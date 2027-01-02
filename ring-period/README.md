# A proved period for a three-inverter ring

**853.239732 to 853.239747 ns at 170 mV and 0 °C.** In the charge model
below, one periodic orbit exists and attracts all starts in the stated
region. It is the only periodic orbit up to phase intersecting the specified
section. The interval is for the least period. The two partial
derivatives stay negative over the whole rectangle.

| Fixed supply and temperature during each run | Proved least period (ns) |
|---|---:|
| 170 mV, 0 °C | 853.239732–853.239747 |
| 169.992–170.008 mV, −0.004 to +0.004 °C | 852.995036–853.484518 |
| 170.008 mV, +0.004 °C | 852.995036–852.995046 |
| 169.992 mV, −0.004 °C | 853.484507–853.484518 |

The unrounded intervals have relative widths below **0.00000163%** at
the center and **0.057384%** across the box. The actual range must span
at least 489.461 ps from the two enclosed corners. Throughout the
rectangle the supply slope lies in
**[−25.710, −15.675] ns/mV** and the temperature slope lies in
**[−22.395, −15.621] ns/°C**. At this low voltage raising either
quantity shortens the period. All table endpoints round outward.
See the [exact arithmetic results](results/finish.txt).

## Limits

* Three identical inverters. Each uses two parallel n and three
  parallel p fingers, all 250 nm by 45 nm, with a **1.5 fF additional**
  shunt on each output. Include the drain and following gate charges
  and currents. The 45 nm HP BSIM4-derived comparison equations are
  given in [the model and proof](METHOD.md). This is a low-voltage
  mathematical benchmark. Its period has no demonstrated accuracy
  for a fabricated chip, full BSIM, noise or time-dependent supplies.
* Local attraction is convergence up to time shift. There is no claim
  of unique oscillation throughout the state space or guaranteed startup
  from arbitrary initial voltages. The parameter box is intentionally
  small. It is not an operating range qualification.
* The proof relies on the analytic argument and the outward C++
  computation under [stated arithmetic assumptions](ARITHMETIC.md).
  Lean checks a conditional final step. It does not verify the device
  or ODE enclosures. AI systems wrote this work. No human review.

## Which fixed step counts miss?

We wrote two constant-step methods, the trapezoidal rule and Gear 2, for
the same equations. This measures the **step-size error of the methods**.
No simulator program was tested here and no program fault is claimed.
All twelve second-order printouts are **above** the point interval.
The table shows the mean period in ns, followed by the distance above
the certified upper endpoint in ps. Displayed numerical values round
to nearest. The [distance table](results/distance.txt) also gives
relative errors and distances to the entire parameter range.

| Steps per estimated cycle | Trapezoid ns | Above ps | Gear 2 ns | Above ps |
|---:|---:|---:|---:|---:|
| 20 | 858.996636 | 5756.890 | 871.326545 | 18086.798 |
| 40 | 854.706164 | 1466.418 | 858.308210 | 5068.464 |
| 80 | 853.605107 | 365.361 | 854.601051 | 1361.304 |
| 160 | 853.331427 | 91.681 | 853.593226 | 353.480 |
| 320 | 853.262707 | 22.961 | 853.329617 | 89.871 |
| 640 | 853.245475 | 5.729 | 853.262434 | 22.688 |

Even allowing *any* fixed supply and temperature in this box cannot
account for the first three trapezoid values or the first four Gear
values. The numerical RK4 cross-checks at 320 and 640 steps both fall
inside the point interval. These are our constant-step charge methods,
using a tight nonlinear solve and 24-cycle averages after warmup.
See [settings](SIMULATION.md) and [all prints](results/sim.csv).
Tightening the Newton residual tenfold changes each of the twelve
measurements by less than 0.0000005 ps in the [review test](results/tight.csv).
These observations concern the chosen steps, nonlinear solver and
crossing readout. They establish no software defect or error bound
for a simulator using adaptive steps. A finer grid does change the
decision. In a [short run](results/fine.csv) the trapezoid value falls inside
the point interval at 20,480 steps and the Gear value at 40,960.

## How far can a repeated period drift?

From any start in the section below, after **any** N full turns the
elapsed time differs from N times the true period at that setting by
less than **88.2 ps**. The individual flight errors decay geometrically.
In particular, warmup bias in the exact equations is below 10⁻¹⁸ ps
for the 24-cycle mean used here.

At 640 steps per cycle, repeating the printed period 1,000 times
predicts the thousandth return **5.64–5.84 ns late** for trapezoid
and **22.59–22.79 ns late** for Gear 2 at the center. This is a
[bound on extrapolating a printout](results/phase.txt). It does not
predict the result of a new 1,000-cycle numerical integration.

## Where the proof applies

At the rising crossing of wire 0 through s, use the following closed
section rectangle, in volts. The centers are binary64 constants, given
exactly in [the event file](results/family.hex). The rounded-in radii
below select starts in the checked section.

    x₀ = s = binary64(0.085)
    |x₁ − binary64(0.1267987928207119)| ≤ 40 µV
    |x₂ − binary64(0.001023122162092494)| ≤ 6 µV

Track the next rising crossing on wire 2 and cyclically relabel the
three wires. This map takes the section strictly inside itself, into
at most 78.47% and 47.83% of its radii respectively. Its Lipschitz
constant in the maximum norm scaled by the two radii is below **0.281**.
Thus three applications give a first return with factor below 0.0222.
The proof encloses every intervening voltage, excludes competing
crossings and rules out smaller periods. It also excludes longer
cycles through the rectangle. The same holds under cyclic relabeling.

We also checked a volume of starts away from this section. Pick the
three voltages independently in **[74.990, 75.010] × [129.980, 130.020]
× [2.990, 3.010] mV**. After four validated flights, by **1.158153 µs**,
every state has reached the contracting section up to cyclic relabeling.
This [entry check](results/entry.txt) covers the same closed parameter box.

## Evidence

* [Pre-run goals](BEFORE.md) and [prior work with distinctions](SOURCES.md).
  A local directory label in the goals was replaced by “[flip-flop model]”
  during review. [Digests](FROZEN.sha256) distinguish both versions.
  For the first 1 n / 2 p design at 0 °C an interval straddled an
  exponential cutoff. A −5 °C point simulation was exploratory.
  The final 2 n / 3 p design keeps the original rail, temperature and
  load while avoiding that switch. No smoothing was used.
* [Reproduce](REPLAY.md) from the small event records or rebuild with
  pinned coefficients. [Cases](cases.txt), [main](results/family.txt),
  [fast](results/fast.txt) and [slow](results/slow.txt) logs.
* [Conditional fixed point](Return.lean), [generated inequalities](Numbers.lean)
  and [Lean log](results/lean.txt). [Adversarial tests](results/damage.txt),
  [independent numerical checks](results/points.txt) and [full replay](results/fresh.txt).
* [MIT license](LICENSE). Upstream code attribution retained. No deck
  is distributed.
