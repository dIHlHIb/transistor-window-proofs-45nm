# First crossings measured from ramp start

Time in ps. L and U are proof endpoints. Fast and slow come from the
finest implicit simulation of the two selected witnesses for each
level. Ratios use unrounded times. Thresholds are absolute mV.

| Cell | mV | L | Fast | Slow | U | Fast / L | U / Slow |
|---|---:|---:|---:|---:|---:|---:|---:|
| AOI21 | 300 | 32 | 38.3868 | 59.4194 | 72 | 1.1996 | 1.2117 |
| AOI21 | 700 | 16 | 18.9691 | 27.2663 | 33 | 1.1856 | 1.2103 |
| BUF | 300 | 24 | 28.5041 | 46.5665 | 56 | 1.1877 | 1.2026 |
| BUF | 700 | 35 | 41.9818 | 78.3480 | 95 | 1.1995 | 1.2125 |
| CARRY | 300 | 29 | 35.9008 | 63.6111 | 82 | 1.2380 | 1.2891 |
| CARRY | 700 | 42 | 51.2290 | 98.4280 | 126 | 1.2197 | 1.2801 |
| INV | 300 | 23 | 25.2625 | 34.1100 | 38 | 1.0984 | 1.1140 |
| INV | 700 | 13 | 14.9698 | 18.8728 | 21 | 1.1515 | 1.1127 |
| MUX2 | 300 | 15 | 18.7595 | 27.5767 | 35 | 1.2506 | 1.2692 |
| MUX2 | 700 | 27 | 33.2238 | 61.6653 | 76 | 1.2305 | 1.2325 |
| NAND2 | 300 | 32 | 37.5681 | 57.9994 | 70 | 1.1740 | 1.2069 |
| NAND2 | 700 | 16 | 18.6648 | 26.6826 | 32 | 1.1665 | 1.1993 |
| NAND3 | 300 | 39 | 48.5640 | 80.1780 | 105 | 1.2452 | 1.3096 |
| NAND3 | 700 | 16 | 20.3942 | 31.0882 | 40 | 1.2746 | 1.2867 |
| NOR2 | 300 | 20 | 23.1728 | 46.8360 | 56 | 1.1586 | 1.1957 |
| NOR2 | 700 | 43 | 49.8795 | 119.8613 | 142 | 1.1600 | 1.1847 |
| NOR3 | 300 | 21 | 26.2493 | 58.9159 | 77 | 1.2500 | 1.3069 |
| NOR3 | 700 | 56 | 67.9740 | 180.5623 | 238 | 1.2138 | 1.3181 |
| OAI21 | 300 | 20 | 23.6910 | 48.2722 | 58 | 1.1846 | 1.2015 |
| OAI21 | 700 | 44 | 51.0992 | 123.2492 | 147 | 1.1613 | 1.1927 |
| TRI | 300 | 31 | 36.7639 | 56.6072 | 68 | 1.1859 | 1.2013 |
| TRI | 700 | 15 | 18.3548 | 26.1428 | 32 | 1.2237 | 1.2240 |
| XOR2 | 300 | 29 | 37.1901 | 57.3543 | 75 | 1.2824 | 1.3077 |
| XOR2 | 700 | 15 | 18.1671 | 25.6950 | 33 | 1.2111 | 1.2843 |

## Serial costs in seconds and evidence counts

