#!/bin/sh
# Run from public/. Use a new private build directory on each replay.
set -eu
: "${BUILD:?set BUILD to an absolute directory outside public}"
export PYTHONDONTWRITEBYTECODE=1
if [ -n "${CARD:-}" ]; then python3 -B card.py; fi
python3 -B identity.py
sh lean.sh
python3 -B table.py lookup.csv
python3 -B audit.py
sh build.sh atlas regular upper mis early refuse forest treepoint
"$BUILD/regular"
"$BUILD/atlas" "$BUILD/grid" warm
"$BUILD/refuse" "$BUILD/grid"
"$BUILD/upper" "$BUILD/grid" "$BUILD/shape.tsv" > "$BUILD/upper.log" 2> "$BUILD/guard.log"
cat "$BUILD/upper.log"
cmp "$BUILD/shape.tsv" shape.tsv
python3 -B shape.py "$BUILD/shape.tsv" "$BUILD/Profile.lean"
cmp "$BUILD/Profile.lean" Profile.lean
cmp "$BUILD/upper.log" upper.log
"$BUILD/mis" "$BUILD/grid" > "$BUILD/mis.log"
cat "$BUILD/mis.log"
cmp "$BUILD/mis.log" mis.log
"$BUILD/early" "$BUILD/grid" 4 > "$BUILD/early.log"
cat "$BUILD/early.log"
cmp "$BUILD/early.log" early.log
for step in 2 8; do
    "$BUILD/early" "$BUILD/grid" "$step" >"$BUILD/early$step.log"
    cat "$BUILD/early$step.log"
    cmp "$BUILD/early$step.log" "early$step.log"
done
for name in forest treepoint; do
    "$BUILD/$name" "$BUILD/grid" 8 >"$BUILD/${name}8.log"
    cat "$BUILD/${name}8.log"
    cmp "$BUILD/${name}8.log" "${name}8.log"
done
if [ -f "$BUILD/mos.hpp" ]; then
    python3 -B second.py
    export NORMALIZED_CARD="$BUILD/equivalent.pm"
    sh build.sh gridcheck
    "$BUILD/gridcheck" "$BUILD/grid"
fi
if [ "${DIAGNOSTICS:-0}" = 1 ]; then
    sh build.sh sta sim treefloat
    "$BUILD/sta" 4 "$BUILD/lookup.csv"
    "$BUILD/sim" 4
    "$BUILD/treefloat" 4
fi
