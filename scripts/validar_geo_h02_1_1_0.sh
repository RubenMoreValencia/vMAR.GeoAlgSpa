#!/bin/bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
PHASE="${1:-}"
NUMALG_SOURCE="${NUMALG_SOURCE:-}"
PYTHON="${PYTHON:-python3}"
CC="${CC:-clang}"
JOBS="${JOBS:-4}"
if [[ -z "$NUMALG_SOURCE" ]]; then echo 'Defina NUMALG_SOURCE con /Users/rubenmorevalencia/Desktop/vMAR_Proyecto/vMAR.NumAlg' >&2; exit 2; fi
NUMALG_SOURCE="$(cd "$NUMALG_SOURCE" && pwd)"
WORK="${VMAR_GEO_WORK:-}"
if [[ -z "$WORK" ]]; then echo 'Defina VMAR_GEO_WORK con una carpeta nueva de validación fuera de los repositorios.' >&2; exit 2; fi
mkdir -p "$WORK"
WORK="$(cd "$WORK" && pwd)"
E="$WORK/evidence"
mkdir -p "$E"

check_dependencies() {
  command -v cmake >/dev/null
  command -v "$CC" >/dev/null
  command -v "$PYTHON" >/dev/null
  "$PYTHON" -c 'import setuptools, wheel, numpy, scipy; assert int(setuptools.__version__.split(".")[0]) >= 77'
  "$PYTHON" "$ROOT/scripts/verificar_fuente_numalg.py" "$NUMALG_SOURCE" > "$E/numalg_source_lock.log"
  grep -q 'PASS' "$E/numalg_source_lock.log"
  if [[ "$(uname -s)" != "Darwin" ]]; then echo 'Este gate de aceptación está diseñado para la máquina macOS del proyecto.' >&2; exit 2; fi
  if [[ -e "$WORK/na-release/CMakeCache.txt" || -e "$WORK/geo-release/CMakeCache.txt" ]]; then
    echo 'La carpeta de validación ya contiene cachés; elija un VMAR_GEO_WORK nuevo.' >&2; exit 2
  fi
  printf 'GEO-H02 dependencies PASS\nNumAlg=%s\nCompiler=%s\nPython=%s\n' "$NUMALG_SOURCE" "$CC" "$PYTHON" > "$E/deps.ok"
  echo "GEO-H02 deps PASS — evidencia: $E"
}

configure() {
  cmake "$@" -DCMAKE_OSX_DEPLOYMENT_TARGET="${MACOSX_DEPLOYMENT_TARGET:-15.7}"
}

