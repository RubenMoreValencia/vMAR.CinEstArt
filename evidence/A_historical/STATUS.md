# Estado de ejecución real
- NumAlg commit coincidente y árbol Git limpio; compilación e instalación Release en Linux, log adjunto. No se repiten gates de cierre de NumAlg.
- Core Release 181 comprobaciones, 1/1 suite.
- Core ASan/UBSan 181 comprobaciones, 1/1 suite. CinEstArt instrumentado; NumAlg dependencia Release no instrumentada.
- Oráculo Python independiente 2184/2184 filas (no escenarios independientes). Importación de fuente Python directa. No pip instalado.
- Full: configuración CMake bloqueada por vmar_geoalgspa 1.0.0 ausente. No compilar con stubs. Pose, consumidor instalado, R, RStudio, R CMD check, package R, paridad full, benchmarks formales y ABI final pendientes.
- No hay publicación ni cambios en repositorios remotos. La carpeta no es una versión final ni candidato de cierre.

## HF1
- 31 NumAlg build-input blobs matched with Git metadata and without it. Altered src/numalg.c rejected. See hf1_source_lock.log.
- 20 GeoAlgSpa build-input blob IDs retrieved at the pinned commit; no complete source tree available locally for executing this verification.
- Bash syntax checked; full native and R runners not executed here. Original mathematical sources and tests unchanged. macOS verification pending.
