#!/bin/sh
# Complete MP-F3-Final reproduction; source and dependency remain untouched.
# NUMALG_SOURCE must point to the verified 1.2.0 source tree (not the parent).
set -eu
export PYTHONDONTWRITEBYTECODE=1
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
: "${NUMALG_SOURCE:?Defina NUMALG_SOURCE con la carpeta fuente vMAR.NumAlg 1.2.0}"
NUMALG_SOURCE=$(CDPATH= cd -- "$NUMALG_SOURCE" && pwd)
PYTHON=${PYTHON:-python3}
COMPILER=${CC:-clang}
JOBS=${JOBS:-4}
# Check the same Python interpreter that will build and run the package.
if ! "$PYTHON" -c 'import setuptools, wheel, numpy, scipy; assert int(setuptools.__version__.split(".")[0]) >= 77, "setuptools >= 77 required"'; then
  echo "Faltan dependencias de construcción/oráculos en $PYTHON. Instale setuptools>=77 wheel numpy scipy en el mismo entorno." >&2; exit 1
fi
# Avoid mixed deployment targets in CMake and direct compiler consumers on macOS.
if [ "$(uname -s)" = Darwin ]; then
  MACOSX_DEPLOYMENT_TARGET=${MACOSX_DEPLOYMENT_TARGET:-$(sw_vers -productVersion | cut -d. -f1,2)}
  export MACOSX_DEPLOYMENT_TARGET
  echo "macOS deployment target: $MACOSX_DEPLOYMENT_TARGET"
fi
configure() {
  if [ "$(uname -s)" = Darwin ]; then cmake "$@" -DCMAKE_OSX_DEPLOYMENT_TARGET="$MACOSX_DEPLOYMENT_TARGET";
  else cmake "$@"; fi
}
WORK=${VMAR_GEO_WORK:-$(mktemp -d "${TMPDIR:-/tmp}/vmar-geo-mpf3final.XXXXXX")}
mkdir -p "$WORK"
WORK=$(CDPATH= cd -- "$WORK" && pwd)
if [ -e "$WORK/na-release/CMakeCache.txt" ] || [ -e "$WORK/geo-release/CMakeCache.txt" ]; then
  echo 'Use un directorio VMAR_GEO_WORK nuevo; no se reutilizan cachés previas.' >&2;exit 1
fi
E="$WORK/evidence";mkdir -p "$E"
echo "Evidencias de reproducción: $E"
printf "1.0.0\n" > "$E/candidate_version.txt"
"$PYTHON" "$ROOT/scripts/verificar_fuente_numalg.py" "$NUMALG_SOURCE" > "$E/numalg_source_lock.log"
tail -1 "$E/numalg_source_lock.log"
build_na() {
  profile=$1;type=$2;san=$3;prefix=$4
  configure -S "$NUMALG_SOURCE" -B "$WORK/na-$profile" -DCMAKE_C_COMPILER="$COMPILER" -DCMAKE_BUILD_TYPE="$type" -DCMAKE_INSTALL_LIBDIR=lib -DBUILD_TESTING=OFF -DNA_SANITIZE="$san" > "$E/numalg_config_$profile.log" 2>&1
  cmake --build "$WORK/na-$profile" --target vmar_numalg --parallel "$JOBS" > "$E/numalg_build_$profile.log" 2>&1
  cmake --install "$WORK/na-$profile" --prefix "$prefix" > "$E/numalg_install_$profile.log" 2>&1
}
build_geo() {
  profile=$1;type=$2;san=$3;prefix=$4
  configure -S "$ROOT" -B "$WORK/geo-$profile" -DCMAKE_C_COMPILER="$COMPILER" -DCMAKE_BUILD_TYPE="$type" -DCMAKE_INSTALL_LIBDIR=lib -DVMAR_GEO_SANITIZE="$san" -DCMAKE_PREFIX_PATH="$prefix" > "$E/config_$profile.log" 2>&1
  cmake --build "$WORK/geo-$profile" --parallel "$JOBS" > "$E/build_$profile.log" 2>&1
  if ! ctest --test-dir "$WORK/geo-$profile" -V > "$E/ctest_$profile.log" 2>&1; then cat "$E/ctest_$profile.log";exit 1;fi
  tail -3 "$E/ctest_$profile.log"
}
build_na release Release OFF "$WORK/na-stage"
build_geo release Release OFF "$WORK/na-stage"
cmake --install "$WORK/geo-release" --prefix "$WORK/geo-stage" > "$E/install_release.log" 2>&1
# Instrument both engines. LeakSanitizer is not supported on every AppleClang profile.
if [ "$(uname -s)" = Darwin ]; then
  suffix=dylib; ASAN_OPTIONS=detect_leaks=0:halt_on_error=1
else
  suffix=so; ASAN_OPTIONS=detect_leaks=1:halt_on_error=1
