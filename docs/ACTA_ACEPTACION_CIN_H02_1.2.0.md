# Acta de aceptación — vMAR.CinEstArt 1.2.0 CIN-H02

**Fecha de ejecución:** 11 de diciembre de 2026  
**Plataforma:** macOS Sequoia 15.7.9, `x86_64-apple-darwin20`, Apple Clang 17.0.0, R 4.6.0  
**Directorio de validación informado:** `Validacion_CinEstArt_CIN-H02_1.2.0_run2`

## Resultado por gate

| Gate | Resultado informado |
|---|---|
| Dependencias | NumAlg 1.2.0 y GeoAlgSpa 1.0.0 instalados; recibos SHA-256 válidos. NumAlg: commit fijado y 31 archivos de build fijados PASS. |
| C23 nativo | `vMAR.CinEstArt 1.2.0 CIN-H02 NATIVE PASS`; ABI 37/37 símbolos; ASan/UBSan 9/9 suites; seis consumidores instalados, incluido CIN-H02. |
| Python | Paquete `vmar-cinestart` 1.2.0; pytest 7/7; oráculo EXT-A 55 464/55 464, 19 modelos y error absoluto máximo `3.907985e-14`. |
| Benchmark | 50 condiciones apareadas; se registran tiempos y memoria, sin certificación de tiempo real ni afirmación previa de mejora. El CSV original debe copiarse desde el directorio de validación. |
| R | Paquete 1.2.0 instalado; `R CMD check Status: OK`; testthat OK; oráculos independientes A–E y EXT-A: 232 948 comprobaciones; `vMAR.CinEstArt 1.2.0 CIN-H02 R PASS`. |

## Trazabilidad R

| Oráculo | Comprobaciones |
|---|---:|
| Pose | 1 464 |
| Cinemática directa (FK) | 28 089 |
| Diferencial | 147 965 |
| Diagnóstico | 20 523 |
| Inversa | 1 559 |
| EXT-A segundo orden | 33 348 |
| **Total R** | **232 948** |

## Cierre para versionado

Los gates técnicos se consideran aprobados según los registros compartidos por el investigador. Para conservar la trazabilidad en el repositorio, copiar los logs y recibos de `$CIN_WORK/evidence` a `evidence/CIN_H02_1.2.0/`, incluido `benchmark_CIN_H02.csv`. Después regenerar y verificar `SHA256SUMS`. El archivo benchmark debe leerse como medición de una máquina y carga concretas; no representa garantía de rendimiento general.
