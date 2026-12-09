# vMAR.GeoAlgSpa · 1.0.0 — MP-F3-Final

**Native algebraic and spatial geometry · DSNeuralRNAS philosophy**  
Dr. Rubén Alexander More Valencia · Universidad Nacional de Piura, Peru.

[Español](README.md) · [Scientific specification (ES)](docs/SPEC_GeoAlgSpa_1.0.0.md) · [API/ABI catalog (ES)](docs/API_ABI_1.0.0.md)

Cumulative native C23 geometry library, using vMAR.NumAlg 1.2.0 (`695af3e311f42e9b931d9541d01bc447bd61f5cf`) for algebra and multidirectional automatic differentiation. R and Python call the native engine; NumPy/SciPy and base-R computations are independent test oracles only. Provides vector/tensor fundamentals, SO/SE and Lie, quaternions, spatial motion/force/inertia, geometric projections/intersections, interpolation, differential point actions and composed transformations. 107 public C23 symbols and 123 FFI operations; typed chain and tangent limits 16, E FFI three poses and three/six directions. No articulated mechanism or multibody solver, exact predicates or continuous collision detection.

## Status and build

Publication candidate 1.0.0. Linux passed 11/11 Release and 11/11 sanitizer suites, two installed consumers and two E-linked binary replays, 29 Python tests, and 24,132 recorded oracle comparisons/expected rejections across all protocols. The preparatory MP-F4 consumer passed 336 checks. The complete mathematical core is unchanged from E. The researcher reported E macOS/RStudio acceptance; Final macOS/R is not yet executed here. The original SPEC-01 text remains unrecovered. Do not confuse the reconstructed release specification with that source.

```sh
export NUMALG_SOURCE=/absolute/path/to/vMAR.NumAlg
export PYTHON=/absolute/path/to/python
RUN_R=0 sh scripts/validar_mpf3final.sh
```

CMake ≥3.21 with C23 support, Clang/AppleClang, NumAlg source lock, Python ≥3.10 with setuptools≥77, wheel, NumPy, SciPy for validation. Set RUN_R=1 when R, roxygen2 and testthat are available. On macOS use an appropriate deployment target. Optional `VMAR_GEO_E_SOURCE` points to the sealed E 0.6.0 source for binary replay. RStudio runner: `source("reference/run_in_RStudio_MP_F3_Final.R")` from repository root, fresh session and correct NUMALG_SOURCE/PYTHON. See Spanish README for setup. The installed CMake target is `vmar::vmar_geoalgspa` and example requires version 1.0.0 exactly; retain loader ABI epoch 0 to preserve compatible E binaries.

## Python and R usage

After building and installing the native engine, set `VMAR_GEOALGSPA_LIB` to its installed absolute path. Install the Python wrapper from `bindings/python`; `GeoAlgSpa().geometry(...)`, `.integration(...)`, `.lie(...)` consume C23. R package `vmar.geoalgspa` uses a registered native adapter and explicit namespace. The RStudio runner installs locally for reproducible validation. See `examples/GeoAlgSpa_1_0.ipynb` and `examples/installed_consumer`.

## Reproducibility and publication

Contracts A–E, final specification, 123-operation lock, source lock, oracles, benchmarks and Linux logs are included. Historical logs are separated. Final R validation and source-scope ratification are required before proclaiming complete acceptance. GitHub Desktop instructions are in `docs/GUIA_PUBLICACION_GITHUB_DESKTOP.md`; no `.git` history or remote publication is fabricated. MIT license; cite using CITATION.cff.
