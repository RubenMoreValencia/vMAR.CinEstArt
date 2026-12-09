# MP-F4-Final-DOC — vMAR.CinEstArt 1.0.0 (2026-12-09)

## Estado actual: HF1 aprobado tecnológicamente

Ejecución comunicada por el investigador en macOS 15.7.9 Intel, AppleClang 17, R 4.6.0, roxygen2 8.1.1, NumPy 2.5.5 y pytest 9.2.0. Recibos consolidados en [Final_local_gates](Final_local_gates/).

| Gate | Resultado | Evidencia |
|---|---|---|
| G0 | Base preservada, dependencias fijadas | [Registro](Final_math_source_preservation.log) |
| G1 | Especificación del perfil escalar; requisitos generales pendientes | [SPEC](../docs/SPEC_CinEstArt_1.0.0.md) |
| G2 | 230.553 Python, 199.600 R; 150/150 benchmark no lineal | [Python](Final_local_gates/python-final-pass.txt), [R](Final_local_gates/R-final-pass.txt), [CSV](Final_local_gates/benchmark_nonlinear.csv) |
| G3 | Native PASS: 7/7 Release y sanitizer, 93.889 por modalidad, 26 símbolos, cuatro consumidores | [Recibo](Final_local_gates/native-pass.txt), [Release](Final_local_gates/cin-ctest.log), [Sanitizer](Final_local_gates/san-ctest.log), [API](Final_local_gates/public-symbols.txt) |
| G4 | R CMD check Status OK (sin manual ni viñetas), roxygen2 y testthat; Python 4/4 pytest | [R](Final_local_gates/R-check.log), [roxygen](Final_local_gates/R-roxygen.log), [pytest](Final_local_gates/python-pytest.log) |

Total 524.042 comprobaciones Release + R + Python, excluyendo la repetición bajo sanitizadores. Los conteos de oráculos completos proceden de las transcripciones del investigador; se publicaron recibos, logs seleccionados y benchmarks, no todos los CSV crudos. DOC no reejecutó las pruebas.

Las huellas [C23](Final_local_gates/installed.sha256), [R](Final_local_gates/R-installed.sha256) y [Python](Final_local_gates/python-installed.sha256) coinciden. [Hash del paquete R](Final_local_gates/R-package-sha256.log). La consolidación original verificó 271 entradas del manifiesto.

## Resultados experimentales

- Oráculo E: 151 condiciones, 143 alcanzadas, 7 estancamientos, 1 límite de iteraciones.
- [Benchmark lineal](Final_local_gates/benchmark_E.csv): 12 condiciones × 10 repeticiones; no caracteriza la no linealidad general.
- [Benchmark no lineal HF1](Final_local_gates/benchmark_nonlinear.csv): 15 condiciones × 10 repeticiones, 150 alcanzadas, 0 estancadas, 0 límites; máximo residual normalizado 4.948319016410617e-10.
- No se afirma superioridad universal, certificación CRAN, seguridad física ni tiempo real.

## Pendientes científicos

Perfil n_q=n_v, raíz fija, árbol acíclico y articulaciones escalares. Caso general n_q≠n_v no implementado; SPEC-04–06/D04 no recuperados literalmente. La delimitación describe lo implementado y no resuelve por sí misma los requisitos rectores. DOC no crea tag/release. [Trazabilidad](../docs/TRAZABILIDAD_FINAL.csv).

## Registro histórico de preparación (anterior a HF1 y a las ejecuciones macOS)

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

El apartado anterior se conserva como registro histórico. Los pendientes de ejecución integral se resolvieron mediante los gates HF1 descritos arriba; sus observaciones sobre el entorno original de elaboración permanecen intactas.
