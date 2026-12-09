# vMAR.GeoAlgSpa · 1.0.0 — MP-F3-Final

**Native algebraic and spatial geometry · DSNeuralRNAS philosophy**  
Dr. Rubén Alexander More Valencia · Universidad Nacional de Piura, Peru.

[Español](README.md) · [Scientific specification (ES)](docs/SPEC_GeoAlgSpa_1.0.0.md) · [API/ABI catalog (ES)](docs/API_ABI_1.0.0.md)

Cumulative native C23 geometry library, using vMAR.NumAlg 1.2.0 (`695af3e311f42e9b931d9541d01bc447bd61f5cf`) for algebra and multidirectional automatic differentiation. R and Python call the native engine; NumPy/SciPy and base-R computations are independent test oracles only. Provides vector/tensor fundamentals, SO/SE and Lie, quaternions, spatial motion/force/inertia, geometric projections/intersections, interpolation, differential point actions and composed transformations. 107 public C23 symbols and 123 FFI operations; typed chain and tangent limits 16, E FFI three poses and three/six directions. No articulated mechanism or multibody solver, exact predicates or continuous collision detection.

## Publication and validation status

Version 1.0.0 source code is published on [GitHub](https://github.com/RubenMoreValencia/vMAR.GeoAlgSpa), on `main`. Original engine reference: [`1c6c574`](https://github.com/RubenMoreValencia/vMAR.GeoAlgSpa/commit/1c6c574d97b0c5f746fe0dadd7e5fcdbf14c7804). Publication does not establish a new macOS/R test result or literal SPEC-01 ratification. Linux passed 11/11 Release and 11/11 sanitizer suites, two installed consumers and two E-linked binary replays, 29 Python tests, and 24,132 recorded oracle comparisons/expected rejections across all protocols. The preparatory MP-F4 consumer passed 336 checks. The complete mathematical core is unchanged from E. The researcher reported E 0.6.0 macOS/RStudio acceptance (4,231/4,231 contrasts and R CMD check OK); the published evidence does not establish a completed Final 1.0.0 macOS/R run. The original SPEC-01 text remains unrecovered. Do not confuse the reconstructed release specification with that source.

## Scientific capabilities

| Block | Responsibility | FFI operations |
|---|---|---:|
| A | Vector/tensor geometry and orientations | 37 |
| B | SO/SE, Lie, exponential/logarithm and adjoints | 40 |
| C | Spatial motion, force, inertia, power and energy | 10 |
| D | Projection, intersections, proximity, interpolation and sensitivity | 29 |
| E | Composed transformations and differential propagation | 7 |
| **Total** | | **123** |

T_AB maps coordinates from B to A; SI units, radians, wxyz quaternions and angular–linear twists apply. See the scientific specification for frames, numerical domains and limitations. Articulated-system kinematics belongs to CinEstArt (MP-F4), not this engine.

## Get and validate the source

```sh
git clone https://github.com/RubenMoreValencia/vMAR.NumAlg.git
git -C vMAR.NumAlg checkout --detach 695af3e311f42e9b931d9541d01bc447bd61f5cf
git clone https://github.com/RubenMoreValencia/vMAR.GeoAlgSpa.git
cd vMAR.GeoAlgSpa
shasum -a 256 -c SHA256SUMS
export NUMALG_SOURCE="$(cd ../vMAR.NumAlg && pwd)"
export PYTHON=/absolute/path/to/python
RUN_R=0 sh scripts/validar_mpf3final.sh
```

On Linux, `sha256sum -c SHA256SUMS` is an alternative. The current manifest covers published LF-normalized files except the manifest itself. The original engine snapshot's manifest referred to the sealed ZIP before Git normalized five CSV files. To retain generated evidence, set `VMAR_GEO_WORK` to a fresh directory outside the repository. The runner prints the installed library and evidence paths.

CMake ≥3.21 and a Clang/AppleClang compiler supporting C23, NumAlg source lock, Python ≥3.10 with pip, setuptools≥77, wheel, NumPy and SciPy for validation. Set RUN_R=1 when R, roxygen2 and testthat are available. On macOS use an appropriate deployment target. Optional `VMAR_GEO_E_SOURCE` points to the sealed E 0.6.0 source for binary replay. RStudio runner: `source("reference/run_in_RStudio_MP_F3_Final.R")` from repository root, fresh session and correct NUMALG_SOURCE/PYTHON. See Spanish README for setup. The installed CMake target is `vmar::vmar_geoalgspa` and example requires version 1.0.0 exactly; retain loader ABI epoch 0 to preserve compatible E binaries.

## Native C23 usage

With both installed library prefixes available through `CMAKE_PREFIX_PATH`:

```cmake
find_package(vmar_geoalgspa 1.0.0 EXACT CONFIG REQUIRED)
# consumer must be a previously defined CMake target.
target_link_libraries(consumer PRIVATE vmar::vmar_geoalgspa)
```

See the [installed consumer](examples/installed_consumer/CMakeLists.txt) and [MP-F4 preflight](examples/installed_consumer/mpf4_preflight.c). NumAlg remains an independent dependency.

## Python and R usage

After building and installing the native engine, set `VMAR_GEOALGSPA_LIB` to its installed absolute path. Install the Python wrapper from `bindings/python`; `GeoAlgSpa().geometry(...)`, `.integration(...)`, `.lie(...)` consume C23. R package `vmar.geoalgspa` uses a registered native adapter and explicit namespace. The RStudio runner installs locally for reproducible validation. See the [Jupyter notebook](examples/GeoAlgSpa_1_0.ipynb) and [installed consumer examples](examples/installed_consumer).

After building the engine, use the chosen Python interpreter to install the wrapper with `python -m pip install ./bindings/python` from the repository root. With `VMAR_GEOALGSPA_LIB` set to the installed library path:

```python
from vmar_geoalgspa import GeoAlgSpa
geo = GeoAlgSpa()
print(geo.geometry("project_segment2", [2, 3], [0, 0, 4, 2]))
# (2.8, 1.4, 0.7, 1.788854...) — approximate values
```

After running the RStudio validation entry point:

```r
vmar.geoalgspa::geo_geometria("project_segment2", c(2, 3), c(0, 0, 4, 2))
```

## Reproducibility and publication

Contracts A–E, final specification, 123-operation lock, source lock, oracles, benchmarks and Linux logs are included. Historical logs are separated. See [final results](docs/RESULTADOS_MP_F3_FINAL.md), [original closing record](docs/ACTA_CIERRE_MP_F3.md), [traceability](docs/TRAZABILIDAD_MP_F3.csv), [MP-F4 consumer contract](docs/CONTRATO_CONSUMIDOR_MP_F4.md) and [GitHub Desktop publication guide](docs/GUIA_PUBLICACION_GITHUB_DESKTOP.md). The closing record preserves the pre-publication state; full Final macOS/R acceptance and literal SPEC-01 remain unverified in the published evidence. [MIT license](LICENSE); cite using [CITATION.cff](CITATION.cff) and record the exact commit for reproducibility.
