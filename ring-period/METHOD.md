# From device equations to a least period

## Circuit

Index nodes 0,1,2 modulo 3. The transistors with drain at i have gate at
i−1. There are two parallel n and three parallel p fingers per stage,
all drawn 250 nm by 45 nm. Each source and body pair is tied to its own
rail, 0 for n, V for p. Each node has an additional **1.5 fF** to ground.
The 15 fingers, three loads and ideal rails are the entire netlist.
No shift, offset, external drive, input ramp, series wire or extra fanout.
V and temperature θ in degrees Celsius are fixed during a run.

Use [finger.hpp](finger.hpp) after [pair.py](pair.py), with the 95 pinned
pairs of parameters, as a specification of real expressions. Decimal
physical constants have their indicated decimal values. Binary64 parameter
fields are interpreted as exact rationals. Use the underlying analytic
expressions where the interval evaluator intersects equivalent bounds.
The card's width and length corrections are applied to the drawn
dimensions. The geometry uses
drain area 0.025 µm², drain free sidewall 0.30 µm and gate edge 0.25 µm.
The series term scales inversely with drawn width. Source charges and
currents go into an ideal supply. Normalized (D,G,S) for n are the
physical voltages relative to ground and for p are V minus those
voltages. Negate normalized p charges and currents on return.

For x in volts let Q be load charge 1.5 x plus the sum of the attached
drain and **next stage gate** charges on each wire, in fC. F is minus
the corresponding sum of currents leaving each wire, in mA. The
autonomous equation, with time in ps and p=(V,θ), is

    d Q(x,p)/dt = F(x,p).

This is the BSIM4-derived comparison law, including intrinsic partition,
overlap, junction charge, leakage, tunnelling, diode, channel, impact and
substrate-current terms. It uses cvchargemod 1, the comparison gate
leakage conventions and no gate or body resistors. It is a specified
mathematical experiment with a predictive card. Extrapolation to this
very low supply, geometry and temperature is uncalibrated. There is no
guarantee for silicon, noise, supply ripple, mismatch, startup at power
on, parasitics, a complete BSIM4 implementation or a simulator default.

### Smooth specialization

[core.hpp](core.hpp) is a separately expressed evaluation of the part
needed by the proof. Here are the reductions to audit against finger.hpp.

* All normalized drains stay positive. Source and body are zero. The
  first body root gives 30.001, hence zero after the first subtraction.
  The second root is 0.95φ + 0.001, again giving zero. The body terms
  therefore disappear, including the UC and KT2 corrections. The gate
  stays below the poly onset. With zero overdrive in the poly correction,
  the root is 1.17 and (1.07 + 1.17)/2 cancels the 1.12 offset.
  The drain GIDL argument therefore has zero positive part. The
  constant part of the threshold is
  fb + φ + K√φ. The factor in shortTerm comes from dividing by exp(2x).
* The gate surface expression is norm + acc by addition. The conjugate
  formulas for the positive inversion root agree. The partition uses
  the forward drain numerator. The junction uses the reverse-biased
  integral, with bottom grading 1/2. Every gate and drain overlap stays.
* The smoothed drain drop d and excess D−d are the two equivalent
  conjugate expressions of the input evaluator. Squaring the root gives
  0 < d < min(D,sat). For the saturation fraction f the formula solves
  f=(1−f)(Y+J(2−f)) with Y,J positive, hence 0 < f < 1. The channel
  reduction therefore belongs to [1/2,1]. The analogous CV fraction
  lies in [0,1]. The two tunnel numerators before regularization equal
  the integrals of t exp(−t) and (d−t) exp(−t) from 0 to d. Dividing by
  d² and mixing with 1/2 proves the evaluator's fractional bounds.
