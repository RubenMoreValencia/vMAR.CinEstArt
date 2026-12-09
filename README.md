# vMAR.CinEstArt — 1.0.0 candidato
**Cinemática de sistemas articulados** · Filosofía DSNeuralRNAS · Rubén Alexander More Valencia.

Motor C23 de representación, cinemática directa, diferencial, diagnóstico espectral e inversa. Reutiliza vMAR.NumAlg 1.2.0 y vMAR.GeoAlgSpa 1.0.0; sin dependencia matemática de R, NumPy o motores externos. Código matemático 0.6.0 conservado; 26 símbolos nativos. Perfil: árbol de raíz fija, articulaciones escalares fijas/revolutas/prismáticas, 256 cuerpos, 255 coordenadas. No cubre nq≠nv, lazos, dinámica ni planificación global. La certificación definitiva requiere resolver los pendientes de alcance y ejecutar los nuevos gates.

[English](README.en.md) · [Especificación](docs/SPEC_CinEstArt_1.0.0.md) · [API/ABI](docs/API_ABI_1.0.0.md) · [Trazabilidad](docs/TRAZABILIDAD_FINAL.csv) · [Estado](evidence/STATUS.md) · [Publicación](docs/GUIA_PUBLICACION.md)

## 1. CLion/C23 (macOS Intel)
```bash
cd ~/Downloads/vMAR.CinEstArt
shasum -a 256 -c SHA256SUMS
export NUMALG_SOURCE="$HOME/Downloads/vMAR.NumAlg"
export GEOALGSPA_SOURCE="$HOME/Downloads/vMAR.GeoAlgSpa"
export MACOSX_DEPLOYMENT_TARGET=15.7
bash scripts/validar_mpf4final_c23.sh deps
```
Abrir la raíz en CLion, perfil Release, opciones CMake:
```text
-DCMAKE_PREFIX_PATH=/Users/rubenmorevalencia/Downloads/vMAR.CinEstArt/build-mpf4final/prefix
-DBUILD_TESTING=ON
-DCIN_CORE_ONLY=OFF
```
Reload y Build. Luego en terminal CLion:
```bash
bash scripts/validar_mpf4final_c23.sh native
```
Gate previsto: siete suites Release y ASan/UBSan, 26 símbolos, cuatro consumidores independientes, `MP-F4-Final 1.0.0 NATIVE PASS`. Las dependencias se verifican por blobs de compilación y HEAD si existe .git; no se modifican.

## 2. RStudio
En sesión nueva y tras gate nativo:
```r
setwd("~/Downloads/vMAR.CinEstArt")
# Sólo si faltan estas herramientas:
# install.packages(c("roxygen2", "testthat"))
source("reference/run_in_RStudio_MP_F4_Final.R", encoding="UTF-8")
```
Repite oráculos A–E, genera NAMESPACE/Rd mediante roxygen2 sin borrar el namespace inicial, construye el paquete en staging y ejecuta R CMD check. Sólo `Status: OK` produce `R PASS`; revisar cualquier NOTE, WARNING o ERROR. El paquete usa las nueve rutinas registradas del motor nativo instalado en VMAR_CINESTART_PREFIX. No incluye ni compila los motores matemáticos dentro del paquete. Para instalar tras gate R:
```r
Sys.setenv(VMAR_CINESTART_PREFIX=normalizePath("build-mpf4final/prefix"))
install.packages("build-mpf4final/vmar.cinestart_1.0.0.tar.gz", repos=NULL, type="source")
library(vmar.cinestart)
cin_twist(1L,c(0,0,1),0.5)
```
Las funciones del paquete no reciben dll; los scripts históricos conservan su interfaz. `cin_traza(resultado)` diferencia residual después y diagnóstico antes.

## 3. Python
```bash
export PYTHON="$HOME/.venvs/vmar-geo/bin/python"
# Sólo si faltan herramientas de prueba/build:
# "$PYTHON" -m pip install numpy pytest setuptools wheel
bash scripts/validar_mpf4final_python.sh
```
Instalación temporal del paquete 1.0.0, pytest completo, regresiones A–E, estudios y benchmarks lineal/no lineal. Las dependencias NumPy/pytest son experimentales. El adaptador requiere `CINESTART_LIB` o ruta explícita. Gate `MP-F4-Final 1.0.0 PYTHON PASS`.

## 4. Consolidación para GitHub Desktop
Tras los tres PASS:
```bash
bash scripts/consolidar_gates_final.sh
```
Promueve documentación R comprobada, conserva recibos y regenera SHA256SUMS. Revisar `docs/GUIA_PUBLICACION.md` y los pendientes científicos antes del tag definitivo; no se publica automáticamente. La carpeta no contiene `.git` ni binarios. Los logs históricos acreditan 0.6.0, no las nuevas pruebas de 1.0.0.

## 5. Evidencia
0.6.0: 93.889 C23, 230.553 Python, 199.600 R, 7 suites Release y sanitizadores por modalidad, 26 símbolos. Candidato 1.0.0: 21 archivos matemáticos nativos idénticos, 181 núcleo, 102 solver aislado por modalidad, 3.197 Python aislado, instalación de Python y 3 pytest PASS (1 full omitido). Falta ejecución completa GeoAlgSpa y paquete R de Final. SPEC originales y nq≠nv pendientes; no declarar certificación total. MIT.
