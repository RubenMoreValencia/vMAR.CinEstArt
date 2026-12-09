# vMAR.CinEstArt 1.0.0 — release candidate
Articulated-system kinematics in C23: topology, forward/differential kinematics, spectral diagnostics and local inverse kinematics. Preserves the validated 0.6.0 mathematical source. Pinned engines: NumAlg 1.2.0 and GeoAlgSpa 1.0.0. Fixed-root trees, scalar fixed/revolute/prismatic joints; 256 bodies, 255 coordinates. No general nq≠nv, closed loops, dynamics or global trajectory planning.

[Spanish installation and reproducibility guide](README.md) · [Scientific specification](docs/SPEC_CinEstArt_1.0.0.md) · [API/ABI](docs/API_ABI_1.0.0.md) · [Evidence status](evidence/STATUS.md) · [Publication guide](docs/GUIA_PUBLICACION.md).

Run the native gate (`scripts/validar_mpf4final_c23.sh deps` then `native`), RStudio runner (`reference/run_in_RStudio_MP_F4_Final.R`), and installed Python gate (`scripts/validar_mpf4final_python.sh`). Set pinned dependency source paths and the Python interpreter as described in README.md. After successful validation, `scripts/consolidar_gates_final.sh` records receipts and promotes checked R documentation. No remote action is performed.

Historical 0.6.0 results are not final-version execution evidence. In this preparation environment the 1.0.0 isolated core and inverse solver, installed Python smoke tests and source-preservation checks passed. Full GeoAlgSpa-linked execution and formal R check remain pending. Original SPEC-04–06/D04 and scope resolution for nonscalar generalized coordinates remain outstanding. MIT license.
