# Erratum

**No bound, log, netlist or proof changed.** Three values of the transistor
card had been typed into the programs. They are now read from the card the
reader supplies, like all the others. The digests that had to change are listed
here, old and new.

## What was wrong

| Card parameter | Where it was typed in | Now |
|---|---|---|
| cgidl (drain leakage) | finger.hpp, function leak. second.py, normalized card | read by card.py, `p.cgidl` |
| mjs, mjd (bottom junction grading, source and drain) | finger.hpp, function junction. second.py, normalized card | read by card.py, `p.mjs` and `p.mjd` |

The constructor in finger.hpp now also requires cgidl to be positive and both
gradings to lie between zero and one. [MODEL.md](MODEL.md) says which numbers
are still written in the source, and why they are not card values.

## Why the results are the same

The typed numbers were equal to those in the reference card, and both are
taken through the same operations. With the mended programs the complete
tables of transistor bounds were built again from the raw card:

| Table | SHA-256 before | SHA-256 after |
|---|---|---|
| Hot grid, 970–975 mV, 80–85 °C | `6432de2caa181158369667166cf78aa4fc60a0b804c131aa45be3ac8d2aaac05` | the same |
| Wide grid, 970–1030 mV, 0–85 °C | `53263a3fb6a096e2cdc71ae21870f7903795c82cc4c33255098f0b87439ead6d` | the same |

All upper and lower certificates of both adders, the table comparison, and the
wider range were then run again. Every archived log that check.sh and wide.sh
compare was reproduced byte for byte. So were regular.log, refuse.log and
gridcheck.log. The normalized card made by second.py
holds the same 130 values for each polarity.
The optional floating-point diagnostics (sta.log, lookup.csv, sim.log,
treefloat.log) were reproduced byte for byte too, and so was the output of
review/lawcheck.cpp, compiled like the package with -ffp-contract=off. At
1,200,000 random points the old and the new device law give the same bits. The
other programs in review/ were not rerun. Their only card input is the
normalized card, whose values are the same.


## Pins that changed

| Pin | Old | New |
|---|---|---|
| Ordered parameter pairs (card.py, second.py), 95 then, 98 now | `0724eba9bb125061eeddb3f6b26936503b414cfd3d398d5330e643decc3d0f8b` | `a8110902940d67f577472d7b28ee0480e08174cff07d1385c8cbc512cb1617aa` |
| input.hpp (identity.py) | `b278e415519385fd195495ae1054b9be3f23843f82bef58d5d2fe901124c6c69` | `372f5ec5863f7f2a99d1b42e4b01d735cb4634f0dbc15b4e1ab88f3064b18868` |
| Raw card | `c9ed2e513523c57a76912a35b2860cb85e4aaa3402b69757d84efa9cc2fb8410` | the same |

The 95 old pairs are the first 95 of the 98, unchanged.

## Files that changed

| File | Old SHA-256 | New SHA-256 | Change |
|---|---|---|---|
| MODEL.md | `02cf094126fd23aa27ac6d8215882b34bc8576a3d039b7f592504ce296c45e98` | `3c00363530d59ed88ddf502eda5765a934286566260312cee9b082de8b47342d` | 98 pairs, list of written constants |
| README.md | `bc8f1d829027f6f3e610eb8df3df1778296491355096187e0575f59a227ee413` | `ec7ecf781e60c5469d136fe68b2978d35f6417fc422f2a2050473aa97d176d90` | result first, origin sentence, check command |
| REPLAY.md | `0759b1be0c4fe674a28d348c31554751e5848b25e456a17042095316175e637b` | `782060408748a9b4a647369e433b41cbaea4aaef1bf6a41e8615ffdc7376e795` | new pin, check_all.sh, run record |
| REVIEW.md | `42ddd286e36a3edca66a44f9bdeb46229a97d92641d7ca8947a1dd8d84bec0c9` | `d0db6ff45a865d1e092f0b41ac1ae9b0d030efd114405a1155050463b068488b` | wording |
| card.py | `22ae5a2631ffabf44b14037370713bb6608b3256b38a27ff044e5a1746808977` | `beda63e2e907c6165cbe393128666ef8c828e63674f54fe54fd735f894cfff88` | three more fields, new pin |
| finger.hpp | `e7938591c94a8e380ce2eea2b338aaa1d6a196b6a28485b7f88380f4e95f7f39` | `506ae9d159dedc82e679a0cd6841f9958eb0f3f7527cc50a3cf060cb73cb7f70` | three values read from the card, three sign checks |
| identity.py | `8096e16ff3846b4d479807690c378df99129fde39595f41dabd220d8d99ef118` | `98f8f0b0b602e6166e16be9366df385d2f38b5fa8aa4275ba3c411a4e4ce9690` | new pin |
| review/bounds.log | `d2b961686a11ec9fb6e19177b2fdcd0129599b2060d53f865e9c552e3e8a49c3` | `dd3f59ccab53f15902c8c12c16120b29191ba3c63a5c3321179dc8bab986b758` | wording of one heading line, no number |
| second.py | `a717ff7ad68b53b55d0ebc33023b05371d1c5012ffe71cb6abb5dc4a4a44e0f5` | `ed80816b630581cb2577942aebe9be8435212119f8513b88d547d3f46d5e09fe` | two values read from the card, new pin |

New files: check_all.sh and this one. SHA256SUMS was rebuilt. All other files are
byte for byte as before.
