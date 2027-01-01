#!/bin/sh
set -eu
: "${BUILD:?set BUILD to a private absolute build directory}"
python3 -B identity.py
compile() {
    "${CXX:-c++}" -std=c++17 -O3 -fno-fast-math -ffp-contract=off -I"$BUILD" -I. -shared -fPIC "$1.cpp" -o "$BUILD/$1.so"
}
case "$1" in
  proof) python3 -B errors.py; python3 -B term.py; compile oracle ;;
  search) compile transient ;;
  second) python3 -B second.py; compile rk; compile stress ;;
  *) exit 1 ;;
esac
