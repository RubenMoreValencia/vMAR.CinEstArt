# vMAR.CinEstArt 1.2.0 — Articulated-system kinematics

**Scientific C23 engine · DSNeuralRNAS philosophy · vMAR ecosystem**  
Author: Rubén Alexander More Valencia.

[Español](README.md) · [CIN-H02 dossier](docs/CIN_H02_1.2.0.md) · [API 1.2.0](docs/API_ABI_1.2.0.md) · [EXT-A contract](docs/SPEC_MP_F4_EXT_A.md) · [MIT](LICENSE)

**Folder status:** CIN-H02 1.2.0 passed the native, Python and R gates on Intel macOS on December 11, 2026. The paired benchmark ran 50 conditions; no general performance improvement is claimed. Before committing, copy its results and receipts from `CIN_WORK/evidence` to `evidence/CIN_H02_1.2.0/`, update the manifest, and review the folder in GitHub Desktop. Remote publication remains the researcher’s decision.

## Architecture and capabilities

```mermaid
flowchart TD
    N[NumAlg 1.2.0] --> G[GeoAlgSpa 1.0.0]
    N --> C[CinEstArt 1.2.0 candidate]
    G --> C
    C --> A[A-E: topology, poses, Jacobians, diagnostics, IK]
    C --> X[EXT-A: accelerations and bias]
    C --> H[CIN-H02: prepared model and batched tasks]
    A --> D[F5-S: intended dynamics consumer]
    X --> D
    C --> R[R: registered interface]
    C --> P[Python: ctypes]
```

| Block | Scientific capability |
|---|---|
| A | Rooted trees, frames, fixed/revolute/prismatic joints |
| B | Forward kinematics, absolute/relative SE(3) poses and point action |
| C | Point/body/spatial Jacobians, tangents and velocities |
| D | SVD, rank, conditioning, pseudoinverse, Tikhonov and projectors |
| E | Local inverse kinematics, bounds, secondary posture and geometric exploration |
| EXT-A | Poses, body twists, twist derivatives, bias and fixed-point acceleration |
| CIN-H02 | Immutable topology preparation and batched point-task evaluation |

Capacity: 1–256 bodies, 0–255 scalar coordinates, up to 32 tangent directions, 1–6 inverse-task components, and up to 256 point tasks per batch. The 30 public C23 symbols from 1.1.0 are preserved and seven CIN-H02 symbols are added. CMake requires GeoAlgSpa 1.0.0 exactly. The source gate verifies NumAlg 1.2.0 by commit and pinned files because its CMake package has no version metadata. SOVERSION stays 0; consumers of CinEstArt 1.2.0 must request the exact version.

The prepared handle copies topology, axes and home poses; state evaluation reuses body order and coordinate offsets. The batch propagates second-order kinematics once and evaluates position, velocity, acceleration and bias for multiple points. No consumer is migrated, real-time behavior is not certified, and no speedup is claimed until measured.

## Second order and the F5-S consumer contract

For each edge, let `X_i = Ad(T_ip)` and `S_i` denote its local joint motion subspace. Recursion computes

$$V_i=X_iV_p+S_iv_i$$

$$A_i=X_iA_p+S_ia_i+\operatorname{ad}(V_i)S_iv_i,$$

$$c_i=A_i(q,v,0).$$

`A_i` is the time derivative of body-twist components, not Cartesian origin acceleration. For a fixed local point `p`, with `V=[ω;u]` and `A=[α;b]`, world acceleration is `R(b + ω×u + α×p + ω×(ω×p))`. Fixed root: V=A=c=0. Gravity is outside CinEstArt.

GeoAlgSpa supplies transforms and spatial algebra, NumAlg numerical algebra. Neither NumPy nor R is a runtime mathematical engine. The new oracles use standard Python and base R; historical regression tools retain their test dependencies (including NumPy in D/E).

## Accepted 1.1.0 baseline evidence (historical for CIN-H02)

