# All contacts through 500 ps

The columns for each threshold show [floor, latest] in ps.
After the later endpoint, the output stays strictly on the new side
through 500 ps. The last ratio is the larger of the two latest times
divided by their respective slowest first crossings found. Cost includes
reading and verifying the short proof, extending it and verifying the
long proof. A separate fresh verification follows.

| Cell | 300 mV | 700 mV | Upper ratio | Extend s | Recheck s |
|---|---:|---:|---:|---:|---:|
| AOI21 | [32, 72] | [16, 33] | 1.2117 | 9.245 | 7.379 |
| BUF | [24, 57] | [35, 95] | 1.2241 | 2.050 | 1.839 |
| CARRY | [29, 82] | [42, 128] | 1.3004 | 91.261 | 7.950 |
| INV | [23, 38] | [13, 22] | 1.1657 | 0.429 | 0.357 |
| MUX2 | [15, 36] | [27, 76] | 1.3055 | 2.738 | 2.408 |
| NAND2 | [32, 70] | [16, 32] | 1.2069 | 5.372 | 4.505 |
| NAND3 | [39, 106] | [16, 41] | 1.3221 | 173.305 | 21.819 |
| NOR2 | [20, 56] | [43, 144] | 1.2014 | 4.352 | 4.857 |
| NOR3 | [21, 78] | [56, 240] | 1.3292 | 28.271 | 17.183 |
| OAI21 | [20, 59] | [44, 149] | 1.2222 | 8.219 | 7.656 |
| TRI | [31, 69] | [15, 32] | 1.2240 | 7.259 | 6.411 |
| XOR2 | [29, 75] | [15, 33] | 1.3077 | 9.059 | 8.070 |

12/12 met the extended goal. Worst upper ratio among completed proofs was 1.329181.

The extension cost includes the first unsuccessful attempt for NAND3.
See the [initial table](FIRST_EXTENSION.md) and the [uniform retry](retry.log).