* Require excess strictly above the CLM switch, strictly below the SCBE
  and impact switches. Use **both** prescribed floors. GIDL is zero by
  its field guard. The positive drain makes the forward diode limit
  irrelevant since the saturation current is nonnegative. The normalized
  source is tied to zero. Its omitted currents and charges do not enter
  a wire equation, and its forward diode test is trivial. Every clipped
  exponential used by the wire equations is either on a proved constant
  branch or has argument strictly between −34 and 34. A straddling
  interval aborts. No tiny current jump is silently differentiated.

The domain checks also certify positive determinant for every interval
matrix Qx used below. In particular the charge differential equation is
locally the smooth ODE x' = B F, B = Qx⁻¹. This proves local existence,
uniqueness, and differentiable dependence on initial data and parameters
by the usual ODE theorems. Equivalently, a continuous solution of the
integrated charge equation is locally differentiable by the inverse
function theorem. No global injectivity of Q is needed.

## A single sector

Use x₀ = s rising, with s the exact binary64 value of 0.085. This
fixed section is independent of p. The section coordinates are x₁,x₂.
Follow the solution to x₂ = s rising and reorder to (x₂,x₀,x₁). Write
G for the resulting two-dimensional map and τ for the flight time.
The equations commute with this reordering. All three sectors therefore
use the same map. This does not assume that arbitrary solutions are
rotating waves.

[flow.hpp](flow.hpp) certifies a set of initial values and parameters,
a candidate duration H, and n equal time intervals h=H/n. For each step
there are two distinct objects, the family of true solutions and a
reference point c (a triple of doubles). All the following assertions
are propagated by induction starting with the exact center of the
section rectangle. Arithmetic details are in [ARITHMETIC.md](ARITHMETIC.md).

1. **Tube.** Enclose the starting states and c by a box A. Exhibit a
   box U with A + [0,h] B(U)F(U) strictly inside U. By integration up to
   a hypothetical first exit, all solutions stay inside U. Compact
   containment in the smooth domain gives continuation through the step.
   This includes the local solution restarted at c at center parameters.
   Only the tested inclusion matters, not the predictor used to find U.
