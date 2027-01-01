# Frozen before experiments, 31 Dec 2026

First choice is complementary NAND2 (top pin carries late data), inverters,
32-bit ripple on AB + (A OR B)C and parity, then a parallel prefix version.
Use the 1 µm × 45 nm comparison law from the supplied cells with actual
receiver terminals. Try full charges first. Report any simplification or
small box prominently. Geometry, multiplicities, loads, envelopes, discretization,
examples and circuit implementation are design variables. This is a
construction, not evaluation of a pre-existing design. Start with 970–1030
mV common supply, 0–85 C, independent constant physical gate shifts ±25 mV,
full rail linear primary ramps starting at zero, durations independently
12–120 ps. Aim also for a wider slew test against tables. No promise of
that original box. Require positive widths in all four dimensions.
Launch from old rails (internal stack nodes may have separate initial
conditions). Explicit shunts. Time from start. Require low ≤0.3 VDD,
high ≥0.7 VDD continuously from a common T, no horizon cutoff. Count
absolute guarantees on all continuing solutions separately from existence.
No inference from point trajectories to a continuum.

Pass the main upper test only for all 2^128 ordered operand changes and
all 33 pins in one stated model and box, including arbitrary intermediate
input motion consistent with proved envelopes. Require graph, logic,
envelope and deadline composition in Lean and replay of the transistor
inequalities. Kill tightness unless a specified feasible launch and point
in that same box have an enclosed violation of final logic at or after
2T/3. Unenclosed simulations don't count. Record each circuit separately.

Compare same-cell single-input switching (other pin sensitizing)
static timing, latest arrival plus arc delay, 50% to 50%, with slew
propagation for a graph comparison. For a proved miss require strict
separation of an enclosed multiple-input event from BOTH single-pin
entries at the same load, parameters, primary slew, time origin and
threshold, no interpolation excuse. Prioritize a reachable case. Say
whether local, endpoint or whole maximum. Do not promote a pin miss to
a global miss. Test with independent calculations and try to falsify
the certificates. Any escape invalidates the affected proof. Keep
failures. No silicon or priority claims.
