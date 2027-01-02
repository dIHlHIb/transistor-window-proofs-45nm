# Arithmetic and trust

The result is a computer-assisted mathematical proof with an external
interval calculation. The analytic argument, the correspondence of
code and equations, the binary floating point implementation and
the compiler are trusted. The simulation has no logical role.

[Ranges](ranges.hpp) and [rational checks](errors.py) come from
the supplied flip-flop material. Use IEEE binary64 nearest-even,
gradual underflow, correctly rounded basic operations and square
root, correct decimal parsing to within one ulp, no fast math,
contraction, excess precision or reassociation. The entry check
tests binary64, rounding mode and a subnormal. It cannot test the
compiler. Decimal physical constants are widened. Algebra on
coefficient fields in the proof uses interval operands (or exact
negation). Midpoints, predictor inflations, the chosen event window
and trial input doubles can be arbitrary proposals. Each inclusion
uses outward intervals. A failed check gives no theorem.

* Endpoints of basic operations are widened by 8u times their
  magnitude plus 10⁻²⁸⁰, u=2⁻⁵³. The allowance covers rounding of
  the operation and the pad itself, including subnormal results.
  Quotients multiply by a widened reciprocal excluding zero.
  Reversed intervals and huge magnitudes fail. Matrix inversion
  uses the adjugate and a positive determinant test.
* Exponential uses x/4096 of magnitude below 0.1, Horner evaluation
  through degree 12 and 12 squarings. Each Horner level propagates
  previous absolute error by at most 0.1 and adds at most 12u plus
  negligible underflow. Bound the omitted tail by
  2(0.1)^13/13!, divide by 0.9 for relative error, then compound
  4096 copies and 4095 rounding errors. The program uses 3·10⁻¹¹
  relative padding.
* For log, frexp gives exact scaling into [0.75,1.5) after adjusting
  the exponent by at most one. Compute 2 atanh((m−1)/(m+1)) by the
  odd series through 35 and add the exponent times log 2. The reduced
  argument has magnitude at most 1/5. The numerator subtraction is
  exact, and division and the denominator addition perturb the ratio
  by at most 3u relatively. On this range the relative condition
  number of atanh is below 1.05. In the Horner evaluation after
  factoring out 2z, the next error is multiplied by at most 0.041,
  and 16u per level covers coefficient, product and addition errors.
  Truncation relative to 2|z| is at most
  |z|^36/(37(1−z²)). The final addition and exponent product are
  covered by the 2·10⁻¹² absolute pad. For log1p on [−.25,.25]
  use z=x/(2+x) and the same series, with 2·10⁻¹³ relative pad
  and 10⁻²⁸⁰ absolute. Underflow in z² or a Horner product has
  negligible absolute effect inside the factored series. For small
  atan the interval alternating polynomial through 19 adds 10⁻²⁴
  absolute for truncation. Host libm transcendental results are
  only used in untrusted point calculations.
* [Series](series.hpp) propagates first partials or Taylor coefficients
  by convolution. Solve y v = u for quotient y and y² = u for a
  square root. Use y' = y u' for exp and u y' = u' for log, with
  u replaced by 1+u for log1p. These are derivatives of the real
  functions. There is no differentiation of an interval algorithm or
  of its numerical approximation. The atan input is constant.
* Hex exported endpoints keep all bits. Python converts them to exact
  rationals and checks the last matrix and width tests, without
  tolerance or decimal rounding. The table of simulator discrepancies
  uses the printed decimals exactly. The widths divide by the lower
  endpoint. The optional Lean part has the scope described in the README.

The elementary error estimates and their applicability to C++ are
external arguments. The short rational script checks the error budgets,
not the compiled object code. Compiling a second way and testing against
the original equations provide diagnostics only.
