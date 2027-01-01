# What was tried

See also [the recomputation by a second AI system](REVIEW.md).

The [frozen plan](BEFORE.md) precedes any measurement. It leaves the
cell construction, shunts, refinement, examples and parameter ranges
open. This is a circuit designed with the benefit of seeing results.
No claim of a blind prediction or independent evaluation. The
1.5 threshold, every-input quantifier, indefinite hold and requirement
of strict separation from both single-pin entries were kept.

## What changed

* Early attempts used equal 240 fF outputs, a 50 fF midpoint and the
  supplied broad temperature grid. The simple output guard failed at
  the high rail when the internal stack node could also be high. A
  weighted upper sum fixed this. On uniform loads the first repeated
  carry estimates were about 550 ps per stage for the upper bound and
  about 350 ps for the point lower bound. That ratio already exceeded
  1.5 before allowing for the endpoint logic. These are exploratory
  figures, not the final graph proof.
* The final tight test uses the fine grid, 970–975 mV and 80–85 °C,
  with large 960 fF shunts on the two ripple gates in bits 0 through
  30. The smaller last stage uses the pin order needed for the
  case-constrained experiment. The slew range was extended to include
  a slow, 8000 ps simultaneous event after numerical exploration.
  No claim that a fast pair of edges always produces the same effect.
* A draft of the constant-level tests used 240 fF on the partial
  bit-zero carry and on the lower fixed slices in the table test.
  That draft did not prove either lower result. The corrected checks
  use 960 fF for all L sites. [binding.hpp](binding.hpp) now checks
  the physical load, pin order and receiver count against the Lean
  deck. At 4 ps steps its first carry midpoint bound changed from 6536 to 6548 ps.
  The final bound and both comparison gaps survived rechecking.
* The first tree check gave 36520 ps. A trial that kept the earliest
  repeatable enclosure after input bands became constant could not
  establish the steady high or low error on every output. Allowing
  at least 1096 ps of constant input bounds before looking for
  repetition, with separate profiles for each wire, gave 18144 ps.
  The tree's own [slow example](treepoint8.log) then passed the
  factor-1.5 test.
* In the [wide range](WIDE.md), using 60 mV both ways and allowing
  1600 ps per small gate failed at 975–980 mV. The high error budget
  there and on the other eleven bands was relaxed to 68 mV from
  the top of the band, still much tighter than 70% of supply.
  Neither wide bound passes the 1.5 test with these witnesses.

## Checks

* [Lean output](lean.log) includes the axiom reports, physical counts
  and malformed deck tests. The full adder identity is proved for
  arbitrary streams. Both printed graphs are independently topologically
  evaluated on named extremes and 256 deterministic random pairs.
  The acceptance proof in Lean uses neither native_decide nor a new
  axiom. The terminal premises are ordinary hypotheses.
* [Device checks](gridcheck.log) use the second MOS implementation on
  1,320,000 points with tie and box endpoint probes. No sampled escape.
  Every one-dimensional integer query and every canonical range partition
  in the fine grid was checked. [Derivative bounds](regular.log) are
  outward tests over complete voltage covers. Printed decimals there
  are illustrative. The comparison with 12 uses the interval upper
  endpoint before printing.
* [Negative tests](refuse.log) include false voltage progress, a
  wrong duration, invalid grid coverage and caps beyond the guards.
  The separate acceptance pass shares the terminal calculus and the
  projection code with the search. A grid or proof program supplied
  by an untrusted party must not replace the reference sources.
* The ripple carry stays below 70% through 90304 ps with [8 ps steps](early8.log),
  90716 ps with [4 ps steps](early.log), and 90920 ps with
  [2 ps steps](early2.log). All three pass the same ratio test. Each
  is a separate enclosure. No extrapolation in step size is used.
* [Full numerical checks](sim.log) integrate all 1,280 devices and 640
  dynamic nodes simultaneously using floating implicit trapezoids and
  4 ps steps. The [tree check](treefloat.log) reads all 2,146 MOS
  rows and integrates 1,073 dynamic nodes with the same method.
  These use the same point law and a different numerical algorithm
  from the proof. No gate receives a reconstructed internal ramp.

| Simulation case | Event | Half supply, ps | 70%, ps |
|---|---|---:|---:|
| 1 | Both MSBs rise | 5802.002 | 5961.782 |
| 2 | Only A31 rises | 5216.697 | 5385.882 |
| 3 | Only B31 rises | 5244.458 | 5400.092 |
| 0 | Long carry | 105202.881 | 105354.548 |

The first three half times lie in their computed windows. The long
carry high time exceeds the lower bound. In the tree example, sum
bit 31 crosses half supply at 14539.070 ps and 30% at 14667.795 ps,
inside the 13112 to 18144 ps bounds for that low transition. These
are numerical cross-checks,
with no certified accuracy assigned to any of the decimals. The
enclosures come from [mis.cpp](mis.cpp) and [early.cpp](early.cpp).
No supremum is asserted to occur at the chosen points.
