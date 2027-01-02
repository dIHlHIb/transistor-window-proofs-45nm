# What an accepted proof means

## Physical boundary

Use V, ps, fF, fC and mA in the equations. One rail, temperature, shunt per
node and gate shift per finger are chosen independently once per trace.
There is a common body rail for p and a common ground for n. All dynamic
voltages are continuous. At each node take the physical shunt charge C v
plus **all** incident terminal charges. This sum is absolutely continuous
and its increment on every interval equals the integral of net conduction
into the node. Ideal voltage sources absorb the other currents. There is
no other injection. Assume a solution continues through the specified end.
The conclusion holds for every such solution. Existence, uniqueness, a
previous vector that produces launch, and behavior after the horizon are open.

Use the mathematical device law in the [read-cycle definition, section 1](https://github.com/dIHlHIb/sram-read-restore-cycle/blob/main/PROOF.md)
at exact biases, with the [pinned source](UPSTREAM.sha256). The present
decks do not import the read-cycle storage voltage errors, disturbances,
moving supply or controller. In particular
this is the BSIM4-derived comparison law, with the PTM 45 nm high performance
bulk parameters. It uses cvchargemod 1, omits the oxide ratio factor in p gate leakage and omits gate and body resistance. For the pinned card this factor equals 1, so leaving it out changes nothing. A simulation using all
the card defaults would implement a different law. One finger has drawn
width 1 µm, length 45 nm, drain/source areas 0.10/0.11 µm² and perimeters
1.3/1.2 µm. Device charge comes in addition to the explicit ground shunt.

For n use physical D,G+offset,S in volts. For p subtract each of them from
the supply and negate both currents and charges on return. Upstream positive
current enters the device. The oracle reports upper bounds on signed charge
or **negative** signed current. Varying the independent offset across calls
only enlarges the enclosure. A parallel multiplicity multiplies one upper
bound, valid for every finger even when they choose different offsets.
At D=S and current branch ties take the joint convex hull of limiting
conduction tuples. Use the
continuous terminal charges. Retain the physical junction labels at exchange.

## From the deck to device boxes

Each node has comparison coordinate x equal to v (plus) or supply minus v
(minus). Subtracting the constant shunt charge C times the supply from a
reflected balance has no effect on its increments. For either sign of x use
that sign on the whole balance, including terminal charges. Thus the stamp
sign is the product of the tested direction, the node orientation and the
device polarity. The same node appearing at several pins gets several stamps.
The body is never a dynamic pin.

For each stamp replace the tested coordinate by its requested interval and
all other dynamic pins by their currently established closed intervals.
Matching node and device orientations use the coordinate directly. Opposite
orientations use rail minus the interval, enclosing rail dependence. The two
rails transform exactly. A driven input initially ranges over the full sweep,
even at endpoints of a charge comparison. Once every ramp has ended use
the final rail. Enlarge the normalized gate by the offset interval. This
allows switching charge from the very first instant. The proof does not
depend on the ramp slopes, only continuity, the sweep and the finish time.
The same rule covers data-dependent gates through their node bounds.

[device.cpp](device.cpp) converts integer mV to outward intervals and calls
the [upstream split and centered evaluation](https://github.com/dIHlHIb/sram-read-restore-cycle/blob/main/law/law.hpp).
The two closed exchange pieces cover the input box. A center lies in its
piece. On a segment to another point of that convex piece the integrated
gradient encloses the change, including temperature. The intersection with
natural interval evaluation is valid. The current core is enclosed this way
before adding the non-core terms. On a domain or arithmetic exception the
whole parent is replaced by two closed children sharing a midpoint, or the
test fails. The queue covers all inputs even when refinement stops early.
Only the largest upper endpoint decides the result. Midpoint estimates,
split order and budgets affect tightness and time only. The oracle scales by
one million with another outward step then takes a ceiling. All subsequent
comparisons use integers. Each new temperature band uses fresh upstream
constants in a fresh process image. Adjacent bands share endpoints.

Trust the real equations, interval and derivative identities, basic IEEE
binary64 round-to-nearest arithmetic with gradual underflow and correctly
rounded square root, compiler flags, and elementary-function estimates in
[the upstream numerical argument](https://github.com/dIHlHIb/sram-voltage-temperature-read-window/blob/main/EVIDENCE.md).
The build runs the pinned rational series checks. No interpolation between
temperatures or monotonicity of a transistor is assumed.

## Comparison and integers

Each guard gives a lower outer level, lower inner, upper inner and upper
outer. Launch fits between the inners. Reflect a lower wall by negating x
and its signed charge so that the forbidden direction is increasing.
Write total signed charge as S + D, where S is the shunt and D the device
sum, and F for signed conductive inflow. Let E be the last requested time.

1. Suppose any outer level is reached. Pick the earliest contact across all
   nodes and signs. From the last crossing of its inner level through this
   contact every guard is closed and that coordinate stays in the tested
   layer. If the voltage gap is g, the shunt has gained at least Cmin g.
   Let B bound D(inner) minus D(outer), using separate one-sided endpoint
   evaluations. Require Cmin g > B + E max(0, sup F). This contradicts
   integrated KCL even if several contacts are simultaneous.
2. After the ramps a drop stage knows x < H and seeks x < b permanently
   through E, with an inner level a < b < H. Require F ≤ −r < 0 throughout
   [a,H]. If x never reaches or falls below a during duration t, it cannot
   lose more than K = Cmax (H−a) + sup D − inf D. Both extrema range over
   the **whole band**. Choose t with r t > K. After a low point, crossing
   back to b would require positive charge gain by the same endpoint test
   as in step 1 with zero adverse budget. This proves x < b from the stage
   deadline onwards. No monotonicity of x was used.
3. Start each stage after all prior deadlines. Their caps can tighten any
   device pin, including an internal source, for subsequent stages. Only
   use caps established by the start of the observation. Otherwise retain
   the original outer interval. Strict outer walls let a bound equal the
   requested threshold. The reflection back to physical volts uses the
   appropriate endpoint of the supply interval.

The tape stores signed upper bounds in micro-fC or micro-mA. Shunts times
mV times 1000 are micro-fC. A drop uses floor(1000 K/r)+1 femtoseconds.
The deadline comparison is strict even for exact multiples.

## Proof boundary

[Comparison.lean](Comparison.lean) proves joint first contact for a finite
list, the charge contradiction, simultaneous guards and the deadline with
no recrossing. It abstracts an ordered additive line and the scalar first
and last crossing facts of continuous functions on compact intervals.
Instantiate S and D with the two charge terms above. The local Block
premises supply the shunt and device differences, integrated KCL and the
strict numeric separation. For a drop with no low point the two lower
bounds are the negatives of the two parts of K and the integrated upper
bound is −rt. Python applies the theorems stage by stage. Lean does not
connect a netlist, device equations or solution to these premises.

[audit.py](audit.py) separately parses the five frozen files, reconstructs
affine rail expressions, terminal requests, multiplicities and closed
coverage, and recomputes adequate times with rational arithmetic. It may
use the smallest saved upper bound among repeated evaluations on the same
box. It also emits small Lean integer checks for each band. Those check
the local sums and products after export. The signed device bounds, their
connection to the rows, and coverage remain external to the kernel. A
saved replay trusts those bounds. A fresh run rebuilds them from the card.
