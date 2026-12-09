# vMAR.CinEstArt 1.1.0 — Cinemática de sistemas articulados

**Motor científico C23 de la filosofía DSNeuralRNAS · Ecosistema vMAR**  
Autor: Rubén Alexander More Valencia.

[English](README.en.md) · [Contrato EXT-A](docs/SPEC_MP_F4_EXT_A.md) · [API 1.1.0](docs/API_ABI_1.1.0.md) · [Evidencias](evidence/EXT_A/STATUS.md) · [MIT](LICENSE)

**Estado:** MP-F4-EXT-A validado el 9 de diciembre de 2026 en macOS Intel, con RDOC regenerado y R CMD check `Status: OK`. Esta distribución documenta el perfil implementado de raíz fija y articulaciones escalares. La publicación remota y la creación de etiquetas son decisiones del investigador.

## Arquitectura y capacidades

```mermaid
flowchart TD
    N[NumAlg 1.2.0] --> G[GeoAlgSpa 1.0.0]
    N --> C[CinEstArt 1.1.0]
    G --> C
    C --> A[A-E: topología, poses, Jacobianos, diagnóstico e inversa]
    C --> X[EXT-A: aceleraciones y sesgos]
    A --> D[F5-S: consumidor dinámico previsto]
    X --> D
    C --> R[R: interfaz registrada]
    C --> P[Python: ctypes]
```

| Bloque | Capacidad |
|---|---|
| A | Árboles, marcos, articulaciones fijas, revolutas y prismáticas |
| B | Cinemática directa, poses absolutas/relativas SE(3), acción sobre puntos |
| C | Jacobianos de punto, corporales y espaciales, tangentes y velocidades |
| D | SVD, rango, condicionamiento, pseudoinversa, Tikhonov y proyectores |
| E | Cinemática inversa local, límites, postura secundaria y exploración geométrica |
| EXT-A | Poses, twists corporales, derivadas de twists, sesgo y aceleración de puntos fijos |

Capacidad: 1–256 cuerpos, 0–255 coordenadas escalares, hasta 32 direcciones tangentes, tareas inversas de 1–6 componentes. Las 26 funciones C23 anteriores se mantienen; se añaden cuatro símbolos. El paquete CMake usa versión exacta 1.1.0. El código matemático A–E permanece intacto.

## Segundo orden y contrato consumidor F5-S

Para cada arista, sea `X_i = Ad(T_ip)` y `S_i` el subespacio de movimiento local. La propagación evalúa

$$V_i=X_iV_p+S_iv_i$$

$$A_i=X_iA_p+S_ia_i+\operatorname{ad}(V_i)S_iv_i,$$

$$c_i=A_i(q,v,0).$$

`A_i` es la derivada temporal de los componentes del twist corporal, no la aceleración cartesiana del origen. Para un punto local fijo `p`, con `V=[ω;u]` y `A=[α;b]`, la aceleración mundial es `R(b + ω×u + α×p + ω×(ω×p))`. Raíz fija: V=A=c=0. La gravedad no pertenece a CinEstArt.

Se reutiliza GeoAlgSpa para transformaciones y álgebra espacial, y NumAlg para álgebra numérica. No se requiere NumPy ni R como motor de ejecución. Los oráculos nuevos usan Python estándar y base R; los contrastes históricos conservan sus dependencias de validación (incluido NumPy en D/E).

## Validación reproducible registrada

| Entorno | Comprobaciones acumulativas | Evidencia |
|---|---:|---|
| C23 | 98.607 por modalidad | [Release](evidence/EXT_A/local_gates/cin-ctest.log) y [ASan/UBSan](evidence/EXT_A/local_gates/san-ctest.log): 8/8 suites |
| Python | 286.017 | [5/5 pytest](evidence/EXT_A/local_gates/python-pytest.log), [EXT-A 55.464](evidence/EXT_A/local_gates/python_EXT_A.log) |
| R | 232.948 | [R CMD check OK](evidence/EXT_A/local_gates/R-check.log), [EXT-A 33.348](evidence/EXT_A/local_gates/R_EXT_A.log) |
| ABI | 30 símbolos | [Registro](evidence/EXT_A/local_gates/public-symbols.txt) |
| F5-S | PASS | [Torque de péndulo](evidence/EXT_A/local_gates/consumer_EXT_A.log) |

