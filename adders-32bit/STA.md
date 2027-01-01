# A proved table miss at the carry output

**Constrain A[30:0] and B[30:0] to zero.** At bit 31 take the rising
event on both pins. Both 32-bit words change from 0 to 0x80000000.
Observe rising carry-out, time from launch to first half supply. Use
970 mV, 85 °C, all gate shifts zero and an 8000 ps full ramp on each
moving pin. The input 50% time is 4000 ps. [mis.log](mis.log) gives
all outward bounds. The exact table arithmetic is in [table.py](table.py).

| Method on this event | Absolute carry-out 50% time in ps |
|---|---:|
| Published single-input table, interpolated | 5334.937546… |
| Upper bound even with exact recharacterization in the certified entry intervals | 5588 |
| Simultaneous switching, all solutions of the loaded circuit | **5604 to 5976** |

The printed table misses by **at least 269.06 ps**. Measured from
the input midpoint, the circuit takes at least 1604 ps against
1334.94 ps predicted, an increase of more than 20%. Even the favorable
5588 ps extreme still misses by **at least 16 ps**. For example a 5600 ps
test at this endpoint gives opposite decisions. These are bounds on a
first crossing. The 30/70% settling theorem answers a separate question.

The underlying effect, a series stack slowed by simultaneous rising
inputs, is known and was published by 2006 at the latest, see the
[work cited here](PRIOR.md). Commercial timers offer corrections for it.
The table here deliberately has none.

## How the miss depends on ramp and load

*Numerical, not proved.* Same cone, corner and law, equal ramps on both
pins, both gates with the shunt shown, 2 fF per pin in the table. The table
is evaluated at the exact slew, without interpolation. Times in ps from
the input midpoint. A negative miss means the table is pessimistic.

| Shunt, fF | Midpoint, fF | Ramp, ps | Table | Both pins | Miss |
|---:|---:|---:|---:|---:|---:|
| 240 | 50 | 12 | 631.4 | 622.6 | −8.9 (−1.4%) |
| 240 | 50 | 100 | 648.2 | 641.2 | −7.0 (−1.1%) |
| 240 | 50 | 500 | 712.0 | 734.4 | 22.4 (3.1%) |
| 240 | 50 | 1000 | 801.7 | 853.7 | 52.0 (6.5%) |
| 240 | 50 | 2000 | 963.7 | 1068.1 | 104.4 (10.8%) |
| 240 | 50 | 4000 | 1159.3 | 1379.3 | 220.0 (19.0%) |
| 240 | 50 | 8000 | 1335.7 | 1802.1 | 466.4 (34.9%) |
| 240 | 1 | 8000 | 1278.5 | 1800.4 | 521.9 (40.8%) |
| 20 | 1 | 50 | 73.3 | 81.1 | 7.7 (10.5%) |
| 20 | 1 | 670 | 132.6 | 178.7 | 46.1 (34.8%) |
| 10 | 1 | 20 | 45.3 | 48.8 | 3.5 (7.7%) |
| 10 | 1 | 100 | 58.7 | 66.9 | 8.3 (14.1%) |
| 10 | 1 | 300 | 77.8 | 99.2 | 21.3 (27.4%) |
| 4 | 1 | 20 | 31.0 | 33.2 | 2.2 (7.2%) |
| 4 | 1 | 100 | 43.0 | 50.4 | 7.4 (17.2%) |
| 4 | 1 | 300 | 55.0 | 75.9 | 20.9 (37.9%) |

The 8000 ps case is therefore the most favorable one tried for these loads,
and by our judgment it lies far beyond the slews at which a library is
normally used.
The effect does survive at light loads: from 4 to 20 fF the table was
optimistic at every ramp tried, by 7% to 38%. A finer slew
axis does not remove it: with no interpolation the prediction for the
proved case is 5335.7 ps instead of 5334.9. Changing the assumed pin
capacitance from 1 to 3 fF moves it between 5330.0 and 5341.5 ps.

## What is being compared

[sta.cpp](sta.cpp) is a small conventional single-input delay/slew
table implementation. Characterize each inverting cell on a linear
input with any other pin at one. Use the same shunt and transistor law.
For the ordinary lumped-load approximation add 2 fF per driven pin.
These nominal capacitances are an explicit modeling choice. Each
fanout that occurs has its own column. Tabulate delay from 50% in to
50% out and the full linear-equivalent slew, 2.5 times the 30–70%
width, from first hits. Index the slew axis with the same convention.
The [364 entries](lookup.csv) are numerical trapezoid simulations.
Use linear interpolation. Propagate the latest arrival and largest
slew independently for each direction. Fold zero/one constants before
propagating. This deliberately allows the latest pin and the slowest
slew to come from different arcs. There is no wire resistance, derating,
dependence on simultaneous pins or signal integrity correction.

