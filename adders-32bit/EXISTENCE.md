# Why trajectories exist

Timing inequalities for every continuing solution could otherwise
leave an empty set. The following mathematical argument uses a separate
interval check of charge derivatives. It is outside Lean. It applies
to the actual circuits and isolated table loads, with prescribed primary
inputs as in [MODEL.md](MODEL.md). It does not require arbitrary formal
port envelopes to be physically realizable.

## A quantitative inverse

Use volts, fF and fC. On the full voltage guards let E(t,x) be all
terminal contributions to total charge, excluding the diagonal matrix B
of external shunts. The [derivative check](regular.cpp) bounds the absolute
directional derivative of **each** terminal charge by 12 fF for every
direction in the unit supremum ball, on each smooth piece. This includes
directions of the other terminals of that device. A midpoint has two
pins. An output has at most three diffusion and six gate pins. Thus
the Lipschitz constants for the rows of B⁻¹ E are at most 24/50 and
108/240, both below 1. The same bound works for 244 fF in the comparison.

Project x coordinatewise onto its closed voltage guards and use these
projected voltages inside all terminal functions. Call this projection P.
For every total charge q and time t the map

    x ↦ B⁻¹(q − E(t,Px))

is a contraction on the entire finite-dimensional voltage space. Its
unique fixed point X(t,q) is continuous in (t,q). Indeed differences of
the maps at one fixed point bound the displacement of the fixed point
after division by 1 minus the contraction constant. This proves a
continuous inverse for the extended charge law. It agrees with the
unextended one as long as the voltages remain within the guards.

## Details of the derivative test

For normalized terminal voltages D,G,S after shifts and reflection, box
the variables u₀=min(D,S), G−u₀ and |D−S|. A rail source has u₀≤0.
Otherwise u₀≤1075 mV. Always u₀≥−205 mV. Given a band [l,h] mV on u₀,
cover G−u₀ from −135−h to 1110−l and drop from 0 to 1180−l. These
bounds include the reflected p devices, the lower n device whose drain
is the midpoint, and every receiver. The independent box subdivision
keeps all temperatures. Each bisection shares its endpoint. Local
failure to enclose a derivative forces subdivision or rejection.
For the [wider calculation](WIDE.md), replace 1075, 1110 and 1180
by 1130, 1165 and 1235 mV, respectively. The lower endpoints stay
the same since each supply band still has width 5 mV. Repeat with
17 temperature bands of width 5 °C. See the [log](wide-reg.log).

The J pairs implement value and directional derivative, with interval
product, quotient and chain rules. The lower terminal varies at speed at
most one, the drop and raw gate difference at most two. Several more
details matter when checking the code against [finger.hpp](finger.hpp).

* Both body smoothings have slope in [0,1]. The poly gate subtracts a
  smoothed penalty. With y the positive part of the gate excess, the
  inner drop is poly·(sqrt(1+2y/poly)−1). The derivative of its square
  divided by 2 poly is 1−1/sqrt(1+2y/poly), so the total gate slope is
  in [0,1]. acc and surface have slopes in [0,1] in their own arguments.
  At positive-part corners allow any multiplier in [0,1].
* For inversion charge the rod has square a²+0.004u and iv is
  (a+rod)/2 even when evaluated by rationalization. Its derivative in
  u is (1+a/rod)a′/2+0.001/rod. For the partition t with y=1−t,
  drop = vs·t + j·t/(1−t), where j=0.02. Thus
  dy = (t d(vs)−d(drop)) y²/(j+vs y²). Both polynomials for the
  diffusion partition are bounded. The gate partition derivative in
  y is 2y(2+y)/(3(1+y)²). The centroid and width terms use ordinary
  chain rules, rationalizing (1+h/sqrt(h²+4ab))/2 when h is negative.
* For overlap, b′ is between zero and one and the nonlinear bracket
  has slope 1−b′+b′/sqrt(1−4b/kappa) in [0,1] since b≤0. Multiply by
  two for a difference of pin voltages. For junctions, nonnegative
  bias has slope at most the zero-bias capacitance. For negative bias
  use that capacitance times 1+0.205/potential. All grading exponents
  are between zero and one. The direct gate-to-body term is linear.
* At D=S the two diffusion partitions both equal 1/2. The electrical
  junction contributions stay attached to their own physical terminals.
  Charge is consequently continuous even there. Line segments split
  at exchange and at piece boundaries. Equivalently each smooth
  expression composed with max or min is locally Lipschitz, and
  along a segment its derivative almost everywhere is covered by the
  same calculation. Integration gives the asserted global bound.

## Continuing the motion

At (t,q), evaluate the conductive inflows at P X(t,q), retaining the
original prescribed inputs. The right hand side is a nonempty compact
convex set with closed graph and a common finite norm bound. Indeed the
guard domain is compact, the terminal evaluations are bounded there
(the enclosing grid covers it), coefficients are fixed, finite branch
limits at ties are included, and finite sums, convexification of finitely
many bounded branch values and continuous substitution preserve these
properties. At a clipping threshold include both limiting values. This
gives upper semicontinuity, sufficient here even in the absence of
uniqueness of the motion.

For completeness, start with the exact launch charges and form Euler
polygons on any compact time interval using any allowed derivative at
each left endpoint. The common derivative bound gives a uniformly
convergent subsequence with Lipschitz limit. At any differentiability
time of the limit, fix ε>0. All nearby slopes of sufficiently late
polygons lie in the ε-neighborhood of the permitted set at that time
and charge, by upper semicontinuity and uniform convergence. Secants
lie there too by convexity, with closure allowed. Pass to the limit,
shrink the secant and send ε to zero. This gives the charge inclusion
almost everywhere, hence integrated balance. Repeat on successive
finite intervals, keeping endpoint charges. Equivalently, if terminal
currents are wanted, take subsequential limits of the integrated
individual current tuples simultaneously and apply the same secant
argument to their product set. Linear stamping commutes with this limit.

A first guard contact is impossible by the static charge tests in
[METHOD.md](METHOD.md) on its closed prefix. Therefore P never changes
these voltages, and the constructed solution solves the original model
for all positive time. Every finite solution can be extended in the same
way. At a finite open endpoint bounded current gives a charge limit
and the continuous inverse gives its voltage limit. No uniqueness or
measured-silicon accuracy follows.
