#!/bin/sh
# Everything that can be checked without the transistor card: file digests,
# the Lean proofs, the two netlists, and the integer and rational arithmetic
# of the saved certificates. Needs Python 3.10+ and Lean 4.19.0
# (on PATH, in ~/.elan/bin, or named by LEAN). Takes under a minute.
# The transistor inequalities themselves need the card: see REPLAY.md.
cd "$(dirname "$0")" || exit 1
export PYTHONDONTWRITEBYTECODE=1
T=$(mktemp -d) || exit 1
export BUILD="$T/build"; mkdir "$BUILD" "$T/plot"
if [ -z "${LEAN:-}" ]; then
    LEAN=lean
    command -v lean >/dev/null 2>&1 || LEAN="$HOME/.elan/bin/lean"
fi
export LEAN
unset CARD
good=0; bad=0
check() {
    label=$1; shift
    if "$@" >"$T/log" 2>&1; then good=$((good+1)); echo "ok      $label"
    else bad=$((bad+1)); echo "FAILED  $label"; grep -v ': OK$' "$T/log" | tail -5; fi
}
sums() {
    if command -v shasum >/dev/null 2>&1; then shasum -a 256 -c SHA256SUMS
    else sha256sum -c SHA256SUMS; fi
}
listed() { # no file outside the list
    find . -type f ! -name SHA256SUMS ! -name .DS_Store ! -path './.git/*' | sed 's|^\./||' | LC_ALL=C sort >"$T/have"
    sed 's/^[0-9a-f]*  //' SHA256SUMS | LC_ALL=C sort >"$T/want"
    diff "$T/want" "$T/have"
}
proofs() { sh lean.sh >"$T/lean.log" || { cat "$T/lean.log"; return 1; }; }
profile() { python3 -B shape.py shape.tsv "$T/Profile.lean" && cmp "$T/Profile.lean" Profile.lean; }
figure() { cp plot.py mis.log "$T/plot/" && (cd "$T/plot" && python3 -B plot.py) && cmp "$T/plot/timing.svg" timing.svg; }
refusal() { # a file that is not the reference card must be refused
    echo "not a card" >"$T/wrong.pm"
    if CARD="$T/wrong.pm" python3 -B card.py >"$T/refused" 2>&1; then return 1; fi
    grep -q 'reference raw card' "$T/refused"
}
version() { "$LEAN" --version | grep 'version 4\.19\.0'; }

check "digests of all listed files" sums
files=$(grep -c ': OK$' "$T/log")
check "no unlisted file" listed
check "Lean is version 4.19.0" version
check "Lean: eight modules compile, netlists regenerate, six altered netlists refused" proofs
check "Lean output and axiom list equal lean.log" cmp "$T/lean.log" lean.log
theorems=$(grep -c "^'" "$T/lean.log")
check "carry profile: saved rows to the Lean literal" profile
check "saved certificates: coverage, deadlines, ratios of both adders" python3 -B audit.py
check "timing table: exact rational interpolation" python3 -B table.py lookup.csv
check "rounding budgets of the interval kernel" python3 -B errors.py
check "figure regenerates from mis.log" figure
check "card reader refuses a foreign card" refusal
echo "check_all: $good checks passed, $bad failed; $files files verified, $theorems Lean reports; transistor inequalities not rerun (they need the card)"
[ "$bad" = 0 ]
