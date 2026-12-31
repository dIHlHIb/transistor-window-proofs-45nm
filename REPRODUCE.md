# How to check and use the package

Use a writable checkout. Work from this directory. Python 3.11 or later
with its standard library is sufficient for saved arithmetic. The other
commands need C++17, strict IEEE binary64, and/or stock Lean 4.19.0.
Development was on Apple silicon. No networking, EDA program or Mathlib
build is needed. Use serial execution.

## Offline

Make an empty private build directory outside the package and set an
absolute path. Start with a trusted copy of SHA256SUMS.

```sh
export BUILD="$PWD/../private-build"
python3 -B replay.py "$BUILD"
LEAN=lean sh lean.sh
```

The Python command checks hashes, replays the requested terminal boxes with
saved bounds, checks the comparisons again with a separate wiring reader and
rational sums, tries changed inputs and exports integer checks. It also
compares the independent stored maxima against all five sets of bounds.
[Rebuild the second enclosures and simulations](review/README.md) separately.
Omit BUILD
from that command to skip export. The Lean command checks the comparison
proof and the generated arithmetic files serially. It needs no downloaded
packages. The comparison theorems use only standard axioms. The arithmetic
theorems should report none. See [the proof boundary](METHOD.md).

## Recompute the device bounds

Obtain [the upstream checkout and PTM card](ORIGIN.md) separately.
Use an empty BUILD outside this directory. The shared library and header
contain card data and must stay out of any release. Do not point BUILD
at an untrusted directory. Use a fresh file name for each output.
The five cases in the loop are independent.

```sh
export SRAM=/absolute/path/to/sram-read-restore-cycle
export CARD=/absolute/path/to/45nm_HP.pm
export BUILD="$PWD/../private-build"
python3 -B build.py device testlaw
for case in inv nand2 nor2 tg read6; do
    python3 -B run.py prove "cases/$case.net" "$BUILD/$case.jsonl" 5 || exit 1
done
python3 -B challenge.py both inv nand2
python3 -B challenge.py both nor2 tg
python3 -B challenge.py both read6
```

The last three commands check the *distributed* tapes at corners, other
biases and exchange ties, then runs separate numerical trajectories.
To compare fresh results, use the following after the loop.

```sh
python3 -B compare.py "$BUILD"
```

Each proof command starts one clock after loading inputs and before
loading the temperature-specific library. It includes all later interpreter
restarts, interval work, checkpoint writes and a final arithmetic replay.
Queue waiting, building, proof proposal development, separate audits, Lean
and the test solver are excluded. The timer is a refusal test, checked
between queries and at the end. An expensive query can overrun it. It is
not a process killer. Each successful band appends a complete JSON line.
A failed run may leave a partial file. Only a complete fresh success
establishes a timed decision. A digest comparison against the distributed
tapes can be stricter than necessary for a new valid proof if rounding,
compiler, queue tie ordering or subdivision changes.

## New circuit

Copy a .net to a new name outside the package. Keep the same units and
device geometry. [The deck grammar](PLAN.md) has one record per line.
Names are case sensitive, start with a letter, and may also contain
digits and underscores. The rails 0 and V are reserved. Use # for comments.
Use every scalar setting once and include at least one dynamic node, one
device and one query. All values in a deck are integers. The temperature
range must be inside 0–85 °C. Use an offset magnitude between 0 and 100 mV
and a positive supply no higher than 1200 mV. A wider bias than these
examples may fail the device domain checks. The program accepts only
ground shunts and the stated devices. Supply, temperature, offsets and
loads may vary between trajectories. Only ideal ramp inputs and the
dynamic nodes move within one trajectory.

```sh
cp cases/inv.net "$BUILD/new.net"
python3 -B propose.py "$BUILD/new.net"
python3 -B run.py prove "$BUILD/new.net" "$BUILD/new.jsonl"
python3 -B run.py saved "$BUILD/new.net" "$BUILD/new.jsonl"
```

Without a sibling .plan, a heuristic proposes levels for loaded static
gates. Save or edit the proposal as new.plan to override it. All proposals
must pass identical checks. The provided five plans were designed by hand.
For a node X, `guard X + -165 -25 1070 1200` uses physical voltage. A
minus sign uses supply minus voltage. In either coordinate the numbers
are lower outer, lower inner, upper inner, upper outer, in mV. Enclose
every launch between the inner levels. Use one guard per node.
`drop X 175 200` requests a stage after every input ramp and preceding
stage. It requires the current to bring the coordinate to 175 mV and a
separate bound preventing return to 200 mV. Drops may alternate nodes.
No step can assume that a voltage moves monotonically. Try a different
internal bound or intermediate stage on UNKNOWN. A plan is a proposal,
never an additional physical assumption.

`trial` instead of `prove` checks only the last band and writes no tape.
The last argument is the temperature subdivision width in °C (default 5).
Use `saved` only with trusted bounds. The run log reports the first failed
condition. For wall rows the final columns are shunt gain, terminal debit,
upper current and remaining charge. For drops they are charge cost, upper
current, start, duration and end. Units are micro-fC, micro-mA and fs.
A failed test prints the slack using the available guard at the observation
start. It gives no lower bound on the size of an actual violation.
