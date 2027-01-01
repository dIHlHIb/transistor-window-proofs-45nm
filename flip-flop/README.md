# One rising-edge capture in a 45 nm transmission-gate D flip-flop model

**For this 22-finger master–slave model, 62 ps setup, 6 ps hold and 90 ps to valid Q suffice for one capture.** Time zero is the rising midpoint of the ideal clock. The result assumes the charge law, complementary clocks and parameter ranges below. It gives no timing guarantee for silicon or a second cycle. D must equal the chosen rail throughout [−62,6] ps.
For every continuing solution of the specified charge model this gives
Q < 197 mV for zero or Q > 862 mV for one throughout [90,100] ps.
The test thresholds are absolute, 200 and 800 mV. The ten guaranteed picoseconds
include the first half of the falling edge.

These are rail arrival and departure times measured from the rising
clock midpoint. The output deadline bounds logic validity. It gives
neither a particular crossing time nor a requirement to switch if Q
already has the right value. There is no validity promise before 90 ps
or after 100 ps. This is a sufficient condition for one capture, with
no claim of minimal setup or hold. It cannot be entered directly as a
[characterized cell-library arc](SOURCES.md#related-work).

**Two such cells cannot be chained on this statement alone.** For example, a second stage with a rising clock midpoint at 200 ps would require an exact data rail on [138,206] ps under this rule. The first stage guarantees only a logic level on [90,100] ps. No minimum
clock-to-output delay is proved either, so a hold check against a
following stage has no number to use. At 6 ps hold and a 90 ps deadline, the sufficient 62 ps setup is about 2.74 times the 22.602 ps miss confirmed by both solvers.

For a single full-swing linear arrival and departure, each lasting
2 ps from rail to rail, a designer could require the two 50% data
crossings at or before −63 ps and at or after +7 ps respectively,
with an uninterrupted rail plateau between the ramps. This example
translates the input promise only. A general slew measurement cannot
establish exact settling to a rail.

| Time (ps) | Event |
|---:|---|
| −100 | Six independent starting voltages anywhere between the rails |
| −62 | D must have reached the selected rail |
| −6 | Clock starts rising |
| 0 | Clock crosses half supply |
| 6 | Clock finishes rising and D may leave the rail |
| 90 | Start of guaranteed output window |
| 94 | Clock starts falling |
| 100 | Falling midpoint and end of guarantee |

A low clock enables the master input and slave feedback gates. A high clock enables the master feedback and interstage gates. All transistors remain in the charge and current equations.
The netlist contains four transmission gates and four inverters, 22
physical fingers of 250 nm by 45 nm. The clock and its complement are
ideal and exactly complementary. Each clock transition is a linear 12 ps rail-to-rail ramp.
Outside its stable window D may follow any continuous path
between the rails. Parameters are constant in time.

| Independent choices | Closed range |
|---|---:|
| Supply | 970–1030 mV |
| Temperature | 0–85 °C |
| Additive gate-voltage shift, each of 22 fingers | −25 to +25 mV |
| Explicit shunt, each of X, M, K, Y and B | 1.5–1.7 fF |
| Explicit shunt on Q | 2.5–3.5 fF |

These are **additional** loads. The law includes the device charges
of every connected terminal. The assumptions include integrated charge
balance and continuing solutions with continuous voltages. The PTM HP BSIM4-derived
comparison law is specified in [the interval notes](INTERVALS.md). There is
no proof of solution existence, guaranteed restart, clock skew tolerance
or equivalence to a production simulator or process.

The proof combines interval bounds and integer replay with a
formalized comparison argument. Lean checks part of the argument.
[Fresh replay](REPRODUCE.md#fresh-interval-verification) checks the
device inequalities externally. The faster saved-data check assumes
them. All failures below come from numerical experiments.

## Timing comparison

In each of the first three rows the search found a miss within 40 ps of the sufficient timing triple, varying only the named coordinate. Distance is measured from that search result. The last row reduces setup and hold together by the same amount. Only the proved column gives a joint guarantee.

| Time in ps | Eight corners, fail / pass | Search failure | Proved | Distance |
|:---|---:|---:|---:|---:|
| Setup S at H=6, L=90 | 19.46 / 19.47 | 22.602 | 62 | 39.398 |
| Hold H at S=62, L=90 | −8.25 / −8.24 | −7.300 | 6 | 13.300 |
| Clock to output L at S=62, H=6 | 49.78 / 49.79 | 53.704 | 90 | 36.296 |
| Reduction d in both S=62−d, H=6−d at L=90 | 14.25 / 14.24 | 13.299 | 0 | 13.299 |

The eight settings combine the two supplies, two temperatures and
**common** low or high shunts, with zero offsets. X, K and Q start at
the opposite rail from the data bit. M, Y and B start at the selected
rail. D starts opposite, ramps to the chosen rail and returns, with
0.125 ps per ramp. These settings sample a small subset of the box.
In the corner column the left value fails at one sampled condition
and the right passes all 16 traces (eight settings and two bits), with both
solvers. The closest pair confirmed to fail by both solvers at all four refinement steps was **(48.701, −7.299) ps**, a maximum coordinate change of 13.299 ps from (62, 6) ps. Negative H permits D to leave the rail before the rising clock midpoint. In these test pulses it leaves at H. The 1 fs data ramps used in
the last hold and pair refinement approach a step on the ideal driver.
With 0.0625 ps ramps, the search also found failures at H=−7.335 and
at (48.664, −7.336) ps. These are numerical witnesses, with no global
nearest-failure guarantee.

**The four search failures are misses of the level at the deadline, close
to the edge of capture.** They are not proofs of a lost bit. In the setup
and delay rows Q is about 1 mV and 0.01 mV above 200 mV at L and is
below 73 mV by 100 ps. With a 0.015625 ps maximum step, both solvers report a wrong high level for data zero at 90 ps and again at 100 ps. At both samples Q exceeds 940 mV for S=21.5 ps and exceeds 1029 mV for H=−7.32 ps, changing one timing coordinate at a time. In the hold and
pair rows the two solvers still differ by tens of mV at L, so only the
sign of those misses should be read.
See [the recorded values](results/late.log).

For each of the four search failures in the table, both solvers
give a negative margin at maximum steps 0.0625, 0.03125, 0.015625
and 0.0078125 ps. The rounded corner brackets use 0.0625 ps.
Search setup and delay pulses have arrival and departure ramps of
0.0625 and 1 ps respectively. The 53.704 ps miss is only about
0.008 mV. At 53.604 ps the miss grows to about 1.95 mV and the gap is still 36.396 ps.
For setup at 22.502 ps both miss by over 50 mV, within 39.498 ps.
The difference between a local failing and passing input can be
smaller than the uncertainty from numerical integration. In particular,
one coarse setup trace passed where all finer checks failed.
See [the sampling and search details](SIMULATION.md).

## A decision at 21 ps

A 21 ps setup with 6 ps hold and a 90 ps deadline passes all eight
zero-shift corners for both bits on the specified test pulses. At 970 mV
and 85 °C with all high loads, the largest sampled zero-bit Q changed
from about 26 mV to 967 mV when **only** the 22 offsets were changed.
In expanded netlist order the adverse offsets in mV are

    −25 +25 +25 +25 +25 +25 +25 +25 −25 −25 −25
    +25 −25 +25 +25 −25 −25 −25 +25 −25 +25 +25

The pulse uses 0.125 ps ramps and the same starts as the corner tests.
[The control records](results/detail.json)
also show failure for the low loads. With 2 ps data ramps, the high-load
corner moves from about 16 mV to 820 mV under the same offsets.
The search tests a subset of legal settings, including independent
shunts and shifts. All simulation
claims here concern sampled trajectories. Local passing and failing
points do not certify the physical boundary.

## Verification record

The full [band table](results/summary.csv) covers both polarities with
18 closed rectangles and 3,313 time intervals. The latest start of a certified valid-Q window in the table is 90 ps. All 18 windows extend through 100 ps. We used 90 ps as the deadline and varied it in the delay sweep, keeping the logic thresholds fixed.
The least integer headroom is for zero at 980–995 mV and 65–85 °C. Over [90,100]
the output is strictly below 197 mV for zero and strictly above
862 mV for one.

[Fresh replay](results/fresh.log) checked 2,896,514 terminal requests.
The certificates record 54,212,707 accepted leaves. A separate point
model challenged these ceilings with 11,450,930 samples. The smallest
sampled spare bounds were over 23.82 micro-mA and 483.55 micro-fC.
[Core](results/core.log) and [per-case](results/lean.log) Lean runs
check the abstract results and 94,141 integer tests. Lean tests
output against 200 and 800 mV. Integer replay yields the sharper
197 and 862 mV limits. The arithmetic files are regenerated from the
saved records to keep the package small.

## How to inspect the result

1. [Frozen criteria](BEFORE.md), [netlist](cell.json) and [digests](FROZEN.sha256).
   The selection of the timing triple is a result of the experiment.
2. [Mathematical argument](METHOD.md), [device scope and arithmetic](INTERVALS.md)
   and [prior work and inputs](SOURCES.md).
3. [Replay guide](REPRODUCE.md), [cases](jobs.txt), [compressed proofs](evidence/)
   and [independent replay](replay.py).
4. [Formal comparison](Capture.lean), [one interval](Slab.lean),
   [load and shift arguments](Endpoints.lean) and [integer decisions](Exact.lean).
5. [Simulation procedure](SIMULATION.md) and [records](results/).

The saved replay does not require the model card. It trusts the terminal
ceilings. Use fresh replay to rebuild the enclosures from the separately
supplied pinned parameters. Lean checks the abstract comparison and the
exported numerical decisions. Physical assumptions, their instantiation,
the netlist and time binding and the outward arithmetic remain external.

AI systems from two makers wrote and reviewed it.
