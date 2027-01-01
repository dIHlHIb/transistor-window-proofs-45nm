# From a MOS netlist to a crossing window

**12 of 12 fixed transitions proved.** The same program generated both
limits for both thresholds of every cell, with a maximum first-contact
upper ratio of 1.319 rounded up, below the 1.6 target. Fresh
reconstruction of every certificate passed. These are conditional
results under a specific 45 nm comparison model for continuing solutions.
A second check covered **all contacts through 500 ps** on all 12 cells.
Its largest upper ratio was 1.3292. The initial extension lost NAND3.
One automatic smaller-step retry closed it. See [both rounds](LONG.md).
The predeclared early ratio uses the fastest observation and is at most
1.283. Using the slowest observation for that lower-bound test too would
leave only INV. See the last table in [Results](RESULTS.md).

| Read | Contents |
|---|---|
| [First contacts](RESULTS.md) | Every level, fast and slow witnesses, ratios and times |
| [All contacts](LONG.md) | Separate test of stable output through 500 ps |
| [Tested arcs](ARCS.md) | Circuit sizes, controls and output directions |
| [Contract](BEFORE.md) and [erratum](ERRATUM.md) | Fixed netlists, scoring and one pre-timing truth-table correction |
| [Proof](METHOD.md) and [intervals](INTERVALS.md) | Mathematical argument, assumptions and NOR3 worked step |
| [Replay and format](REPRODUCE.md) | Build, use other decks, check certificates, reproduce experiments |
| [Adversarial search](SEARCH.md) | Two numerical methods and device counterchecks |
| [Sources](SOURCES.md) | External inputs, provenance and related work |

After building with the reference card, run from this directory with
BUILD pointing to the private build directory.

```sh
python3 -B window.py prove cases/NAND2.json "$BUILD/my-proof.json"
python3 -B window.py check cases/NAND2.json "$BUILD/my-proof.json"
python3 -B window.py prove-all cases/NAND2.json "$BUILD/all.json"
python3 -B window.py check-all cases/NAND2.json "$BUILD/all.json"
```

The [NAND2](cases/NAND2.json) result places the first 700 mV crossing
between 16 and 32 ps and the first 300 mV crossing between 32 and 70 ps.
The time origin is the start of the input ramp. Raw output is in fs.
Use prove for first crossings and prove-all to also bound every later
contact through the specified horizon. The latter automatically retries
an unresolved extension with a smaller step.
[window.py](window.py) returns PROVED only after [check.py](check.py)
reconstructs and validates the path. Incomplete search, malformed input
and failed verification give UNKNOWN with a reason. The verifier takes
no signed transistor bounds on faith from a certificate. Rechecking
needs the same device model. PROVED refers to whatever library is in
BUILD. The program does not authenticate it, so build it from this source
with the pinned card. The frozen suite additionally checks the
file identities before use.

The generator makes its own proof coordinates from the channel graph.
Each is the signed total charge of a node or a connected group. A
transistor between two members contributes no net channel transport
to their sum. Near contact with a moving charge limit the program
subtracts limits for neighboring groups, which tightens the voltage
box used for the remaining current. [One numerical example](worked.log)
shows the difference on a series stack. No device sizing, slew, launch
or proof plan is selected by a cell-name dispatch.

### Beyond the scored set

The separate [14-device example](extra.json) has seven dynamic nodes,
three inputs rising in 9, 14 and 18 ps, two outputs and six requested
levels. At 980–1020 mV, 15–65 °C and independent −18 to +22 mV offsets
the [proof](proofs/extra.json) gave the following first windows in ps.
Fresh generation plus checking took 6.833 s rounded up. This example
has no adversarial ratio score.

| Output | 300 mV | 500 mV | 700 mV |
|---|---:|---:|---:|
| Y = AB | 33–73 | 40–88 | 47–106 |
| Z = A or B or C | 21–42 | 28–57 | 35–77 |

Success is not assured on other decks. In a later review a different
14-device cell (pass-gate selector, three-high stack, inverter) gave
UNKNOWN with shunts of 6–25 fF and was proved with the 16 and 30 fF
shunts of the scored suite.

### Scope

The scored tests use one specified transition per cell, fixed shunts,
12 ps ramps, 970–1030 mV, 0–85 °C, independent ±25 mV shifts and
0–5 mV launch distances. The geometry and detailed device law match
the published five-window study. The launch values are premises: see the
[deck schema](REPRODUCE.md#deck-schema) before using a deck with a floating
or weakly driven node. The claim excludes default-card
simulation, fabrication, existence, previous-vector settling, moving
rails and unmodeled loading. [Lean](Moving.lean) checks the general
comparison over an abstract ordered line with scalar crossing and
integrated balance assumptions. Device equations, interval arithmetic,
netlist binding and application of the theorem remain external.
[License](LICENSE). No external model data or binaries included.
