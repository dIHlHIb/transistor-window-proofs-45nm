# External terminal bounds

See the [published derivation](https://github.com/dIHlHIb/transistor-window-proofs-45nm/blob/main/REVIEW.md)
for the direct range operations and scalar reductions in
[finger.hpp](finger.hpp). Use the physical boundary in [METHOD.md](METHOD.md).
Every call requests one signed charge or conductive inflow upper bound
over a closed rectangle in normalized D,G,S and temperature. Ramps use
the two time endpoints clipped to the slew, multiplied by the supply
interval and rounded out to mV. A complementary ramp is computed with
the complementary time fraction. When a node's reference rail is the
device body the coordinate is exact up to sign. Otherwise use interval
addition or subtraction with supply. Shift the gate after reflection,
reversing the shift interval for p. Ignoring shared voltage, temperature
and shift correlations between calls is conservative.

[oracle.cpp](oracle.cpp) considers both closed D/S orientations. It
clips each box to coordinate projections of the corresponding exchange
half. It cuts at shared midpoints, testing both children. Empty exchange
pieces can be dropped. Joint convex hulls at branch ties satisfy each
linear functional if their endpoints do. Corners in ordinary floating
point set a target precision only. If an interval upper endpoint exceeds
the target and the current accepted maximum, the algorithm tries finer
boxes. At the precision budget it can accept a larger **interval**
upper endpoint. The returned integer is the ceiling of the largest
accepted endpoint, after outward scaling. A domain exception requires
subdivision or refusal. The recursion limit, nonfinite result, empty
overall cover or excess visits fail closed.

[term.py](term.py) applies these reductions before compilation.

* When both channel endpoints are in a sum, cancel the equal and opposite
  transport currents. Keep impact current and terminal corrections.
  Physical gate terms are stamped separately, even if their node is
  in the sum.
* For positive s and f, s log(1+exp(f x/s)) is increasing in x and
  nondecreasing in s. Its s derivative is binary entropy in natural
  units at the logistic probability. Pair the endpoints for this
  numerator only.
* The dimensionless saturation fraction r solves
  r=(1−r)(y+j(2−r)), with y=AE/w and j=Az. The right side decreases
  to zero and the root is in (0,1). The dimensional root t=r w/A
  obeys t=(1−At/w)(E+w z(2−At/w)). On its physical interval increasing
  E, w, z or decreasing A raises the right side at fixed t and cannot
  shrink the interval. This justifies the paired endpoints.
* With effective drop d, k=W C(u) u/L, h=1/μ, j=1/(2 velocity L),
  b=A/(2w) and resistance R, let D(d)=h+jd+Rk(1−bd).
  The channel product f(d)=dk(1−bd)/D(d). At the binary64 interval
  center o, direct expansion gives

      f(d)=f(o)+(d−o)[k(1−b(d+o))−f(o)(j−Rkb)]/D(d).

  Intersect this enclosure with the direct one. Only the actual d uses
  1−bd in [1/2,1] from 0≤d≤t≤w/A. The centroid capacitance increases
  with positive u.

## Arithmetic premises

Trust binary64 nearest-even basic operations, gradual underflow, correctly
rounded square root, conventional decimal conversion, binary scaling,
the compiler and the reduction identities. No reassociation or fused
contraction. Use the pinned card values as exact binary64. [ranges.hpp](ranges.hpp)
widens ordinary rounded endpoints r by 8u |r| + 10⁻²⁸⁰ with u=2⁻⁵³.
For exp it uses a degree-12 polynomial after division by 4096, then 12
squarings and relative padding 3×10⁻¹¹. For log it uses mantissa reduction
and the odd series through degree 35, with absolute padding 2×10⁻¹².
Small log1p uses a separate relative allowance. Small atan uses interval
terms through degree 19. Run [errors.py](errors.py) for rational checks
of the stated budgets. These checks and the kernel assume the analysis
and faithful implementation described above. Downstream integer proof
comparisons use unbounded Python integers. Lean does not verify C++,
Python, the terminal calculus or the continuous physical premises.
