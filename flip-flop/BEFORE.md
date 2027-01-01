# Before measurements, 31 December 2026 UTC

Freeze cell.json. Use the reviewed comparison law with 250 nm drawn width,
D/S areas 0.025/0.0275 square microns, free sidewalls 0.30/0.20 microns
and inverse width series term. One shift per physical finger, including
parallel fingers. Independent fixed rail, temperature, shunts and shifts.
Ideal C with midpoint at zero and next falling midpoint at 100 ps, linear
12 ps transitions, N=V-C. Start at -100 ps with every wire independently
in [0,V]. D is continuous in [0,V], at the selected rail on [-S,H],
otherwise arbitrary. Both bits. Require Q strictly below 200 or above
800 mV respectively throughout [L,100] ps, L the clock-to-Q bound.
Universal over all continuing solutions with integrated charge balances.

Seek a certified triplet, then failures within 40 ps on EACH coordinate,
changing only that one from the proved triplet. Also look for the closest
failing pair at fixed L, measuring distance by max of the two changes,
and give signed coordinates. H may be negative (D can leave before zero).
No claim of global optimality from simulation. Failures must survive
step refinement and a second solver. Scan beyond local brackets. Eight
corners use rail and temperature endpoints and all shunts at their common
low or high setting, zero shifts and prior opposite bit at rails. Search
also varies six starts, individual shunts, shifts, both bits and data
transitions. Use the same pass test throughout. No fitted delay or
percentage degradation rule.

Kill the timing claim on any uncovered interval, missing finger, legal
counterexample, invalid device bound or failed comparison. Report UNKNOWN
and identify a failed inequality if the approach breaks. Keep search
separate from proof, and report a miss of the 40 ps goal even if the
proof succeeds. Use exact post-oracle arithmetic and Lean for new steps.
