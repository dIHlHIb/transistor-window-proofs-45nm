# From terminal inequalities to a sampled bit

## Fixed experiment

The frozen files are [cell.json](cell.json) and [BEFORE.md](BEFORE.md).
Node order is X, M, K, Y, Q, B. A transmission gate consists of parallel
n and p fingers. The input gate connects D to X when C is low. X drives
an inverter to M and M drives another to K. The master feedback gate
connects K to X when C is high. The interstage gate connects M to Y
when C is high. Inverters Y to Q and Q to B and a low-enabled gate from
B to Y complete the slave. The polarity of Q equals that of the captured
input. The proof leaves all transistors connected at all times.

* Constant V in [970,1030] mV and temperature in [0,85] °C.
  All 22 constant additive physical gate offsets independently range in
  [−25,25] mV, including fingers in the same parallel group. Independent
  constant shunts are 1.5–1.7 fF except Q at 2.5–3.5 fF. All terminal
  charges are additional. [INTERVALS.md](INTERVALS.md) specifies the law.
* Begin at −100 ps with every dynamic voltage independently in [0,V].
  Hold C at 0 from −100 to −6 ps. Raise C linearly to V at 6 ps, keep it at V until 94 ps and lower it linearly to 0 at 106 ps. N=V−C. End verification at the next
  midpoint, 100 ps. Assume ideal clock and input drivers.
* D is any continuous function in [0,V], equal to the selected rail
  from −62 to 6 ps inclusive. In particular D may move arbitrarily
  quickly afterwards. The proof makes no monotonicity, derivative or
  pulse-count assumption on D.
* Consider **every continuing solution** with continuous wire voltages
  on the full interval. On each dynamic wire, total shunt plus terminal
  charge is absolutely continuous and its increment on each interval
  equals the integral of conduction into that wire. External drivers
  absorb their currents. No other injected current or coupling.
  This statement neither establishes existence or uniqueness nor shows
  that arbitrary repetition brings all six voltages back inside the
  launch set.
* The property is Q strictly below 200 mV for data 0, strictly above
  800 mV for data 1, **throughout** [90,100] ps. There is no claim of
  a single crossing, an earlier noise margin, metastability statistics
  or a 50% delay measurement.

## Coordinates and scaling

For each node use error voltage x equal to physical voltage for a target
low, or V minus physical voltage for a target high. X,K,Q target the bit
and M,Y,B its complement. The first six coordinates are these errors.
The next six are their negatives. No rail clipping is allowed.

Use mV, aF, fs, micro-fC and micro-mA in [replay.py](replay.py).
Let C be the wire's actual shunt, L its lower limit, A a fixed positive
scale in the list `cp`, and Dq the signed sum of device charges after the
fixed shift correction of [INTERVALS.md](INTERVALS.md). Define

    α = (L+A)/(C+A)
    q = α (C x + Dq + offset).

The signed constant offset may be chosen arbitrarily once per case. All
time-independent changes of origin cancel. The opposite charge is −q.
Thus over any interval, q changes by the integral of α times the signed
inflow, divided by 1000 in the integer units. For x ≤ h and Dq+offset ≤ d
use the maximum of (L+A)(C h+d)/(C+A) at the two shunt endpoints. Its
derivative has constant sign because it depends on C through a positive
denominator squared. No monotonicity of Dq in the voltage is required.
The terminal request must cover **the whole retained strip** x ≤ h.
Negating the opposite bound handles x ≥ h. This is also why a trial
voltage cut discovered by a heuristic root finder can be checked directly.

Add six projections for the sums of charges of X+K, M+Y and Y+B and
their negatives. These are the three internal switched paths. For
unscaled rates u,v, take upper bounds U,W for the two separately and
J for their sum, using port 3 once per joining finger. This cancels
the large through-current while keeping the two physical terminal
corrections. For any fixed multipliers α,β the upper bound is

    min(α,β) J + max(α−β,0) U + max(β−α,0) W.

Evaluate at the four corners of the multiplier rectangle. This suffices
because for the actual fixed rates the left side αu+βv is linear, and
all three ceilings are valid independently of the multipliers. We
do not maximize the displayed piecewise-linear expression by assuming
that it has no interior maximum. The resulting outward integer ceilings
cover unequal, independently loaded nodes.

## A closed time interval [a,b]

At a, each charge projection is strictly below k. At launch the checker
uses the entire initial box. Later steps inherit the preceding end bounds.
Let n be the proposed strict end limits and P=max(k,n) componentwise.
A sum with nᵢⱼ ≥ nᵢ+nⱼ is discharged by its two components. Use Pᵢ+Pⱼ
as its prefix bound. For every other projection choose z below n.
For each voltage direction let g be the new limit, and G the greater
of g and its previous limit. G includes the actual start.

