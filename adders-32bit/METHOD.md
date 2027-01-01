# From terminal rectangles to an unbounded deadline

See [the model and units](MODEL.md) and [trajectory existence](EXISTENCE.md).
The key simplification is to forget the history of a glitch **only after**
bounding what charge it could have left. The same two cell checks can
then serve every wire of the appropriate load class. The checked numbers
are in [upper.log](upper.log), [guard.log](guard.log), [early2.log](early2.log)
and [mis.log](mis.log).

## Two levels of comparison

Write y for a cell output, x for the internal n-stack node, and Y,X for
their **total** charges. Throughout this section use the integer units
from MODEL.md. The six faces in order are Y, −Y, X, −X, Y+X, −Y−X.
An inverter uses only the first two. The initial global proof changes
face 4 to 8Y+X. Every charge includes the shunt, diffusion terminals
and the gate terms for exactly the number of receivers. A receiver can
be an inverter or either pin of either NAND. Enclose the p gate term
over the full receiver output guard. Take the maximum of the rail n,
lower n and upper n gate terms over the appropriate guards. These are
componentwise upper bounds for each sign and for charge and inflow
separately. They remain valid through arbitrary activity at the other
end. No bound on the gate voltage derivative is required.

For any signed singleton known to have charge q ≤ k on a voltage box,
let x' be its signed voltage, C its shunt coefficient and D the signed
device contribution. If −D ≤ E, then x' ≤ ceil((k+E)/C).
For any split m one can also restrict to x' ≥ m, recompute E, and take
the larger of m and this new ceiling. Every such cut is valid, no matter
how the split was proposed. [cell.hpp](cell.hpp) intersects the resulting
bounds in project. Empty intersections on a putative contact strip
make the current test vacuous there.

First impose guards [−100,1075] mV for outputs and [−205,1180] mV
for internal nodes. Also check [−100,1070] and [−205,1175] at 970 mV
for the points. Through an attempted first contact with any guard we
can use all these closed guards at once. Function invariant makes the
following tests for a constant vector K of charge ceilings.

1. Even the full launch rectangle with all nodes between the rails
   satisfies qᵢ ≤ Kᵢ−1. Projecting the singleton ceilings puts voltages
   strictly inside the guards. The projected voltages may be used when
   checking charge contact.
2. On qᵢ ≥ Kᵢ−1 with all charge and voltage limits in force, check that
   the signed inflow is nonpositive. Other ceilings narrow the box.
   E.g. if Y is active then X ≤ K₄−8(K₀−1). At the weighted face
   −Y ≤ (K₂−K₄+1)/8 and −X ≤ 8K₀−K₄+1. The inflow for that face is
   seven copies of the Y inflow plus the Y+X inflow. This allows a
   weakly conducting upper n device and a strongly discharging lower
   node to be treated together. For a gate with unconstrained inputs,
   partition both inputs into intervals up to 40 mV wide if needed.
   Thus the opposing devices still have to agree on a narrow pin range,
   even with simultaneous switching.

A charge contact is impossible by integrated balance on the suffix
from the last unit of clearance to that contact. The voltage projection
then rules out a first voltage contact. Apply this argument on every
finite prefix to the joint network. It closes the circular assumptions
on receiver voltages. All charge guards now apply at arbitrary restart
times. For moving comparison replace the weighted upper sum by the sum
of the two proved singletons. Keep the stronger lower sum. None of this
uses the final logic bits.

## Moving comparison and indefinite reuse

Let k be certified upper bounds on the signed charges at the left edge
of a closed step. [advance.hpp](advance.hpp) proposes end bounds n. For
each retained face start at k+1 and interpolate linearly to n. For a
dropped face use its already established static guard throughout.
Write a,b for these start and end vectors. On the unit strip next to
a retained face i use qᵢ ≥ min(aᵢ,bᵢ)−1. Each other face j also gives

    qⱼ − qᵢ ≤ 1 + max(aⱼ − aᵢ, bⱼ − bᵢ).

A difference differing by one node gives a singleton voltage cut after
projection. For example near maximum Y+X the ceilings on Y and X give
lower bounds on X and Y at the same instant. This matters when the
midpoint is being charged through the output. Intersect, then bound
inflow on the restricted rectangle. The acceptance pass recomputes
these differences in reverse face order and requires

    step_fs · max_inflowᵢ ≤ 1000 (bᵢ − aᵢ).

