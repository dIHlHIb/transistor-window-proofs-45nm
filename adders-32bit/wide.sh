#!/bin/sh
# Additional run with the original temperature range.
set -eu
: "${BUILD:?}"
if [ -n "${CARD:-}" ]; then python3 -B card.py; fi
python3 -B identity.py
python3 -B errors.py
python3 -B term.py
for name in atlas wide upper regular; do
    "${CXX:-clang++}" -std=c++17 -O3 -DWIDE -ftrapv -fno-fast-math -ffp-contract=off -I"$BUILD" -I. "$name.cpp" -o "$BUILD/full-$name"
done
"$BUILD/full-regular"
"$BUILD/full-atlas" "$BUILD/wide.grid" all
for i in 970 975 980 985 990 995 1000 1005 1010 1015 1020 1025; do
    "$BUILD/full-wide" "$BUILD/wide.grid" "$i"
done >"$BUILD/wide.log"
cat "$BUILD/wide.log"
cmp "$BUILD/wide.log" wide.log
"$BUILD/full-upper" "$BUILD/wide.grid" "$BUILD/band" >"$BUILD/wide-upper.log"
cat "$BUILD/wide-upper.log"
cmp "$BUILD/wide-upper.log" wide-upper.log
