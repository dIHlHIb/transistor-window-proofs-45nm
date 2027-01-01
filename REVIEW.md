# Independent review of the five windows

**No bound or voltage window was refuted under the specified comparison
law.** The second interval program covered every requested cell. It
relies on the [same real equations](METHOD.md), a separate implementation
and ordinary floating-point assumptions. The simulations below are
attempts to find counterexamples. Neither program establishes existence
of a solution or a guarantee for the default card.

## Rechecking the terminal inequalities

The raw input from the [public mirror](ORIGIN.md) matched both the reference
file digest and the digest of the 95 selected pairs. The independent reader
now takes 96 pairs, these 95 and cgidl, and checks the file digest and the
digest of the 96. No other card fields enter this computation. The two terminal
evaluators share the mathematical specification, parameter names and
geometry. The second evaluator imports no code from the first.

| Signed upper limits | Tape rows | Distinct requests | Missed or unresolved |
|---|---:|---:|---:|
| Conductive inflow | 2,416 | 1,292 | 0 |
| Terminal charge | 4,988 | 3,417 | 0 |

A key consists of temperature endpoints, polarity, physical pin, sign,
quantity, then the D, G and S endpoints in mV. It includes the gate shift.
A finer subdivision budget changes the answer but leaves this question
unchanged. [prepare.py](review/prepare.py) takes the minimum of all upper
limits on the same key. [cover.cpp](review/cover.cpp) works from the
entire input rectangle for each key, including both temperature endpoints
and every intermediate temperature. It cuts each closed exchange half
to its coordinate projections, and uses the corresponding physical
junctions, channel orientation and partition. At equality both halves
contribute. Linear signed bounds survive taking convex combinations.
Every split uses a common endpoint. An arithmetic failure requires further
subdivision. A missing half with feasible inputs, a lost row, an unresolved
box or an excessive upper endpoint cannot pass the receipt check.

The program evaluated full D, G and S tuples, using 517,580 visits and
259,742 accepted pieces. It recomputes body bias from the lower potential,
includes gate and source charge, verifies the positive substrate and oxide
arguments, checks the body and bulk branches, and checks the diode limits.
The [receipt check](review/receipts.py) compares each final outward
endpoint as an exact dyadic fraction with every matching integer limit.
The nearest upper endpoints were as follows. These are distances between
bounds, with no implication for physical noise margin.

* Request 3814, p drain inflow at 65–70 °C. Normalized D is 1070–1200,
  G is −25–1055 and S is −135–125 mV. The second upper endpoint was
  −1.000018492483927 micro-mA against −1 micro-mA. The gap was about
  1.85 × 10⁻¹¹ mA.
* Request 2241, negative n drain charge at 40–45 °C. D is −52, G is
  745–1190 and S is 0 mV. The second upper endpoint was
  829854.995630913 micro-fC against 829855 micro-fC. The gap was about
  4.37 × 10⁻⁹ fC.

A separate sweep in point mode tested 620,432 values, counting repetitions.
It used the 16 corners, 64 interior draws and, where possible, ties and
one-sided probes 10⁻⁹ V away. The smallest observed current gap was
1.18 × 10⁻¹⁰ mA in request 1182, at 25 °C and D,G,S = 1115,1055,1165 mV.
The smallest observed charge gap was 2.83 × 10⁻⁶ fC.
As a transcription check, [cross.cpp](review/cross.cpp) compared the
independent scalar tuple with the original single-bias interval tuple on
the 18 temperature boundaries, at eight bias corners and their center.
All [269,244 comparisons](review/data/cross.log) were inside. These
point tests have no role in the interval acceptances.

## Why the second enclosure works

[finger.hpp](review/finger.hpp) uses direct range substitution with
monotone scalar subexpressions. There are no interval derivatives,
tangent planes or simulated extrema in this calculation. The endpoint
helper `inc` moves only its explicit arguments, keeping captured
coefficients as intervals. The following facts justify the reductions.

* Each smoothed body limit and the smoothed flat-band expressions have
  slopes of the form (1 ± x/√(x²+c))/2 for positive c. For poly depletion,
  writing the excess as a ≥ 0 and the positive scale as k, the unsmoothed
  loss is k(√(1+2a/k)−1)²/2. Its slope lies in [0,1], as does the
  subsequent smoothing slope. The net gate potential is increasing.
  The accumulation thickness increases with its exponential argument.
* Junction charge increases with voltage. At nonnegative bias it is
  capacitance times the integral from 0 to bias of (1+x/P)^(−m).
  The integrand increases with positive potential P. At negative bias
  the quadratic has the same derivative sign in P. The overlap correction
  subtracts a term whose derivative lies between 0 and the extra overlap
  coefficient. The fixed fringe and base overlap make the result increasing.
