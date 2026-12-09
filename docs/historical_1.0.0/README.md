# vMAR.CinEstArt 1.0.0

**Motor científico de cinemática de sistemas articulados**  
Filosofía DSNeuralRNAS · Ecosistema vMAR · Rubén Alexander More Valencia

[English](README.en.md) · [SPEC](docs/SPEC_CinEstArt_1.0.0.md) · [API/ABI](docs/API_ABI_1.0.0.md) · [Trazabilidad / Traceability](docs/TRAZABILIDAD_FINAL.csv) · [Evidence](evidence/STATUS.md) · [MIT](LICENSE)

**Estado:** MP-F4-Final HF1 validado tecnológicamente el 9 de diciembre de 2026 en macOS 15.7.9 Intel. Los tres gates C23, R y Python están aprobados. MP-F4-Final-DOC actualiza la documentación sin cambiar la versión matemática, los motores ni sus interfaces. No certifica las extensiones científicas pendientes ni crea un tag o GitHub Release.

## 1. Propósito y arquitectura

CinEstArt integra representación, configuración geométrica, movimiento diferencial, diagnóstico de movilidad y búsqueda local de configuraciones. Reutiliza [vMAR.NumAlg 1.2.0](https://github.com/RubenMoreValencia/vMAR.NumAlg) y [vMAR.GeoAlgSpa 1.0.0](https://github.com/RubenMoreValencia/vMAR.GeoAlgSpa), con un núcleo C23 único. R y Python son consumidores; los oráculos independientes no sustituyen los motores.

```mermaid
flowchart TD
    NA["vMAR.NumAlg 1.2.0"] --> GEO["vMAR.GeoAlgSpa 1.0.0"]
    NA --> CIN["vMAR.CinEstArt 1.0.0"]
    GEO --> CIN
    CIN --> A["A · Topology"]
    A --> B["B · Forward kinematics"]
    B --> C["C · Differential kinematics"]
    C --> D["D · Spectral diagnostics"]
    D --> E["E · Inverse kinematics"]
    CIN --> R["R · Native package"]
    CIN --> P["Python · ctypes"]
    CIN --> N["C23 · CMake"]
```

| Bloque | Capacidad científica |
|---|---|
| A | Topología de árboles, marcos, articulaciones fijas, revolutas y prismáticas |
| B | Poses absolutas y relativas SE(3), acción sobre puntos |
| C | Jacobianos cartesianos, corporales y espaciales; tangentes y velocidades |
| D | SVD, rango, condicionamiento, pseudoinversa, proyectores y Tikhonov |
| E | Cinemática inversa local, límites articulares, redundancia y exploración geométrica |

**Perfil implementado:** raíz fija, hasta 256 cuerpos, 255 coordenadas escalares, tareas de 1–6 componentes, 1–32 direcciones tangentes por llamada y 26 símbolos C23. Convenciones SI, radianes, rotaciones activas diestras y twists angular–lineal. El Jacobiano normalizado A = W_t J S_q separa escalas de tarea y articulares; el rango esperado es una hipótesis explícita del consumidor.

## 2. Validación científica y tecnológica

| Entorno | Comprobaciones A–E | Evidencia |
|---|---:|---|
| C23 Release | 93.889 | [7/7](evidence/Final_local_gates/cin-ctest.log) |
| C23 ASan/UBSan | 93.889 | [7/7](evidence/Final_local_gates/san-ctest.log) |
| Python | 230.553 | [PASS](evidence/Final_local_gates/python-final-pass.txt) · [4/4 pytest](evidence/Final_local_gates/python-pytest.log) |
| RStudio | 199.600 | [PASS](evidence/Final_local_gates/R-final-pass.txt) · [R CMD check: Status OK](evidence/Final_local_gates/R-check.log) |
| API C23 | 26 símbolos | [API](evidence/Final_local_gates/public-symbols.txt) |
| Benchmark no lineal | 150/150 alcanzadas | [CSV](evidence/Final_local_gates/benchmark_nonlinear.csv) |

**524.042 comprobaciones** = 93.889 Release + 230.553 Python + 199.600 R. Los sanitizadores repiten las comprobaciones nativas; los recuentos no representan muestras estadísticas independientes. Los conteos de oráculos completos se basan en los registros del investigador. Se publicaron recibos, logs seleccionados y benchmarks; no todos los CSV crudos de los oráculos.

Las huellas [C23](evidence/Final_local_gates/installed.sha256), [R](evidence/Final_local_gates/R-installed.sha256) y [Python](evidence/Final_local_gates/python-installed.sha256) coinciden. R CMD check se ejecutó sin manual ni viñetas; no implica certificación CRAN. Se conservaron 21 archivos matemáticos nativos de 0.6.0 byte por byte ([registro](evidence/Final_math_source_preservation.log)).

### Singularidad y calidad del movimiento

En el mecanismo 2R de segmentos 1,5 m y 1 m, la configuración totalmente extendida tiene rango 1. La exploración controlada permite alcanzar (2, 0) desde (2,5; 0) en seis pasos aceptados, con un escape y residual normalizado aproximado de 2,04 × 10⁻¹¹ (escalas unitarias). El primer desplazamiento recupera posibilidades de movimiento; la regularización y la exploración son complementarias.

El oráculo E incluye 151 condiciones: 143 alcanzadas, 7 estancadas y 1 por límite de iteraciones. Las terminaciones no exitosas forman parte del banco de contraste. El [benchmark no lineal HF1](evidence/Final_local_gates/benchmark_nonlinear.csv) comprende cinco casos × tres estrategias × diez repeticiones: 150/150 objetivos alcanzados, máximo residual normalizado 4,95 × 10⁻¹⁰. No se afirma superioridad universal de una estrategia ni garantía de tiempo real. Las repeticiones miden rendimiento en esa plataforma.

## 3. Instalación reproducible — C23 / CLion

Requisitos: Git, Bash, CMake con soporte C23, compilador C23, Python 3 y shasum. Los scripts contemplan macOS y Linux; la validación integral de esta distribución corresponde a macOS Intel. Los commits de dependencia se fijan en [dependencies.lock](docs/dependencies.lock). Los gates verifican HEAD o los blobs de compilación, no cualquier revisión arbitraria. Ejecute en un directorio nuevo:

```bash
# In a new working directory:
git clone https://github.com/RubenMoreValencia/vMAR.CinEstArt.git
git clone https://github.com/RubenMoreValencia/vMAR.NumAlg.git
git clone https://github.com/RubenMoreValencia/vMAR.GeoAlgSpa.git
git -C vMAR.NumAlg checkout --detach 695af3e311f42e9b931d9541d01bc447bd61f5cf
git -C vMAR.GeoAlgSpa checkout --detach 1c6c574d97b0c5f746fe0dadd7e5fcdbf14c7804
cd vMAR.CinEstArt
python3 scripts/manifest_final.py
export NUMALG_SOURCE="$(cd ../vMAR.NumAlg && pwd)"
export GEOALGSPA_SOURCE="$(cd ../vMAR.GeoAlgSpa && pwd)"
# Validated macOS profile (omit on Linux):
# export MACOSX_DEPLOYMENT_TARGET=15.7
bash scripts/validar_mpf4final_c23.sh deps
bash scripts/validar_mpf4final_c23.sh native
```

En CLion, abrir la raíz y configurar Release con CMAKE_PREFIX_PATH apuntando a la ruta absoluta de `build-mpf4final/prefix`, BUILD_TESTING=ON y CIN_CORE_ONLY=OFF. No utilizar core-only como sustituto del motor completo. Reconstruir localmente regenera los recibos de ese entorno.

### Consumidor C23 instalado

```bash
cmake -S examples -B build-consumer -DCMAKE_PREFIX_PATH="$PWD/build-mpf4final/prefix"
cmake --build build-consumer
./build-consumer/cin_consumer_E
```

El [consumidor E](examples/consumer_E.c) resuelve el ejemplo singular 2R y comprueba el residual y la exploración. Otros consumidores: [B](examples/consumer.c), [C](examples/consumer_C.c), [D](examples/consumer_D.c). Todos enlazan con `vmar::vmar_cinestart`.

## 4. RStudio — paquete vmar.cinestart

Iniciar una sesión nueva en la raíz. El ejecutor realiza los oráculos, genera Rd y NAMESPACE mediante roxygen2, construye el paquete y ejecuta R CMD check. Solo Status: OK emite el recibo R. La biblioteca nativa debe estar instalada previamente.

```r
# From the repository root, after the native gate:
# install.packages(c("roxygen2", "testthat"))
source("reference/run_in_RStudio_MP_F4_Final.R", encoding = "UTF-8")
Sys.setenv(VMAR_CINESTART_PREFIX = normalizePath("build-mpf4final/prefix"))
install.packages("build-mpf4final/vmar.cinestart_1.0.0.tar.gz",
                 repos = NULL, type = "source")
library(vmar.cinestart)
cin_twist(1L, c(0, 0, 1), 0.5)
```

Ejemplo de cinemática inversa 2R con API registrada:

```r
I <- as.double(diag(3))
marcos <- c(1L, 2L, 3L)
padres <- c(-1L, 0L, 1L)
tipos <- c(0L, 1L, 1L)
ejes <- rbind(c(0,0,0), c(0,0,1), c(0,0,1))
home <- rbind(c(I,0,0,0,1,1), c(I,0,0,0,1,2),
              c(I,1.5,0,0,2,3))
r <- cin_inversa(marcos, padres, tipos, ejes, home,
                 cuerpo=2L, mascara=3L, p=c(1,0,0),
                 objetivo=c(2,0,0), q0=c(0,0),
                 inferior=c(-3,-3), superior=c(3,3),
                 escala_tarea=c(1,1), escala_articular=c(1,1),
                 cfg=cin_config_inversa(2L, estrategia=2L))
print(r[c("reason", "q", "final_norm", "escapes")])
stopifnot(r$reason == "reached", r$final_norm <= 1e-9)
cin_traza(r)
```

`cin_traza` distingue el residual después del paso del diagnóstico anterior; la fila inicial no contiene diagnóstico. [Paquete y documentación](bindings/R/package/vmar.cinestart).

## 5. Python — paquete vmar-cinestart

Python ≥3.10. NumPy y pytest son herramientas de contraste. El gate instala el paquete en una ubicación aislada, ejecuta pytest y los oráculos.

```bash
python3 -m venv "$HOME/.venvs/cinestart"
source "$HOME/.venvs/cinestart/bin/activate"
python -m pip install "setuptools>=77" wheel numpy pytest
export PYTHON="$(command -v python)"
bash scripts/validar_mpf4final_python.sh
# Use the isolated, checked installation produced by the gate:
export PYTHONPATH="$PWD/build-mpf4final/python-site"
case "$(uname -s)" in
  Darwin) export CINESTART_LIB="$PWD/build-mpf4final/prefix/lib/libvmar_cinestart.dylib";;
  Linux) export CINESTART_LIB="$PWD/build-mpf4final/prefix/lib/libvmar_cinestart.so";;
esac
```

En ese entorno:

```python
from vmar_cinestart import Engine
from vmar_cinestart.inverse import config, ik

engine = Engine()
I = [1,0,0, 0,1,0, 0,0,1]
frames, parents, kinds = [1,2,3], [-1,0,1], [0,1,1]
axes = [[0,0,0], [0,0,1], [0,0,1]]
home = [I + [0,0,0,1,1], I + [0,0,0,1,2], I + [1.5,0,0,2,3]]
r = ik(engine, frames, parents, kinds, axes, home,
       target=2, mask=3, point=[1,0,0], goal=[2,0,0], goal_R=I,
       q0=[0,0], lower=[-3,-3], upper=[3,3],
       task_scale=[1,1], joint_scale=[1,1], posture=[0,0],
       cfg=config(expected=2, strategy=2))
print(r["reason"], r["q"], r["final_norm"], r["escapes"])
assert r["reason"] == "reached" and r["final_norm"] <= 1e-9
```

La máscara 3 selecciona x e y; los índices de cuerpo son base cero. Se espera `reached`, con q aproximadamente (0,50536; −1,31812) y residual ≤10⁻⁹; otra rama puede diferir según estrategia. Los ejemplos documentales siguen las firmas públicas y el consumidor validado; no se reejecutaron durante DOC.

## 6. Investigación y reproducción

- Cuadernos: [A](examples/CinEstArt_A.ipynb) · [B](examples/CinEstArt_B.ipynb) · [C](examples/CinEstArt_C.ipynb) · [D](examples/CinEstArt_D.ipynb) · [E](examples/CinEstArt_E.ipynb). Adaptar las rutas a la biblioteca 1.0.0 instalada.
- [Oráculos independientes](reference/) y [benchmarks](benchmarks/).
- [Benchmark lineal](evidence/Final_local_gates/benchmark_E.csv) y [no lineal](evidence/Final_local_gates/benchmark_nonlinear.csv).
- [Estado y procedencia de evidencias](evidence/STATUS.md), [especificación](docs/SPEC_CinEstArt_1.0.0.md), [API/ABI](docs/API_ABI_1.0.0.md) y [trazabilidad](docs/TRAZABILIDAD_FINAL.csv).
- Tras reproducir los tres gates, ejecutar `bash scripts/consolidar_gates_final.sh` para consolidar localmente los nuevos recibos y el manifiesto. No publica automáticamente.

## 7. Alcance y límites

El perfil tiene n_q = n_v, raíz fija y árbol sin lazos. No incluye coordenadas generalizadas no escalares, base flotante, lazos cerrados, masas, fuerzas, dinámica, colisiones ni planificación global. La búsqueda inversa es local: estancamiento no demuestra inalcanzabilidad global. SO(3) utiliza el logaritmo principal y no es globalmente diferenciable en π. La regularización contextual no es metaaprendizaje. Los documentos rectores originales SPEC-04–06 y D04 no se recuperaron literalmente; la especificación consolidada no los sustituye. Su resolución formal sigue pendiente.

## 8. Autoría, citación y licencia

Rubén Alexander More Valencia · Filosofía DSNeuralRNAS. Consultar [CITATION.cff](CITATION.cff), [CHANGELOG](CHANGELOG.md) y [licencia MIT](LICENSE). Citar la revisión concreta del repositorio, las revisiones de dependencias y el protocolo experimental utilizado.
