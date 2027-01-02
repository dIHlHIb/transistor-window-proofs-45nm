# Aims frozen before any model run, 2026-12-31 UTC

Target the [flip-flop model] comparison equations for the 45 nm HP
law with all charges and leakage, no threshold edits or gate shifts.
Three identical inverters, first try one n and two p fingers of 250 nm
and 1.5 fF explicit per output. Try a subthreshold rail, first 0.17 V,
0 degrees C, to stay below high-field switches and above the lower
gate-body exponent cutoff in absolute value. This is a design search.
Adjust rail, temperature, sizing, section and loads as needed for a
nontrivial oscillation separated from switches. Report the choice and
any failed attempts. No smoothing a discontinuous current to get a proof.

Require a strictly contracting enclosed return (may factor through a
permutation), a strict self-map on an explicit nonzero section box,
transversality, existence and uniqueness of flows, least positive period
and convergence modulo phase. Demand (upper-lower)/lower < 1/1000 at a
point and also for a single interval covering the whole closed rectangle
of half widths 8 microvolt and 0.004 degree C about that point. Bound
both partial derivatives there. A failed margin, uncovered branch, or
excess width kills the corresponding claim. Report any smaller success
separately. Try to prove derivative signs, enlarge the set of starts,
and give a kernel-checked final implication if feasible.

At the selected center compare our constant-step charge trapezoid and
Gear 2 (backward Euler start), 20, 40, 80, 160, 320, 640 steps per
approximate cycle. Use interpolated rising crossings averaged over at
least ten cycles after ten or more warmup cycles. Report every outcome,
including failure. No required direction or size of miss. Cross-check
with a separate solver and challenge the enclosures. No inference about
all settings of any simulator or about silicon.

Search before runs includes Kapela, Wilczak & Zgliczyński on rigorous
sections, Galias & Tucker on limit cycles, van den Berg & Queirolo on
branches, Krogh, Rutenbar & Frehse on oscillator invariants, Yan,
Greenstreet & Yang and Ul Asad & Jones on ring startup. Full credit
and distinctions to accompany the result.
