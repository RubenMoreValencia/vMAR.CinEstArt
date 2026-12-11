#!/usr/bin/env python3
"""Paired CIN-H02 benchmark; reports measurements and makes no speed claim."""
import argparse, csv, hashlib, math, platform, statistics, sys, time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "reference"))
from oracle_fk import cases, Engine
from vmar_cinestart import PreparedModel
from vmar_cinestart.second_order import motion2, point_acceleration


def summary(samples):
    ordered = sorted(samples)
    return statistics.median(ordered), ordered[max(0, math.ceil(.95 * len(ordered)) - 1)]


def break_even(prepare_us, baseline_us, prepared_us):
    saving = baseline_us - prepared_us
    return math.ceil(prepare_us / saving) if saving > 0 else "not_observed"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--lib", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--reps", type=int, default=100)
    args = ap.parse_args()
    if args.reps < 5:
        raise SystemExit("Use at least 5 repetitions")

    eng = Engine(args.lib)
    digest = hashlib.sha256(Path(args.lib).read_bytes()).hexdigest()
    rows = []
    for name, frames, parents, kinds, axes, home, q in cases():
        if len(frames) not in (1, 16, 64, 128, 256):
            continue
        v, a = [.2] * len(q), [-.1] * len(q)
        moving = [i for i, kind in enumerate(kinds) if kind]
        body = moving[-1] if moving else 0
        points = [(body, [0.1 * (j + 1), 0.05, -0.02]) for j in range(64)]

        t0 = time.perf_counter_ns()
        prepared = PreparedModel(eng, frames, parents, kinds, axes, home)
        prepare_us = (time.perf_counter_ns() - t0) / 1000
        try:
            native = prepared._lib.vmar_cin_prepared_storage_bytes
            native.argtypes = [type(prepared._handle)]
            native.restype = __import__('ctypes').c_size_t
            storage = native(prepared._handle)
            prepared.motion2(q, v, a)
            full, reused = [], []
            for _ in range(args.reps):
                t0 = time.perf_counter_ns()
                motion2(eng, frames, parents, kinds, axes, home, q, v, a)
                full.append((time.perf_counter_ns() - t0) / 1000)
                t0 = time.perf_counter_ns()
                prepared.motion2(q, v, a)
                reused.append((time.perf_counter_ns() - t0) / 1000)
            full_med, full_p95 = summary(full)
            prep_med, prep_p95 = summary(reused)
            rows.append([name, len(frames), len(q), "motion2", 1, args.reps,
                         prepare_us, storage, full_med, full_p95, prep_med, prep_p95,
                         break_even(prepare_us, full_med, prep_med), platform.platform(), digest])

            for count in (1, 4, 16, 64):
                tasks = points[:count]
                scalar, batch = [], []
                for _ in range(args.reps):
                    t0 = time.perf_counter_ns()
                    current = motion2(eng, frames, parents, kinds, axes, home, q, v, a)
                    for bi, point in tasks:
                        point_acceleration(eng, current['pose'][bi], current['velocity'][bi],
                                           current['acceleration'][bi], point)
                        point_acceleration(eng, current['pose'][bi], current['velocity'][bi],
                                           current['bias'][bi], point)
                    scalar.append((time.perf_counter_ns() - t0) / 1000)
                    t0 = time.perf_counter_ns()
                    prepared.tasks2(q, v, a, tasks)
                    batch.append((time.perf_counter_ns() - t0) / 1000)
                scalar_med, scalar_p95 = summary(scalar)
                batch_med, batch_p95 = summary(batch)
                rows.append([name, len(frames), len(q), "point_tasks", count, args.reps,
                             prepare_us, storage, scalar_med, scalar_p95, batch_med, batch_p95,
                             break_even(prepare_us, scalar_med, batch_med), platform.platform(), digest])
        finally:
            prepared.close()

    with open(args.out, "w", newline="", encoding="utf-8") as stream:
        writer = csv.writer(stream)
        writer.writerow(["case", "bodies", "nq", "workload", "tasks", "reps",
                         "prepare_us", "storage_bytes", "baseline_median_us", "baseline_p95_us",
                         "prepared_median_us", "prepared_p95_us", "estimated_break_even_calls",
                         "platform", "library_sha256"])
        writer.writerows(rows)
    print(f"CIN-H02 benchmark: {len(rows)} paired conditions; no real-time or speedup claim")


if __name__ == "__main__":
    main()
