#!/bin/sh
# Reproduce D-linked binary replay with E. Arguments: sealed D source, E reproduction work, fresh ABI work.
set -eu
[ "$(uname -s)" = Linux ] || { echo 'Linux only (LD_LIBRARY_PATH).'; exit 1; }
[ "$#" = 3 ] || { echo 'Uso: validar_abi_D_linux.sh D_SOURCE E_WORK ABI_WORK'; exit 1; }
D=$(CDPATH= cd -- "$1" && pwd); E=$(CDPATH= cd -- "$2" && pwd); mkdir -p "$3"; W=$(CDPATH= cd -- "$3" && pwd)
(cd "$D" && sha256sum -c SHA256SUMS >/dev/null)
[ ! -e "$W/build/CMakeCache.txt" ] || exit 1
cmake -S "$D" -B "$W/build" -DCMAKE_C_COMPILER="${CC:-clang}" -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$E/na-stage" -DBUILD_TESTING=OFF
cmake --build "$W/build" --parallel "${JOBS:-4}"
"${CC:-clang}" -std=c2x -O2 -I"$D/include" -I"$E/na-stage/include" "$D/examples/installed_consumer/main.c" -L"$W/build" -L"$E/na-stage/lib" -Wl,-rpath,"$W/build" -Wl,-rpath,"$E/na-stage/lib" -lvmar_geoalgspa -lvmar_numalg -lm -o "$W/d-consumer"
"$W/d-consumer"
LD_LIBRARY_PATH="$E/geo-stage/lib:$E/na-stage/lib" ldd "$W/d-consumer" | grep -F "$E/geo-stage/lib/libvmar_geoalgspa.so.0"
LD_LIBRARY_PATH="$E/geo-stage/lib:$E/na-stage/lib" "$W/d-consumer"
echo 'D-linked consumer replay E: PASS'