fi
export ASAN_OPTIONS
export UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1
build_na sanitizers Debug ON "$WORK/na-san-stage"
build_geo sanitizers Debug ON "$WORK/na-san-stage"
unset ASAN_OPTIONS UBSAN_OPTIONS
cp -R "$ROOT/examples/installed_consumer" "$WORK/external-consumer"
configure -S "$WORK/external-consumer" -B "$WORK/external-build" -DCMAKE_C_COMPILER="$COMPILER" -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$WORK/geo-stage;$WORK/na-stage" > "$E/external_consumer_config.log" 2>&1
cmake --build "$WORK/external-build" --parallel "$JOBS" > "$E/external_consumer_build.log" 2>&1
ctest --test-dir "$WORK/external-build" -V > "$E/external_consumer.log" 2>&1
export VMAR_GEOALGSPA_LIB="$WORK/geo-stage/lib/libvmar_geoalgspa.$suffix"
# Install from a temporary source copy to leave the distribution sealed.
cp -R "$ROOT/bindings/python" "$WORK/python-source"
"$PYTHON" -m pip install --no-deps --no-build-isolation --target "$WORK/py-stage" "$WORK/python-source" > "$E/python_install.log" 2>&1
export PYTHONPATH="$WORK/py-stage${PYTHONPATH:+:$PYTHONPATH}"
"$PYTHON" -m unittest discover -s "$ROOT/bindings/python/tests" -v > "$E/python_installed.log" 2>&1
"$PYTHON" "$ROOT/examples/fundamentos.py" > "$E/python_example.log"
"$PYTHON" -c 'import numpy, scipy' # independent validation tools, not runtime dependencies
"$PYTHON" "$ROOT/tests/oracle_fundamentals.py" > "$E/oracle_fundamentals.json"
"$PYTHON" "$ROOT/tests/oracle_scipy.py" > "$E/oracle_legacy_scipy.json"
"$PYTHON" "$ROOT/tests/oracle_lie.py" > "$E/oracle_lie.json"
"$PYTHON" "$ROOT/tests/oracle_spatial.py" > "$E/oracle_spatial.json"
"$PYTHON" "$ROOT/tests/oracle_geometry.py" > "$E/oracle_geometry.json"
"$PYTHON" "$ROOT/tests/oracle_integration.py" > "$E/oracle_integration.json"
"$PYTHON" "$ROOT/tests/oracle_final.py" > "$E/oracle_final.json"
"$PYTHON" "$ROOT/scripts/verificar_api_final.py" "$VMAR_GEOALGSPA_LIB" > "$E/API_final.log"
"$PYTHON" "$ROOT/scripts/verificar_api_anterior.py" "$ROOT/historical/MP-F3-D_evidence/public_symbols.txt" "$VMAR_GEOALGSPA_LIB" > "$E/API_compatibility.log"
"$PYTHON" "$ROOT/examples/lie.py" > "$E/python_lie_example.log"
# Native C23 timing, not Python wrapper latency.
if [ "$(uname -s)" = Darwin ]; then set -- "-mmacosx-version-min=$MACOSX_DEPLOYMENT_TARGET"; else set --; fi
"$COMPILER" "$@" -std=c2x -O3 -Wall -Wextra -Werror -fno-fast-math -ffp-contract=off \
  -I"$WORK/geo-stage/include" -I"$WORK/na-stage/include" "$ROOT/benchmarks/bench_fundamentals.c" \
  -L"$WORK/geo-stage/lib" -Wl,-rpath,"$WORK/geo-stage/lib" -lvmar_geoalgspa -lm -o "$WORK/bench_fundamentals"
"$WORK/bench_fundamentals" > "$E/benchmark_native.csv"
"$COMPILER" "$@" -std=c2x -O3 -Wall -Wextra -Werror -fno-fast-math -ffp-contract=off \
  -I"$WORK/geo-stage/include" -I"$WORK/na-stage/include" "$ROOT/benchmarks/bench_geometry.c" \
  -L"$WORK/geo-stage/lib" -Wl,-rpath,"$WORK/geo-stage/lib" -lvmar_geoalgspa -lm -o "$WORK/bench_geometry"
"$WORK/bench_geometry" > "$E/benchmark_geometry.csv"
"$COMPILER" "$@" -std=c2x -O3 -Wall -Wextra -Werror -fno-fast-math -ffp-contract=off \
  -I"$WORK/geo-stage/include" -I"$WORK/na-stage/include" "$ROOT/benchmarks/bench_integration.c" \
  -L"$WORK/geo-stage/lib" -Wl,-rpath,"$WORK/geo-stage/lib" -lvmar_geoalgspa -lm -o "$WORK/bench_integration"
"$WORK/bench_integration" > "$E/benchmark_integration.csv"
"$COMPILER" "$@" -std=c2x -O3 -Wall -Wextra -Werror -fno-fast-math -ffp-contract=off \
  -I"$WORK/geo-stage/include" -I"$WORK/na-stage/include" "$ROOT/benchmarks/bench_lie_spatial.c" \
  -L"$WORK/geo-stage/lib" -Wl,-rpath,"$WORK/geo-stage/lib" -lvmar_geoalgspa -lm -o "$WORK/bench_lie_spatial"
"$WORK/bench_lie_spatial" > "$E/benchmark_lie_spatial.csv"
if [ -n "${VMAR_GEO_E_SOURCE:-}" ]; then
  sh "$ROOT/scripts/validar_abi_E_final.sh" "$VMAR_GEO_E_SOURCE" "$WORK" "$WORK/abi-E-final" > "$E/ABI_binary_E_to_Final.log" 2>&1
  tail -1 "$E/ABI_binary_E_to_Final.log"
else
  echo 'ABI binary replay not run: set VMAR_GEO_E_SOURCE to the sealed 0.6.0 source.' > "$E/ABI_binary_E_to_Final.log"
fi
printf 'PASS\n' > "$E/native_gates.ok"
if [ "${RUN_R:-0}" = 1 ]; then
  command -v Rscript >/dev/null 2>&1 || { echo 'Rscript requerido pero no disponible.' >&2;exit 1; }
  Rscript "$ROOT/scripts/validar_R.R" "$ROOT/bindings/R" "$WORK/r-check" > "$E/R_check.log" 2>&1
  tail -1 "$E/R_check.log"
else
  echo 'R no ejecutado: establezca RUN_R=1 para validación real.' > "$E/R_check.log"
fi
printf 'MP-F3-Final: gates C23 Release, ASan/UBSan, consumidor instalado, Python y oráculos completados.\n'
echo "Biblioteca: $VMAR_GEOALGSPA_LIB"
echo "Evidencias: $E"
