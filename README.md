# vMAR.CinEstArt 1.2.0 — Cinemática de sistemas articulados

**Motor científico C23 de la filosofía DSNeuralRNAS · Ecosistema vMAR**  
Autor: Rubén Alexander More Valencia.

[English](README.en.md) · [Expediente CIN-H02](docs/CIN_H02_1.2.0.md) · [API 1.2.0](docs/API_ABI_1.2.0.md) · [Contrato EXT-A](docs/SPEC_MP_F4_EXT_A.md) · [MIT](LICENSE)

**Estado:** CIN-H02 1.2.0 superó los gates nativo, Python y R en macOS Intel el 11 de diciembre de 2026. El benchmark generó 50 condiciones apareadas y no se afirma una mejora general. Antes del commit, copia sus resultados y recibos desde `CIN_WORK/evidence` a `evidence/CIN_H02_1.2.0/`, actualiza el manifiesto y revisa la carpeta en GitHub Desktop. La publicación remota queda a decisión del investigador.

## Arquitectura y capacidades

```mermaid
flowchart TD
    N[NumAlg 1.2.0] --> G[GeoAlgSpa 1.0.0]
    N --> C[CinEstArt 1.2.0 candidata]
    G --> C
    C --> A[A-E: topología, poses, Jacobianos, diagnóstico e inversa]
    C --> X[EXT-A: aceleraciones y sesgos]
    C --> H[CIN-H02: modelo preparado y tareas múltiples]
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
| CIN-H02 | Preparación inmutable de topología y evaluación simultánea de tareas de puntos |

Capacidad: 1–256 cuerpos, 0–255 coordenadas escalares, hasta 32 direcciones tangentes, tareas inversas de 1–6 componentes y hasta 256 tareas de punto por lote. Se preservan los 30 símbolos C23 de 1.1.0 y se agregan siete para CIN-H02. CMake exige GeoAlgSpa 1.0.0 exacto. El gate de fuentes verifica NumAlg 1.2.0 por commit y archivos fijados; su paquete CMake no incluye metadatos de versión. SOVERSION continúa en 0; CinEstArt 1.2.0 debe solicitarse con versión exacta.

El handle preparado almacena copias de topología, ejes y poses locales; la evaluación por estado reutiliza el orden y los offsets. El lote propaga segundo orden una vez y calcula posición, velocidad, aceleración y sesgo de varios puntos. No se cambian consumidores, no se certifica tiempo real y no se afirma una aceleración hasta medirla en la aceptación.

## Segundo orden y contrato consumidor F5-S

Para cada arista, sea `X_i = Ad(T_ip)` y `S_i` el subespacio de movimiento local. La propagación evalúa

$$V_i=X_iV_p+S_iv_i$$

$$A_i=X_iA_p+S_ia_i+\operatorname{ad}(V_i)S_iv_i,$$

$$c_i=A_i(q,v,0).$$

`A_i` es la derivada temporal de los componentes del twist corporal, no la aceleración cartesiana del origen. Para un punto local fijo `p`, con `V=[ω;u]` y `A=[α;b]`, la aceleración mundial es `R(b + ω×u + α×p + ω×(ω×p))`. Raíz fija: V=A=c=0. La gravedad no pertenece a CinEstArt.

Se reutiliza GeoAlgSpa para transformaciones y álgebra espacial, y NumAlg para álgebra numérica. No se requiere NumPy ni R como motor de ejecución. Los oráculos nuevos usan Python estándar y base R; los contrastes históricos conservan sus dependencias de validación (incluido NumPy en D/E).

## Evidencia aceptada de la base 1.1.0 (histórica para CIN-H02)

La tabla siguiente registra la aceptación previa de EXT-A 1.1.0 y no acredita por sí sola CIN-H02 1.2.0. El resultado vigente se documenta en el [acta de aceptación CIN-H02](docs/ACTA_ACEPTACION_CIN_H02_1.2.0.md).

| Entorno | Comprobaciones acumulativas | Evidencia |
|---|---:|---|
| C23 | 98.607 por modalidad | [Release](evidence/EXT_A/local_gates/cin-ctest.log) y [ASan/UBSan](evidence/EXT_A/local_gates/san-ctest.log): 8/8 suites |
| Python | 286.017 | [5/5 pytest](evidence/EXT_A/local_gates/python-pytest.log), [EXT-A 55.464](evidence/EXT_A/local_gates/python_EXT_A.log) |
| R | 232.948 | [R CMD check OK](evidence/EXT_A/local_gates/R-check.log), [EXT-A 33.348](evidence/EXT_A/local_gates/R_EXT_A.log) |
| ABI | 30 símbolos de 1.1.0 | [Registro histórico](evidence/EXT_A/local_gates/public-symbols.txt) |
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
bash scripts/validar_cin_h02_1_2_0.sh deps
bash scripts/validar_cin_h02_1_2_0.sh native
```

