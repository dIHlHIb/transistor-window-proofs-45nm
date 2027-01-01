# Wider operating range

**For fixed supply anywhere from 970 to 1030 mV and fixed temperature
from 0 to 85 °C, all 33 outputs meet the 30/70% levels permanently by
157.504 ns on ripple and 33.576 ns on prefix.** Use exactly the same
two circuits, loads, launches, input ramps and independent fixed ±25 mV
device shifts as in [the model](MODEL.md). Every old and new pair is
covered. This second proof recovers the starting temperature and supply
ranges from [the plan](BEFORE.md). The factor-1.5 tests and tighter
output voltage claims apply to the smaller hot box.

## New numerical premises

Use twelve closed 5 mV supply bands. Let h denote the upper endpoint
in mV. The voltage guards are [−100,h+100] for outputs and [−205,h+205]
for midpoints. [The wide build](wide.sh) selects a separate grid with
6 mV cuts on rail transistors and 16 mV gate cuts on upper n devices.
Each terminal rectangle takes the maximum over a cover by ten or six
temperature slabs respectively. [The grid build](wide-atlas.log)
recorded 6,610,888 evaluations with no invalid bin. The derivative test
uses a different cover of the same temperature range. The [12 fF
bound](wide-reg.log) still holds.

[wide.cpp](wide.cpp) checks the static guards for each used cell and
fanout class, for the same real-valued gate and shift ranges as the
time-dependent proof. It then propagates constant bands for all final
pin assignments. A low can range up to 85 mV and a high down to h−100.
From arbitrary prior motion the small cells return to these bands
within 1112 ps, the large ones within 3976 ps. See [all twelve
checks](wide.log). The constant tail uses the same enclosure induction
as the [main calculation](METHOD.md). Encode readings for Lean as
max(0,y−25) and max(0,h−40−y) respectively over each closed ps slab
with upward rounding. This makes the predicate ≤60 describe precisely
these bands. The 23 small-gate delays give 8000+23·1112 = 33576 ps
for the tree. Voltages there remain ≤85 or ≥875 mV.

[upper.cpp](upper.cpp) then checks a separate tighter band and moving
carry profile for ripple at every supply band. Use errors max(0,y) and
max(0,h−8−y), with the same rounding. The stable threshold 60 now gives
≤60 or ≥907 mV. Each profile is generated in its own supply band. The
8 ps rows cover the entire interval of each step. Each low or high
profile is at most 60 by 5104 ps and forever afterwards. The program
checks a small gate delay of 1600 ps and a link shift of 2200 ps in
each band. See [the transfers](wide-upper.log). The per-band stop
lines use the exact recovery found there. [Wide.lean](Wide.lean)
uses a common recovery of 5104, so its deadline is

    8000 + 5·1600 + 62·2200 + 5104 = 157504 ps.

All reasoning is within a single supply band at a time. One can pick
either band at a shared endpoint. No claim is made for a varying
supply or temperature. The operating point for the table miss is
inside this wider range, but the separation is proved at that one point.