run_native() {
  if [[ ! -f "$E/deps.ok" ]]; then check_dependencies; fi
  if [[ -e "$WORK/na-release/CMakeCache.txt" || -e "$WORK/geo-release/CMakeCache.txt" ]]; then
    echo 'La carpeta de validación ya fue usada; elija un VMAR_GEO_WORK nuevo.' >&2; exit 2
  fi
  configure -S "$NUMALG_SOURCE" -B "$WORK/na-release" -DCMAKE_C_COMPILER="$CC" \
    -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_LIBDIR=lib -DBUILD_TESTING=OFF > "$E/numalg_release_config.log" 2>&1
  cmake --build "$WORK/na-release" --parallel "$JOBS" > "$E/numalg_release_build.log" 2>&1
  cmake --install "$WORK/na-release" --prefix "$WORK/na-stage" > "$E/numalg_release_install.log" 2>&1
  configure -S "$ROOT" -B "$WORK/geo-release" -DCMAKE_C_COMPILER="$CC" \
    -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_LIBDIR=lib \
    -DCMAKE_PREFIX_PATH="$WORK/na-stage" -DBUILD_TESTING=ON > "$E/geo_release_config.log" 2>&1
  cmake --build "$WORK/geo-release" --parallel "$JOBS" > "$E/geo_release_build.log" 2>&1
  ctest --test-dir "$WORK/geo-release" --output-on-failure | tee "$E/ctest_release.log"
  cmake --install "$WORK/geo-release" --prefix "$WORK/geo-stage" > "$E/geo_install.log" 2>&1
  configure -S "$NUMALG_SOURCE" -B "$WORK/na-sanitize" -DCMAKE_C_COMPILER="$CC" \
    -DCMAKE_BUILD_TYPE=Debug -DCMAKE_INSTALL_LIBDIR=lib -DBUILD_TESTING=OFF \
    -DNA_SANITIZE=ON > "$E/numalg_sanitize_config.log" 2>&1
  cmake --build "$WORK/na-sanitize" --parallel "$JOBS" > "$E/numalg_sanitize_build.log" 2>&1
  cmake --install "$WORK/na-sanitize" --prefix "$WORK/na-san-stage" > "$E/numalg_sanitize_install.log" 2>&1
  configure -S "$ROOT" -B "$WORK/geo-sanitize" -DCMAKE_C_COMPILER="$CC" \
    -DCMAKE_BUILD_TYPE=Debug -DCMAKE_INSTALL_LIBDIR=lib -DCMAKE_PREFIX_PATH="$WORK/na-san-stage" \
    -DVMAR_GEO_SANITIZE=ON -DBUILD_TESTING=ON > "$E/geo_sanitize_config.log" 2>&1
  cmake --build "$WORK/geo-sanitize" --parallel "$JOBS" > "$E/geo_sanitize_build.log" 2>&1
  ASAN_OPTIONS=detect_leaks=0:halt_on_error=1 UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1 \
    ctest --test-dir "$WORK/geo-sanitize" --output-on-failure | tee "$E/ctest_sanitize.log"
  configure -S "$ROOT/examples/installed_consumer" -B "$WORK/consumer" \
    -DCMAKE_C_COMPILER="$CC" -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_PREFIX_PATH="$WORK/geo-stage;$WORK/na-stage" > "$E/consumer_config.log" 2>&1
  cmake --build "$WORK/consumer" --parallel "$JOBS" > "$E/consumer_build.log" 2>&1
  ctest --test-dir "$WORK/consumer" --output-on-failure | tee "$E/consumer_ctest.log"
  LIBRARY="$(find "$WORK/geo-stage/lib" -type f -name 'libvmar_geoalgspa*.dylib' -print -quit)"
  [[ -n "$LIBRARY" && -f "$LIBRARY" ]]
  "$PYTHON" "$ROOT/scripts/verificar_api_geo_h02.py" "$LIBRARY" | tee "$E/api_abi_candidate.log"
  printf '%s\n' "$LIBRARY" > "$E/library_path.txt"
  printf 'PASS\n' > "$E/native_gates.ok"
  echo "GEO-H02 NATIVE PASS — biblioteca: $LIBRARY — evidencia: $E"
}

run_python() {
  [[ -f "$E/native_gates.ok" ]] || { echo 'Ejecute primero la fase native.' >&2; exit 2; }
  LIBRARY="$(cat "$E/library_path.txt")"
  export VMAR_GEOALGSPA_LIB="$LIBRARY"
  PY_STAGE="$WORK/python-stage"
  mkdir -p "$PY_STAGE"
  "$PYTHON" -m pip install --no-deps --no-build-isolation --target "$PY_STAGE" "$ROOT/bindings/python" > "$E/python_install.log" 2>&1
  PYTHONPATH="$PY_STAGE:$ROOT/bindings/python" VMAR_GEOALGSPA_LIB="$LIBRARY" \
    "$PYTHON" -m unittest discover -s "$ROOT/bindings/python/tests" -v 2>&1 | tee "$E/python_unittest.log"
  printf 'PASS\n' > "$E/python_gates.ok"
  echo "GEO-H02 PYTHON PASS — evidencia: $E"
}

case "$PHASE" in
  deps) check_dependencies ;;
  native) run_native ;;
  python) run_python ;;
  *) echo 'Uso: bash scripts/validar_geo_h02_1_1_0.sh {deps|native|python}' >&2; exit 2 ;;
esac
