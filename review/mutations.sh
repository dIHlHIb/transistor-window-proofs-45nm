#!/bin/sh
# Run from public/ after the private device build and attack.py.
set -eu
: "${BUILD:?}"
for case in inv nand2 nor2 tg read6; do
    for edit in early heavy; do
        file="$BUILD/${case}_$edit"
        result=0
        if [ -n "${QUEUE:-}" ]; then
            python3 "$QUEUE" python3 -B run.py prove "$file.net" "$file.jsonl" > "$file.log" 2>&1 || result=$?
        else
            python3 -B run.py prove "$file.net" "$file.jsonl" > "$file.log" 2>&1 || result=$?
        fi
        test "$result" = 2
        grep -q '^failed on (0, 5)' "$file.log"
        printf '%s %s ' "$case" "$edit"
        grep '^UNKNOWN readout ' "$file.log"
    done
done
