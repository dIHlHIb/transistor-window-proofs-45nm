# What “transistor” means in this experiment

## Geometry, law and attribution

Each transistor has drawn width 1 µm and length 45 nm. The mathematical
law follows [dIHlHIb's 45 nm comparison model](https://github.com/dIHlHIb/transistor-window-proofs-45nm/blob/main/METHOD.md).
See also the [device derivation](https://github.com/dIHlHIb/transistor-window-proofs-45nm/blob/main/REVIEW.md).
It uses parameters of the PTM bulk HP 45 nm card. It fixes geometry,
junction, mobility, leakage and charge conventions, including cvchargemod
1, no oxide ratio in p gate leakage and no body or gate resistance network. For the pinned card this factor equals 1, so leaving it out changes nothing.
It differs from running the card with simulator defaults. No claim about
BSIM compliance, calibration, extracted interconnect, power integrity or
manufactured parts.

The defining scalar expressions are in [finger.hpp](finger.hpp). Interpret
constants inside c(...) as the indicated real decimals and the 98 pairs
from [card.py](card.py) as exact binary64 numbers. All unmarked numeric
literals in arithmetic on model variables are exact integers or dyadic
fractions. Use the physical branch of every square root and ordinary real
elementary functions. inc evaluates the indicated scalar function,
cut merely asserts the known range, pos is positive part. For the tiny
excess-drop branch of channel length modulation use the log expression
in increase, with the alternative joined value allowed in the small-drop
region. At exchange of channel endpoints or any jump of a limiter take
the closed convex hull of limiting **whole current tuples**. Both choices
at equality are covered. Charges agree at exchange. There is one continuous
charge function. The existence argument is in [EXISTENCE.md](EXISTENCE.md).

The MIT implementation of the interval devices and comparison lemmas
comes via two companion cell packages by AI systems. In particular
finger.hpp, ranges.hpp, card.py, identity.py, term.py, errors.py,
Comparison.lean, Moving.lean, second.py and the range-tree lookup are
inherited. The atlas, grid layout and optional device comparison adapt
that code. The adder circuits, shaped timing rules, charge integrator
with static limits, capacitance comparison, timing proofs, proofs of
slow inputs and table comparison are developed here. See [LICENSE](LICENSE).
The optional independent comparison uses the second MOS implementation
from [sram-read-restore-cycle](https://github.com/dIHlHIb/sram-read-restore-cycle).
No adjacent project's arrival times or simulated traces supply bounds.

### Which numbers come from the card, and which do not

Every card value that the law uses, other than zeros, ones and the nominal
temperature below, is read from the card the reader supplies. None is stored
here. Where the card repeats a value for the source side or the gate-edge
sidewall, one reading serves both. Card entries the law does not use, such
as gate and body resistances, are not read. The numbers that are written in
[finger.hpp](finger.hpp) are of these kinds.

* **Nominal temperature, 27 °C and 300.15 K.** This is the usual reference
  temperature of compact models. The law fixes it. The card states the same value.
* **Ones and zeros.** Built-in junction potentials of 1 V, unit prefactors
  and unit exponents are left unwritten, and terms with a zero coefficient
  are left out. The law fixes this, so a card with other values
  there is a different model. The digest of the card rejects it.
* **Guard constants of the published equations.** The partition of the gate
  current between drain and source is
  (x − 1 + e⁻ˣ + 10⁻⁴)/(x² + 2·10⁻⁴). The two small constants belong to the
  equation. They keep 0/0 away and give one half at x = 0. That the second
  equals a leakage parameter of the card is a coincidence. The
  10⁻⁴ under the root of the edge tunneling voltage, and the 0.02, 0.08,
  0.001, 0.004 and 0.12 of the smoothing functions, are of the same kind.
* **Physical constants and fitted constants of the equations**, such as
  permittivities, the electron charge, the band gap, the tunneling
  prefactors and the charge centroid.
* **Geometry of this experiment**: 1 µm width, 45 nm length, junction areas
  and perimeters.

## Physical connections

The decks [ripple](ripple.net) and [tree](tree.net) are generated from
the Lean graphs. Wires 2i and 2i+1 carry the operand bits of weight 2^i.
Wire 64 is ground. Each gate record gives output, type, upper and lower
input and count of driven pins. I is INV and uses −1 as the absent second
input. N and L are NAND2, L marking a large shunt. The MOS rows are
polarity, drain, gate, source. An inverter uses an n device to ground and
a p device to VDD. NAND uses two parallel p devices and an n stack.
The first pin drives the n device touching the output. The second drives
the device touching ground. Every n body is at ground and p body at supply.
For p reflect physical D, G, S about VDD before evaluation, then negate
each returned charge and current. Add the device's own offset to the
physical gate voltage before reflection.

At each dynamic node take total charge Q as its shunt contribution
plus the sum of terminal charges on **all** incident D, G, S pins,
including the gates of actual receivers. Use 240 fF on logic outputs,
960 fF on L outputs and 50 fF on each stack midpoint. An observed pin
adds no further load. Require continuous voltages and absolutely continuous
total charges satisfying Q(t)−Q(s) = ∫ F, on every finite subinterval.
F is total conductive inflow, the negative of the outward currents.
The convex combinations are shared across the pins of a device.
VDD is common and fixed in [970,975] mV. Temperature is common and fixed
in [80,85] °C. Each device's shift is independently fixed in [−25,25] mV.
No random distribution or corner correlation. The [additional upper
checks](WIDE.md) expand supply to [970,1030] mV and temperature to
[0,85] °C with the same shunts, input rules and device shifts.

An ordered pair of old operands sets the ideal input levels at time zero.
Launch all dynamic nodes exactly at the corresponding ideal old Boolean
rails. A stack midpoint is high precisely for upper input one and lower
input zero. Launch is an initial condition, including when the midpoint
floats. There is no claim of DC equilibrium. Each changed primary goes
linearly from its old to new rail over its own real duration in [12,8000]
ps, beginning at zero, then holds. Unchanged inputs hold. Delay in this
work starts at zero unless explicitly marked midpoint-to-midpoint.
The ripple and gate-count upper proofs only need continuity, the rail
bounds, and the final levels by 8000 ps. The sharper prefix proof also
uses the primary input envelopes implied by the linear ramps. All
upper proofs tolerate arbitrary initial dynamic voltages in the rails.
This strengthening does not apply to the point certificates.
For the logic specification a low is at most 30% and a high is at least
70% of the actual VDD. The time after which all pins remain correct is
the quantity bounded. The STA comparison uses first contact with 50%.

## Numerical trust

Rebuild the grid from the pinned parameters. It is never a certificate
input in the public replay. Each Cartesian box is closed. Rail n and p
devices have source fixed in normalized coordinates. Both drain/source
orientations of the upper n device are evaluated whenever possible.
The exchange-half restrictions only remove impossible values. In each
dimension, abutting integer mV cuts are divided by 1000 with outward
rounding. At any tie either closed grid bin must cover the point, including
both limiting currents at an exchange. The lookup takes componentwise
maxima over canonical tree segments covering the requested rectangle.
Axis keys fit 17 bits, and all three are checked before reusing a cache
entry. The 14 signed bounds are D,G,S charge and D,G,S,D+S inflow, each
in both directions. The last one cancels equal and opposite transport
before rounding, retaining impact, diode and leakage terms.

Use C++17, binary64 nearest even, gradual underflow, correctly rounded
basic operations and square roots, ordinary decimal conversion, no fast
math, no FMA contraction. Trust the compiler, arithmetic, interval code,
analytic reductions, data binding and circuit-to-model correspondence.
[errors.py](errors.py) checks rational error budgets. The interval
elementary functions do not trust a system exp or log as an enclosure.
[ranges.hpp](ranges.hpp) uses a scaled Taylor series and squaring for exp,
an odd series for log after range reduction, and separate small-argument
bounds. The inherited reductions in [term.py](term.py) use monotonicity
of the smoothed numerator (the temperature derivative is binary entropy),
of the saturation root, and intersection with a centered transport bound.
For the saturation root t use the decreasing right hand side of
t=(1−At/w)(E+w z(2−At/w)) on [0,w/A]. It moves up with w,E,z and down
with A. For f(d)=dk(1−bd)/(h+jd+Rk(1−bd)), subtract the value at o by
factoring d−o. The remaining numerator is k(1−b(d+o))−f(o)(j−Rkb).
These reductions are external to Lean.

After the device bounds all timing inequalities use integers. One voltage
unit is 1 mV, one charge unit 10⁻⁶ fC, one current unit 10⁻⁶ mA. One fF
contributes 1000 charge units per mV. A step of D fs at rate f adds
D f / 1000 units. Round every upper bound up, including negative values.
Signed 64-bit products suffice for the fixed decks (at most nine incident
pins, each magnitude below 10⁹, weight at most eight and step at most
8000 fs). Compile with overflow trapping. Neither Lean nor the random
device challenge proves the correctness of this implementation.