* With d the nonnegative drain difference, a positive saturation scale h
  and smoothing δ, the effective drop w is the smaller root of
  w²−(h+d+δ)w+hd = 0. It lies in [0,min(d,h)]. The partials in d and h
  are respectively (h−w) and (d−w) divided by the positive discriminant
  root. Both are at most one. Thus d−w increases in d and decreases in h.
  The fraction w/h increases in d and decreases in h, also seen from
  the denominator h+d+δ+√((h−d−δ)²+4δh).
* With y = 1−w/h the intrinsic source and drain weights have numerators
  6+12y+8y²+4y³ and 4+8y+12y²+6y³ over 15(1+y)². Their derivatives
  have nonnegative numerators on [0,1]. Their sum gives the unit weight.
  Both weights are 1/2 at exchange. The physical junctions stay at their
  own pins through exchange.
* For the current saturation solve, let A denote the bulk factor,
  E the field-length product, W the overdrive plus twice the thermal
  voltage and Z the velocity-resistance product. Set y=AE/W and j=AZ.
  The normalized smaller root f solves
  jf²−(1+y+3j)f+y+2j=0 and lies in (0,1). Its partials have numerators
  1−f and (1−f)(2−f) over the positive discriminant root. This also
  gives the lower bound 1/2 used in the conductance factor.
  Conductance divided by one plus its product with resistance is
  increasing in conductance. The length modulation term log(1+cx)/c
  increases in x and decreases in positive c by integrating 1/(1+ct).
  Both small-current choices are enclosed at and below the cutoff.
* The tunnel partition numerators before regularization are integrals
  of t exp(−t) and (d−t) exp(−t) from 0 to d, here the effective drop.
  Division by d² gives values between exp(−d)/2 and 1/2. The added
  numerator and denominator constants average these with 1/2, including
  the zero-drop limit. The two fractions sum to the gate term.
  The positive junction cubic divided by itself plus a positive constant
  is increasing. Exponential cutoffs include both limits at ties.

### Arithmetic assumptions

[ranges.hpp](review/ranges.hpp) assumes finite nearest-even IEEE binary64
basics, correctly rounded square root, gradual underflow, conventional
decimal conversion, exact binary exponent manipulation, no contraction
and no fast math. The card values are exact binary64 inputs. Real decimal
constants get padding. After a basic endpoint operation with rounded
result r, the program adds or subtracts 8u|r| + 10⁻²⁸⁰ with u = 2⁻⁵³.
Even allowing for rounding this padding and the final addition, the
relative allowance exceeds the two roundings. The absolute term dominates
all subnormal rounding. Invalid ranges require splitting or refusal.

For exp, divide by 4096, use degree 12 on |x| < 0.1 and square 12 times.
Horner values stay below 2, with absolute rounding error below 12u per
stage. Add 2(0.1)¹³/13! for the tail. The reduced exponential exceeds
0.9. Propagate the relative error through 4096 factors and 4095 product
roundings using (1−sum of errors)⁻¹ as an upper bound for inflation.
For original |x| < 400 the resulting relative allowance is below
2 × 10⁻¹¹, inside the implemented 3 × 10⁻¹¹.

For log, reduce the mantissa to [0.75,1.5) and use the odd atanh series
through degree 35 at z = (m−1)/(m+1). For small log(1+x) use x/(2+x)
directly. In both cases |z| ≤ 0.2. After extracting 2z the tail is at
most 0.2³⁶/(37(1−0.2²)). Horner values stay below 2. Allow 16u per
stage including rounded coefficients, and another 16u for argument
reduction and final scaling. The reduced error is below 10⁻¹³ relative
away from underflow. Small log(1+x) uses twice that allowance plus
10⁻²⁸⁰. Including the rounded exponent multiple of log 2 and addition
costs less than 10⁻¹² absolute, inside the 2 × 10⁻¹² padding. Small atan
uses alternating interval terms through degree 19 and a tail below 10⁻²⁴.
[errors.py](review/errors.py) checks the budget inequalities with fractions.
The mapping from formulas to code and these rounding arguments require
review outside Lean.

## What the comparison permits during an edge

The first contact is taken over both signs of every dynamic node together.
Through contact the other nodes may use their closed outer ranges. On the
suffix from the last inner contact the tested node stays in its wall
layer. Total terminal charge at the two endpoints includes the displacement
from the input ramp. Gate leakage enters the integrated current. There is
no step that clips a node to the supply or resets it at ramp end.

