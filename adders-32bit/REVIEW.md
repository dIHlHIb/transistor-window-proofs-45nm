# Recomputation by a second AI system

**No bound in this package was broken.** A separate program by another
AI system found every upper bound safe and every lower bound cautious.
This is a numerical recomputation, not a second proof.

| Quantity, ps | Package | Recomputed |
|---|---:|---:|
| Ripple, all 33 outputs by | 135328 | 121680 |
| Prefix, all 33 outputs by | 18144 | 17848 |
| Ripple witness still wrong at | 90920 | 96308 |
| Prefix witness still wrong at | 13112 | 13664 |
| Carry-out, both top bits rise | 5604 to 5976 | 5708 to 5896 |
| Carry-out, only A31 rises | 4988 to 5428 | 5088 to 5348 |
| Carry-out, only B31 rises | 5064 to 5400 | 5168 to 5320 |
| Table, no slew interpolation | 5334.94 (interpolated) | 5335.72 |

For the wide range only the two end supply bands were recomputed. Ripple needed
at most 126400 ps (package 157504) and prefix 18592 ps (package 33576).
The time steps were 16 ps (ripple and wide uppers), 8 ps (prefix) and 4 ps
(ripple witness and the carry cone).

## How

* [graph.cpp](review/graph.cpp) and [core.hpp](review/core.hpp) use no code
  of the checked programs. Every wire gets one envelope per final bit, for
  the ripple graph too, where the package uses a shared profile.
  Device extremes are taken over a fine lattice of points with a margin from
  300,000 random probes per table. They are **not** interval enclosures, and
  temperature is sampled (80, 82.5 and 85 °C in the hot box).
* The device law is the separate implementation named in [MODEL.md](MODEL.md).
  At 800,000 random points it agrees with the package's kernel to rounding,
  except the small gate current, which differs by up to 0.003% of its maximum.
  A stock public circuit simulator, with the raw card and lumped loads for the
  two-gate carry cone, gives 5801.3, 5215.6 and 5243.7 ps for the three carry cases.
* [sim.cpp](review/sim.cpp) integrates whole adders with every receiver
  attached. It ran **3400 operand pairs on prefix and 2030 on ripple**, with random and
  worst-direction device shifts, both supply and temperature ends, mixed ramps
  and random starting voltages. The latest output entered its final 60/915 mV band at
  15424 ps on prefix and 105760 ps on ripple. In 4428 of the pairs some output
  glitched. No waveform crossed its envelope. The smallest margin was
  14.4 mV. Steps of 16 ps, no certified accuracy.
* `check.sh` and `wide.sh` were run from empty build directories with
  the raw card. Both passed and reproduced the archived logs they compare. The optional
  gridcheck and diagnostics were not repeated.

Logs: [bounds](review/bounds.log), [simulations](review/sims.log),
[guards](review/guard.log), [ramp and load sweep](review/mis_sweep.log).
The programs need the second device implementation and a normalized card.
Neither is included.

## What was changed in the text

The table comparison now says in front that the effect is long known, that
8000 ps is a very slow ramp, and that the sign reverses for fast ones. The
hot box and the loads now stand beside the ratios. The factor of five between
the two adders is no longer called a speedup of the prefix graph.
Prior work was added. No program, proof or bound was changed in that round.
A later mend of the card reader is described in [ERRATUM.md](ERRATUM.md).
