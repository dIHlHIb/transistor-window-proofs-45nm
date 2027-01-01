# What failed in simulation

A timing triple (S,H,L) is in ps. Demand the chosen input rail from
−S through H. Test Q at L and at every later solver sample through 100.
A positive margin means success on this finite trace. In mV this is the
minimum of 200−Q for bit 0 and Q−800 for bit 1. One failing sample gives
a numerical miss. It need not be a wrong final bit. A late transition or a voltage
in the indeterminate band can suffice. Numerical integration error remains possible.

## Experiments

The central promise is (62,6,90). Sweep one of S, H or L at a time,
keeping the other two at their promised values. A negative H means
D may leave before the clock midpoint. In the joint sweep set
(S,H)=(62+x,6+x) with L=90. The table uses d=−x. Decreasing x weakens the
stable-data obligation. The distance to (62,6) is the larger absolute
coordinate change. Any failure inside distance d satisfying the data window is
also admissible at (62−d,6−d), since that window is contained in the
original one. This reduction applies to arbitrary legal waveforms.
Here d is small enough that the reduced window is nonempty.
A finite search using a restricted waveform family cannot certify the
globally closest witness. The distance describes the witnesses found.
It does not prove that any smaller relaxation is safe.

The data waveform starts at the opposite rail, ramps to the chosen
rail in a ps, arriving at −S, and starts a b ps ramp back at H. The
eight corners are the two supplies, two temperatures and common low
or common high loads, all offsets zero. Index = 4 times the supply bit
plus 2 times the temperature bit plus the load bit. Both data values
are tested at every corner. Use a=b=0.125 and initialize X,K,Q at the
opposite bit and M,Y,B at the chosen bit. At each ramp duration the 21 ps control
keeps the other conditions fixed and changes only the gate shifts.
For linear full swings, a 50% data crossing would occur at −S−a/2
on arrival and H+b/2 on departure. Arbitrary allowed continuous D
need not have identifiable single crossings.

[search.py](search.py) uses seed 451231. It bisects local crossings for
all 16 traces, then starts separately for each data value from the
most adverse margin among 8 corners and 48 additional candidates.
Those candidates include independent interior and endpoint choices.
The two coordinate passes try each physical axis at its endpoints,
and the two slew durations at several settings from 0.0625 to 12 ps.
A timing bisection separates the passes. Retain the worse of the two
bit finalists and try 40 random local perturbations. Ten further probes
test the provisional passing side through the promised timing. These
tests do not assume or establish global monotonicity.

[confirm.py](confirm.py) seeks a local failed point on a 1 fs grid and
a nearby pass. It requires both methods at maximum steps 0.0625 and
0.03125 ps to agree on each sign, and records the 0.125 ps results
even when those disagree. [detail.py](detail.py) rechecks 0.1 ps further
on both sides, the worst coarse corner, and the 21 ps control.
[fine.py](fine.py) halves the step twice more and tests rounded corner
brackets, one failing trace on the left and all 16 passing on the right,
with two methods at 0.0625 ps. It also repeats the control with 2 ps data
edges. [closer.py](closer.py) explores the nearly vertical hold boundary
using both adverse settings and up to 24 combinations of arrival and
departure slews per sweep, including a 0.001 ps ramp. The ideal input
driver permits such short ramps. They can be physically unrealistic.
[late.py](late.py) prints Q at L and at 100 ps for the four reported
failures and for slightly larger relaxations of the same inputs, which
separates a late output from a wrong bit. Its output is
[late.log](results/late.log).
The separate 0.1 ps checks and slower control help assess sensitivity.

## Two numerical calculations

* [rk.cpp](rk.cpp) stamps the circuit explicitly with the upstream
  automatic differentiation model. It solves the coupled six-node
  charge Jacobian system including input slopes, then uses classical
  fourth-order Runge–Kutta.
* [trap.cpp](trap.cpp) stamps from the JSON netlist and scalar comparison
  equations. It integrates terminal **charge increments** with implicit
  trapezoids and a secant iteration for the nonlinear residual. The trapezoid solver uses the scalar version of the device equations. At the small length-correction cutoff it keeps the smooth branch described in INTERVALS.md. The two numerical calculations
  use different device implementations, stamp construction and integration
  methods but share input conventions and the comparison deck.

[sim.py](sim.py) puts step boundaries at all drive breakpoints, observation
start and end. Each data ramp gets at least max(16,ceil(2/h)) substeps
at step limit h ps. In a pilot run omitted here, the two methods disagreed on a fast transition that used only one step. The supplied search code subdivides every data ramp and takes no pilot measurements as inputs. Very near loss of capture, apparently
small solver differences can become large final voltage differences.
The displayed femtosecond digits identify repeatable inputs. They are
not an accuracy guarantee on a physical threshold.

## Reading the records

In [search.json](results/search.json), input = [bit,z,[a,b]].
The 36 components of z are mapped linearly from [0,1] onto V,
temperature, six launches, six shunts and the 22 physical voltage
shifts. Use X,M,K,Y,Q,B order and expand each group in cell.json in
file order. The physical array uses V, °C, V, fF and V respectively.
Corner rows contain the lower and upper probe, bit and index.
Each `cumulative` value counts calls to `search.test` through the end of that search, including confirmations of earlier searches in the same run. It excludes the current search’s confirmation.
In [confirmed.json](results/confirmed.json), times are ordered S,H,L,
and margin pairs are RK then trapezoids in mV. See also
[detail.json](results/detail.json), [fine.json](results/fine.json)
and [closer.json](results/closer.json).