| Cell | Proof | Recheck | Trials | Search | RK4 | Slabs | Rate tests | Device boxes | Probes |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| AOI21 | 5.066 | 4.031 | 352 | 8.42 | 2.651 | 249 | 2988 | 29254 | 721084 |
| BUF | 1.235 | 1.093 | 232 | 4.27 | 1.677 | 307 | 1228 | 13705 | 332124 |
| CARRY | 7.241 | 5.356 | 282 | 8.51 | 2.558 | 397 | 3176 | 37444 | 922486 |
| INV | 0.298 | 0.237 | 153 | 0.63 | 0.858 | 150 | 300 | 2405 | 57897 |
| MUX2 | 1.938 | 1.520 | 311 | 7.74 | 2.540 | 252 | 1008 | 15534 | 376530 |
| NAND2 | 2.349 | 2.570 | 274 | 5.23 | 1.615 | 243 | 1458 | 13308 | 325728 |
| NAND3 | 11.159 | 9.195 | 349 | 9.47 | 1.946 | 347 | 4164 | 38264 | 962432 |
| NOR2 | 3.675 | 3.071 | 248 | 3.66 | 1.369 | 434 | 2604 | 22295 | 550004 |
| NOR3 | 17.013 | 11.974 | 298 | 9.58 | 2.214 | 698 | 8376 | 70717 | 1792318 |
| OAI21 | 6.089 | 5.114 | 312 | 8.97 | 2.197 | 450 | 5400 | 46588 | 1150556 |
| TRI | 5.479 | 4.529 | 350 | 5.91 | 2.257 | 237 | 3318 | 23254 | 572734 |
| XOR2 | 6.382 | 5.329 | 400 | 11.43 | 2.942 | 258 | 2064 | 34043 | 840028 |

12/12 proved, 12/12 met both ratio tests and the time limit.
Largest upper ratio 1.318104, largest lower ratio 1.282417.
The largest individual proof cost was 17.0133 s and the largest
standalone recheck time was 11.9738 s. Counts exclude extra.json.
The proofs contain 4,022 slabs and 36,084 signed current rate tests.

The search evaluated 3,561 distinct parameter settings, counted
separately per circuit. Maximum final mesh change across either method
was 0.0001587 ps. Finest solver disagreement was at most
0.0000192 ps on the retained witnesses. Independent port challenges
tested 8,603,921 points over 346,811 boxes (unique within each cell,
including terminal, sign and quantity in the key).

## What if the slowest trace is also used to grade the floor?

The predeclared score compares the early limit to the fastest trace and
the late limit to the slowest. All late limits pass when just the
slowest trace is used for deadline scoring. The stronger separate
requirement L ≥ Slow / 1.6 would leave 1/12 cells.
The observed spread itself exceeds 1.6 at one or more thresholds in
7 cells. If the simulations are accurate, no valid universal
floor can satisfy that stronger requirement on those arcs.

| Cell | mV | Slow / L | Slow / Fast |
|---|---:|---:|---:|
| AOI21 | 300 | 1.8569 | 1.5479 |
| AOI21 | 700 | 1.7041 | 1.4374 |
| BUF | 300 | 1.9403 | 1.6337 |
| BUF | 700 | 2.2385 | 1.8662 |
| CARRY | 300 | 2.1935 | 1.7719 |
| CARRY | 700 | 2.3435 | 1.9213 |
| INV | 300 | 1.4830 | 1.3502 |
| INV | 700 | 1.4518 | 1.2607 |
| MUX2 | 300 | 1.8384 | 1.4700 |
| MUX2 | 700 | 2.2839 | 1.8561 |
| NAND2 | 300 | 1.8125 | 1.5438 |
| NAND2 | 700 | 1.6677 | 1.4296 |
| NAND3 | 300 | 2.0558 | 1.6510 |
| NAND3 | 700 | 1.9430 | 1.5244 |
| NOR2 | 300 | 2.3418 | 2.0212 |
| NOR2 | 700 | 2.7875 | 2.4030 |
| NOR3 | 300 | 2.8055 | 2.2445 |
| NOR3 | 700 | 3.2243 | 2.6563 |
| OAI21 | 300 | 2.4136 | 2.0376 |
| OAI21 | 700 | 2.8011 | 2.4120 |
| TRI | 300 | 1.8260 | 1.5398 |
| TRI | 700 | 1.7429 | 1.4243 |
| XOR2 | 300 | 1.9777 | 1.5422 |
| XOR2 | 700 | 1.7130 | 1.4144 |
