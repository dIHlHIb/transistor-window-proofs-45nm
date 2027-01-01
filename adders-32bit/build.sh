#!/bin/sh
set -eu
: "${BUILD:?}"
python3 -B identity.py
python3 -B errors.py
python3 -B term.py
for name in "$@"; do
  "${CXX:-clang++}" -std=c++17 -O3 -ftrapv -fno-fast-math -ffp-contract=off -I"$BUILD" -I. "$name.cpp" -o "$BUILD/$name"
done
