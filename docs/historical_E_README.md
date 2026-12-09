# vMAR.CinEstArt 0.6.0 — MP-F4-E
Cinemática inversa y diagnóstico operacional. Base 0.5.0 aceptada; fuentes matemáticas A–D intactas. C23 reutiliza NumAlg 1.2.0 y GeoAlgSpa 1.0.0 (commits fijados en docs/dependencies.lock). Véase docs/SPEC_MP_F4_E.md. Candidato, no release final.

## 1. CLion/C23 (macOS)
```bash
cd ~/Downloads/vMAR.CinEstArt_MP-F4-E_0.6.0
shasum -a 256 -c SHA256SUMS
export NUMALG_SOURCE="$HOME/Downloads/vMAR.NumAlg"
export GEOALGSPA_SOURCE="$HOME/Downloads/vMAR.GeoAlgSpa"
export MACOSX_DEPLOYMENT_TARGET=15.7
bash scripts/validar_mpf4e_c23.sh deps
```
Abrir proyecto en CLion, perfil Release, options: `-DCMAKE_PREFIX_PATH=/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt_MP-F4-E_0.6.0/build-mpf4e/prefix -DBUILD_TESTING=ON -DCIN_CORE_ONLY=OFF`. Reload y Build. Ejecutar `bash scripts/validar_mpf4e_c23.sh native`. Gate previsto siete suites Release/sanitize, 26 símbolos públicos, consumidores B/C/D/E. No se modifican fuentes de dependencias.

## 2. RStudio (después del PASS nativo)
```r
setwd("~/Downloads/vMAR.CinEstArt_MP-F4-E_0.6.0")
source("reference/run_in_RStudio_MP_F4_E.R",encoding="UTF-8")
```
Ejecuta A+B+C+D+E con corrección HF2-R y recibo nativo E; evidencia R-E-* con CSV y casos. Interfaz directa R, no paquete formal.

## 3. Python (terminal CLion)
```bash
PYTHON="$HOME/.venvs/vmar-geo/bin/python"
LIB="$PWD/build-mpf4e/prefix/lib/libvmar_cinestart.dylib"
EV="$PWD/build-mpf4e/evidence"
"$PYTHON" reference/oracle.py --lib "$LIB" --out "$EV/python_A.csv" --full
"$PYTHON" reference/oracle_fk.py --lib "$LIB" --out "$EV/python_B.csv"
"$PYTHON" reference/oracle_diff.py --lib "$LIB" --out "$EV/python_C.csv"
"$PYTHON" reference/oracle_diagnostic.py --lib "$LIB" --out "$EV/python_D.csv" --full
"$PYTHON" reference/oracle_inverse.py --lib "$LIB" --out "$EV/python_E.csv" --full
"$PYTHON" reference/study_inverse.py --lib "$LIB" --out "$EV/study_E.csv" --full
"$PYTHON" benchmarks/inverse.py --lib "$LIB" --out "$EV/benchmark_E.csv"
cat "$EV/benchmark_E.csv"
```
NumPy sólo para referencias. `--full` imprescindible para el gate de E; sin él es contraste con callback analítico, no integración FK. Resultados aislados: 102 checks nativos y sanitizers, 3197 Python/151 condiciones. 143 reached, 7 stalled, 1 iteration_limit. Estudio 36 condiciones. Pendiente full GeoAlgSpa, R y benchmark macOS. El solver no certifica inalcanzabilidad global. Ver evidence/STATUS.md.