CLion: abrir esta raíz, perfil Release, `CMAKE_PREFIX_PATH` apuntando a la ruta absoluta de `build-cin-h02/prefix`, `BUILD_TESTING=ON`, `CIN_CORE_ONLY=OFF`. Ejecutar en Terminal `bash scripts/validar_cin_h02_1_2_0.sh deps` y después `bash scripts/validar_cin_h02_1_2_0.sh native`. Los consumidores C23 se enlazan con `vmar::vmar_cinestart`; [ejemplo F5-S](examples/consumer_EXT_A.c) y [consumidor CIN-H02](examples/consumer_CIN_H02.c).

```bash
cmake -S examples -B build-consumer -DCMAKE_PREFIX_PATH="$PWD/build-cin-h02/prefix"
cmake --build build-consumer
./build-consumer/cin_consumer_EXT_A
./build-consumer/cin_consumer_CIN_H02
```

## RStudio — paquete vmar.cinestart

Desde la raíz y en una sesión nueva, tras el gate nativo:

```r
# Si faltan herramientas de validación: install.packages(c("roxygen2", "testthat"))
source("reference/run_in_RStudio_CIN_H02_1_2_0.R", encoding="UTF-8")
source("examples/example_EXT_A.R", encoding="UTF-8")
```

El ejecutor requiere el gate nativo PASS, genera NAMESPACE/Rd, construye, comprueba e instala el paquete 1.2.0 en el área de trabajo; integra pruebas de los wrappers preparados. [Fuentes y documentación R](bindings/R/package/vmar.cinestart/).

## Python — paquete vmar-cinestart

Python ≥3.10; los bindings usan solo la biblioteca estándar. Preparar el entorno de pruebas fuera del repositorio:

```bash
python3 -m venv "$HOME/.venvs/cinestart"
source "$HOME/.venvs/cinestart/bin/activate"
python -m pip install 'setuptools>=77' wheel numpy pytest
export PYTHON="$(command -v python)"
bash scripts/validar_cin_h02_1_2_0.sh python
export PYTHONPATH="$CIN_WORK/python-site"
case "$(uname -s)" in
  Darwin) export CINESTART_LIB="$CIN_WORK/prefix/lib/libvmar_cinestart.dylib";;
  Linux) export CINESTART_LIB="$CIN_WORK/prefix/lib/libvmar_cinestart.so";;
esac
"$PYTHON" examples/example_EXT_A.py
"$PYTHON" benchmarks/prepared.py --lib "$CINESTART_LIB" --out "$CIN_WORK/evidence/benchmark_CIN_H02.csv"
```

NumPy se instala aquí para reproducir regresiones históricas, no como dependencia del paquete. Para ejecutar únicamente el contraste nuevo sin NumPy:

```bash
"$PYTHON" reference/oracle_motion2.py --lib "$CINESTART_LIB" \
    --out "$CIN_WORK/evidence/python_EXT_A.csv"
```

Tras aprobar C23, Python y R, copiar recibos y benchmark desde `$CIN_WORK/evidence` a `evidence/CIN_H02_1.2.0/`, actualizar y verificar el manifiesto. La [secuencia de aceptación](docs/SECUENCIA_ACEPTACION_CIN_H02_1.2.0.md) detalla los archivos. Los scripts históricos `consolidar_gates_exta.sh` y `consolidar_gates_final.sh` corresponden a hitos anteriores; no usarlos para cerrar CIN-H02.

## Documentación, alcance y continuidad

[Cuaderno EXT-A](examples/CinEstArt_EXT_A.ipynb) · [Oráculos](reference/) · [Benchmarks](benchmarks/) · [Contrato F5-S](docs/CONTRATO_CONSUMIDOR_MP_F5_EXT0.md) · [Matriz de brechas](docs/MATRIZ_BRECHAS_MP_F5_EXT0.csv) · [Historial 1.0.0](docs/historical_1.0.0/) · [API 1.0.0 histórica](docs/API_ABI_1.0.0.md).

El perfil actual tiene n_q=n_v, árbol acíclico y raíz fija. No implementa base flotante, articulaciones no escalares, lazos cerrados, dinámica, planificación temporal, contacto ni optimización restringida general. La cinemática inversa es local; el diagnóstico depende de escalas y rango esperado declarados. Las especificaciones históricas SPEC-04–06/D04 pendientes conservan su estado. No se declara certificada la generalidad aún no implementada.

Siguiente consumidor: **vMAR.DinDifMBody, perfil F5-S**. Dinámica y fuerzas pertenecen a ese motor; la integración diferencial a vMAR, la planificación temporal a PlanTray y el control a CtrlMov. Ampliar capacidades solo ante un consumidor científicamente justificado.

Autor: Rubén Alexander More Valencia. [CITATION.cff](CITATION.cff) · [CHANGELOG](CHANGELOG.md) · [Licencia MIT](LICENSE). Citar revisión concreta del repositorio, dependencias y protocolo experimental.
