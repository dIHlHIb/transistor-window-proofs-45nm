# Replay guide

Run in this directory with Python 3.10+, a C++17 compiler and stock
Lean 4.19.0. No package manager or Mathlib. All commands are serial.
Use a **new absolute path outside the distribution** for BUILD.
The examples assume a POSIX shell and IEEE binary64 as specified in
[INTERVALS.md](INTERVALS.md). Long commands on a shared machine must
also follow the host's scheduling rules.

## Saved data and integer checks

```sh
export BUILD="$HOME/flop-build"
mkdir -p "$BUILD"
export PYTHONDONTWRITEBYTECODE=1
shasum -a 256 -c SHA256SUMS
python3 -B reject.py
python3 -B validate.py
python3 -B check.py --lean
sh lean.sh
```

The first part needs no model files. It can accept an invented
terminal bound when the subsequent inequalities still pass. Always
run the fresh check to test such a bound. File digests separately
detect edits relative to a trusted manifest. The validate.py check
compares the saved numerical records and the claimed gaps without
running a solver. The Python replay verifies the union
of bands over both bits, all time steps, the netlist, charge arithmetic,
voltage cuts, endpoint propagation and the output claim **given the
recorded terminal ceilings**. It prints the smallest integer margin by
bit. To compare the full table, add `--csv "$BUILD/summary.csv"` to
the saved check and run `cmp results/summary.csv "$BUILD/summary.csv"`.

The option `--lean` generates one file per case. Run `sh lean.sh core`
for the abstract lemmas and definitions, then `sh lean.sh receipts` for
the per-case kernel computations. The default runs both. It invokes
Lean separately per file with one worker. Use LEAN to specify its path.
If set, HEAVY names a Python queue wrapper that execs the requested
program. Each block is a balanced conjunction, proved by kernel
reduction. An axiom report for block zero is printed in each file.

A record starts with bit, low and high mV, low and high °C. Each time
step has a line of integers consumed by [replay.py](replay.py),
followed by previously unseen terminal requests and a dot line.
The zero-length initial record carries offsets and initial bounds.
A request has temperature endpoints, polarity, port, sign, charge flag,
D,G,S endpoints (mV, including the shift on G), an integer ceiling,
nodes visited, accepted leaves and rounded-up greatest outward
endpoint. These counts are audit information. The branch tree is
regenerated in fresh mode. File hashes authenticate neither the
physical assumptions nor the result of interval subdivision.

## Fresh interval verification

Obtain the model separately as described in [SOURCES.md](SOURCES.md).
Use the comparison-law parameters, checked by digest. No raw model or
private build data are included.

```sh
export CARD=/absolute/path/to/45nm_HP.pm
python3 -B device/reader.py
sh build.sh proof
python3 -B reject.py --fresh
python3 -B check.py --fresh --lean --csv "$BUILD/summary.csv"
cmp results/summary.csv "$BUILD/summary.csv"
sh lean.sh
```

The build checks rational error budgets, creates private headers and
builds the shared libraries. The fresh verification uses `cover.so` and
never calls the proposer. It rebuilds both source/drain orientations
for every unique terminal request in each case. The proof generator
can also be run from scratch with

```sh
python3 -B batch.py jobs.txt "$BUILD/regenerated"
python3 -B check.py --data "$BUILD/regenerated" --fresh
```

Use an empty output directory. A job row has bit, rail endpoints,
temperature endpoints, base step in fs, initial current and charge
allowances, contraction passes and split setting. The last setting
also selects the prehistory strategy. See [gen.cpp](gen.cpp).
The initial suggestions can depend on platform rounding. Replaying
the supplied ceilings avoids dependence on the heuristic solver.
Each case is saved as soon as it passes.

## Independent challenges and simulation

```sh
cp /absolute/path/to/sram-read-restore-cycle/second/mos.hpp "$BUILD/mos.hpp"
sh build.sh simulation
python3 -B check.py --stress
python3 -B scans.py
python3 -B fine.py
python3 -B closer.py
python3 -B late.py
```

[normalize.py](normalize.py) checks the digest of the upstream source
and the 95 selected pairs and generates a private 130-field comparison
deck. Unit multipliers and symmetry conventions belong to the
comparison law. The adapter takes the cubic saturation coefficient
directly from the public device equation. The two numerical codes
therefore share that constant as well as the selected inputs.
The adapter replaces the raw-deck length test with an exact field-count
test. The stress pass checks every request against point calculations
from that separate implementation, including near D/S exchange.
It can be combined with `--fresh --lean`.

[scans.py](scans.py) runs the seeded search and writes search.json,
confirmed.json and detail.json to BUILD. For a shorter repeat of the
last checks, copy search.json from results/ to BUILD, run
`python3 -B confirm.py`, then `python3 -B detail.py`.
The refinement scripts can read the supplied records directly using
`python3 -B fine.py results` and `python3 -B closer.py results`. They write fine.json and closer.json to BUILD. This section assumes the private input.hpp from the model reader is already in BUILD. The final late.py command always reads the supplied search, confirmed and closer records in results/, even after you rerun the search.
Small discrepancies in the last numerical digits are expected across
systems. These are two-sided simulation checks. They do not replace
the interval proof.
