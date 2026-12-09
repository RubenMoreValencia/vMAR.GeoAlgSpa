# vMAR.GeoAlgSpa — MP-F3-B · 0.3.0 candidate

DSNeuralRNAS philosophy. Native C23 scientific library with R and Python consumers. Researcher: Dr. Rubén Alexander More Valencia, Universidad Nacional de Piura, Peru.

Cumulative A+B candidate, based on vMAR.NumAlg 1.2.0 (locked Git revision 695af3e311f42e9b931d9541d01bc447bd61f5cf). All 51 previous public symbols are retained; 13 new mathematical functions and four transport functions bring the total to 68. The experimental B FFI exposes 40 operation IDs alongside the unchanged A protocol (37 IDs).

Implemented: vectors, tensors, quaternions, SO2/SO3, rigid planar SE2 and spatial SE3 transforms, explicit frame composition/inversion, Lie hat/vee, Ad/ad, left/right Jacobians. Column vectors, row-major storage, radians, angular-first twists. Candidate Jacobian domain: angular norm <= 2*pi; no inverse promised. Exp/log use stable near-zero formulas and principal logarithm branches. NumPy/SciPy are validation oracles only, not runtime dependencies.

```sh
shasum -a 256 -c SHA256SUMS
export NUMALG_SOURCE="$HOME/Downloads/vMAR.NumAlg"
export PYTHON="$HOME/.venvs/vmar-geo/bin/python"
export MACOSX_DEPLOYMENT_TARGET=15.7 # macOS reference system; adjust as needed
RUN_R=1 sh scripts/validar_mpf3b.sh
```

Requires a C23-capable Clang/AppleClang and CMake >=3.21, setuptools/wheel/NumPy/SciPy in the selected Python environment, plus Rscript/roxygen2/testthat for RUN_R=1. Use RUN_R=0 when R is unavailable. The script builds from locked NumAlg source without editing it; uses a clean temporary directory, installs libraries, tests an independent C23 consumer and an installed Python package, runs regression and independent oracles, and optionally checks the R package. On macOS the same deployment target is passed to CMake and the direct compiler invocation. No cloud service is required.

See README.md for CLion/CMake installation, docs/API_MP_F3_B.md for the FFI catalog, docs/CONTRATO_MP_F3_B.md for mathematical and computational contracts, docs/PROTOCOLO_VALIDACION_B.md for tests, docs/TRAZABILIDAD_MP_F3_B.csv for traceability and docs/RESULTADOS_MP_F3_B.md for actual results. Historical A evidence is retained in historical/0.2.0/.

Linux: 6/6 Release and ASan/UBSan, 20/20 installed Python tests, 4752/4752 new comparisons, 10420/10420 A regression, 308/308 legacy scenarios. R and macOS B still require runtime verification; original literal SPEC-01 remains unavailable. Candidate, not final release. MIT. No remote publication performed.
