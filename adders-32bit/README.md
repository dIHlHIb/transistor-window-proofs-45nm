# Two 32-bit adders with proved transistor-level settling times

**Two whole 32-bit adders, 1,280 and 2,146 transistors, have a proved
latest settling time over all 2¹²⁸ pairs of old and new operands, from any
starting voltages between the rails, glitches included: 135.328 ns for the
ripple adder and 18.144 ns for the prefix adder.** These times hold at
970–975 mV and 80–85 °C, with an independent fixed gate shift of up to
±25 mV on every transistor, an independent full input ramp of 12–8000 ps on
every operand bit, and the loads stated below, in a modified 45 nm PTM
comparison model.

From its deadline on, every one of the 32 sum bits and the carry stays
correct for all later time: a low output is at most 60 mV, a high output at
least 915 mV. Time starts at launch.

| Circuit | MOS devices | Dynamic nodes | All 33 outputs by | Proved lower bound on worst 30/70% settling time | Ratio below |
|---|---:|---:|---:|---:|---:|
| [Ripple](ripple.net) | 1,280 | 640 | 135.328 ns | 90.920 ns | 1.489 |
| [Balanced prefix](tree.net) | 2,146 | 1,073 | 18.144 ns | 13.112 ns | 1.384 |

The lower bounds come from two proved slow examples in the same box, so **in
this 5 mV by 5 °C box and with these loads** the deadlines are within the
factors of the last column of the true worst settling times. In both examples A
goes from 0xfffffffe to 0xffffffff and B from 0 to 1, from exact old rails.
The ripple carry is still short of 70% at 90.920 ns. The prefix sum bit 31
is still above 30% at 13.112 ns. Each circuit has its own fixed device
shifts. [Witness settings and integrator](METHOD.md#lower-side)

**The wider range 970–1030 mV and 0–85 °C** is proved too, with the same
loads, ramps and shifts: all 33 outputs meet the 30/70% levels permanently
by **157.504 ns** on ripple and **33.576 ns** on prefix. No factor to the
true worst case is proved there. [Wider range](WIDE.md)

The nanoseconds come from the loads. Every logic output carries a
240 fF shunt, and the ripple carry gates of bits 0 to 30 carry 960 fF,
against about 2 fF for a gate pin. These are not the delays of a compact
45 nm adder.

## Check it

```sh
sh check_all.sh
```

This needs Python 3.10+ and Lean 4.19.0, but no transistor card. It verifies
the file digests, compiles the Lean proofs, regenerates both netlists and
recomputes the integer and rational arithmetic of the saved certificates.
The transistor inequalities are proved again from your own copy of the
public card with `sh check.sh` and `sh wide.sh`, one to two minutes each on a
laptop. The card is not included, and every program reads its values from
the file you give. [Reproduce](REPLAY.md)

## What is checked

* [Lean](Final.lean) proves the arithmetic, the two explicit graphs,
  propagation of stable bands and a time-indexed carry envelope, and
  the numeric deadlines given local cell premises.
  [Forest.lean](Forest.lean) composes the per-wire prefix envelopes.
  See [the Lean output](lean.log).
* An [interval program](METHOD.md) checks the cell inequalities for
  every waveform inside the bands. This includes simultaneous transitions,
  arbitrary prehistory inside the guards and glitches. An inductive
  tail closes the infinite horizon. Capacitive and conductive feedback
  from the actual receiving gates is included. It never converts an
  internal voltage to a new ideal ramp in the proof.
* A [separate charge derivative bound](EXISTENCE.md) gives a contraction.
  The mathematical argument establishes continuing solutions in the
  specified convexified model. The bounds apply to all of them.
* A second AI system [recomputed the bounds with its own
  program](REVIEW.md) and simulated 5430 operand pairs. No bound was broken.

[Model](MODEL.md) · [Before measurement](BEFORE.md) ·
[Checks and failed attempts](TESTS.md) · [Earlier work](PRIOR.md) ·
[Erratum](ERRATUM.md) · [MIT](LICENSE)

AI systems from two makers wrote and reviewed it. Upstream software
attribution is retained in the license and source notes.

## Comparison with a timing table

**A single-input timing table predicts rising carry-out of the ripple adder by
5334.94 ps. It cannot reach half supply before 5604 ps.** The gap is at least
**269.06 ps**, for one chosen stimulus: both pins rising together over a
very slow 8000 ps. This is the long-known weakness of
single-input-switching tables
([Amin et al. 2006, Stevens and Dartu 2006 and others](PRIOR.md)), here
with a proof on an adder output. It is not a new effect.

**The size and even the sign depend on the ramp and the load.** With this
circuit's loads the numerical sign reverses for fast ramps: at 100 ps and
below the table is about 1% *pessimistic*. With light loads of 4 to 20 fF
it was optimistic at every ramp tried, by 7% to 38%, also numerical
([sweep over ramps and loads](STA.md#how-the-miss-depends-on-ramp-and-load)).

Hold the lower 31 bits of both operands at zero. Raise both most
significant bits together from zero in 8000 ps, at 970 mV, 85 °C and
zero device shifts. Even maximizing the prediction over all
certified entry intervals leaves a 16 ps miss. A 5600 ps check passes in the
table and fails in the circuit equations. With one most significant bit
already high and the other rising alone, the same ripple adder reaches half
supply by 5428 ps in either pin order. This is a case-constrained rising
endpoint. Whether the largest unrestricted table prediction misses the
largest 50% delay is open. [Comparison, controls and timing conventions](STA.md)

![Certified carry-out intervals with either input alone and both together](timing.svg)

## Comparison of the two adders

The two circuits as built differ by more than a factor of five in worst
settling time (5 × 18.144 = 90.720 ns, below the ripple example). Do not
read that as the gain of the prefix graph: the ripple carries have four
times the load. With 240 fF on every output the ripple witness settles
at about 32.1 ns in simulation, against 14.7 ns for the prefix witness,
a ratio near 2.2 (numerical, not proved).

## Limits

* **The circuits are constructed**, with large shunts, a tight supply and
  temperature box, long input ramps and ideal primary sources. Supply and
  temperature are common to the circuit and constant.
* **One operand change per launch.** A second change before the deadline is
  not covered. The primary inputs start at their old rails. Launch need not
  be a DC equilibrium.
* **The model is not silicon.** The law and its treatment of discontinuities
  are explicit. Uniqueness, statistics, variation over time, interconnect
  extraction, commercial signoff and silicon performance are outside the
  claim.
* **Lean does not verify** the device kernel, the C++ and Python
  implementations, or the real-analysis argument.
* The card and the derived parameter table are excluded.
