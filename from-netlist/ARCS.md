# Which transition was tested

A letter followed by ↑ or ↓ is the sole 12 ps ramp on that deck.
Other listed controls are ideal held inputs. The terminal order of each
device is D G S. The buffer, carry, XOR, MUX and tri-state include
their on-chip controls. There is no externally generated complementary
pulse. Initial distances and shunt loads are specified for each dynamic
node, including stack nodes. Ground and V are ideal body rails.

| Deck | MOS | Inputs | Y | Node count |
|---|---:|---|---|---:|
| [INV](cases/INV.json) | 2 | A↑ | falls | 1 |
| [BUF](cases/BUF.json) | 4 | A↑ | rises | 2 |
| [NAND2](cases/NAND2.json) | 4 | A↑ B=1 | falls | 2 |
| [NAND3](cases/NAND3.json) | 6 | A↑ B=C=1 | falls | 3 |
| [NOR2](cases/NOR2.json) | 4 | A↓ B=0 | rises | 2 |
| [NOR3](cases/NOR3.json) | 6 | A↓ B=C=0 | rises | 3 |
| [AOI21](cases/AOI21.json) | 6 | A↑ B=1 C=0 | falls | 3 |
| [OAI21](cases/OAI21.json) | 6 | A↓ B=0 C=1 | rises | 3 |
| [XOR2](cases/XOR2.json) | 8 | A↑ B=1 | falls | 3 |
| [MUX2](cases/MUX2.json) | 6 | A=0 B=1 S↑ | rises | 2 |
| [TRI](cases/TRI.json) | 6 | A↑ E=1 | falls | 4 |
| [CARRY](cases/CARRY.json) | 6 | A↑ B=1 | rises | 3 |

AOI21 inverts (A AND B) OR C. OAI21 inverts (A OR B) AND C. XOR2
selects B or its complement using transmission gates. MUX2 selects
A for S=0 and B for S=1. The inverting tri-state is enabled throughout
this timing test. Its Z states are checked by the switch screen only.
CARRY is the AND output of a half adder implemented as NAND and inverter.
