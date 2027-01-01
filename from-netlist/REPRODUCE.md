# Replay

Run from this directory on a Unix-like machine with a C++17 compiler,
Python 3.11 or later and stock Lean 4.19.0. The experiments used Apple
clang 21.0.0 on arm64 and Python 3.14.8. Only the Python standard library
is used. No network access, Mathlib or external circuit simulator is
needed. Use trusted source and a fresh, private, writable BUILD outside
the distribution. On a shared machine use the owner's scheduler for
long commands. All loops are serial.

### No external model needed

```sh
shasum -a 256 -c SHA256SUMS
shasum -a 256 -c FROZEN.sha256
python3 -B net.py
python3 -B errors.py
export BUILD="$PWD/../private-build"
mkdir "$BUILD"
LEAN=lean sh lean.sh
python3 -B results.py
```

The last command audits saved measurements and prints the main tables.
A trusted manifest authenticates the files only given a trusted copy of
the manifest itself. To verify a physical window use the following steps.

### Obtain the private input and check a window

Supply the [reference card](SOURCES.md) separately. The recorded local
run already had the exact reader output in BUILD.

```sh
export CARD=/absolute/path/to/45nm_HP.pm
python3 -B card.py
sh build.sh proof
python3 -B window.py check cases/NAND3.json proofs/NAND3.json
python3 -B window.py prove cases/NAND3.json "$BUILD/new.json"
python3 -B window.py check cases/NAND3.json "$BUILD/new.json"
python3 -B negative.py
python3 -B test_all.py
python3 -B worked.py
```

The certificate destination for prove must be new. A PROVED result has
one [node, level in mV, earliest floor in fs, latest ceiling in fs] row
per threshold. Exit 2 means UNKNOWN, including invalid input, failed
proof, insufficient budget or an invalid certificate. Any uncaught
error or interrupted computation is a failure to certify. The tool
does not authenticate a user-supplied specification. Compare against
a trusted deck or expected digest if the design identity matters.
A different build can change interval tightness near equality and may
require fresh generation.

### First arrival and stable output in one command

```sh
python3 -B window.py prove-all cases/INV.json "$BUILD/long.json"
python3 -B window.py check-all cases/INV.json "$BUILD/long.json"
```

The prove-all wrapper runs the first search in a private scratch
directory, then extends and rechecks the whole proof. It retries
an unsuccessful extension once with half the maximum step. Total
wall budget is 870 s. check-all independently computes all_fs and
through_fs from a full file. The recorded tables time the stages
separately. This wrapper was added after the staged experiment.
[test_all.py](test_all.py) reproduces the INV full file, rejects a
short path and a corrupted last step, then forces an initial search
failure to test the retry with real interval checks.

### Entire fixed suite

```sh
python3 -B suite.py check proofs
python3 -B suite.py prove "$BUILD/fresh"
python3 -B hold.py check proofs full
python3 -B hold.py extend "$BUILD/fresh" "$BUILD/extended"
```

The all-contact command for a single deck is
`python3 -B hold.py extend deck.json first.json full.json`.
Replace extend by check to check full.json independently. The short
path is only an input to extension. The full path includes everything
needed for its own verification. It has the same first-crossing
certificate format. Use hold.py to derive the later stability times.

### Adversarial points and cross-check

```sh
sh build.sh search
python3 -B search.py search "$BUILD/points"
cp "$SRAM/second/mos.hpp" "$BUILD/mos.hpp"
sh build.sh second
python3 -B search.py audit "$BUILD/points"
python3 -B stress.py proofs
```

SRAM denotes the pinned [external source tree](SOURCES.md).
The scalar challenge also covers extra.json if its proof exists.
For the exact recorded workflow use a clean source copy without the
output directories or run logs. Build all three targets. Run
`python3 -B search.py search witnesses > search.log` then
`python3 -B batch.py`. The batch writes proofs, audit, recheck, stress
and extension results one case at a time. Keep the command logs.
The evidence files in this release are already populated.

## Deck schema

ASCII JSON, exact keys and integer quantities. Look at
[cases/MUX2.json](cases/MUX2.json) or [extra.json](extra.json).

* rail is an ordered pair of mV endpoints in 900–1100, temp a pair in
  0–85 °C and shift a pair in −60 to +60 mV. limit is 1–2000 ps.
* inputs has 1–3 keys. Each value is [initial bit, final bit, ramp
  duration in ps]. Constant inputs have duration zero. All ramps
  start at zero. Names begin with a letter, contain letters, digits
  and underscores, length at most 24, case sensitive. V and 0 are rails.
