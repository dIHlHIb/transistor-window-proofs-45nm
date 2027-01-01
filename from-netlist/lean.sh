#!/bin/sh
set -eu
: "${LEAN:=lean}"
export LEAN_PATH="${BUILD:?}"
"$LEAN" -j1 -o "$BUILD/Comparison.olean" Comparison.lean
"$LEAN" -j1 Moving.lean
