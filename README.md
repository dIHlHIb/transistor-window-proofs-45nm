# Five voltage windows under a specified PTM 45 nm HP model

**Proved only under the [comparison equations](METHOD.md) with this card's
95 parameter pairs, assuming a solution continues through the window.**
The equations change the charge option and p gate leakage and omit gate
and body resistance relative to default card simulation. The results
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

| Circuit and transition | Required voltage | Window in ps | Proved by ps |
|---|---|---:|---:|
| [Inverter](cases/inv.net), A rises | Y < 200 mV | 85–115 | 48.801 |
| [NAND2](cases/nand2.net), A rises, B tied high | Y < 200 mV | 160–200 | 117.410 |
| [NOR2](cases/nor2.net), A falls, B tied low | Y > 800 mV | 260–300 | 241.185 |
| [Transmission gate](cases/tg.net), enables slew on, high data | Y > 800 mV | 130–160 | 101.303 |
| [6T read](cases/read6.net), word rises | BL < 650 mV and BH > 850 mV | 150–190 | 134.926 |
| Same read, storage | L < 300 mV and H > 700 mV | 0–190 | 0 |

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
[Rebuild the bounds](REPRODUCE.md) with a local card and the pinned upstream
source, check [Lean](Comparison.lean), or change a netlist. Keep generated
headers, binaries and the card outside this package.

[Before running](DESIGN.md) · [Input conventions](PLAN.md) ·
[Measurements and checks](RESULTS.md) · [Additional test](EXTRA.md)

Code, text and both rounds of checks were produced by OpenAI models.
Written and checked with heavy use of AI systems. No human expert or journal has reviewed it. [MIT license](LICENSE) for this distribution.
