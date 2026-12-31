# Evidence and limits

The five [input files](FROZEN.sha256) and [failure criteria](DESIGN.md)
were fixed before the first run. The UTC record is local, with no external
timestamp authority. All five cases passed with their specified initial
conditions, thresholds and closed windows. Each row covers 17 continuous
temperature bands, 970–1030 mV supply, ±25 mV per finger and independent
load intervals. See [the exact premises](METHOD.md).

| File | Successful run, s | Device evaluations | Latest stage, ps | Smallest wall surplus, fC |
|---|---:|---:|---:|---:|
| [inv](evidence/inv.jsonl) | 3.468 | 33,943 | 48.801 | 0.310106 |
| [nand2](evidence/nand2.jsonl) | 40.739 | 1,577,173 | 117.410 | 0.270493 |
| [nor2](evidence/nor2.jsonl) | 65.240 | 1,441,345 | 241.185 | 0.078886 |
| [tg](evidence/tg.jsonl) | 6.985 | 131,371 | 101.303 | 0.215587 |
| [read6](evidence/read6.jsonl) | 153.962 | 3,228,084 | 134.926 | 0.711150 |

One core on a shared Apple silicon Mac. Wall time of an individual
successful verification includes restarting the interpreter for each
band. Excludes build, queue, proposal design and extra checks. Each tape
stores an elapsed time just before the final write and replay, slightly
less than the completion time. These are individual observations. There
is no guarantee of the same runtime on a different host. Surplus measures charge in a comparison. It gives no bound on tolerable
additional noise or voltage headroom.

The initial NAND2 success took 96.570 s. The later NOR2 subdivision
change prompted a NAND2 rerun. A fresh run completed in 40.739 s
after an interrupted start. Fourteen coarse bounds changed and
all comparison rows stayed identical. The table uses the final NAND2
tape. The different runtimes on this shared machine do not establish
a speedup. The inverter repeated in 2.264 s with identical bounds.

## What made the difference

* The 12 ps ramps are covered from launch. The inverter proof first
  confines Y strictly between −165 and 1200 mV. Across all temperatures
  it then obtains Y < 490 mV by 32.707 ps and Y < 200 mV by 48.801 ps.
  The earlier bounds apply to every instant in their stated interval.
* NAND2 has a second state X on the upper transistor's physical source.
  A simultaneous guard keeps X below 125 mV before using the three
  output stages. The 6-to-1 strength choice is deliberate.
* NOR2 initially failed when a coarse device bound exceeded the integer
  interface. Subdividing such boxes further exposed a failed charge
  comparison for X. A second proposal kept X within 125 mV of the high
  rail on the low side, but at 70–75 °C needed 265.309 ps, too late.
  The [final proof](cases/nor2.plan) first gets the output within 248 mV
  of the high rail on that side. It then tightens the internal source
  distance to 84 mV by 200.579 ps. Only then does it prove the last
  170 mV cap. The input and 260 ps deadline were unchanged.
* The two transmission-gate control voltages move in opposite directions.
  Data are already high. This tests turn-on and transfer, with n source
  at high supply and n body grounded.
* The read uses four dynamic nodes. Its first proposed lower layer for
  L needed only 1.92 fC in the shunt, less than the 3.194392 fC terminal
  debit in the cold band. Widening the comparison layers and changing
  the other guards gave a simultaneous proof. L stays below 244 mV,
  H above 770 mV and BH above 860 mV throughout. BL falls below 650 mV
  by 134.926 ps. The line difference thus exceeds 210 mV at every instant
  in 150–190 ps. No read restoration is modeled.

## Attempts to break the result

The [independent review](REVIEW.md) adds a separate interval implementation,
implicit time integration, raw-card ngspice runs and ten failing variants.
The rest of this section records the original checks.

The [second checker](audit.py) constructs requests from affine rail
expressions, verifies temperature coverage and recomputes the wall and
stage inequalities with fractions. [Stock Lean](evidence/lean-all.log)
checked both comparison theorems and 85 arithmetic groups, 782 inequalities
in all. Changing the first inverter shunt gain from 2240000 to 1 in the
generated Lean file made its first theorem fail. [Negative tests](negative.py)
reject 18 changes with errors or insufficient evidence. They include
reversing drain and source without new device bounds, omitting a band,
a larger load and observing earlier. Changing the starting range from
0–10 to 0–200 mV below the rail still fits the original inverter guards
and passes when the comparison is rerun. These tests exercise proof
binding and refusal behavior.

[Independent scalar checks](evidence/challenge.log) used the upstream
second transistor implementation at 16 corners and 16 additional samples
per recorded request, with additional tie points where the source and
drain ranges meet. Repeated or coincident points count. No sampled
quantity exceeded its bound. The separate [circuit integrator](testlaw.cpp)
advances total charge by explicit midpoint, solving for the voltages at
each midpoint and end by Newton iteration. It uses the scalar model's
charge derivatives. For every circuit the [driver](challenge.py) takes
32 combinations of rail and temperature endpoints, low or high loads
together and four offset patterns, with seeded launch corners. It
repeats at 0.5 and 0.25 ps steps. Across these 160 paired trials
there was no sampled violation. The largest change in a sampled window
margin was 0.02191 mV. This is a finite check with common inputs,
no error bound and no guarantee between samples. It contributes no
universal decision.

## Follow-up outside the five

[Additional inputs](EXTRA.md) were specified after the original experiment.
With the inverter deck alone and no plan file, the [proposal heuristic](propose.py)
produced a [checked proof](extra/auto.jsonl) in 2.310 seconds with a
48.433 ps deadline. The slightly different intermediate levels are
sufficient. Neither inverter deadline claims optimality.

[Equal-finger NAND](extra/equal.net) remains UNKNOWN. A hot-band trial
at 80–85 °C [failed](extra/equal.log) on the X guard from 270 to 305 mV.
The minimum shunt gain was 1.120000 fC and the terminal debit bound
0.600665 fC. The 0.015454 mA possible outward flow costs 6.181600 fC
over 400 ps. The comparison falls short by 5.662265 fC. This failure
already prevents certification by this plan. The queued full run was
cancelled before it began. There is no conclusion about whether the
equal-width circuit meets the requirement. With the environment from
[reproduction](REPRODUCE.md), the following should give UNKNOWN and
exit 2.

```sh
python3 -B run.py trial extra/equal.net unused 5
```
