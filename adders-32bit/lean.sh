#!/bin/sh
set -eu
: "${BUILD:?}" "${LEAN:=lean}"
export LEAN_PATH="$BUILD"
for name in Comparison Moving Adder Prefix Profile Final Forest Wide; do
    "$LEAN" -j1 -o "$BUILD/$name.olean" "$name.lean" > "$BUILD/$name.log" || { cat "$BUILD/$name.log"; exit 1; }
    cat "$BUILD/$name.log"
    if grep -Eq 'sorry|native_decide|error:' "$BUILD/$name.log"; then exit 1; fi
done
"$LEAN" -j1 --run Export.lean > "$BUILD/net"
python3 -B decks.py "$BUILD/net" "$BUILD"
cmp "$BUILD/ripple.net" ripple.net
cmp "$BUILD/tree.net" tree.net
python3 -B negative.py "$BUILD/net"
