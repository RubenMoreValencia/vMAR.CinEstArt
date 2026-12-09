# vMAR.CinEstArt — MP-F4-C 0.4.0
Candidato acumulativo de cinemática diferencial. A+B operacionalmente aceptados; C implementado, pendiente de gate nativo y paridad integral. La distribución no es una publicación. NumAlg y GeoAlgSpa fijados en `docs/dependencies.lock`. No hay fallback.

## 1. CLion/C23: primero
Descomprimir en Downloads y verificar integridad:
```bash
cd ~/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0
shasum -a 256 -c SHA256SUMS
export NUMALG_SOURCE="$HOME/Downloads/vMAR.NumAlg"
export GEOALGSPA_SOURCE="$HOME/Downloads/vMAR.GeoAlgSpa"
export MACOSX_DEPLOYMENT_TARGET=15.7
bash scripts/validar_mpf4c_c23.sh deps
```
Abrir la carpeta C en CLion, perfil Release, toolchain C23 habitual. Opciones CMake `-DCMAKE_PREFIX_PATH=<ruta absoluta del proyecto>/build-mpf4c/prefix -DBUILD_TESTING=ON -DCIN_CORE_ONLY=OFF`. Reload CMake Project y Build Project. Ejecutar `test_core`, `test_joint`, `test_fk`, `test_differential` o CTest. Gate canónico en Terminal de CLion:
```bash
bash scripts/validar_mpf4c_c23.sh native
```
Esperado (no obtenido aún): 4/4 CTest Release y sanitizer, 19 símbolos A+B+C, ambos consumidores instalados PASS, `MP-F4-C 0.4.0 NATIVE PASS`. Evidencia `build-mpf4c/evidence/`. Sanitizadores instrumentan CinEstArt; dependencias Release. `all` realiza ambas etapas. La instalación aislada no modifica A/B ni las fuentes de NumAlg/GeoAlgSpa. ZIP sin .git admitido si coinciden los blobs de compilación. No utilizar el gate B histórico para C.

## 2. RStudio (sesión nueva, después del NATIVE PASS)
```r
setwd("~/Downloads/vMAR.CinEstArt_MP-F4-C_0.4.0")
source("reference/run_in_RStudio_MP_F4_C.R", encoding="UTF-8")
```
Verifica recibo y SHA-256 de dylib/so mediante la regresión A+B; repite los oráculos A (1464) y B (28089) y ejecuta C. Carga la biblioteca `.dylib` de CMake en Darwin (no .Platform$dynlib.ext). Resultado esperado `R independent differential oracle: N / N PASS`. N se reporta realmente en ejecución, no se presupone un total. CSV `evidence/R-...`, `R-B-...`, `R-C-...`. No recompila. R directo, paquete formal pendiente. Si se usó CIN_WORK distinto, establecerlo también en R.

## 3. Python (Terminal, raíz)
```bash
PYTHON="$HOME/.venvs/vmar-geo/bin/python"
LIB="$PWD/build-mpf4c/prefix/lib/libvmar_cinestart.dylib"
"$PYTHON" reference/oracle.py --lib "$LIB" --out "$PWD/build-mpf4c/evidence/python_A.csv" --full
"$PYTHON" reference/oracle_fk.py --lib "$LIB" --out "$PWD/build-mpf4c/evidence/python_B.csv"
"$PYTHON" reference/oracle_diff.py --lib "$LIB" --out "$PWD/build-mpf4c/evidence/python_C.csv"
"$PYTHON" benchmarks/differential.py --lib "$LIB" --out "$PWD/build-mpf4c/evidence/benchmark_C.csv"
```
Linux: extensión `.so`. A y B deben conservar sus resultados 3648 y 30133; C imprime conteos por operación y error máximo. El benchmark mide tiempo integral del binding, FK y validación, sin umbral de éxito por rendimiento. Se conserva `benchmarks/fk.py` de B. Para instalar binding `"$PYTHON" -m pip install -e bindings/python` y definir CINESTART_LIB con ruta instalada. `examples/example_C.py` y `.R`, `examples/CinEstArt_C.ipynb` ilustran el consumo. En notebook ejecutar desde raíz del proyecto. Reproducción exclusivamente de referencia (sin motor): `python reference/oracle_diff.py --reference-only --out /tmp/ref_C.csv`.

## 4. API y alcance
`vmar_cin_jacobians` -> 15×nq filas: punto(3), corporal(6), espacial(6). `vmar_cin_tangents` -> 15×nd, nd=1..32; `vmar_cin_velocities` -> n×12 cuerpo/espacial por cuerpo. `vmar_cin_diff_flat/bridge` transportan los resultados. `docs/SPEC_MP_F4_C.md`, `docs/TRAZABILIDAD_MP_F4_C.csv`, `evidence/STATUS.md`. Se preservan `src/core.c`, `src/joint.c`, `src/fk.c` y sus tests. No se implementan aceleraciones, Jdot, base flotante, juntas multidimensionales, cinemática inversa, diagnóstico SVD ni lazos cerrados. El perfil actual tiene nq=nv, no se generaliza esa igualdad. D04/SPEC-04–06 literales y paquete formal R pendientes. Los resultados de referencia local no equivalen a paridad C23. No publicar antes de completar gates.
