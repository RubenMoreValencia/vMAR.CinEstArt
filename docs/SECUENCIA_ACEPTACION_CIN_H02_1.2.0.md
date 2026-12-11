# Secuencia de aceptación local — vMAR.CinEstArt 1.2.0 CIN-H02

## Estado

Los gates C23, Python y R fueron ejecutados en el Mac de aceptación el 11 de diciembre de 2026 y terminaron en PASS. El benchmark generó 50 condiciones apareadas. Para completar el expediente versionado, copie el CSV y los recibos de `$CIN_WORK/evidence` a `evidence/CIN_H02_1.2.0/`, revise el manifiesto y continúe con GitHub Desktop.

## Preparación

Use una carpeta de trabajo nueva y mantenga juntas las tres fuentes fijadas: CinEstArt 1.2.0 candidato, NumAlg 1.2.0 en el commit `695af3e311f42e9b931d9541d01bc447bd61f5cf`, y GeoAlgSpa 1.0.0 en el commit `1c6c574d97b0c5f746fe0dadd7e5fcdbf14c7804`. La Directiva permite conservar GeoAlgSpa 1.0.0 porque CIN-H02 no consume sus funciones nuevas. No copie el árbol de NumAlg 1.3.0 a esta aceptación.

En Terminal, desde la raíz `vMAR.CinEstArt`:

```bash
export NUMALG_SOURCE="/ruta/a/vMAR.NumAlg_1.2.0"
export GEOALGSPA_SOURCE="/ruta/a/vMAR.GeoAlgSpa_1.0.0"
export CIN_WORK="/ruta/nueva/Validacion_CinEstArt_CIN-H02_1.2.0"
# En macOS Intel, igual que el entorno usado para EXT-A:
export MACOSX_DEPLOYMENT_TARGET="15.7"
bash scripts/validar_cin_h02_1_2_0.sh deps
bash scripts/validar_cin_h02_1_2_0.sh native
```

`deps` valida las fuentes y construye las dependencias fijadas. `native` verifica el recibo de dependencias, ejecuta suites Release y ASan/UBSan, instala la biblioteca en el prefijo aislado y compila/ejecuta los seis consumidores, incluido CIN-H02. Si se usa CLion, configurar el perfil Release con `CMAKE_PREFIX_PATH` igual a `$CIN_WORK/prefix`; después ejecutar los comandos anteriores en la Terminal de CLion.

## Python

Use el entorno Python de validación existente o uno con `numpy`, `pytest`, `setuptools>=77` y `wheel`. El binding de ejecución de CinEstArt continúa usando solo la biblioteca estándar.

```bash
export PYTHON="$(command -v python3)"
bash scripts/validar_cin_h02_1_2_0.sh python
```

Esta fase exige el marcador NATIVE PASS; instala el binding en staging, ejecuta `pytest`, corre el oráculo EXT-A y produce el benchmark CIN-H02 con huella de la biblioteca.

## RStudio

En una sesión R nueva, `getwd()` debe ser la raíz candidata. Instale previamente `roxygen2` y `testthat` si faltan; defina `CIN_WORK` en el entorno de R con la misma carpeta de aceptación usada en Terminal. Luego:

```r
Sys.setenv(CIN_WORK="/ruta/nueva/Validacion_CinEstArt_CIN-H02_1.2.0")
source("reference/run_in_RStudio_CIN_H02_1_2_0.R", encoding="UTF-8")
```

El script exige el marcador NATIVE PASS, trabaja sobre una copia en `R-source`, regenera NAMESPACE y documentación roxygen, ejecuta `R CMD build`, `R CMD check`, instala el tarball comprobado y corre el oráculo R de EXT-A. Las pruebas `testthat` incluyen la paridad preparada y el lote de tareas.

## Evidencia que debe acompañar el commit

Copiar `evidence/benchmark_CIN_H02.csv`, `evidence/installed.sha256`, `evidence/public-symbols.txt`, `evidence/symbol-gate.log`, `evidence/native-pass.txt`, `evidence/python-pass.txt`, `evidence/R-pass.txt`, y los logs de `cin-ctest`, `san-ctest`, `R-check`, `python-pytest` y oráculos desde `$CIN_WORK/evidence` a `evidence/CIN_H02_1.2.0/`. El CSV de benchmark registra sistema, SHA-256, repeticiones, medianas, p95, coste de preparación y memoria. Interpretarlo como evidencia de esta máquina y carga; no como garantía de tiempo real ni como afirmación general de superioridad.

Al terminar la copia de evidencia, ejecutar `python3 scripts/manifest_final.py --write` y luego `python3 scripts/manifest_final.py`; revisar `git diff` y la carpeta con GitHub Desktop. No migrar DinDifMBody ni CtrlMov en este hito.
