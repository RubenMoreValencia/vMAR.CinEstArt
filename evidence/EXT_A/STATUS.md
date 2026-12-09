# EXT-A 1.1.0 RDOC — validación consolidada (2026-12-09)

Gates locales del investigador aprobados en macOS 15.7.9 Intel, AppleClang 17, R 4.6.0. El exportador verifica recibos, CSV nuevos, logs, manifiesto, símbolos y documentación generada; no repite las pruebas. R CMD check Status: OK, sin manual ni viñetas. RDOC regeneró ambos Rd, NAMESPACE y documentación promovida desde el archivo fuente comprobado. [R-roxygen](local_gates/R-roxygen.log) · [R-check](local_gates/R-check.log).

| Entorno | A–E | EXT-A | Total |
|---|---:|---:|---:|
| C23 por modalidad | 93889 | 4718 | 98607 |
| Python | 230553 | 55464 | 286017 |
| R | 199600 | 33348 | 232948 |

Total 617572 sin duplicar sanitizadores. 8/8 suites por modalidad; 5/5 pytest; 30 símbolos y 5 consumidores instalados. Recuento A–E según transcripciones del investigador. El preflight F5-S dio 6.55631030088 N·m, coincidente con la referencia. Los nuevos CSV completos se conservan. Error absoluto máximo Python 3.90798505e-14, R 5.68434189e-14, según sus CSV; todos los valores satisfacen sus tolerancias. Las huellas nativas/R/Python son iguales. SHA-256 del motor en el benchmark: `a3f55ef2806807703fcba1ffd7ad7916dba2dac12fd0e914a642cb3ed1499102`.

[Recibos y registros locales](local_gates/) · [Python CSV](local_gates/python_EXT_A.csv) · [R CSV](local_gates/R_EXT_A.csv) · [Benchmark](local_gates/benchmark_EXT_A.csv).

## Rendimiento

| Modelo | Cuerpos | nq | Mediana (ms) | p95 (ms) | Max (ms) |
|---|---:|---:|---:|---:|---:|
| chain/1 | 1 | 0 | 0.035437 | 0.045438 | 0.054000 |
| tree/1 | 1 | 0 | 0.036344 | 0.044347 | 0.047856 |
| chain/16 | 16 | 9 | 1.106361 | 1.123888 | 1.126782 |
| tree/16 | 16 | 7 | 0.951183 | 1.022427 | 1.145261 |
| chain/64 | 64 | 38 | 4.872658 | 4.955549 | 4.965554 |
| tree/64 | 64 | 46 | 4.869601 | 5.016986 | 5.092471 |
| chain/128 | 128 | 82 | 9.879777 | 11.193664 | 12.345749 |
| tree/128 | 128 | 86 | 9.270373 | 9.443520 | 9.520622 |
| chain/256 | 256 | 184 | 20.656815 | 22.598438 | 22.663407 |
| tree/256 | 256 | 168 | 18.879258 | 19.790797 | 20.216590 |

20 repeticiones por condición; llamada completa, incluye FFI y preparación. Escalabilidad observada aproximadamente lineal en los tamaños ensayados, no prueba de complejidad asintótica. El número de coordenadas difiere entre cadena y árbol. No se certifica tiempo real.

## Decisión científica

Perfil escalar F5-S aceptado para iniciar DinDifMBody. No se amplían articulaciones o coordenadas por anticipación. No se implementa dinámica, interpolación temporal ni control en CinEstArt. Requisitos históricos SPEC-04–06/D04 y generalización nq≠nv permanecen pendientes; no bloquean el consumidor escalar. Evidencia de 1.0.0 intacta. La publicación remota y tag son responsabilidad del investigador.

## Registro histórico de preparación (antes de las pruebas macOS)

# EXT-A 1.1.0 — candidato

- EXT-0 referencia matemática reproducida por investigador: 3541/3541 vectores, 19128 componentes, máximo 8.3932861e-14 en NumPy 2.5.5; no era ejecución nativa.
- Nuevo oráculo Python sin NumPy, modo reference-only: 3126/3126 comprobaciones, 19 modelos, máximo absoluto 1.0000086e-06 (diferencias finitas, tolerancia 3e-5 relativa a max(1,|ref|)). No es gate nativo.
- Clang C2x -Wall -Wextra -Werror -pedantic: sintaxis de src/second_order.c, test y consumidor F5-S aprobada contra encabezados NumAlg reales y subconjunto declarativo de GeoAlgSpa pin 1c6c574d. Compilación de objeto sin enlace; no se usa un motor Geo simulado.
- Pila local observada en objeto Clang -O2: motion2 95000 bytes, bridge 96408 bytes; estos marcos pueden acumularse con llamadas y dependencias. No constituye medición del máximo de pila total ni certificación temporal.
- C23 integral, R, Python native parity y benchmark nuevos pendientes de ejecución en macOS con dependencias reales. Los recibos 1.0.0 permanecen históricos e intactos; no se promoverán a 1.1.0.
- Sin acciones remotas. Sin nuevas dependencias de runtime externas. No se alteran fuentes matemáticas A–E; se añade second_order.c y encabezado/puentes, versión y construcción de paquetes.
- NumAlg 1.2.0: commit fijado y 31/31 blobs de compilación verificados; construcción e instalación efectiva en Linux/Clang. Regresión aislada del núcleo A: 181/181 checks, CTest 1/1. No es una prueba de la implementación EXT-A enlazada con GeoAlgSpa.
- Ensamblaje de prueba sobre copia de 1.0.0+HF1: 294 entradas verificadas; 20 archivos nativos originales preservados (el encabezado agregado se amplía). La prueba de ensamblaje se ejecutó sin inventar recibos; el aplicador de producción rechazó esa copia por ausencia de recibos reales. El aplicador de producción exige la base validada del investigador.
- Instalación de distribución Python 1.1.0 en directorio aislado: PASS, Requires-Dist vacío; importación de las dos nuevas interfaces con python -S, sin cargar NumPy. No se ejecutó una llamada nativa.

