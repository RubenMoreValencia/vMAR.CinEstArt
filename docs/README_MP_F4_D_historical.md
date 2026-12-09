# vMAR.CinEstArt — MP-F4-D 0.5.0
Candidato acumulativo A+B+C+D. Base 0.4.0 aceptada operacionalmente. D diagnóstico de tarea normalizada (1..6 filas, 0..255 coordenadas), SVD económica, rango, condición, volumen logarítmico, pseudoinversa, Tikhonov, proyectores. NumAlg y GeoAlgSpa fijados; no fallback. D aislado validado con NumAlg real; full y R pendientes de ejecución macOS.

## CLion/C23 primero
```bash
cd ~/Downloads/vMAR.CinEstArt_MP-F4-D_0.5.0
shasum -a 256 -c SHA256SUMS
export NUMALG_SOURCE="$HOME/Downloads/vMAR.NumAlg"
export GEOALGSPA_SOURCE="$HOME/Downloads/vMAR.GeoAlgSpa"
export MACOSX_DEPLOYMENT_TARGET=15.7
bash scripts/validar_mpf4d_c23.sh deps
```
Abrir carpeta en CLion, perfil Release, opciones `-DCMAKE_PREFIX_PATH=<ruta absoluta>/build-mpf4d/prefix -DBUILD_TESTING=ON -DCIN_CORE_ONLY=OFF`. Reload CMake Project, Build Project. Después `bash scripts/validar_mpf4d_c23.sh native`. Esperado: 5/5 Release y 5/5 ASan/UBSan, 22 símbolos, 3 consumidores, `MP-F4-D 0.5.0 NATIVE PASS`. No se han obtenido todavía esos gates integrales. Evidencia en build-mpf4d/evidence. ZIP sin .git admitido por huellas. Sanitizadores instrumentan CinEstArt, no dependencias Release. No utilizar runners nativos históricos para declarar PASS de D.

## RStudio (después del PASS nativo)
```r
setwd("~/Downloads/vMAR.CinEstArt_MP-F4-D_0.5.0")
source("reference/run_in_RStudio_MP_F4_D.R", encoding="UTF-8")
```
Verifica SHA-256, recibo, regresión A+B+C y oráculo D. Carga dylib/so correcta. R directo, paquete formal pendiente. Si CIN_WORK distinto, conservar valor en R. Ver CSV evidence/R-D-*.

## Python
```bash
PYTHON="$HOME/.venvs/vmar-geo/bin/python"
LIB="$PWD/build-mpf4d/prefix/lib/libvmar_cinestart.dylib"
"$PYTHON" -c 'import numpy; print(numpy.__version__)'
"$PYTHON" reference/oracle.py --lib "$LIB" --out "$PWD/build-mpf4d/evidence/python_A.csv" --full
"$PYTHON" reference/oracle_fk.py --lib "$LIB" --out "$PWD/build-mpf4d/evidence/python_B.csv"
"$PYTHON" reference/oracle_diff.py --lib "$LIB" --out "$PWD/build-mpf4d/evidence/python_C.csv"
"$PYTHON" reference/oracle_diagnostic.py --lib "$LIB" --out "$PWD/build-mpf4d/evidence/python_D.csv" --full
"$PYTHON" reference/study_diagnostic.py --lib "$LIB" --out "$PWD/build-mpf4d/evidence/study_D.csv"
"$PYTHON" benchmarks/diagnostic.py --lib "$LIB" --out "$PWD/build-mpf4d/evidence/benchmark_D.csv"
```
Si NumPy no está instalado, `"$PYTHON" -m pip install numpy` (sólo oráculo/experimentos; núcleo y ctypes no requieren NumPy). Linux usa .so. Conteos D full se reportan al ejecutar, no se presuponen. Benchmark incluye interfaz y diagnóstico de matriz precomputada, no FK/J de C. Para reproducir D aislado en Linux o macOS con NumAlg instalado de versión fijada: `NUMALG_PREFIX=<prefijo> bash scripts/validar_d_aislado.sh`. No equivale a full. Ejemplos y especificación en `examples`, `docs/SPEC_MP_F4_D.md`, `docs/TRAZABILIDAD_MP_F4_D.csv`, `evidence/STATUS.md`. La API D se invoca con J de tarea seleccionado y escalas explícitas; todos los factores y proyectores se expresan en coordenadas normalizadas. `cin_diagnostico` R y `vmar_cinestart.diagnostic.diagnostic` Python. No hace IK ni determina automáticamente rango estructural/lambda. Las capacidades de A+B+C no se alteran. No publicar antes de gates.
