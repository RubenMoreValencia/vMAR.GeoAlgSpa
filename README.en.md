# vMAR.GeoAlgSpa · 1.2.0 candidate — NA-H integration · GEO-H02 1.1.0 baseline

**Native algebraic and spatial geometry · DSNeuralRNAS philosophy**  
Dr. Rubén Alexander More Valencia · Universidad Nacional de Piura, Peru.

[Español](README.md) · [Scientific specification (ES)](docs/SPEC_GeoAlgSpa_1.0.0.md) · [API/ABI catalog (ES)](docs/API_ABI_1.0.0.md)

## 1.2.0 integration candidate — NumAlg 1.3.0

The local branch `integration/numalg-1.3.0-geoalgspa-1.2.0` adds `geo_lie_jacobian_h`, an additive operation for left/right Jacobians on SO(2), SO(3), SE(2), and SE(3), evaluated using NumAlg 1.3.0's NA-H matrix exponential. The provider is pinned to `vMAR.NumAlg` commit `3f358526315363b17569ae3a00ba37a810f92695`; consumed source blobs are listed in `docs/NUMALG_SOURCE_LOCK.csv`. The caller supplies workspace; this does not use NumAlg's malloc-based FFI.

Existing B symbols and outputs remain unchanged, including `geo_lie_jacobian`; a separate G bridge with ABI 10000 is added and SOVERSION remains 0. CMake requires NA-AD-01 and NA-H. R and Python call the same C23 implementation. This is an **unvalidated, unpublished candidate**; the acceptance work in `docs/INTEGRACION_NUMALG_1.3.0.md` is pending. Historical 1.1.0 evidence below applies to that release only.


Cumulative native C23 geometry library, using vMAR.NumAlg 1.2.0 (`695af3e311f42e9b931d9541d01bc447bd61f5cf`) for algebra and multidirectional automatic differentiation. R and Python call the native engine; NumPy/SciPy and base-R computations are independent test oracles only. Provides vector/tensor fundamentals, SO/SE and Lie, quaternions, spatial motion/force/inertia, geometric projections/intersections, interpolation, differential point actions and composed transformations. Published 1.0.0 has 107 symbols and 123 A–E operations. Candidate 1.1.0 adds six interface symbols and two F operations for GEO-H02, for a planned 113 symbols and 125 operations; it preserves A–E, SOVERSION=0 and NumAlg 1.2.0. Typed chain and tangent limits remain 16; E FFI remains three poses and three/six directions. No articulated mechanism or multibody solver, exact predicates or continuous collision detection.

## 1.1.0 scalability preparation — GEO-H02

The DEH directive permits a GeoAlgSpa extension only when CtrlMov needs task pose error on SE(3) and the log differential. This is justified for geometric pose-control linearization: 1.0.0 exposes `se3_log` and `se3_jl/jr`, but does not compose the relative pose error or provide `J_l^{-1}`/`J_r^{-1}` as first-class operators. The candidate adds `vmar_geo_se3_pose_error`, `vmar_geo_se3_log_differential` and F transport. A–E, the prior 107 symbols and 123 operation IDs, ABI epoch 0, and the NumAlg 1.2.0 pin remain unchanged. GEO-H03 stays conditional on a consumer exceeding 16 factors.

The contract defines `e=log(T_ref^{-1} T_actual)` for poses with matching destination/source frames. The differential returns `J_l(e)^{-1}` or `J_r(e)^{-1}` for the selected perturbation of the relative error. The principal chart admits angular norm below pi and rejects the pi branch cut for derivatives. Version 1.1.0 is a local candidate and still needs Clang Release/sanitizer gates, macOS/R acceptance, the FFI/symbol lock, and researcher review before publication. See the [GEO-H02 contract](docs/GEO_H02_1.1.0.md) and [macOS/CLion/RStudio acceptance sequence](docs/SECUENCIA_ACEPTACION_1.1.0.md).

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
| F (1.1.0 candidate) | SE(3) pose error and log differential | 2 |
| **Published 1.0.0 total** | | **123** |
| **1.1.0 candidate total** | | **125** |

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

These commands retrieve the published 1.0.0 baseline; they do not contain this delivery's 1.1.0 candidate. The attached candidate archive includes the updated manifest and new sources. On Linux, `sha256sum -c SHA256SUMS` is an alternative. The manifest covers LF-normalized files except the manifest itself. The original engine snapshot's manifest referred to the sealed ZIP before Git normalized five CSV files. To retain generated evidence, set `VMAR_GEO_WORK` to a fresh directory outside the repository. The runner prints the installed library and evidence paths.

CMake ≥3.21 and a Clang/AppleClang compiler supporting C23, NumAlg source lock, Python ≥3.10 with pip, setuptools≥77, wheel, NumPy and SciPy for validation. Set RUN_R=1 when R, roxygen2 and testthat are available. On macOS use an appropriate deployment target. Optional `VMAR_GEO_E_SOURCE` points to the sealed E 0.6.0 source for binary replay. RStudio runner: `source("reference/run_in_RStudio_MP_F3_Final.R")` from repository root, fresh session and correct NUMALG_SOURCE/PYTHON. See Spanish README for setup. The installed CMake target is `vmar::vmar_geoalgspa` and candidate example requires version 1.1.0 exactly; retain loader ABI epoch 0 to preserve compatible E binaries.

## Native C23 usage

With both installed library prefixes available through `CMAKE_PREFIX_PATH`:

```cmake
find_package(vmar_geoalgspa 1.1.0 EXACT CONFIG REQUIRED)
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

Contracts A–E, final specification, 123-operation lock, source lock, oracles, benchmarks and Linux logs are included. Historical logs are separated. See [final results](docs/RESULTADOS_MP_F3_FINAL.md), [original closing record](docs/ACTA_CIERRE_MP_F3.md), [traceability](docs/TRAZABILIDAD_MP_F3.csv), [MP-F4 consumer contract](docs/CONTRATO_CONSUMIDOR_MP_F4.md) and [GitHub Desktop publication guide](docs/GUIA_PUBLICACION_GITHUB_DESKTOP.md). The closing record preserves the pre-publication state; full Final macOS/R acceptance and literal SPEC-01 remain unverified in the published 1.0.0 evidence. GEO-H02 1.1.0 acceptance results are recorded separately in [the GEO-H02 report](docs/RESULTADOS_GEO_H02.md). [MIT license](LICENSE); cite using [CITATION.cff](CITATION.cff) and record the exact commit for reproducibility.