**617.572 verificaciones acumulativas** (una modalidad C23 + R + Python), no muestras estadísticas independientes. Las pruebas nuevas EXT-A suman 93.530. Los CSV nuevos de oráculos están incluidos ([Python](evidence/EXT_A/local_gates/python_EXT_A.csv), [R](evidence/EXT_A/local_gates/R_EXT_A.csv)); los conteos A–E proceden de los registros del investigador. R check se realizó sin manual ni viñetas; no equivale a certificación CRAN. Los [recibos](evidence/EXT_A/local_gates/) identifican las mismas bibliotecas instaladas. Las evidencias 1.0.0 en `evidence/Final_local_gates` son históricas.

### Experimento analítico y rendimiento

En el caso 2R (L1=1,5 m; L2=1 m; q=(0,0), v=(1,2) rad/s, a=(0,0)), se obtiene velocidad del extremo (0; 4,5; 0) m/s, y aceleración (-10,5;0;0) m/s². El consumidor preliminar F5-S coincide con el torque analítico de 6,55631030088 N·m; no constituye una implementación completa de dinámica.

El [benchmark EXT-A](evidence/EXT_A/local_gates/benchmark_EXT_A.csv) mide la llamada completa incluyendo empaquetado FFI, topología, cinemática directa, propagación y desempaquetado (20 repeticiones por condición). En macOS Intel, las medianas para 256 cuerpos fueron aproximadamente 20,657 ms (cadena) y 18,879 ms (árbol); p95 22,598 y 19,791 ms respectivamente. Los modelos difieren en número de articulaciones móviles; no atribuir la diferencia solo a topología. No se certifican plazos de tiempo real. Véase [análisis](evidence/EXT_A/STATUS.md).

## Instalación desde fuentes y validación C23/CLion

Necesarios: Git, Bash, CMake, compilador con C23, Python 3 para el manifiesto, shasum. Usar un directorio nuevo. Las dependencias tienen revisiones fijadas ([lock](docs/dependencies.lock)). Los scripts contemplan macOS y Linux; la validación integral aquí documentada corresponde a macOS Intel.

```bash
git clone https://github.com/RubenMoreValencia/vMAR.CinEstArt.git
git clone https://github.com/RubenMoreValencia/vMAR.NumAlg.git
git clone https://github.com/RubenMoreValencia/vMAR.GeoAlgSpa.git
git -C vMAR.NumAlg checkout --detach 695af3e311f42e9b931d9541d01bc447bd61f5cf
git -C vMAR.GeoAlgSpa checkout --detach 1c6c574d97b0c5f746fe0dadd7e5fcdbf14c7804
cd vMAR.CinEstArt
python3 scripts/manifest_final.py
export NUMALG_SOURCE="$(cd ../vMAR.NumAlg && pwd)"
export GEOALGSPA_SOURCE="$(cd ../vMAR.GeoAlgSpa && pwd)"
# En macOS Intel, para reproducir el perfil validado:
# export MACOSX_DEPLOYMENT_TARGET=15.7
bash scripts/validar_mpf4exta_c23.sh deps
bash scripts/validar_mpf4exta_c23.sh native
```

CLion: abrir esta raíz, perfil Release, `CMAKE_PREFIX_PATH` apuntando a la ruta absoluta de `build-mpf4exta/prefix`, `BUILD_TESTING=ON`, `CIN_CORE_ONLY=OFF`. No usar los scripts históricos de 1.0.0 para validar 1.1.0. Los consumidores C23 se enlazan con `vmar::vmar_cinestart`; [ejemplo F5-S](examples/consumer_EXT_A.c).

