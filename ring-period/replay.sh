#!/bin/sh
# Run from public/. Use an empty scratch path outside this directory.
set -eu
: "${BUILD:?Set BUILD to an empty directory outside public}"
mkdir -p "$BUILD"
BUILD=$(cd "$BUILD" && pwd -P)
export BUILD PYTHONDONTWRITEBYTECODE=1 LEAN_NUM_THREADS=1
if [ -n "$(ls -A "$BUILD")" ]; then echo 'BUILD must be empty' >&2; exit 1; fi
export TMPDIR="$BUILD" CLANG_MODULE_CACHE_PATH="$BUILD/cache" LEAN_PATH="$BUILD"
run() {
    if [ -n "${HEAVY:-}" ]; then python3 "$HEAVY" "$@"
    else "$@"; fi
}
compile() {
    run "${CXX:-c++}" -std=c++17 -O2 -fno-fast-math -ffp-contract=off -I"$BUILD" -I. "$1.cpp" -o "$BUILD/$1"
}
: "${CARD:?Set CARD to an external PTM 45 nm HP card}"
run python3 reader.py
run python3 pair.py "$BUILD"
run python3 errors.py
compile certify
while read -r name y z H r s n dv dt v t; do
    run "$BUILD/certify" "$y" "$z" "$H" "$r" "$s" "$n" "$dv" "$dt" "$BUILD/$name.hex" "$v" "$t"
done < cases.txt
run python3 finish.py "$BUILD"
run python3 damage.py "$BUILD" "$BUILD"
run python3 export.py "$BUILD" > "$BUILD/Numbers.lean"
if [ -n "${LEAN:-}" ]; then
    run "$LEAN" -j1 -o "$BUILD/Return.olean" Return.lean
    run "$LEAN" -j1 "$BUILD/Numbers.lean"
fi
compile entry
run "$BUILD/entry" cases.txt
compile checkpoints
run "$BUILD/checkpoints" cases.txt
compile stress
run "$BUILD/stress" cases.txt
compile sim
read -r name y z H rest < cases.txt
run "$BUILD/sim" "$y" "$z" "$H" > "$BUILD/sim.csv"
run python3 compare.py "$BUILD"
run python3 phase.py "$BUILD"
run "${CXX:-c++}" -std=c++17 -O2 -fno-fast-math -ffp-contract=off -DTIGHT_RESIDUAL -I"$BUILD" -I. sim.cpp -o "$BUILD/tight"
run "$BUILD/tight" "$y" "$z" "$H" > "$BUILD/tight.csv"
run "${CXX:-c++}" -std=c++17 -O2 -fno-fast-math -ffp-contract=off -DFINE_GRID -I"$BUILD" -I. sim.cpp -o "$BUILD/finegrid"
run "$BUILD/finegrid" "$y" "$z" "$H" > "$BUILD/fine.csv"
run python3 tighter.py "$BUILD"