| Circuit | Guaranteed outer range in mV from launch | Largest sampled excursion outside the rails |
|---|---|---:|
| Inverter | −165 < Y < 1200 | 16.86 mV above |
| NAND2 | −235 < Y < 1200 and −135 < X < 125 | 11.89 mV above |
| NOR2 | −235 < V−Y < 1200 and −135 < V−X < 125 | 12.02 mV below |
| Transfer | −160 < V−Y < 1200 | none observed |
| Read | −172 < L < 244, −135 < V−H < 200, −265 < BL < 1170, −207 < V−BH < 110 | 7.65 mV above |

For NAND the six rail fingers constrain X while the other n device uses
X as its physical source. For NOR, X initially uses the full reflected
guard. Only after the output cap of 248 mV by 178.697 ps may the X stage
start at the corresponding band deadline. It tightens V−X to below 84 mV
by 200.579 ps. The last output stage can then use that source cap. This
gives V−Y < 170 mV by 241.185 ps, hence Y > 800 mV even at 970 mV supply.
The tightest return wall is the preceding 235 to 248 mV step at 70–75 °C.
The shunt gains 0.312 fC, the terminal debit is at most 0.233114 fC and
the signed flow is negative, leaving 0.078886 fC. No internal potential
is assumed monotone.

The read stamps L and H both as channel terminals and as opposite gates.
For example the L balance includes six n drains, one p drain, the gates
of the opposite n and two p fingers, and the access source. Parallel
counts multiply one-finger bounds, valid for independently shifted fingers.
The early control range is the entire rail sweep at both charge endpoints.
Ideal voltage sources take the current at their own driven pins.

## Counterexample search

[attack.py](review/attack.py) parses the five decks separately. It tests
96 endpoint trials and 64 seeded interior trials per circuit. Some
endpoint combinations repeat.
Initial voltages, shunts and individual offsets vary, with deliberately
adverse sign patterns among the corners. The slowest sampled case is a
witness choice. No claim of global worst case follows.

[transient.cpp](review/transient.cpp) solves implicit trapezoidal steps
in total charge, with an inverse secant iteration starting from the
inverse shunts. The accepted per-node residual is below 2 × 10⁻¹¹ fC.
Both 0.5 and 0.25 ps grids include every window endpoint and ramp corner.
All 800 pairs met the original windows. The largest change in a sampled
window margin was 0.00619 mV rounded up. This is a convergence observation,
with no validated error bound.

| Circuit | Least original margin at 0.25 ps, mV | Earlier start, ps | Margin, mV | Higher maximum load, fF | Margin, mV |
|---|---:|---:|---:|---:|---:|
| Inverter | 199.831 | 30 | −3.777 | 78 | −2.282 |
| NAND2 | 199.935 | 45 | −1.390 | 136 | −1.317 |
| NOR2 | 169.363 | 85 | −2.962 | 107 | −2.856 |
| Transfer | 168.304 | 46 | −3.432 | 76 | −1.173 |
| Read | 119.712 | 41 | −4.410 | 327 | −0.190 |

Each edit changes only one field. The timed node is Y or BL. The load
edit keeps the original window. The read's minimum original margin is
on BH. Its L, H and BL minima were 245.091, 265.000 and 634.677 mV.
The original windows have substantial timing slack, so a failing load can
be many fF above the original maximum. At the selected trial the edited
query failed at its start on both 0.125 and 0.0625 ps grids. Moving the
start one ps later or lowering the load one fF made the respective point
pass. The table reports the finer grid. This brackets a numerical crossing
for each witness only.

[All ten fresh proof runs](review/data/refusals.log) returned UNKNOWN
at readout in the first temperature band with the original plans.
Separately the unchanged device requests permitted [170 individual
band tests](review/receipts.py) without relying on file hash rejection.
All failed at the intended test. The first proof failure need not be in
the same temperature band as the violating trajectory.

### Simulator sensitivity

[spice.py](review/spice.py) runs ngspice 47 on the raw reference file
with no model overrides. DC voltage sources impose the offsets while
retaining the load of each gate. The solver constrains dynamic launch
voltages with .ic and initializes internal model nodes at the operating
point. An initial read test with UIC and tighter solver tolerances stopped
at a timestep error. The final suite used constrained initialization,
trapezoidal integration, relative tolerance 10⁻⁵ and maximum steps
0.25 and 0.125 ps throughout. The driver measures extrema and interpolated
endpoints and includes the specified launch at zero.

All 61 original settings, including 20 interior settings, passed on
both grids. The smallest original margin was 120.775 mV. All ten edited
cases failed on both grids. The edited read with 327 fF on BL missed by
0.210 mV on the finer grid. Different charge, resistance and leakage
equations make this a model sensitivity check.

## Reproduction and scope

[Commands and receipt formats](review/README.md) · [Original results](RESULTS.md)
· [Proof boundary](METHOD.md). No Lean executable was available to this
review. The comparison source, exported arithmetic and supplied logs
were inspected. Lean results are credited to the original run.
The review software and text were written by AI systems.