The table below records prior EXT-A 1.1.0 acceptance. It does not establish CIN-H02 1.2.0 acceptance; results for the new scope must be recorded under `$CIN_WORK/evidence` by the new sequence.

| Environment | Cumulative checks | Evidence |
|---|---:|---|
| C23 | 98,607 per modality | [Release](evidence/EXT_A/local_gates/cin-ctest.log), [ASan/UBSan](evidence/EXT_A/local_gates/san-ctest.log): 8/8 suites |
| Python | 286,017 | [5/5 pytest](evidence/EXT_A/local_gates/python-pytest.log), [EXT-A 55,464](evidence/EXT_A/local_gates/python_EXT_A.log) |
| R | 232,948 | [R CMD check OK](evidence/EXT_A/local_gates/R-check.log), [EXT-A 33,348](evidence/EXT_A/local_gates/R_EXT_A.log) |
| ABI | 30 symbols from 1.1.0 | [Historical record](evidence/EXT_A/local_gates/public-symbols.txt) |
| F5-S | PASS | [Pendulum torque](evidence/EXT_A/local_gates/consumer_EXT_A.log) |

**617,572 cumulative computational checks** (one C23 modality + R + Python), not independent statistical samples. EXT-A adds 93,530 checks. New raw oracle CSVs are available ([Python](evidence/EXT_A/local_gates/python_EXT_A.csv), [R](evidence/EXT_A/local_gates/R_EXT_A.csv)); A–E totals are from the researcher's execution records. R check used no-manual/no-build-vignettes options; this does not constitute CRAN certification. [Receipts](evidence/EXT_A/local_gates/) identify the same native libraries. The 1.0.0 evidence in `evidence/Final_local_gates` is historical.

### Analytic example and performance

The 2R case (L1=1.5 m; L2=1 m; q=(0,0), v=(1,2) rad/s, a=(0,0)) yields point velocity (0, 4.5, 0) m/s and acceleration (-10.5, 0, 0) m/s². The F5-S preflight matches the analytic pendulum torque of 6.55631030088 N·m; it is not a full dynamics implementation.

The [EXT-A benchmark](evidence/EXT_A/local_gates/benchmark_EXT_A.csv) measures the full call, including FFI packing, topology, FK, propagation and unpacking (20 repetitions per condition). On Intel macOS the 256-body median times were approximately 20.657 ms (chain) and 18.879 ms (tree), with p95 values of 22.598 and 19.791 ms. Models have different mobile-joint counts; the difference cannot be attributed solely to topology. Hard real-time deadlines are not certified.

## Installation from source and C23/CLion validation

Requirements: Git, Bash, CMake, a C23 compiler, Python 3 for the manifest, shasum. Use a fresh working directory. Dependencies are pinned ([lock](docs/dependencies.lock)). Scripts support macOS and Linux; the full validation recorded here was conducted on Intel macOS.

```bash
git clone https://github.com/RubenMoreValencia/vMAR.CinEstArt.git
git clone https://github.com/RubenMoreValencia/vMAR.NumAlg.git
git clone https://github.com/RubenMoreValencia/vMAR.GeoAlgSpa.git
git -C vMAR.NumAlg checkout --detach 695af3e311f42e9b931d9541d01bc447bd61f5cf
git -C vMAR.GeoAlgSpa checkout --detach 1c6c574d97b0c5f746fe0dadd7e5fcdbf14c7804
cd vMAR.CinEstArt
python3 scripts/manifest_final.py
export NUMALG_SOURCE="$(cd ../vMAR.NumAlg && pwd)"
export GEOALGSPA_SOURCE="$(cd ../vMAR.GeoAlgSpa && pwd)"
# On Intel macOS, to reproduce the validated profile:
# export MACOSX_DEPLOYMENT_TARGET=15.7
bash scripts/validar_cin_h02_1_2_0.sh deps
bash scripts/validar_cin_h02_1_2_0.sh native
```

