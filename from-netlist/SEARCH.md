# Searching for timing counterexamples

The scores use the predeclared directions. A large U/slow ratio measures
deadline pessimism. A large fast/L ratio measures how early the proof
must allow a crossing. Use both on both levels of every proved deck.
Neither an extremum nor a silicon delay is inferred from a search.

For every deck [search.py](search.py) resets seed 1231. It starts with
96 independent random endpoints and 96 independent continuous draws.
For each level and each objective it takes the two best settings seen
so far and makes two randomized coordinate sweeps. At each coordinate
it compares the present value to both endpoints and the midpoint.
Identical argument tuples use cached times. A candidate contains rail
mV, temperature °C, launch distances mV in node order and gate offsets
mV in MOS order. All shunts are fixed by the deck. The search has
no wall inputs. It is run separately from synthesis.

[transient.cpp](transient.cpp) integrates in total charge with implicit
trapezoids, using inverse secant updates starting from the diagonal
shunts. Each nonlinear solve requires a maximum absolute residual under
2×10⁻¹¹ fC. It uses the direct double version of the published terminal
equations. The search mesh is 0.5 ps, with linear interpolation of the
first sampled straddle. The saved winners are rerun at 0.125 and
0.03125 ps. The scores use the last of these reruns without reoptimizing.
A mesh can miss multiple crossings in a step.

The second program [rk.cpp](rk.cpp) uses a separate implementation from
[the upstream source](SOURCES.md). It differentiates charges, constructs
the coupled node capacitance matrix including gate derivatives and driven
slews, solves for slopes and takes classical fourth-order Runge–Kutta
steps. All meshes land exactly at drive corners. The second solver
checks each retained input at the two finer step sizes. It shares the
input parameter list, encoded pin identifiers and crossing interpolation
with the first. These comparisons are numerical tests. They are not
premises of a proof.

The separate [stress test](stress.py) collects the unique signed device
requests during verification of each first-contact path. In normalized
coordinates [stress.cpp](stress.cpp) checks the second model at 16
corners, eight interior draws with temperatures on an interior grid, and
where feasible at exchange and just to either side. Repetitions in
degenerate dimensions count. A sample above an integer ceiling would
trigger an investigation. The saved slacks are in micro-mA and micro-fC.
No such sample establishes an interval bound.
