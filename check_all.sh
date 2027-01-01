#!/bin/sh
# Every check of the four parts that needs no transistor model card. Run: sh check_all.sh
# Lean 4.19.0 is used if found (LEAN=/path/to/lean), otherwise its two checks are skipped.
cd "$(dirname "$0")" || exit 1
top=$PWD
tmp=$(mktemp -d) || exit 1
trap 'rm -f "$tmp"/*.lean "$tmp"/*.olean "$tmp"/log "$tmp"/out; rmdir "$tmp"' EXIT
trap 'exit 1' HUP INT TERM
ok=0 bad=0 skip=0
check() {
    label=$1; shift
    if "$@" > "$tmp/log" 2>&1; then ok=$((ok+1)); echo "ok      $label"
    else bad=$((bad+1)); echo "FAILED  $label"; tail -n 5 "$tmp/log"; fi
}
sums() { if command -v sha256sum >/dev/null; then sha256sum -c "$1"; else shasum -a 256 -c "$1"; fi; }
same() { want=$1; shift; "$@" > "$tmp/out" && cmp "$tmp/out" "$want"; }

check 'five windows: replay with saved bounds, review data, refusals' python3 -B replay.py "$tmp"
cd from-netlist || exit 1
check 'from-netlist: file digests' sums SHA256SUMS
check 'from-netlist: frozen contract and decks' sums FROZEN.sha256
check 'from-netlist: 12 netlists read and truth tables checked' python3 -B net.py
check 'from-netlist: rounding budgets' python3 -B errors.py
check 'from-netlist: first-contact table from the logs' same RESULTS.md python3 -B results.py
check 'from-netlist: 500 ps table from the logs' same LONG.md python3 -B long_results.py
LEAN=${LEAN:-lean} BUILD=$tmp
export LEAN BUILD
if command -v "$LEAN" >/dev/null; then
    check 'from-netlist: Lean comparison theorems' sh lean.sh
    cd "$top" || exit 1
    check 'five windows: Lean theorems and exported inequalities' sh lean.sh
else
    skip=2; echo 'skipped two Lean checks: lean not found'
fi
cd "$top/adders-32bit" || exit 1
check 'adders-32bit: its own check_all.sh' sh check_all.sh
cd "$top/flip-flop" || exit 1
check 'flip-flop: file digests' sums SHA256SUMS
check 'flip-flop: damaged evidence refused' python3 -B reject.py
check 'flip-flop: recorded numbers' python3 -B validate.py
echo 'Not run here, needs the model card: device bounds and the 12 + 12 certificates (see REPRODUCE.md in each part).'
echo "check_all: $ok passed, $bad failed, $skip skipped"
test "$bad" = 0
