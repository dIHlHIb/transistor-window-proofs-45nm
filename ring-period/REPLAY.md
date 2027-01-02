# Reproduction

## Quick arithmetic replay

From this directory, Python 3.10+ standard library suffices.

```sh
python3 -B finish.py
python3 -B compare.py
python3 -B phase.py
python3 -B errors.py
```

The first three read the compact records in [results](results/).
They **trust** the event enclosures. An event file has four lines of ten
hexadecimal floating point values. Line one gives reference V, θ, section
threshold, y and z, flight H, then radii in y, z, V and θ. Lines two
through four correspond to τ, G₁ and G₂. Each contains five closed pairs
as described in [METHOD.md](METHOD.md). Simulation output values are
nominal numerical results. There is no assumption of statistical variation.

## Full independent reproduction from coefficients

Use a C++17 compiler with the floating point settings in
[ARITHMETIC.md](ARITHMETIC.md) and Python as above. Choose an empty
writable directory outside this package. On the original machine all
runs used the serialized job wrapper. Set HEAVY to its absolute path
if required locally. No external service is needed.

```sh
export BUILD=/path/to/new-directory
export CARD=/path/to/external/45nm_HP.pm
# Optional
export LEAN=/path/to/lean
sh replay.sh
```

Supply an external 45 nm HP PTM file with all 95 fields for each polarity.
The reader checks the ordered name and binary64 value digest. Those fields,
the stated geometry and the specified equations define the target.
Generated headers stay in BUILD. The quick replay needs neither a card
nor network access.

[replay.sh](replay.sh) checks coefficients, prepares the general device
for simulation, checks scalar arithmetic budgets, builds the interval
evaluator and runs the three calculations in [cases.txt](cases.txt).
Every line after the name is y, z, H, section radii, step count, parameter
radii, rail and temperature. All radii are positive. The exact tests in
[finish.py](finish.py) then check contraction, strict inclusion, parameter
coverage, time bounds, both derivative signs and corner identity. The
program also runs deliberate mutations, generates the integer proof,
checks Lean when enabled, verifies the launch box, challenges the
specialization and simulates the ring. A failure is inconclusive.
Slightly different proposals or endpoint bits are possible with a
different compiler. Check the bounds it actually emits.

To check only the formal portion with Lean 4.19 and Std, without
building C++ or downloading libraries, create an empty scratch directory
and run from here with BUILD set to its absolute name.

```sh
export LEAN_PATH="$BUILD" LEAN_NUM_THREADS=1
python3 -B export.py results > "$BUILD/Numbers.lean"
lean -j1 -o "$BUILD/Return.olean" Return.lean
lean -j1 "$BUILD/Numbers.lean"
```

### Meaning of the conditional Lean theorems

[Return.lean](Return.lean) uses a type X for a nonempty closed section.
Interpret near n as weighted distance ≤ 2·2⁻ⁿ. Its completeness field
is the closed-ball form of completeness. For a sequence whose tail from
n has diameter at most that number, pass to the limit of the second
argument to keep the same bound. The other fields follow from separation,
the diameter bound and the triangle inequality. For a self-map improving
nearness by one level the kernel proof constructs a fixed point from the
iterates, proves convergence with a rate and excludes every other point
fixed by any positive iterate. In particular this covers the third iterate.

[export.py](export.py) rounds the weighted row sums and the normalized
residual bounds including parameter variation up in units of 10⁻⁶.
The type of f already assumes a self-map. The bridge must supply the
connection from these tests to contraction for the given near relation.
It remains external to show that the real circuit has a return there
and that its image lies in the section.
For any section fixed point at the specified decimal parameters use
y,z = ceilings of absolute displacements in 10⁻¹⁵ V and t = floor
of three times the transit in 10⁻⁶ ps. Absolute derivative bounds for
the two voltage rows are rounded up in millionths. Add one displacement
tick for the final ceiling. The time derivative bounds in ps/V are
rounded up to integers before tripling. Hence the time inequalities
multiply the time ticks by 10⁹, the conversion between the two grids.
They allow one clock tick for the floor. These four inequalities form
the receipt premise. Integer elimination proves the displayed time
bracket and checks relative width. The integer and signed rational
enclosures use different estimates. Neither is required to contain the other.
The rectangle theorem needs the ordering proved analytically from the
derivative signs. The family fixed point result applies at any parameter
in the box, while its numerical clock receipt is for the center only.

The actual circuit semantics, completeness instance, ODE argument,
event isolation, derivative signs, interval arithmetic, permutation
argument, transfer to these integer premises and generation of the
constants remain external. No assumption of the existence of a fixed
point is needed. The checker is intended to catch last-step arithmetic
and logical mistakes. The proof of the physical model statement is the
combination of the argument and the floating point interval replay.

### Recorded tests

[Fresh replay](results/fresh.txt) is the output of one uninterrupted
serial run of [replay.sh](replay.sh) in this final form, made in review on
arm64 macOS with an external card and Lean enabled. The three event
files, the generated Numbers.lean, sim.csv, tight.csv and fine.csv match
the saved files byte for byte.
Use `python3 -B phase.py` for the exact timing consequences with the
saved files. The replay also runs two controls added in review, the
tighter residual in [tight.csv](results/tight.csv) and the finer grid in
[fine.csv](results/fine.csv). Both are checked by `python3 -B tighter.py`.
The packaged numerical experiment uses the specified equations throughout.

* [checkpoints.cpp](checkpoints.cpp) compares both terminal sums at all
  three nodes for 2,000 pseudorandom configurations. The general-model
  doubles fell inside every interval. Maximum floating differences
  between implementations were below 1.67·10⁻¹⁶ fC and 3.90·10⁻²⁰ mA.
  [Recorded returns](results/points.txt) use RK4 with a numerical charge
  Jacobian and bisected event steps. All three closure errors were
  below 10⁻¹² V and all three numerical period estimates lay inside
  the corresponding intervals. The four finite difference columns
  for the main case are ordered by y, z, V and θ. Each gives time,
  then the reordered state including the fixed section component.
  All 12 nontrivial estimates fall within the corresponding event
  derivative bounds. This tests the transcriptions at points only.
* [stress.cpp](stress.cpp) repeats the main event on 1,457 steps in
  place of 2,048. The [enclosure](results/stress.txt) is consistent
  with the same center and stays inside the section box. The review
  copy prints the heading and 16 significant digits used in this record.
  The 8-step
  request and an initial drain voltage of zero are rejected.
* [damage.py](damage.py) changes 11 copies of event records to
  challenge parameter coverage, derivatives, width, containment
  and consistency. [All eleven were rejected](results/damage.txt).
  The quick replay presupposes truthful event data. The mutations
  do not demonstrate resistance to arbitrary forged records.