2. **Local step at c.** In ordinary Taylor coefficients, the order k
   term of Q is Qx x[k] + q[k], with q[k] obtained by setting x[k]=0.
   Thus x[k]=B(F[k−1]/k − q[k]). Take orders 1–3 at c with center
   parameters. Add h⁴ times order 4 on U for that same restart. The
   series evaluator uses the center parameters. Its inverse Jacobian
   and first velocity coefficient may use the wider parameter box.
   Only the center restart requires a Taylor bound. Taylor's theorem,
   separately for each component, puts the endpoint
   in loc. Take c' at the computed midpoint. Check loc lies inside U.
   The charge defect of this restart relative to c' belongs to
   Qx(U)(loc−c') by the mean value formula.
3. **Charge error.** Track z=Q(x_center,p_center)−Q(c,p_center).
   Within one step, compare the true center to the restart. The difference
   of their charges solves a homogeneous linear equation with coefficient
   A(t) in J = Fx(U) B(U). Indeed it is the average Fx along their segment
   times the inverse of the average Qx. The interval inverse encloses that
   inverse as well. Apply the homogeneous propagator to the old error
   and add the local charge defect at the end.
4. **Variations.** Track variations w of total charge, initially
   Qx δx + Qp δp. Since δx(t) = B(w−Qp δp),

       w' = J(t) w + E(t) δp,    J(t)=Fx B,    E(t)=Fp−J(t) Qp.

   The same interval J serves here. The parameter columns start with
   Qp, including the reflected p terminals. Apply B and subtract the
   Qp contribution at the destination to recover voltage variations.
   At step end the center voltage error is in B(U) z, by the segment
   argument again. Add the interval action of all voltage variations
   on the initial deviations, by the mean value formula in the full
   initial and parameter rectangle. This produces the next starting
   enclosure. The derivative ranges already apply to that entire
   rectangle by step 1, so this use of the derivatives is noncircular.

### Transport calculation

For interval step length h, put A=hJ and r=‖A‖∞ < 1/2. The ordered
iterated integrals for a time-varying linear equation are enclosed by
interval products with independent occurrences of J, multiplied by the
simplex volumes. This follows by expanding each entry as sums of products
under the integrals, or by successive substitutions into the integral
equation. Bound positive or negative h by rescaling the integration
variable to [0,1]. Define

    K = I + A/2! + A²/3! + ... + A⁵/6! + tail,
    |tail_ij| ≤ r⁶ / (7! (1−r/8)).

Then I+KA encloses the homogeneous map and h K E the response to a
constant parameter increment. The powers denote interval products.
The bound on the tail follows from the geometric majorant for subsequent
ratios, and the resulting series converges absolutely. Binary grouping
of consecutive affine products limits interval overestimation. Only a
logarithmic number of groups is stored. The extra error column is used
only for charge defects.

### The event really is a first crossing

The initial signs are x₁>s and x₂<s. On every tube, x₀>s or x₀'>0,
x₁ stays strictly on one side or x₁'<0, and x₂<s or x₂'>0. Over a
symmetric interval of radius w about H the checker certifies a fresh
tube, x₀>s, x₁<s, x₂'>0. It checks w < H/10 and

    (s−x₂(H))/x₂'(tube) ⊂ (−w,w).

Integration to the endpoints and the intermediate value theorem give a
unique crossing there. These tests also exclude any other rising hit
between the initial and final hits on any wire. For the center residual,
use the center charge error at H, transformed by B on the new tube.
Bound travel from H to the hit by the velocity there. For derivatives,
propagate the charge variations to the interval of possible hit times
as fixed-time variations. With D denoting any one such voltage variation
at the hit and b the velocity there, implicit differentiation gives

    δτ = −D₂/b₂,      δG = (D₀,D₁) + (b₀,b₁) δτ.

These are the three rows exported as hex endpoints, time first, then
two section coordinates. Column groups are the residual relative to H
or the section center, derivatives in the two section coordinates, and
derivatives in V and θ.

## Fixed point, convergence and sensitivities

Use weighted maximum norm with weights r,s₂ the two section radii.
For clarity let M, N enclose G's section and parameter derivatives,
e enclose the residual G(c,p₀)−c, and let ρ be the two parameter
half-widths. [finish.py](finish.py) verifies in rational arithmetic

    |e| + |N|ρ + |M| (r,s₂)ᵀ < (r,s₂)ᵀ

entry by entry, using the maximum absolute endpoint of each interval.
This proves a strict self-map and a weighted row-sum bound k<1 on the
Lipschitz constant for each fixed p. The section rectangle is complete.
Banach's theorem gives a unique fixed point a(p). After j applications
the weighted distance to a(p) is at most 2 k^j. Every iterate of
positive order is also a contraction
with the same fixed point. In particular a three-sector return cannot
have a different fixed point or a longer cycle.

Starting at a(p), three flights return to a(p) by permutation symmetry. They have
the same duration and the first rising return of wire 0 occurs at the
third endpoint. The **least** period is therefore 3τ(a(p),p).
Every solution starting in the section rectangle converges to this
orbit. More precisely the flight time errors from the fixed flight
are summable, since τ is Lipschitz on the compact section and section
distances decay geometrically. Subtract the limiting sum as a time
shift. Uniform continuous dependence up to each return, including the
small extensions at its endpoints, then gives convergence at all
intermediate times. The same argument and transversality on the
interior imply orbital stability. A sufficiently short flow of the
section interior sweeps an open set by the inverse function theorem.
Any periodic trajectory intersecting the section rectangle must be
this orbit, since it converges to it and its own image is periodic.
This gives local uniqueness up to time translation even without
assuming any symmetry of a competing orbit.

The fixed point is strictly interior. Since I−Gₓ is invertible, the
implicit function theorem gives a differentiable branch locally, and
uniqueness joins the local branches across the rectangle. This also
gives derivatives by local extension at the boundary. Write L and D
for the time row's section and parameter derivatives. Interval inversion
of the 2 by 2 matrix gives

    a(p₀)−c ∈ (I−M)⁻¹ e,
    period(p₀) ∈ 3 (H + time residual + L (I−M)⁻¹ e),
    period_p ∈ 3 (D + L (I−M)⁻¹ N).

The first line uses the **average** section Jacobian between c and
a(p₀). Each entry lies in M. The last uses the ordinary Jacobian at
the fixed point. The replay checks that the determinant interval
excludes zero. All event data are exact binary64 rationals at this
stage. For the stated decimal center a small parameter displacement
is covered by the derivative bounds. Integration of the derivatives
also gives a first enclosure for the whole box.

Both partials are strictly negative. Thus the shortest period occurs
at the high/high corner and the longest at low/low. For each we repeat
the proof around its own approximate fixed point. Verify containment
of the smaller section rectangle in the main one and inclusion of the
decimal parameter pair in the smaller parameter box. At that pair
the two results refer to the same orbit by uniqueness. Taking the
outer two endpoints yields the tighter uniform interval. The inner
two endpoints bound how much further any uniform interval could
possibly shrink.

## From a volume of starts, and what the time bound buys

[entry.cpp](entry.cpp) reuses the event enclosure four times. The first
starting box has three independent voltage deviations, including the
first wire. Its rounded-in statement in mV is [74.990,75.010] ×
[129.980,130.020] × [2.990,3.010]. The checked radii have 1 nV of
additional slack for decimal conversion. On this flight x₀ need not
start at s. We seek only the rise of x₂ to s. The same tests prove
existence and uniqueness of that hit. The row for each output coordinate
is the center displacement plus the interval derivative applied to
**all three** input deviations and both parameter deviations.
Relabel, take the midpoint of each output interval, bound its radius by
outward subtraction and repeat with x₀=s. H is proposed by a numerical
run, then the entire trajectory is enclosed. The final two intervals
lie strictly within the main section bounds. We can drop correlations
between successive flights because each check is uniform over the same
parameters. The sum of flight times encloses a time of entry, not
necessarily the first. The [entry log](results/entry.txt) records it.

For a section start let t_N be the time of the Nth subsequent upward
crossing on the initial wire, t_0=0. At each fixed p let P be the
true least period. If r₁,r₂ denote the section radii, put
B=|L₁|r₁+|L₂|r₂ (upper endpoints in magnitude). In weighted norm B
bounds the Lipschitz constant of the flight time. The jth flight,
counting from zero, differs from P/3 by at most 2 B k^j. Therefore

    |t_N − NP| ≤ 2 B (1 − k^(3N))/(1−k) < 88.2 ps.

The positive lower bound H−w on each duration excludes accumulation
of infinitely many events in finite time. This estimate is uniform in N
for each fixed parameter pair. From the twelfth full return onward the analogous
tail bound gains k^36. Thus any exact 24-period mean beginning at or
after that return is within 10⁻¹⁸ ps of P. Warmup bias in the exact ODE
cannot explain the observed misses. For a printed period q, the time
obtained by repeating q a thousand times differs from the true thousandth
return by a value enclosed by 1000(q−P) ± 88.2 ps. See [the rational
calculation](phase.py). This concerns a repeated prediction. It does not
assert a particular accumulated error in a fresh thousand-cycle solver run.

### Design search and parameter scope

The first candidate used one n and two p fingers with the same load.
The broad interval evaluation at 170 mV and 0 °C hit the lower
exponential cutoff guard at zero-based step 571 of 1,024. A numerical
trial at −5 °C was also explored. We changed the parallel counts and
kept the original center, section and load. Only the final two n,
three p design is certified. The flip-flop example's temperature sweep
started at 0 °C. We evaluate its formulas down to −0.004 °C here, and
far below its supply sweep. The proof checks the formula domains on
this new tube. It does not extend the flip-flop result.