```bash
cmake -S examples -B build-consumer -DCMAKE_PREFIX_PATH="$PWD/build-mpf4exta/prefix"
cmake --build build-consumer
./build-consumer/cin_consumer_EXT_A
```

## RStudio — paquete vmar.cinestart

Desde la raíz y en una sesión nueva, tras el gate nativo:

```r
# Si faltan herramientas de validación: install.packages(c("roxygen2", "testthat"))
source("reference/run_in_RStudio_MP_F4_EXT_A.R", encoding="UTF-8")
source("examples/example_EXT_A.R", encoding="UTF-8")
```

El ejecutor genera NAMESPACE/Rd, construye, comprueba e instala el paquete 1.1.0. La corrección RDOC regenera los dos documentos nuevos en staging. El ejemplo usa el namespace de la instalación comprobada. [Fuentes y documentación R](bindings/R/package/vmar.cinestart/).

## Python — paquete vmar-cinestart

Python ≥3.10; los bindings usan solo la biblioteca estándar. Preparar el entorno de pruebas fuera del repositorio:

```bash
python3 -m venv "$HOME/.venvs/cinestart"
source "$HOME/.venvs/cinestart/bin/activate"
python -m pip install 'setuptools>=77' wheel numpy pytest
export PYTHON="$(command -v python)"
bash scripts/validar_mpf4exta_python.sh
export PYTHONPATH="$PWD/build-mpf4exta/python-site"
case "$(uname -s)" in
  Darwin) export CINESTART_LIB="$PWD/build-mpf4exta/prefix/lib/libvmar_cinestart.dylib";;
  Linux) export CINESTART_LIB="$PWD/build-mpf4exta/prefix/lib/libvmar_cinestart.so";;
esac
"$PYTHON" examples/example_EXT_A.py
```

NumPy se instala aquí para reproducir regresiones históricas, no como dependencia del paquete. Para ejecutar únicamente el contraste nuevo sin NumPy:

```bash
"$PYTHON" reference/oracle_motion2.py --lib "$CINESTART_LIB" \
    --out build-mpf4exta/evidence/python_EXT_A.csv
```

Tras ejecutar los tres gates, `bash scripts/consolidar_gates_exta.sh` promueve los documentos comprobados y registra las nuevas evidencias. No publica automáticamente.

## Documentación, alcance y continuidad

[Cuaderno EXT-A](examples/CinEstArt_EXT_A.ipynb) · [Oráculos](reference/) · [Benchmarks](benchmarks/) · [Contrato F5-S](docs/CONTRATO_CONSUMIDOR_MP_F5_EXT0.md) · [Matriz de brechas](docs/MATRIZ_BRECHAS_MP_F5_EXT0.csv) · [Historial 1.0.0](docs/historical_1.0.0/) · [API 1.0.0 histórica](docs/API_ABI_1.0.0.md).

El perfil actual tiene n_q=n_v, árbol acíclico y raíz fija. No implementa base flotante, articulaciones no escalares, lazos cerrados, dinámica, planificación temporal, contacto ni optimización restringida general. La cinemática inversa es local; el diagnóstico depende de escalas y rango esperado declarados. Las especificaciones históricas SPEC-04–06/D04 pendientes conservan su estado. No se declara certificada la generalidad aún no implementada.

Siguiente consumidor: **vMAR.DinDifMBody, perfil F5-S**. Dinámica y fuerzas pertenecen a ese motor; la integración diferencial a vMAR, la planificación temporal a PlanTray y el control a CtrlMov. Ampliar capacidades solo ante un consumidor científicamente justificado.

Autor: Rubén Alexander More Valencia. [CITATION.cff](CITATION.cff) · [CHANGELOG](CHANGELOG.md) · [Licencia MIT](LICENSE). Citar revisión concreta del repositorio, dependencias y protocolo experimental.
