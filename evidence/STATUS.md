# MP-F4-Final — 1.0.0 candidate (09/12/2026)
## Historical evidence
0.6.0 macOS user-reported native 7/7 suites, 93,889 checks per Release/sanitizer, 26 symbols, 4 consumers. Python 230,553; R 199,600. 524,042 total excluding repeated sanitizer. See E_historical_macos_C23.md and E_historical_R_Python_summary.md. Raw local CSVs not retrieved. Earlier evidence remains version-specific.

## Actual execution in current preparation environment
- Original 0.6.0 manifest verified; 21 C files/headers/tests byte-identical (Final_math_source_preservation.log).
- NumAlg real pinned Git HEAD and 31 build-input blobs verified.
- CMake 1.0.0 core-only Release, 181 checks PASS; not a full engine.
- Isolated E+D with real NumAlg: 102 Release, 102 ASan/UBSan; Python 3197/3197, 151 conditions, study 36/182. See Final_E_isolated.log; independent analytic callback, not full articulated engine.
- Python 1.0.0 installed in separate target directory; 3 pytest passed, 1 full articulated test explicitly skipped (Final_python_install.log, Final_python_pytest_isolated.log).
- Full CMake configuration attempted and failed because GeoAlgSpa 1.0.0 CMake package is not installed here (Final_full_configure.log). R executable absent. No stubs. No R roxygen generation, R CMD check or full linked tests were executed for 1.0.0 here.

## Gate status
G0: original base and dependency contracts verified within available sources; literal SPEC-04–06/D04 unresolved. G1: scientific consolidated specification for scalar profile; nq≠nv not implemented. G2: historical references and new isolated tests pass; final full experiments pending. G3: full native release/sanitizers/installed consumer and ABI symbol check pending. G4: full Python installation tests and R package check pending. R namespace/Rd are preseeded for HF1 bootstrap; regenerate in staging, promote only after check. Nonlinear benchmark prepared, not executed. No remote publication.
