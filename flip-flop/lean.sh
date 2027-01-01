#!/bin/sh
set -eu
: "${BUILD:?private directory}"
export LEAN_PATH="$BUILD" LEAN_NUM_THREADS=1
check_lean() {
  if [ -n "${HEAVY:-}" ]; then
    python3 "$HEAVY" "${LEAN:-lean}" -j1 -DwarningAsError=true "$@"
  else
    "${LEAN:-lean}" -j1 -DwarningAsError=true "$@"
  fi
}
if [ "${1:-}" != receipts ]; then
  check_lean -o "$BUILD/Comparison.olean" Comparison.lean
  check_lean -o "$BUILD/Capture.olean" Capture.lean
  check_lean -o "$BUILD/Slab.olean" Slab.lean
  check_lean Endpoints.lean
  check_lean -o "$BUILD/Exact.olean" Exact.lean
fi
if [ "${1:-}" != core ]; then
  i=0
  while read -r a b c d e rest; do
    case "$a" in ''|'#'*) continue ;; esac
    echo "$i $a $b $c $d $e"
    check_lean "$BUILD/Tape$i.lean"
    i=$((i+1))
  done < jobs.txt
  test "$i" -gt 0
fi
