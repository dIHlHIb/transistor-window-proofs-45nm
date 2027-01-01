#!/bin/sh
set -eu
: "${BUILD:?private build directory}"
compile() {
  "${CXX:-c++}" -std=c++17 -O3 -fno-fast-math -ffp-contract=off -fPIC -shared -I"$BUILD" -Idevice "$1.cpp" -o "$BUILD/$1.so"
}
case "$1" in
  proof)
    python3 -B term.py
    python3 -B device/errors.py
    compile cover ;;
  simulation)
    python3 -B term.py
    python3 -B normalize.py
    compile trap
    compile rk
    compile stress ;;
  *) exit 2 ;;
esac
if [ "$1" = proof ]; then
  "${CXX:-c++}" -std=c++17 -O3 -fno-fast-math -ffp-contract=off -fPIC -shared -I"$BUILD" -Idevice gen.cpp cover.cpp -o "$BUILD"/gen.so
fi
