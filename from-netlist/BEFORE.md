# Test contract fixed before generating or simulating any cell

12 decks in cases/, one specified sensitized transition each. Input order
is alphabetical, truth strings in ascending binary order, Z for high
impedance. Y is the sole requested output of these decks. The goal is
a tool that can handle other decks as well. Measure from start of ramp,
**first** crossing of each absolute 300 and 700 mV level. Time cap for the
waveform is 500 ps. No promise of monotonicity. A result must include a
strictly positive lower bound L and a finite upper bound U at both levels.
Compare U / slowest found and fastest found / L to 1.6 separately for
each threshold. Also report if the ratios using the slowest observations
alone would give a different conclusion about upper deadlines.

All use the published 1 µm × 45 nm comparison law, full terminal charges,
one finger per line, 970–1030 mV, 0–85 °C, independent fixed additive
gate offsets ±25 mV, independent initial distances 0–5 mV inside the
indicated rails. Fixed shunts 30 fF output, 16 fF internal. Linear 12 ps
rail ramp, other inputs fixed. Exercise series conduction with equal
devices, cascades, parallel networks, local complements, transmission
gates, an enabled inverting tri-state and NAND plus inverter for carry.
These are loaded examples, not characterization of all transitions.
Launch is assumed, solution required to continue through the horizon.

Kill the quantitative goal if fewer than nine pass all tests, any claimed
window misses either ratio, or a claimed proof takes 900 s or more on
one core. Time a fresh proof with all terminal checks, separately report
independent replay, compilation, general Lean and adversarial search.
Any numerical escape to investigate, accepted malformed or logically
mismatched benchmark netlist or accepted false proof invalidates a run.
Do not revise decks, thresholds, scoring or hand supply any proof step
for individual cells. General algorithm development allowed, report
failures. Save witnesses for slow and fast, search interiors and corners,
refine settings coordinate-wise and cross-check with another calculation.