The comparison holds at all real times. At a first retained contact,
all bounds hold on the closed prefix. From the last point with unit
clearance the difference between charge and interpolant cannot have
increased, by the displayed rate inequality and integrated balance.
This contradicts contact. In particular ties need no arbitrary winner.
Projection with the larger endpoint gives a whole-slab voltage bound.
Carry b to the next step. A constant ceiling checked the same way can
last indefinitely. [Moving.lean](Moving.lean) proves the general sweep
under the ordered-line, crossing and integrated-flow hypotheses.
The device inequalities and their application to individual slabs
are external.

One-sided runs drop the sign that is unneeded. For example to guarantee
a final high we propagate upper bounds on −Y, −X, −Y−X and keep the
global upper guards for the other sign. All four final input assignments
of NAND are checked. Before the contract starts inputs can move anywhere
in the guards. After it starts they can still reverse, linger or switch
together anywhere in the indicated bands. No path sensitization,
monotonicity of actual signals, minimum pulse length, or reconstruction
of a ramp at a receiver is used.

Once input constraints are constant, look for a previous endpoint in
that constant portion whose every charge ceiling dominates the new
endpoint. The intervening proof can then be repeated forever. Its
whole-slab voltage hull bounds every future cycle. This is induction
on **enclosures**, with no periodicity condition on a trajectory.
Take suffix maxima to make the voltage error envelope nonincreasing.

## Whole-graph upper proof

A logic 0 uses error max(0,y). A 1 uses max(0,975−y). Round the maximum
over each closed ps slab up to an integer mV. A stable signal has error
at most 60 from its stated time on. This implies at most 60 mV for low
and at least 915 mV for high. Both are stricter than the specified
30% and 70%. The numerical verifier in [upper.cpp](upper.cpp) proves
two reusable rules.

* INV and ordinary NAND, every fanout from zero through two, take stable
  inputs to a stable output in 1240 ps.
* A large NAND takes the [profile](shape.tsv) on its top pin and a
  stable bottom pin to the profile of its Boolean result in 1880 ps.
  Check fanouts one and three. Column 1 is age in ps, columns 2 and 3
  are upper errors in mV for target 0 and 1. Each row covers a closed
  four-ps slab. The tail is 60 forever from 4568 ps. At joins both
  adjacent inequalities are available. The proposed shape comes from
  six applications with realignment and padding. Its validity relies
  only on the final eight transfer tests, the monotone suffix test
  and the inductive tails.

[Adder.lean](Adder.lean) uses least significant bit first. At bit i
let P=A OR B, N=NOT(AB), !X=NAND(P,N), and let C be carry in.
The sum is NAND(NAND(C,!X), NAND(!C,X)). Carry is NAND(NAND(C,P),N).
The final gate on bit 31 has reversed pins. P and N are ready by
8000+2·1240. From there, C starts with ground and advances two
profile transfers per bit for 31 bits. All these timings hold even
if the late gate's other input would control it logically. The final
stage and sum use small gates. The worst deadline is

    8000 + 2·1240 + 62·1880 + 4568 + 3·1240 = 135328 ps.

[Prefix.lean](Prefix.lean) builds a balanced tree of contiguous bit
ranges with an upward pass for group propagation and generation and a
downward pass for carries. A group acts on c by G OR (P AND c). Compose
the low child's map followed by the high child's. A copy of each incoming
carry goes through two inverters on the way to the left, limiting fanout
to two. Additional local logic makes a second copy of each leaf OR.
The root has carry input zero. Both children of the root have their
group quantities by ten gate delays. Five downward levels and three
sum gates give the bound 8000+23·1240 = 36520 ps. The proof in Lean
tracks readiness including the independent computation of parity.

[Export.lean](Export.lean) prints the very graphs used in those theorems.
[decks.py](decks.py) counts loads, checks pin identities for the two
point proofs, topologically orders the gates and emits all MOS stamps.
[Final.lean](Final.lean) uses the profile serialized by shape.py and
specializes both all-input theorems to numeric deadlines. The Boolean
functions are proved to give the integer sum. The theorems quantify
over final streams and arbitrary slab readings satisfying the launch
and local cell contracts. Old streams, continuous parameters and real
waveforms enter through the external proofs of those premises. Lean
does not execute the transistor checker or prove that the printed decks,
card, or reading functions match a physical circuit.

