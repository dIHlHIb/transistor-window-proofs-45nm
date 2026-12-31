# Before running | 31 December 2026

**Goal and stopping rule.** Prove the strict window claims in the five decks
in order, for every continuing solution. Count a win only if the entire closed
box passes from launch, with no assumed state at the end of the ramp, within
200 seconds per case on one core including all temperature bands. Count
build and Lean separately. A miss or timeout is UNKNOWN. A legal countertrace,
a coverage hole or a device interval contradicted by reliable independent
evaluation kills the affected result. If even the inverter needs sampling,
a fitted law, tighter inputs or a later deadline, the transfer has failed.
Freeze the physical inputs first. Search may change the *proof* only.

**What is missing.** The earlier fixed-source adapter cannot handle the upper
device in NAND, an access path, a moving pin or a family of temperature
dependent charge laws. The [read-cycle law](https://github.com/dIHlHIb/sram-read-restore-cycle/blob/main/PROOF.md)
already supplies the local four-terminal enclosures. Missing here is a way
to ask for and compose the right ones from a deck. Use exactly that
predictive law including its deviations from a simulator. Require the same
95 binary64 parameter pairs from the external PTM HP 45 nm card. No card
or generated parameters in the release.

* For a moving source, bound physical drain, gate and source relative
  to bulk, reflecting p devices. Split both closed exchange halves, keep
  junctions at physical pins, include both limiting currents. Subdivide on
  domain failure. Bound charge and signed inflow at every connected terminal.
* Cover the whole gate ramp including independent shifts. A dynamic gate
  uses its node guard. Its own KCL includes gate leakage and gate charge.
  Never divide a drain current by a guessed effective capacitance.
* Use closed overlapping-at-endpoints temperature bands with recomputed
  junction, mobility and threshold terms and interval temperature derivatives.
  Within each bias piece intersect natural and centered enclosures with
  outward rounding. Keep the supply fixed but arbitrary, including in the
  ramp height. Retain exact differences for rail-relative coordinates.

**Proposed comparison.** Give each node two outer voltage limits and two
inner levels containing launch. At first contact with any outer limit, go
back to the last inner crossing of that node. The shunt needs at least
Cmin times the intervening gap. Add the worst signed difference of terminal
charges at the endpoints. It must exceed all possible net conductive gain
on that suffix. Check the layer, including coincident contacts. Thus all
guards hold together. After the ramp, require strictly opposing flow beyond
a target inner level. Charge from the worst initial state runs out by the
deadline. A return across the remaining gap costs more than the possible
gain. The same reasoning allows intermediate levels. Lean should check
these comparison steps. Existence, real continuity facts, integrated KCL,
interval code, hardware and the circuit binding remain external.

**Cost estimate.** Per band and distinct device context, the hard box is
two channel voltages times a moving gate. At 20–50 mV widths expect
10³–10⁵ evaluations per hard box. Split only requested layers, pool parallel
fingers and cache requests. Aim for under a few million evaluations per
deck. The SRAM feedback and an almost floating stack are most at risk.
Large explicit shunts and stronger rail devices are deliberate first tests.
This tests specified edges, with ideal sources and no current disturbance.
