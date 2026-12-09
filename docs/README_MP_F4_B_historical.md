# vMAR.CinEstArt — MP-F4-B 0.3.0
Candidato acumulativo de cinemática directa. A HF1/HF2 aceptada para continuidad; B implementada, pendiente de ejecución integral. No constituye publicación.

## 1. CLion/C23: primero
Descomprimir en Downloads y verificar integridad:
```bash
cd ~/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0
shasum -a 256 -c SHA256SUMS
export NUMALG_SOURCE="$HOME/Downloads/vMAR.NumAlg"
export GEOALGSPA_SOURCE="$HOME/Downloads/vMAR.GeoAlgSpa"
export MACOSX_DEPLOYMENT_TARGET=15.7
bash scripts/validar_mpf4b_c23.sh deps
```
Las dependencias se instalan en prefijo aislado B, sin cambiar las fuentes ni reabrir las pruebas de cierre de NumAlg/GeoAlgSpa. Se aceptan ZIP sin .git si todos los blobs fijados coinciden. No omitir una discrepancia.
Abrir carpeta B en CLion como CMake. Perfil Release, toolchain C23 habitual, opciones CMake `-DCMAKE_PREFIX_PATH=<ruta absoluta del proyecto>/build-mpf4b/prefix -DBUILD_TESTING=ON -DCIN_CORE_ONLY=OFF`. Reload CMake Project y Build Project. Ejecutar `test_core`, `test_joint`, `test_fk` o CTest. Luego gate canónico en Terminal de CLion:
```bash
bash scripts/validar_mpf4b_c23.sh native
```
Esperado: CTest 3/3 Release y sanitizers; 14 símbolos A+B, consumidor instalado PASS, `MP-F4-B 0.3.0 NATIVE PASS`. Evidencia `build-mpf4b/evidence/`. La instrumentación ASan/UBSan es de CinEstArt, no de dependencias Release. Alternativa `all` realiza deps y native.

## 2. RStudio (sesión nueva, después del NATIVE PASS)
```r
setwd("~/Downloads/vMAR.CinEstArt_MP-F4-B_0.3.0")
source("reference/run_in_RStudio_MP_F4_B.R", encoding="UTF-8")
```
Verifica hash de las dylib, usa `.dylib` en Darwin y `.so` en Linux (no .Platform$dynlib.ext). Repite A 1464 filas y ejecuta B (28089 previstas). R consume el motor real sin recompilar, no hay fallback. CSV `evidence/R-...` y `evidence/R-B-...`. Direct DLL, paquete formal R pendiente. Si se usó CIN_WORK diferente, establecerlo también en R.

## 3. Python (terminal, raíz del proyecto)
```bash
PYTHON="$HOME/.venvs/vmar-geo/bin/python"
LIB="$PWD/build-mpf4b/prefix/lib/libvmar_cinestart.dylib"
"$PYTHON" reference/oracle.py --lib "$LIB" --out "$PWD/build-mpf4b/evidence/python_A.csv" --full
"$PYTHON" reference/oracle_fk.py --lib "$LIB" --out "$PWD/build-mpf4b/evidence/python_B.csv"
"$PYTHON" benchmarks/fk.py --lib "$LIB" --out "$PWD/build-mpf4b/evidence/benchmark_fk.csv"
```
En Linux sustituir .dylib por .so. A 3648 filas y B 30133 filas previstas (incluye referencias analíticas y rechazos). Para instalar binding: `"$PYTHON" -m pip install -e bindings/python`; definir CINESTART_LIB con ruta instalada. `examples/example_B.py`, `examples/example_B.R`, `examples/CinEstArt_B.ipynb` ilustran FK 2R. Repetir por q para trayectorias; no integración temporal.

## 4. Documentación y límites
`docs/SPEC_MP_F4_B.md`, `docs/TRAZABILIDAD_MP_F4_B.csv`, header fk.h, inventario de fuentes, estado `evidence/STATUS.md`. A se conserva en src/core.c, src/joint.c y tests originales. B no incluye fuerzas, Jacobianos, inversa, lazos cerrados ni juntas multidimensionales. Capacidad 256 cuerpos, sin truncar cadenas. Aquí se ejecutó regresión A core y el oráculo referencia-only B, no paridad nativa B. No publicar antes de completar gates. Preparar repositorio final con GitHub Desktop sólo tras autorización; no se hicieron cambios remotos.
