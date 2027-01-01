# Scope and sources

The comparison law, its device calculus, parameter reader, interval library
and the separate scalar implementation are from
[dIHlHIb, sram-read-restore-cycle](https://github.com/dIHlHIb/sram-read-restore-cycle).
Use a checkout matching [these SHA-256 values](UPSTREAM.sha256), taken
from the [repository manifest](https://raw.githubusercontent.com/dIHlHIb/sram-read-restore-cycle/main/SHA256SUMS).
Upstream is MIT licensed. This package imports those files at build time.
The original experiments used displayed public sources with blank lines
restored and checked against the pinned hashes. The independent review
verified the same ten files directly from the repository. No upstream SRAM timing
verdict was used as a device bound.

The input is the public [PTM 45 nm HP bulk card](https://mec.umn.edu/ptm/).
The reference raw SHA-256 in the upstream replay is
`c9ed2e513523c57a76912a35b2860cb85e4aaa3402b69757d84efa9cc2fb8410`.
The original experiment used a text rendering of the
[CROW public mirror](https://github.com/CMU-SAFARI/CROW/blob/master/SPICESim/PTM_transistors/HP/45nm_HP.pm),
with raw digest
`67416a8a667c8e78398de4fc5500bb76cac63bb632de0cc0d3d5d49747d0a183`.
For the proof law only the 95 ordered name and binary64 parameter pairs
enter the generated header. The upstream reader verifies their digest
`0724eba9bb125061eeddb3f6b26936503b414cfd3d398d5330e643decc3d0f8b`.
Both the experiment and the build require this identity. This establishes
the inputs of the selected equations. It does not establish equality of
every unused card field. The optional second implementation reads more
fields directly. Its samples apply to the file supplied to that run.
The [independent review](REVIEW.md) used the raw file from that mirror.
It matched the reference raw digest above as well as the 95-pair digest.
In the first public version the review program had one further card value,
cgidl, written in [finger.hpp](review/finger.hpp). It is now read from the
user's card by [prepare.py](review/prepare.py), which checks 96 pairs with digest
`5195855754712d5c41e39fcaeb9f3ef411c1b2d2fccbd6dd5df715be7bd06f1f`.
The number is the same, so no bound or result changed: the rebuilt program
gives the stored files in [review/data](review/data) again byte for byte.
Keep the card, generated headers and compiled libraries outside the distribution.
The [MIT license](LICENSE) covers this package. Obtain external inputs
separately under their own terms. No BSIM simulator source is included.

## Prior work and difference

* [Switched-circuit comparison](https://github.com/dIHlHIb/switched-circuit-charge-comparison)
  compares charge bounds for switched networks. Its published general
  program assumes rail sources and at most two dynamic nodes.
  [The comparator](https://github.com/dIHlHIb/voltage-time-comparator-certificate)
  uses a monotone discharge clock and fixed inputs, supply and temperature.
  The read-cycle work already handles moving sources, charge, moving
  supply and feedback in a specialized larger circuit. This work has
  less clock and noise coverage.
* [Song, Yu and DinakarRao](https://mason.gmu.edu/~spudukot/Files/TCAD14.pdf)
  study SRAM stability by reachability under process variation.
  [Dang, Donzé and Maler](https://www-verimag.imag.fr/~tdang/Papers/dac04.pdf)
  apply hybrid-system analysis to analog and mixed-signal designs.
  No competing solver was timed. The literature search was limited.

The contribution here is a reusable path from variable-terminal connectivity
to per-terminal bounds, charge comparisons, internal-node timing steps
and checked window results on new decks. The algorithm is incomplete.
There is no claim of priority for reachability, first crossings, interval
analysis, BSIM equations or transistor-level verification.

AI systems from two makers wrote and reviewed it.
No model card, extracted parameters or executable
is part of this release.