## Lower side

For [early.cpp](early.cpp) take 970 mV, 85 °C and both operand ramps
at bit 0 rising over 8000 ps. A changes from 0xfffffffe to 0xffffffff,
B from zero to one. All devices of the first N gate and of each
NAND(C,P) at bits 1 through 31 get −25 mV physical gate offset. All
devices of the 32 carry-output gates get +25 mV. Every remaining
offset is zero. This is a single setting in the same box.

Above bit 0 the operand bits are fixed 1 and 0. Check constant charge
ceilings for both initial inverters, P and N, and at bit 0 for the
first partial carry with top pin grounded. Integrate the first N gate
and the first carry gate. Then enclose the **fastest possible loss of
the old level**, first on the high partial carry, then on the low carry.
Each stage can reuse a static old-level invariant while the previous
signal lies in its old band. From the first slab that could leave this
band propagate the actual preceding one-sided voltage enclosures.
Functions hit and propagate use only entire closed slabs. Unrecorded
future slabs revert to the guard. The last stage uses smaller shunts
and reversed pins as in the graph. The [2 ps calculation](early2.log)
keeps the last carry below 679 mV through 90920 ps.
This alone proves a violation of
the final high, even if a glitch preceded it. The point proof uses all
receiver terminal bounds. It does not depend on the floating simulator
or the assumption of a unique waveform.

For the prefix witness use the same operands, ramps, voltage and
temperature. Determine every cell's old and final output by Boolean
evaluation. On each falling cell give all its transistors −25 mV
gate shift, on each rising cell +25 mV and on every unchanged cell
zero shift. This describes fixed offsets for the entire launch.
[treepoint.cpp](treepoint.cpp) reads the generated graph and walks
backwards from sum 31 to find all 310 driving cells. In topological
order integrate both sides on each closed 8 ps interval through
16 ns, using exactly the old-rail and stack rule. Outgoing receivers,
including those outside the cone, remain inside the proved guards.
Reuse a computation only for identical input histories, cell kind,
pin order and fanout. At wire 1445 the first slab which might reach
291 mV from above begins at 13112 ps. The preceding closed slab is
inside [302,974] mV. Thus at 13112 ps the bit is still too high.
[Point log](treepoint8.log)

## Sharper tree proof

[forest.cpp](forest.cpp) computes two envelopes per wire, indexed by
the **final** bit. For a primary input on a slab beginning at t ps
up to 8000, use the following upper errors in integer mV.

    low   975 − floor(t · 975 / 8000)
    high  975 − floor(t · 970 / 8000)

Use the final pair (0,5) thereafter. These include all unchanged pins,
the appropriate ground value, and all independently chosen ramp times.
All profiles use closed slabs. No time-varying phase is selected to
make an actual signal look like one of the profiles.

In topological order take each final input assignment of a gate. Apply
the moving comparison with that pair of incoming envelopes and its
actual fanout. Before an informative constraint, a prefix of slabs
can be left at error 1075 by the global guard. Start the integrator
from that guard, independent of earlier glitches. After the incoming
envelopes are constant find a repeatable enclosure, fill its tail
and take suffix maxima. Take the pointwise maximum over assignments
giving the same output bit. This permits incompatible histories at
reconvergences and thereby overestimates what can happen. Reuse
identical ordered arguments and fanout. The [log](forest8.log) reports
295 distinct pairs including the source and 950 successful tail
checks. The limiting output is sum 31 high. The bound reaches 60 mV
error by 18144 ps on both polarities of every output.

[Forest.lean](Forest.lean) states the local rule as Transfer on whole
histories. Fits says every one-ps reading satisfies its envelope.
Instantiate the existing prefix graph induction with a constant flag
for Fits and zero abstract delay. The times and voltages are in the
envelopes themselves. That yields Fits on each correct sum bit and
carry. Combining this with the numerical bounds on the 66 terminal
profiles gives the sharper theorem. The assignment of envelopes,
numerical cell rules and terminal inequalities are checked externally.
The earlier 36520 ps result also holds under the weaker primary
hypotheses of the gate-count argument.
