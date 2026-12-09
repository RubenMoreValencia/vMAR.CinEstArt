# vMAR.CinEstArt 1.0.0

**Scientific articulated-system kinematics engine**  
DSNeuralRNAS philosophy · vMAR ecosystem · Rubén Alexander More Valencia

[Español](README.md) · [SPEC](docs/SPEC_CinEstArt_1.0.0.md) · [API/ABI](docs/API_ABI_1.0.0.md) · [Trazabilidad / Traceability](docs/TRAZABILIDAD_FINAL.csv) · [Evidence](evidence/STATUS.md) · [MIT](LICENSE)

**Status:** MP-F4-Final HF1 technology gates passed on December 9, 2026, on Intel macOS 15.7.9 (C23, R and Python). MP-F4-Final-DOC updates documentation without changing the mathematical version, engines or interfaces. It does not certify pending scientific extensions or create a GitHub tag/release.

## 1. Purpose and architecture

CinEstArt integrates representation, geometric configuration, differential motion, mobility diagnostics and local configuration search. It uses [vMAR.NumAlg 1.2.0](https://github.com/RubenMoreValencia/vMAR.NumAlg) and [vMAR.GeoAlgSpa 1.0.0](https://github.com/RubenMoreValencia/vMAR.GeoAlgSpa) through a single C23 engine. R and Python are consumers; independent oracles are not mathematical fallbacks.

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

| Block | Scientific capability |
|---|---|
| A | Rooted-tree topology, frames, fixed/revolute/prismatic joints |
| B | Absolute and relative SE(3) poses, point action |
| C | Point, body and spatial Jacobians; tangents and velocities |
| D | SVD, numerical rank, conditioning, pseudoinverse, projectors and Tikhonov |
| E | Local inverse kinematics, joint bounds, redundancy and geometric exploration |

**Implemented profile:** fixed root, up to 256 bodies and 255 scalar coordinates, tasks with 1–6 components, 1–32 tangent directions per call and 26 C23 symbols. SI units, radians, active right-handed rotations, angular–linear twists. Normalized Jacobian A = W_t J S_q separates task and joint scales; expected rank is declared by the consumer.

## 2. Scientific and technical validation

| Environment | Checks A–E | Evidence |
|---|---:|---|
| C23 Release | 93,889 | [7/7](evidence/Final_local_gates/cin-ctest.log) |
| C23 ASan/UBSan | 93,889 | [7/7](evidence/Final_local_gates/san-ctest.log) |
| Python | 230,553 | [PASS](evidence/Final_local_gates/python-final-pass.txt) · [4/4 pytest](evidence/Final_local_gates/python-pytest.log) |
| RStudio | 199,600 | [PASS](evidence/Final_local_gates/R-final-pass.txt) · [R CMD check: Status OK](evidence/Final_local_gates/R-check.log) |
| API C23 | 26 symbols | [API](evidence/Final_local_gates/public-symbols.txt) |
| Nonlinear benchmark | 150/150 reached | [CSV](evidence/Final_local_gates/benchmark_nonlinear.csv) |

**524,042 checks** = 93,889 Release + 230,553 Python + 199,600 R. Sanitizers repeat the native checks; counts are not independent statistical samples. Full oracle counts are based on the researcher's execution records. Selected logs, gate receipts and benchmarks are published, but not all raw oracle CSVs.

The [C23](evidence/Final_local_gates/installed.sha256), [R](evidence/Final_local_gates/R-installed.sha256) and [Python](evidence/Final_local_gates/python-installed.sha256) binary fingerprints match. R CMD check ran without manual or vignettes; no CRAN certification is claimed. The 21 native mathematical files from 0.6.0 were preserved byte-for-byte ([record](evidence/Final_math_source_preservation.log)).

### Singularities and motion quality

The 2R example starts fully extended, with links of 1.5 m and 1 m and rank 1. Controlled exploration reaches (2, 0) from (2.5, 0) in six accepted steps, one escape and normalized residual about 2.04 × 10⁻¹¹ (unit scales). The first displacement recovers mobility; damping and exploration are complementary.

Oracle E includes 151 conditions: 143 reached, 7 stalled, 1 iteration limit. Non-success terminations are part of the validation set. The [HF1 nonlinear benchmark](evidence/Final_local_gates/benchmark_nonlinear.csv) covers five cases × three strategies × ten repetitions: 150/150 goals reached, maximum normalized residual 4.95 × 10⁻¹⁰. No universal winner or real-time guarantee is claimed. Repetitions measure timing on that platform.

## 3. Reproducible installation — C23 / CLion

Requirements: Git, Bash, CMake with C23 support, C23 compiler, Python 3 and shasum. Scripts cover macOS and Linux; full validation of this distribution was recorded on Intel macOS. Dependency revisions are pinned in [dependencies.lock](docs/dependencies.lock). The gates check HEAD or pinned build-input blobs, not arbitrary revisions. Start in a fresh working directory:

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

For CLion, open the root and configure Release with CMAKE_PREFIX_PATH set to the absolute `build-mpf4final/prefix` path, BUILD_TESTING=ON and CIN_CORE_ONLY=OFF. Core-only mode is not the complete engine. Rebuilding regenerates local receipts.

### Installed C23 consumer

```bash
cmake -S examples -B build-consumer -DCMAKE_PREFIX_PATH="$PWD/build-mpf4final/prefix"
cmake --build build-consumer
./build-consumer/cin_consumer_E
```

[Consumer E](examples/consumer_E.c) solves the singular 2R example and checks residual and exploration. Other consumers: [B](examples/consumer.c), [C](examples/consumer_C.c), [D](examples/consumer_D.c). They link `vmar::vmar_cinestart`.

## 4. RStudio — vmar.cinestart package

Start a fresh R session in the root. The runner executes oracles, generates Rd and NAMESPACE with roxygen2, builds the package and runs R CMD check. Only Status: OK produces the R receipt. The native library must already be installed.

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

Registered 2R inverse-kinematics example:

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

`cin_traza` distinguishes the residual after a step from the diagnostic before it; the initial row has no diagnostic. [R package and documentation](bindings/R/package/vmar.cinestart).

## 5. Python — vmar-cinestart package

Python ≥3.10. NumPy and pytest are reference/testing tools. The gate installs the package in an isolated location, runs pytest and all oracles.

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

Run in that environment:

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

Mask 3 selects x and y; body indices are zero-based. Expected result: `reached`, approximately q = (0.50536, −1.31812) and residual ≤10⁻⁹; alternative branches may differ by strategy. Documentation examples follow public signatures and the validated installed consumer; they were not re-executed during DOC.

## 6. Research and reproduction

- Notebooks: [A](examples/CinEstArt_A.ipynb) · [B](examples/CinEstArt_B.ipynb) · [C](examples/CinEstArt_C.ipynb) · [D](examples/CinEstArt_D.ipynb) · [E](examples/CinEstArt_E.ipynb). Adjust paths to the installed 1.0.0 library.
- [Independent oracles](reference/) and [benchmarks](benchmarks/).
- [Linear benchmark](evidence/Final_local_gates/benchmark_E.csv) and [nonlinear benchmark](evidence/Final_local_gates/benchmark_nonlinear.csv).
- [Evidence status and provenance](evidence/STATUS.md), [specification](docs/SPEC_CinEstArt_1.0.0.md), [API/ABI](docs/API_ABI_1.0.0.md) and [traceability](docs/TRAZABILIDAD_FINAL.csv).
- After reproducing all three gates, run `bash scripts/consolidar_gates_final.sh` to record new local receipts and update the manifest. It does not publish automatically.

## 7. Scope and limitations

The implemented profile has n_q = n_v, a fixed root and a loop-free tree. Nonscalar generalized coordinates, floating bases, closed loops, mass, forces, dynamics, collisions and global planning are outside the implementation. Inverse search is local: stagnation is not proof of global infeasibility. SO(3) uses the principal logarithm and is not globally differentiable at π. Contextual damping is not meta-learning. Original governing SPEC-04–06 and D04 documents have not been recovered verbatim; the consolidated specification does not replace them. Formal resolution remains pending.

## 8. Authorship, citation and license

Rubén Alexander More Valencia · DSNeuralRNAS philosophy. See [CITATION.cff](CITATION.cff), [CHANGELOG](CHANGELOG.md) and [MIT license](LICENSE). Cite the concrete repository revision, dependency revisions and experimental protocol when reporting results.
