#!/bin/sh
set -eu
: "${LEAN:=lean}"
: "${BUILD:?use a working directory outside this folder}"
export LEAN_NUM_THREADS=1
"$LEAN" --version
"$LEAN" -j1 -DwarningAsError=true Comparison.lean
for name in inv nand2 nor2 tg read6; do
    "$LEAN" -j1 -DwarningAsError=true "$BUILD/$name.lean"
done
