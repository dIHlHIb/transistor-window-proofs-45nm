# Five voltage windows under a specified PTM 45 nm HP model

**All five circuits are proved to meet their voltage windows** in the stated
device model, for every supply, temperature, gate shift, load and start
voltage in the given ranges.

| Circuit and transition | Required voltage | Window in ps | Proved by ps |
|---|---|---:|---:|
| [Inverter](cases/inv.net), A rises | Y < 200 mV | 85–115 | 48.801 |
| [NAND2](cases/nand2.net), A rises, B tied high | Y < 200 mV | 160–200 | 117.410 |
| [NOR2](cases/nor2.net), A falls, B tied low | Y > 800 mV | 260–300 | 241.185 |
| [Transmission gate](cases/tg.net), enables slew on, high data | Y > 800 mV | 130–160 | 101.303 |
| [6T read](cases/read6.net), word rises | BL < 650 mV and BH > 850 mV | 150–190 | 134.926 |
| Same read, storage | L < 300 mV and H > 700 mV | 0–190 | 0 |

**[From a netlist to a window](from-netlist/README.md)**: a second tool takes
a small MOS netlist and by itself finds and proves an early and a late limit
for each output crossing. It proved 12 of 12 cells, and every late limit is
within 1.33 times the slowest crossing observed in simulation. Its own limits
stand in its README.

**[Two whole 32-bit adders](adders-32bit/README.md)**, 1,280 and 2,146
transistors: a proved latest settling time over all 2^128 pairs of old and new
operands, glitches included, 135.328 ns for the ripple adder and 18.144 ns for
the prefix adder, at 970–975 mV and 80–85 °C with the loads stated there.

**[The period of a ring oscillator](ring-period/README.md)**: a three-inverter
ring at 170 mV and 0 °C has one attracting periodic orbit through the stated
section, and its period lies between 853.239732 and 853.239747 ns. Over ±8 µV
of supply and ±4 mK the period and both of its slopes are enclosed. The table
there shows how far the trapezoidal rule and Gear 2 miss it at given step counts.

**[A whole D flip-flop](flip-flop/README.md)**, 22 fingers of 250 nm: data on the
rail from 62 ps before to 6 ps after the rising clock midpoint gives a valid
output from 90 to 100 ps, for either bit, from any starting voltages between the rails at 100 ps before the clock midpoint, with 1.5–1.7 fF added on each internal node and 2.5–3.5 fF on Q, at
970–1030 mV, 0–85 °C and ±25 mV on every gate. 62 ps are sufficient. Simulation misses the value at 22.602 ps setup, so the smallest sufficient setup is above that. Whether less than 62 ps is enough is open. One capture, ideal
complementary clocks; two such cells cannot be chained on this statement alone.

**Proved only under the [comparison equations](METHOD.md) with this card's
95 parameter pairs, assuming a solution continues through the window.** Existence is not proved for the five windows, from-netlist or the flip-flop. It is argued for the adders in [EXISTENCE.md](adders-32bit/EXISTENCE.md).
The equations change the charge option and omit gate and body resistance relative to default card simulation. They also leave out the oxide ratio factor in p gate leakage, which equals 1 for this card. In 24 ngspice runs of the inverter, NAND2, NOR2 and transmission gate the card as shipped moved the settling time by at most 0.04 ps. This is a numerical comparison, not part of the proof. The results
apply to every such solution. They give no silicon guarantee.

These are large **1 µm × 45 nm fingers**. Both stacks use a 6:1 finger
count ratio. The asymmetric read has **32–40 fF per storage node** and
50–60 fF per bit line in addition to device charge.

**Proof boundary.** Lean proves conditional comparison theorems and
checks exported integer inequalities. Python binds the circuits, ranges,
stages and tests. C++ bounds the real device equations. The binding,
device arithmetic, physical charge balance and continuous crossing
premises remain outside Lean. Offline replay trusts saved bounds.
[Independent interval review and counterexample tests](REVIEW.md) ·
[How to run](REPRODUCE.md)

These are sufficient deadlines. Actual switching times may be earlier. The supply
is fixed anywhere in 970–1030 mV, temperature fixed anywhere in 0–85 °C
and every finger has its own fixed ±25 mV gate shift. All initial voltages
and ground shunts range independently as in the [decks](cases). Inputs
ramp rail to rail in 12 ps, or 24 ps for the word. The early sweep is
enclosed even before the first timing step. Dynamic gate loads include terminal charge and leakage.

**Scope matters.** There are six parallel rail fingers in each stack and
one finger in the output-side device. The 6T example has six transistor
positions and 12 fingers. It reads one polarity from released lines. No
claim about a dense bitcell, write, restoration or sense amplifier.
Launch is assumed. No supply movement, extra current disturbance, wiring
resistance or foundry calibration. See [sources and parameter identity](ORIGIN.md).

## Start here

```sh
python3 -B replay.py
```

This offline command checks connectivity, rational comparison arithmetic
and the independent saved upper limits for the five cases. A fresh proof
returns PROVED or UNKNOWN. UNKNOWN gives no physical diagnosis.
`sh check_all.sh` runs this, the checks of from-netlist that need no card, and
Lean if it is installed.
[Rebuild the bounds](REPRODUCE.md) with a local card and the pinned upstream
source, check [Lean](Comparison.lean), or change a netlist. Keep generated
headers, binaries and the card outside this package.

[Before running](DESIGN.md) · [Input conventions](PLAN.md) ·
[Measurements and checks](RESULTS.md) · [Additional test](EXTRA.md)

AI systems from two makers wrote and reviewed it. [MIT license](LICENSE) for this distribution.
