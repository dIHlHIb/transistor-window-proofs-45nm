# Numerical experiment

[sim.cpp](sim.cpp) uses [numeric.hpp](numeric.hpp) and the general
[finger equations](finger.hpp) with the geometry edits in [pair.py](pair.py).
The numerical right-hand side has its own terminal assembly. No charge
differential, ODE integrator or event code is shared with the proof.
The parameter reader, geometry, three-by-three matrix helper and some
elementary scalar functions are common. This is a numerical cross-check,
not independent formal verification.

A finite-step study needs a precise definition of settings. We use
representative points per approximate period (20 to 640 by doubling)
rather than a particular tool's adaptive default. At the center, set h
to three times the candidate flight time in the first line of cases.txt
divided by that count. h stays constant. Start all methods at that
line's section center. The candidate came from a separate numerical
shooting calculation ([shoot.cpp](shoot.cpp)), not an exact period
supplied to the stepping method. There is no projection or event reset.
V and s use their closest binary64 values. The exact decimal V is
included in the proof, and the proof's slightly wider parameter input
also includes the binary64 setting.

For each step from j to j+1 solve the following equations on total
wire charges, including gate charges, with F positive into the wire.

    Trapezoid    Q[j+1] = Q[j] + h (F[j] + F[j+1])/2
    Gear 2       Q[j+1] = (4 Q[j] − Q[j−1])/3 + 2 h F[j+1]/3
    Gear start   Q[1]   = Q[0] + h F[1]

Newton starts at the previous state. Use a centered numerical residual
Jacobian with 1 µV perturbations, an absolute residual test below
2·10⁻¹⁴ fC in maximum norm and at most 12 tests. A failed solve produces
a failed row. The small solve tolerance is intentional to isolate step
size effects. Each rising crossing of the fixed threshold s on wire 0
uses linear interpolation between adjacent accepted outputs. Count
the first such crossing after launch as index 0. The printed period
is (crossing[36] − crossing[12])/24. A second solver uses classical
explicit RK4 with a centered charge Jacobian and the same measurement.
One interpolated mean is a reproducible number. No exact convergence
of a discrete-time oscillator, solver phase or error order is assumed.

[compare.py](compare.py) compares the printed decimals against exact
rational intervals. Distance is signed, positive above the upper bound,
negative below the lower bound, and zero inside. Relative errors use
the full point interval as possible true values. A positive distance
before display rounding is a **lower bound** on the excess of that
particular printout. Use the unrounded difference for inequalities. A zero
does not certify the trajectory. For the parameter box the distance
answers whether the printed value could fit *some* corner or interior
point on interval information alone. The actual simulation inputs are
at the center. No extrapolation to commercial tools, adaptive timesteps
or cycle-to-cycle jitter is intended.

### Residual test added in review

Recompile the same program with `-DTIGHT_RESIDUAL` to set the stop
threshold to 2·10⁻¹⁵ fC, keeping h, differencing, initial states, limits
on Newton tests and crossing interpolation fixed. Only the two implicit
methods are repeated. [All twelve](results/tight.csv) still exceed the
point interval. Every change is smaller than 5·10⁻⁷ ps. This test was
added after the original results. It was outside the pre-run goals.

### Finer grid added in review

Compile with `-DFINE_GRID` for 5,120 to 40,960 steps, averaging one
cycle after one warmup cycle. [Trapezoid](results/fine.csv) enters the point
interval at 20,480 steps and Gear 2 at 40,960. Coarser counts stay above.
The deviations shrink close to fourfold per halving of h, as expected
for second-order methods. These counts are observations on this grid,
with a start very near the orbit. They are no general sufficiency rule.

The grid study controls the accepted step and the nonlinear equation
residual separately. Reducing that residual alone cannot remove the
discretization error of the time formula. Crossing interpolation and
roundoff can contribute to the measured difference. For a timing target,
refine the step and check the measured period with a second readout
or integration formula. A fixed number of samples per cycle gives no
guarantee of accuracy. In particular the coarsest cases are stress tests.
The [ngspice manual](https://ngspice.sourceforge.io/docs/ngspice-manual.pdf)
describes separate controls for transient integration method, maximum
time step and tolerances. A native BSIM run also changes the device law.
