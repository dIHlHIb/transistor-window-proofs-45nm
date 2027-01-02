# Proof checked by the program

## Model

Time is in ps, voltages in V, capacitance in fF, charge in fC and current
in mA. The physical law is the published
[comparison law for the five windows](https://github.com/dIHlHIb/transistor-window-proofs-45nm/blob/main/METHOD.md),
with the same 1 µm by 45 nm geometry and pinned
[read-cycle equations](https://github.com/dIHlHIb/sram-read-restore-cycle/blob/main/PROOF.md).
Use the PTM 45 nm HP bulk parameters identified in [Sources](SOURCES.md).
One MOS line is one finger. D/S areas are 0.10/0.11 µm² and perimeters
1.3/1.2 µm. The law uses cvchargemod 1, omits the oxide ratio in p gate leakage and omits gate and body resistance. For the pinned card this factor equals 1, so leaving it out changes nothing. The bottom junction grading is a card value still written in finger.hpp; it equals the value in the pinned card. It differs from
default-card simulation.

Use continuous dynamic node voltages, constant ground shunts and ideal
voltage sources including independent linear ramps held after completion.
A single supply V and temperature are chosen once. Each gate gets a
separate additive voltage shift, chosen once. Each initial voltage is
chosen independently at the specified distance inside its launch rail.
Launch is a premise. No preceding trace or DC equilibrium is required.
All stated ranges are closed. There is no additional current source,
power movement, body dynamics or wire coupling.

A finger sees D,G+shift,S directly for n or each of them subtracted
from V for p, with body at the corresponding rail. Reverse device
current and charge signs on return for p. Add charge on **every**
incident D, G, S pin to the shunt charge, including a shifted gate
driven by a dynamic node. Physical junction labels stay attached at
exchange. Use continuous charge and allow the convex hull of limiting
conduction tuples at ties. Require total charge at each dynamic node to
be absolutely continuous and its change on any subinterval to equal
the integral of net conductive inflow (negative device current).
The theorem quantifies over every such solution continuing through
the horizon. Existence, uniqueness and silicon accuracy are outside it.

## Why compare sums

A slow discharge bound on Y can be lost when a separate upper bound on
its source X lets X charge too fast. Independently maximizing the same
channel's contribution with opposite signs allows incompatible flows.
For each D/S-connected set A use both signs of its **total charge**.
Within the sum, channel current between two members cancels. Substrate,
junction, gate and impact terms remain. Near a wall on A, a bound on
A with one member removed gives a *lower* bound on that member.
A bound on A with one member added gives an *upper* bound on the
added member. These constraints hold at the very same instant. They
can exclude impossible D/S combinations even when the full voltage
box is wide. No transistor or trace monotonicity is needed.

The two implementations generate singletons first, then breadth-first
unions along dynamic channel edges in device order, up to four nodes
per set. Expansion stops once the list has grown past 40 sets. Omitting
sums loses information and leaves the proof valid. For each set use
the positive sign followed by the negative sign. Node order comes from
the deck. A subscript i may denote a signed node or a signed set as
appropriate. The opposite sign is written i*.

## Coordinates and a single time step

The certificate uses integer mV, fs, micro-fC and micro-mA. For each
node with launch bit b, use x = v − b V in mV. The singleton charge is
q = c x + D, where c is the shunt in fF times 1000, and D is summed
terminal charge in micro-fC. The subtracted shunt charge is constant.
Negate all three signed quantities x, q, D on the opposite side.
The launch vector k bounds each signed charge by a shunt endpoint
plus interval terminal sums. For larger sets sum the singleton bounds.

Consider a slab from a to b' with duration d in fs. Its certificate
stores b', both voltage walls g for every node, and new charge limits
n for every signed set. The start is always the previous end, initially
zero. Interpolate charge limits K linearly from k+1 to n. The one
micro-fC start clearance is also the width of the tested strip.
The step begins inside the voltage walls. Prove simultaneously for
every instant of the closed slab

    x_i ≤ g_i                     on signed singletons
    q_A ≤ K_A                     on signed connected sets.

The verifier makes the following tests.

1. At x_i = g_i under the closed voltage walls, enclose −D_i from above
   by L. Demand c_i g_i − L > max(k_i+1,n_i). No voltage wall can be
   reached while all charge bounds hold.
2. For a charge face A assume all walls closed and q_A ≥ K_A−1.
   For each available neighbor B differing in just one node, bound
   q_B−q_A by the larger endpoint of K_B−K_A+1, with K_empty = 0.
   This difference is exactly a signed singleton charge. The sign
   reverses for a removed node. Taking the difference **before**
   maximizing preserves the common time. Intersect the corresponding
   voltage projections with the slab walls.
3. Evaluate a signed inflow upper bound F_A throughout that reduced
   box, including all uncertain inputs and biases. Require the integer
   inequality

       d F_A ≤ 1000 (n_A − k_A − 1).

   Negative rates are allowed. Integrating on any subinterval in the
   strip gives a charge increment no larger than the increment of K_A.
4. At the end project n for the singletons back to voltage and check
   containment in the next slab's initial box. Carry n directly as k.
   No voltage rounding feeds back into the stored charge.

**Projection.** Given q_i ≤ P, choose any split l in the current voltage
interval. Bound −D_i by L on x_i ≥ l. On this part c_i x_i ≤ P+L.
On the other part x_i ≤ l. Use the smaller of the existing wall and
max(l,ceil((P+L)/c_i)). Two trial splits based on earlier debits choose
l. Only the last conditional bound matters. The method uses no assumed
sign for a device charge derivative.

**Justification.** For the finite family comprising all voltages and
all errors q−K, take a joint first contact with g or zero. Continuity
gives a closed prefix through contact even for simultaneous events.
Test 1 excludes voltage contact. At a charge contact use the last time
the error was −1. This time exists since its launch value was at most
−1. On the suffix to contact it is in [−1,0]. Tests 2 and 3 imply it
did not increase there, a contradiction. This proves the step by
comparison. Induct over the path. [Moving.lean](Moving.lean) proves the
joint argument using [Comparison.lean](Comparison.lean), and checks the
order arguments for differences, conditional projection and contact.
It assumes an ordered additive line with the stated identities, scalar
crossing properties of continuous functions, wall separation and the
integrated strip bound. The circuit, interval calculus, interpolation,
integration and finite application of the lemma are external to Lean.

## Readout and coverage

For a rising output certify a contiguous initial prefix with g+ below
the threshold. At an end with −x⁻ above it (using the negative-side
voltage bound) contact must have occurred. For a falling output the
initial lower voltage uses Vmin − g⁻, the final upper uses Vmax plus
the positive endpoint bound. Absolute thresholds stay fixed as supply
varies. The latest end of that initial prefix is L, the earliest
certifying end is U. A continuous trace has a first contact in (L,U].
This by itself allows recrossings. For the optional full path insist
on the horizon and find the last slab whose entire voltage box does
not establish the new side. Take its end or U, whichever is later.
All threshold contacts occur by this time. Every later slab is strictly
on the new side, including its left endpoint.

The supply bands must abut exactly and cover both endpoints. Each uses
the whole temperature interval, the full independent shift interval
on each device and the full launch box. Taking the smallest L and
largest U per level covers all traces. No time or temperature sampling
enters the proof.

## How the generator chooses walls

[plan.py](plan.py) splits supply at most 20 mV apart, uses up to 500 fs
steps during ramps and 1000 fs thereafter. It predicts n from the last
rates and predicts voltage expansion from shunts. It expands failing
voltage walls and then charge limits, using fixed margins to avoid
roundoff stalls. On failure after 14 passes or a device failure it
halves the proposed duration down to a final attempt of at most 125 fs.
The extension starts with up to 2000 fs. These are search choices.
The checker accepts any path satisfying the inequalities. UNKNOWN names
the failed stage. It gives no evidence of physical failure.

[check.py](check.py) reconstructs masks, pin boxes, launch sums, rate
tests, readout and partition independently of the proposal. It shares
the deck reader, device oracle and mathematical assumptions with the
generator. A generation call reuses in-memory results for exactly
identical device requests. Separate verification starts with an empty
request cache. There are no supplied rate, slack, voltage sample or
device-bound fields to trust.

## Worked check at 100 ps

Run [worked.py](worked.py) after compiling the proof library and
verifying NOR3. [The printed values](worked.log) come from the
970–990 mV band at 100–101 ps. The rising output has a wall on −qY.
This face must establish at least 100.606 µA flowing into Y. The wall
starts at −12,262,208 and ends at −12,362,814 micro-fC. The 1 ps
difference therefore requires a signed inflow at most −100,606 micro-mA.

The strip on −qY alone narrows Y to 370–388 mV. X can still be
385 mV below supply. The device calculation guarantees only 13.745 µA
into Y on that box. At the same time, the upper limit on −qX−qY
implies an upper bound on −qX by subtraction. The larger endpoint
difference including the strip is 3,397,365 micro-fC. Projecting it
places X at most 256 mV below supply. The same terminal calculation
now guarantees 105.606 µA. That leaves 5 µA above the required rate.
This is a local sensitivity test on one accepted proof. It cannot
establish that every other path without sums must fail.
