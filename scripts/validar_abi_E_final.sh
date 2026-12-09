#!/bin/sh
# E source, Final reproduction directory, fresh ABI workspace. No network.
set -eu
[ "$#" = 3 ] || { echo 'Uso: validar_abi_E_final.sh E_SOURCE FINAL_WORK ABI_WORK'; exit 1; }
E=$(CDPATH= cd -- "$1" && pwd); F=$(CDPATH= cd -- "$2" && pwd); mkdir -p "$3"; W=$(CDPATH= cd -- "$3" && pwd)
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
case $(uname -s) in
 Linux) (cd "$E" && sha256sum -c SHA256SUMS >/dev/null); suffix=so; soname=libvmar_geoalgspa.so.0; set -- ;;
 Darwin) (cd "$E" && shasum -a 256 -c SHA256SUMS >/dev/null); suffix=dylib; soname=libvmar_geoalgspa.0.dylib; set -- "-DCMAKE_OSX_DEPLOYMENT_TARGET=${MACOSX_DEPLOYMENT_TARGET:-$(sw_vers -productVersion | cut -d. -f1,2)}" ;;
 *) echo 'ABI replay soportado en Linux/macOS';exit 1;;
esac
[ ! -e "$W/build/CMakeCache.txt" ]
cmake -S "$E" -B "$W/build" -DCMAKE_C_COMPILER="${CC:-clang}" -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_LIBDIR=lib -DCMAKE_PREFIX_PATH="$F/na-stage" -DBUILD_TESTING=OFF "$@"
cmake --build "$W/build" --parallel "${JOBS:-4}"
# The consumer is compiled once against E's actual headers and library.
if [ "$(uname -s)" = Darwin ]; then set -- "-mmacosx-version-min=${MACOSX_DEPLOYMENT_TARGET:-$(sw_vers -productVersion | cut -d. -f1,2)}"; else set --;fi
for target in main mpf4_preflight; do
 if [ "$target" = main ]; then src="$E/examples/installed_consumer/main.c";else src="$ROOT/examples/installed_consumer/mpf4_preflight.c";fi
 "${CC:-clang}" "$@" -std=c2x -O2 -I"$E/include" -I"$F/na-stage/include" "$src" -L"$W/build" -L"$F/na-stage/lib" -Wl,-rpath,"$W/build" -Wl,-rpath,"$F/na-stage/lib" -lvmar_geoalgspa -lvmar_numalg -lm -o "$W/$target"
 "$W/$target"
 if [ "$suffix" = so ]; then
  LD_LIBRARY_PATH="$F/geo-stage/lib:$F/na-stage/lib" ldd "$W/$target" | grep -F "$F/geo-stage/lib/$soname"
  LD_LIBRARY_PATH="$F/geo-stage/lib:$F/na-stage/lib" "$W/$target"
 else
  # Direct executable, no system binary subject to SIP. Verify loader selection in the trace.
  DYLD_PRINT_LIBRARIES=1 DYLD_LIBRARY_PATH="$F/geo-stage/lib:$F/na-stage/lib" "$W/$target" > "$W/$target.replay.log" 2>&1
  cat "$W/$target.replay.log"
  grep -F "$F/geo-stage/lib/libvmar_geoalgspa." "$W/$target.replay.log"
 fi
done
echo 'E-linked consumers replay Final: PASS (2/2)'