1. Inside the simultaneous outer box x ≤ G, exclude the strip xᵢ ≥ gᵢ
   by proving a lower bound on charge qᵢ there **strictly above** Pᵢ.
   Consequently on a closed prefix with these outer voltage and charge
   limits, all xᵢ < gᵢ. This implication includes a itself.
2. For each active charge projection bound its scaled inflow by r on
   that prefix **only when** the projection is at least z. Use the
   smaller g box. A single active coordinate bounds its negative by −z.
   For an active pair qᵢ+qⱼ ≥ z we have −qᵢ ≤ Pⱼ−z and conversely.
   Propagate each available pair ceiling using qᵢ ≤ Pᵢⱼ+(−qⱼ).
   Split a voltage coordinate into closed strips when requested. In
   each strip, any cut from xᵢ ≤ h₀ to xᵢ ≤ h requires the lower charge
   test on the excluded part within the current box. Reject an empty
   region only by contradictory opposite charge bounds or a charge
   bound inconsistent with the whole box. An entirely empty active
   region has a vacuous rate condition.
3. Put d=b−a in fs. Check the two integer budgets

       1000 k + d r ≤ 1000 n
       1000 z + max(d r,0) < 1000 n.

   Thus 1000 k + max(d r,0) ≤ 1000 P. For any prefix or suffix use
   max(d r,0)/1000, and for the entire interval use d r/1000.
   Normally z=min(k,n)−1. A stationary initial interval may instead take
   z=n−1 and use a nonpositive inflow. No such cut need be a physical
   constitutive threshold.
4. If any outer voltage or active peak is reached, take the **first**
   contact among all of them. Continuity and a finite list give a closed
   prefix satisfying every non-strict limit. A voltage contact contradicts
   step 1. For a charge contact, if the charge stayed above z, integrate
   from a and use the strict start. Otherwise take its last crossing of
   z and use the strict suffix budget. Either contradicts contact. This
   also treats equality at launch for an outer voltage.
5. The full prefix is now available. Repeat the charge argument at b,
   this time using the full signed budget if there was no dip. This
   gives strict end bounds n. Restore omitted sums by addition. At the
   output, a strict voltage bound at a threshold suffices even if the
   integer headroom is zero. Each step covers its endpoints.

This argument uses continuity of charge, including at source exchange.
It never bounds a displacement current by an assumed data slew. The
intervals are logical induction steps, independent of any integrator.

## What is checked where

* [gen.cpp](gen.cpp), [net.hpp](net.hpp) and [oracle.hpp](oracle.hpp)
  propose boxes, cut order, offsets and ceilings. Their point evaluations,
  iteration, caches and mesh heuristics supply no proof premise. Only
  accepted bounds are saved. Changing iteration settings may change which certificates the generator finds. Any replacement still has to pass the same replay and fresh terminal checks.
* `replay.py` expands the frozen netlist, derives the required terminal requests from time, shifts and voltage boxes, and uses the recorded terminal ceilings to check the projections, cuts and time coverage with integers. In fresh mode the checker also verifies each terminal ceiling with the C++ interval code. It requires every saved request to be used. [check.py](check.py)
  covers each elementary closed V,T rectangle for each bit, tests the
  output inequalities and optionally calls the range checker anew.
* [Comparison.lean](Comparison.lean) supplies the finite first contact
  lemma. [Capture.lean](Capture.lean) proves strict advance, protection
  and chaining, including charge cuts. [Slab.lean](Slab.lean) derives
  the simultaneous prefix and sharper end result from the two budgets
  on high intervals. It also checks the common-factor addition and
  corrected-overlap order arguments given their scalar hypotheses.
  [Endpoints.lean](Endpoints.lean) proves the four endpoint test, removal
  of redundant sums and the shift correction order given the slope and
  shift inequalities.
  Interpret the ordered line as the reals. First and last crossings
  are the compact-interval properties of continuous real functions.
* `export.py` writes concrete wall, nonvacuous step and output tests using the predicates in `Exact.lean`. Lean checks the generated conjunctions by kernel reduction. The output tests compare the error limits with the 200 and 800 mV thresholds.
  These are the integer inequalities **after** binding. The abstract
  Lean theorem and the generated arithmetic blocks are separate.
  Neither the binding of the physical trace to the abstract hypotheses,
  the netlist compiler, the calculus, integration, the interval engine
  nor the external replay is verified by Lean. The full argument is a
  mathematical comparison with auditable computation and a formalized
  core. It requires all of these parts.
