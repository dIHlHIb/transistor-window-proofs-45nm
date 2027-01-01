# Reproduction

Run in this directory with Python 3.10+, Lean 4.19.0 and a C++17 compiler
supporting signed overflow traps. No Mathlib, Python packages, circuit
simulator or network access by the scripts. The grid and builds belong outside the
public directory. Use a new, empty, private directory. The scripts are
serial. Use a local queue wrapper if needed on a shared machine.

## Data

Supply the [PTM HP bulk 45 nm card](https://mec.umn.edu/ptm/) under its
own terms. The exact reference is identified in the
[upstream provenance](https://github.com/dIHlHIb/transistor-window-proofs-45nm/blob/main/ORIGIN.md)
and at the [CROW mirror](https://github.com/CMU-SAFARI/CROW/blob/master/SPICESim/PTM_transistors/HP/45nm_HP.pm).
The expected raw SHA-256 is
`c9ed2e513523c57a76912a35b2860cb85e4aaa3402b69757d84efa9cc2fb8410`.
The 98 ordered binary64 pairs read from it have digest
`a8110902940d67f577472d7b28ee0480e08174cff07d1385c8cbc512cb1617aa`.
An earlier version read 95 pairs, see [ERRATUM.md](ERRATUM.md).
[card.py](card.py) writes them to input.hpp in BUILD, and
[identity.py](identity.py) checks that header byte for byte. To reuse
a header already in BUILD leave CARD unset. There is no permission here
to redistribute the model. The raw card, extracted parameter header,
scratch grids and external reference implementation are excluded.

## Commands

Set BUILD to an absolute path. Set LEAN or CXX if needed.

```sh
export BUILD=/absolute/path/to/empty-private-directory
mkdir -p "$BUILD"
export CARD=/absolute/path/to/45nm_HP.pm
sh check.sh
```

The principal check compiles the Lean proofs, emits the two decks and
compares them to the checked-in versions. It checks the printed STA
prediction by rational arithmetic, the numerical kernel budgets,
the charge derivative bound and a fresh grid of device intervals. Then
it tests malformed steps, regenerates the upper, table and witness proofs,
and compares the bounds and profile to the archived files. This includes
the 8 ps per-wire prefix proof and separate trace of its slow example.
The ripple profile
is encoded in Lean by four decimal digits per 4 ps slab for each polarity
up to the constant tail. Paired checks are important. Neither an edited
text table nor an arbitrary binary grid is an input to be trusted.
Run the provided source unmodified. A failing command is inconclusive.
The suite is fixed-purpose and does not parse arbitrary circuit netlists.

The source uses roughly 0.9 GB for one range tree including all three
types, caches and slice indexes. A warm grid occupies about 100 MB of
scratch space. Use a 64-bit build. A new grid is private build data
with native integer encoding. Do not carry it between systems.

After check.sh run `sh wide.sh` to repeat the [wider operating
range](WIDE.md) check. Reuse the same BUILD. This generates a second
private grid of about 55 MB and twelve band profiles. Compare the
logic delays with [wide.log](wide.log) and the carry calculations
with [wide-upper.log](wide-upper.log). The wide job never supplies
input to the point calculations. The principal check repeats the
ripple example at 2, 4 and 8 ps step sizes.

With no card or parameter header, one command runs everything that
can be checked without them.

```sh
sh check_all.sh
```

It verifies the digests of all files, runs lean.sh, table.py, audit.py
and errors.py, and regenerates Profile.lean and the figure. It ends with
one line of counts and status 0 if all passed. Set LEAN if Lean 4.19.0
is not on the PATH. The audit checks the coverage and arithmetic of the published logs.
For example it recomputes the range of table indices needed in the
last interpolation and checks both polarities on all 33 prefix pins.
It cannot establish the transistor inequalities without rerunning them.

To reproduce the optional diagnostics, set DIAGNOSTICS=1 before running
check.sh. The table generator emits BUILD/lookup.csv. The full simulator
integrates 640 dynamic nodes together on ripple and 1073 on the
tree. These traces use implicit trapezoids on total charge, iterating
voltage corrections with the inverse shunt diagonal. A convergence
tolerance is not an enclosure. The integer proof programs use no trace
samples. To reproduce the second implementation test, place the
[upstream second/mos.hpp](https://github.com/dIHlHIb/sram-read-restore-cycle)
named in second.py into BUILD before the run. The normalized adapter
checks its exact digest. The resulting test covers every integer 1D
query and canonical segment and 1,320,000 sampled terminal evaluations,
including exchanges. Its regularizations can differ slightly from the
comparison law. No proof depends on it.

## Run record

The original runs used Apple silicon, Apple Clang 21.0.0
(clang-2100.4.1.1), Python 3.14.8 and stock Lean 4.19.0. The stages
ran separately in this workspace using the hashed parameter header.
The raw-card reader and the complete shell wrappers starting from an
empty directory were not tested end to end in those runs. The
[second AI system](REVIEW.md) later ran check.sh and wide.sh that way,
from the raw card, without the optional gridcheck and diagnostics. After
the card reader was mended ([ERRATUM.md](ERRATUM.md)), check.sh with the
optional gridcheck, wide.sh and the diagnostics were run again from the raw
card. In all of these runs the local scratch grids had the following SHA-256
digests. Equal grids mean that every interval bound used by the timing proofs
is the same bit for bit.

| Range | Digest |
|---|---|
| Hot | `6432de2caa181158369667166cf78aa4fc60a0b804c131aa45be3ac8d2aaac05` |
| Wide | `53263a3fb6a096e2cdc71ae21870f7903795c82cc4c33255098f0b87439ead6d` |

To check package integrity locally, run `shasum -a 256 -c SHA256SUMS`.
Compiler-dependent floating diagnostics may differ in the last digits.
The interval runs use strict arithmetic and recheck every accepted
inequality. A difference in regenerated files requires investigation.