CLion: open the root, Release profile, set `CMAKE_PREFIX_PATH` to the absolute `build-cin-h02/prefix` path, `BUILD_TESTING=ON`, `CIN_CORE_ONLY=OFF`. C23 consumers link `vmar::vmar_cinestart`; see the [F5-S example](examples/consumer_EXT_A.c) and [CIN-H02 consumer](examples/consumer_CIN_H02.c).

```bash
cmake -S examples -B build-consumer -DCMAKE_PREFIX_PATH="$PWD/build-cin-h02/prefix"
cmake --build build-consumer
./build-consumer/cin_consumer_EXT_A
./build-consumer/cin_consumer_CIN_H02
```

## RStudio — vmar.cinestart package

From the repository root, in a fresh session after the native gate:

```r
# If test tools are missing: install.packages(c("roxygen2", "testthat"))
source("reference/run_in_RStudio_CIN_H02_1_2_0.R", encoding="UTF-8")
source("examples/example_EXT_A.R", encoding="UTF-8")
```

The runner requires the native PASS gate, generates NAMESPACE/Rd, builds, checks and installs package 1.2.0 in staging, and includes prepared-wrapper tests. [R package sources and documentation](bindings/R/package/vmar.cinestart/).

## Python — vmar-cinestart package

Python ≥3.10; bindings use the standard library only. Prepare a test environment outside the repository:

```bash
python3 -m venv "$HOME/.venvs/cinestart"
source "$HOME/.venvs/cinestart/bin/activate"
python -m pip install 'setuptools>=77' wheel numpy pytest
export PYTHON="$(command -v python)"
bash scripts/validar_cin_h02_1_2_0.sh python
export PYTHONPATH="$CIN_WORK/python-site"
case "$(uname -s)" in
  Darwin) export CINESTART_LIB="$CIN_WORK/prefix/lib/libvmar_cinestart.dylib";;
  Linux) export CINESTART_LIB="$CIN_WORK/prefix/lib/libvmar_cinestart.so";;
esac
"$PYTHON" examples/example_EXT_A.py
```

NumPy is installed here for historical regressions only, not as a package dependency. Run the new NumPy-free oracle separately:

```bash
"$PYTHON" reference/oracle_motion2.py --lib "$CINESTART_LIB" \
    --out build-mpf4exta/evidence/python_EXT_A.csv
```

After the C23, Python and R gates pass, copy the acceptance receipts and benchmark from `$CIN_WORK/evidence` into `evidence/CIN_H02_1.2.0/`, then update and verify the manifest. The [acceptance sequence](docs/SECUENCIA_ACEPTACION_CIN_H02_1.2.0.md) lists the files. Historical `consolidar_gates_exta.sh` and `consolidar_gates_final.sh` belong to earlier milestones; do not use them to close CIN-H02.

## Documentation, scope and continuity

[EXT-A notebook](examples/CinEstArt_EXT_A.ipynb) · [Oracles](reference/) · [Benchmarks](benchmarks/) · [F5-S contract](docs/CONTRATO_CONSUMIDOR_MP_F5_EXT0.md) · [Gap matrix](docs/MATRIZ_BRECHAS_MP_F5_EXT0.csv) · [1.0.0 history](docs/historical_1.0.0/) · [Historical 1.0.0 API](docs/API_ABI_1.0.0.md).

The current profile has n_q=n_v, fixed root and acyclic trees. Floating bases, nonscalar joints, closed loops, dynamics, time planning, contact and general constrained optimization are outside the implementation. IK is local; diagnostics depend on declared scales and expected rank. Unresolved governing SPEC-04–06/D04 remain pending. No generality beyond implemented capabilities is certified.

Next consumer: **vMAR.DinDifMBody, F5-S profile**. Dynamics and forces belong to that engine; differential integration to vMAR, time planning to PlanTray, and control to CtrlMov. Extend capabilities only when scientifically justified by a consumer.

Author: Rubén Alexander More Valencia. [CITATION.cff](CITATION.cff) · [CHANGELOG](CHANGELOG.md) · [MIT license](LICENSE). Cite the concrete revision, dependency revisions and experimental protocol.