* nodes has 1–14 keys. Each entry is [launch bit, minimum and maximum
  distance inside that rail in mV, shunt fF]. Distance is in 0–100,
  capacitance in 1–500. The first node is the first signed pair in
  the certificate. Internal gate control is limited to ten wires.
* mos has 1–14 entries of the form ["n" or "p", D, G, S]. At least one
  channel endpoint must be dynamic. The device body is implicit.
* outputs maps observed nodes to a truth string and one to eight
  increasing absolute thresholds. The string lists 0, 1 or Z in binary
  input order, alphabetical first input most significant. Levels lie
  strictly between 100 and minimum rail minus 100 mV. Each observed
  output must switch to the opposite bit. A specified floating launch
  is permitted. **The launch is taken from the deck and is not checked
  against a settled circuit.** A node that floats, or is pulled high only
  through n devices or low only through p devices, does not rest near a
  rail. A window for such a deck says nothing about a start outside the
  written 0–100 mV distance. In the 12 scored decks every node is held
  at its rail by a device of the right polarity. In extra.json node X
  floats at launch. In later simulations its 300 mV crossing on Y came at
  76.7 ps with X released from 1.0 V, past the 73 ps deadline. With X
  released from 0 to 0.7 V, which covers the levels left by an earlier
  A pulse in those simulations, every crossing found stayed inside.
  This is a numerical observation and extends no proof.

[net.py](net.py) enumerates internal switch controls for every input
combination. It checks for a unique consistent solution, driven controls,
contention, the truth table, the launch, the requested transition and
structural errors. Ideal sources terminate switch paths. This deliberately
conservative digital screen can refuse circuits outside the intended
combinational class. It cannot tell whether a well-formed different
circuit with the same logic was intended. The byte digest binds each proof
to its full deck, including order, and the frozen manifest pins the suite.

## Certificates

net is the SHA-256 of the supplied bytes. bands holds pairs of a supply
interval and a nonempty path. Each row is [end fs, voltage walls g,
charge limits n]. See [METHOD.md](METHOD.md) for the order, sign, units
and inference. fs is the claimed list of first windows. Any input
device bounds, guessed launch charges or extra keys invalidate the schema.
The checker uses an exact contiguous partition including both rail limits.
It accepts alternative valid paths. For example, in the INV test removing
the 500 fs endpoint makes the first row cover the full 0 to 1000 fs
interval. The combined row passes all the same inequalities. Removing the
first 20 rows fails. [Negative cases](negative.log) also challenge netlist
rehashing, current limits, walls, times, coverage, output identities and
the horizon.

For a **single scheduled job** on a shared host, choose a fresh BUILD
and create the empty file `$BUILD/run-batch.flag` before running the
search into `witnesses`. This specific invocation then calls batch.main()
directly after completing search, writing batch progress to
`$BUILD/progress.log`. Omit the separate batch.py command in this mode.

The additional [extension experiment](EXTEND.md) first used steps of
up to 2 ps. This left one late stability check unresolved. In a clean
rerun, after batch.py, run `python3 -B retry.py` once. It automatically
retries all unresolved rows using at most 1 ps, and checks the resulting
full certificates anew. For a single unresolved deck use hold.py refine
with the same arguments as extend. The initial costs and failures stay
in hold-extend.log. For a missing full file the initial hold-check.log
records UNKNOWN. The later verification of a refined path is in retry.log.
Use `python3 -B long_results.py --initial` and `python3 -B long_results.py`
to print both tables. A direct `python3 -B hold.py check proofs full`
checks all available final files from scratch.

### Timing boundaries

These are serial wall times on a shared host. The common scheduler's
queue delay is excluded, and any interruption inside a timed case is
included. The first scheduled job waited 1,754 s for a slot. It ran
search, generation, RK4, replay, port tests and the first extension
sequentially. Each generation includes interval calculation and
reconstruction with an identical-request cache, starting with no
device results. The C++ temperature constants may persist across cases.
The separate replay has no cache of the generated bounds. Rebuilding
from the pinned header in a clean directory took 3.34 s for proof,
0.59 s for the point integrator and 2.26 s for the second model
and probe library. The two Lean files took 0.81 s combined. See
[build.log](build.log) in this order and [lean.log](lean.log). Xcode
reported sandbox file-watcher and cache warnings. The build exited
successfully. Lean, negative tests and the worked step reproduced
their saved text with the rebuilt files.
