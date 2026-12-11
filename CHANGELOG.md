# 1.2.0 candidate — CIN-H02 (2026-12-11)

- Add immutable prepared topology, cached body order and coordinate offsets, second-order state evaluation, and batched fixed-point tasks.
- Preserve the accepted 1.1.0 EXT-A base and its 30 public symbols; add seven C symbols. Keep SOVERSION 0 and exact NumAlg 1.2.0 / GeoAlgSpa 1.0.0 dependency pins.
- Add C, Python, and R interfaces, an installed C consumer, acceptance runners, and paired time/memory benchmark. Native, R and Python acceptance plus benchmark remain pending on the target Mac; this candidate is not a publication receipt.
- Include `Rinternals.h` and register `.Call` methods in the correct `R_registerRoutines` slot; align Python distribution metadata/tests to version 1.2.0.
- Align the EXT-A R oracle's package-version guard with the 1.2.0 package under acceptance.
- CIN-H03 remains closed because the current point-bias API covers the consumer need. CIN-H04 remains deferred under the fixed-root scalar-joint profile. No consumer migration is included.

# 1.1.0 — MP-F4-EXT-A RDOC (2026-12-09)

- Add second-order body kinematics, bias and fixed-point acceleration for F5-S. Four additive symbols; 26 previous symbols preserved. No new external runtime mathematical dependency.
- Native 8/8 suites per modality; 98,607 checks per modality, 30 symbols and five installed consumers. F5-S pendulum preflight PASS.
- Python 286,017 oracle checks, 5/5 pytest; R 232,948 checks, R CMD check Status: OK. RDOC regenerates the two new help files.
- Preserve 1.0.0 historical evidence; record 1.1.0 raw second-order oracles and full-call benchmark. Bilingual documentation and clean publication tree. No automatic remote changes or release tag.
- Scope remains fixed-root scalar joints; general nq!=nv and original governing specifications remain pending.

# Changelog

## 1.0.0 — MP-F4-Final-DOC (2026-12-09)

- Bilingual scientific README, navigable evidence and reproducible C23, R and Python examples.
- Reconcile specification, API/ABI, traceability, publication guide and citation with actual HF1 results.
- Documentation and SHA-256 manifest only: no change to mathematical code, ABI, dependencies, package versions or experimental data. No tag or release created by DOC.
- Fixed-root scalar-joint scope maintained; nonscalar coordinates and original SPEC-04–06/D04 resolution remain pending.

## 1.0.0 — MP-F4-Final HF1 (2026-12-09)

- Align R deployment target to installed libraries (15.7 in the validated run); escape non-ASCII R string and remove unsupported check option.
- SPDX MIT metadata and license file for Python; receipt preflight and checked roxygen metadata promotion.
- Native: 7/7 suites Release and ASan/UBSan, 93,889 checks per modality, 26 symbols and four consumers. R: 199,600 checks, R CMD check Status OK (without manual/vignettes). Python: 230,553 checks, 4/4 pytest.
- Three gates passed and binary fingerprints matched. Nonlinear benchmark: 150/150 reached, maximum normalized residual 4.95e-10. [Published evidence](evidence/Final_local_gates/).
- No change to mathematical source or ABI.

## 1.0.0 — MP-F4-Final initial candidate

- Preserve 21 native mathematical sources, headers and tests byte-for-byte from 0.6.0; retain 26 symbols and SOVERSION 0.
- Formal R package (9 registered bridges, 13 exports), installable Python package, trace helper, nonlinear benchmark and consolidated specification.
- Initial isolated checks passed; initial macOS R check reported two warnings, corrected by HF1.

## 0.6.0 — MP-F4-E

- Local position/orientation IK, accepted-step trace, joint bounds, secondary posture, exploration and three spectral strategies.
- Operational macOS acceptance: 7 suites, 93,889 native checks per modality, 230,553 Python and 199,600 R. E: 151 conditions, 143 reached, 7 stalled, 1 iteration limit.

## 0.5.0 — MP-F4-D

- Normalized SVD, expected rank, deficit, conditioning, log task volume, pseudoinverse, Tikhonov, task projector and null action using NumAlg.
- Operational acceptance: 22 symbols, 5 suites and independent R/Python oracles.

## 0.4.0 — MP-F4-C

- Point/body/spatial Jacobians, tangent directions and recursive velocities using GeoAlgSpa and NumAlg.
- Operational acceptance: 19 symbols, 4 suites, independent oracles and chain/tree benchmark.

## 0.3.0 — MP-F4-B

- Rooted-tree forward kinematics, relative poses, point action, transactional outputs and flat C/R/Python interfaces.
- Operational acceptance: 14 symbols, 3 suites and independent oracles.

## 0.2.0 — MP-F4-A / HF1 / HF2-R

- Topology, frame IDs, separate nq/nv fields and fixed/revolute/prismatic exponential coordinates.
- Pinned build-input blobs, installed consumer workflow and integrity receipts.
- HF2-R uses .dylib on macOS instead of R's .so suffix. Operational native, R and Python acceptance.

Historical records and version-specific specifications remain in [evidence](evidence/) and [docs](docs/).