These are the numerical unrestricted tables at the same point, with all
primary input slews 8000 ps. Each number is absolute ps from launch,
including the 4000 ps input midpoint. See [sta.log](sta.log).

| Graph | Latest 50% time over 33 outputs | Pin | Rising carry | Falling carry |
|---|---:|---|---:|---:|
| Ripple | 88008.81 | sum 31 | 87205.28 | 87646.97 |
| Tree | 13177.23 | sum 31 | 9048.50 | 9368.04 |

The proved miss concerns the **case-constrained rising carry** of
the ripple graph. Unrestricted analysis includes other paths.
No conclusion here that the table's maximum over the unrestricted
graph underestimates the actual maximum. Also the long-carry witness
uses other offsets. No comparison to a commercial tool or a foundry
library is intended.

## Enclosing the predictions

With the low bits fixed, the first 31 carries are Boolean zero. At the
last bit T=NAND(C,P) is Boolean one. This leaves only Gbar=NAND(A,B)
followed by NAND(Gbar,T). The pin order here is part of the circuit.
The loads for the table are 244 fF and 240 fF respectively, as Gbar
also feeds parity logic. Pin numbers 0 and 1 mean upper and lower.

| Gbar single event | Initial AB | Exact arc delay bound | Exact slew bound | Printed delay | Printed slew |
|---|---|---:|---:|---:|---:|
| Upper rises | 01 | 472–784 | 1350–2900 | 629.144 | 2135.916 |
| Lower rises | 10 | 600–836 | 980–2160 | 727.084 | 1569.081 |

So the largest input slew to the second stage is between 980 and
2900 ps even when ignoring the additional lower bound obtained by
taking a maximum. This uses only table rows at 500, 1000, 1500, 2000,
2500 and 3000 ps. [mis.cpp](mis.cpp) encloses each corresponding
upper-pin falling-input delay with the lower pin held high. Their
upper endpoints are 342, 456, 546, 624, 690 and 752 ps. Every linear
interpolation stays below or at 752. The arrival upper bound follows
by addition, 4000+836+752 = 5588. A tighter numerical prediction uses
the actual decimals, interpolating between 2000 and 2500.

## Two controls for load and waveform errors

The following use **the actual adder and its receivers**. Both columns
are interval results in ps from launch. For the first control change
only A31 from the initial word pair (0,0x80000000) or only B31 from
(0x80000000,0). For both controls use the same old-rail rule,
supply, temperature, offsets, duration and final words.

| Active pins | Gbar falls through 50% | Carry rises through 50% |
|---|---:|---:|
| Upper only | 4444–4816 | 4988–5428 |
| Lower only | 4580–4860 | 5064–5400 |
| Both | 5092–5404 | **5604–5976** |

Thus even using end-to-end single-input crossing times with real input
shapes and receiver loading would miss by at least 176 ps. The difference
already at Gbar is at least 232 ps. For a second control, in the exact
same isolated 244 fF cell used for the table, simultaneous switching
falls in 5120–5376 ps, **at least 284 ps** later than either single
switch. These comparisons exclude interpolation, slew reconstruction
and load approximation as necessary causes for the effect. See the
[prior work](PRIOR.md) on simultaneous switching in NAND.

The checker establishes an inductive invariant for the low bits.
With a low top input at most 130 mV and the specified launch with
low midpoint, the ordinary NAND driving Gbar stays at or above
947 mV. On bits 0–30, the 960 fF NAND driving T stays at or above
964 mV. Both bounds allow the lower input to vary throughout its
guard. With both inputs at least 930 mV each 960 fF carry gate
stays at or below 36 mV from low launch. This closes the induction.
At bit 31 the 240 fF T stays at or above 955 mV even as P changes.
The final gate uses the weaker bound [950,1070] mV for that input.
For the moving pair use both signs of all faces. A contiguous prefix
strictly on the old side rules out earlier contact. A certified closed
slab on the new side guarantees contact by continuity. No waveform
sample or transient interpolator is a premise.
