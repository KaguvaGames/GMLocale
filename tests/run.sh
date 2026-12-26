#!/bin/bash
# GMLocale core test (Linux or macOS): builds tests/core_test.cpp with the core, the system side and SheenBidi, then runs it.
#   bash tests/run.sh            fixed checks
#   bash tests/run.sh compare    also the CLDR side next to the system's results
#   SAN=1 bash tests/run.sh      with the address and undefined behaviour sanitizers
set -e
cd "$(dirname "$0")/.."
S=source/GMLocale_gml/extensions/GMLocale/source
OUT=${OUT:-/tmp/gmlocale_core_test}
mkdir -p "$OUT"
FLAGS="-O1 -g"
[ -n "$SAN" ] && FLAGS="$FLAGS -fsanitize=address,undefined -fno-omit-frame-pointer"
CXX=${CXX:-c++}
CC=${CC:-cc}
$CC $FLAGS -w -c -I$S/third_party/sheenbidi/Headers -I$S/third_party/sheenbidi/Source -I$S/third_party $S/third_party/gmlc_sheenbidi.c -o "$OUT/sb.o"
EXTRA=""
if [ "$(uname)" = "Darwin" ]; then
  $CXX $FLAGS -std=c++17 -fobjc-arc -c -I$S/src/core -I$S/src/platform $S/src/platform/lc_sys_apple.mm -o "$OUT/apple.o"
  EXTRA="$OUT/apple.o -framework Foundation"
fi
$CXX $FLAGS -std=c++17 -Wall -Wextra -I$S/src/core -I$S/src/platform -I$S/third_party \
  tests/core_test.cpp $S/src/core/*.cpp $S/src/platform/lc_sys_icu.cpp $S/src/platform/lc_sys_none.cpp "$OUT/sb.o" $EXTRA -ldl -o "$OUT/core_test"
"$OUT/core_test" "$@"
