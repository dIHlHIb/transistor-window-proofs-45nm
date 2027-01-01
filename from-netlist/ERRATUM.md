The first static truth-table check (before any timing computation)
caught a transcription error in the OAI21 expectation. For ABC ordered
000 through 111, !((A|B)&C) is 11101010. The failing deck and original
manifest remain in negative/. Only this Boolean expectation changed.
The circuit, arc, timing conditions and criteria are unchanged.
2026-12-31T12:11:24Z

## Second correction, after the results: one model value now comes from the card

One value of the transistor model card, cgidl, was written in finger.hpp
and second.py. It is now the 96th pair that card.py reads from the user's
card. The number is the same, so no bound, certificate or window changes.
All 12 first-contact and all 12 full certificates were checked again with
the library built from the mended source and gave the recorded windows.

SHA-256 of the files that changed:

| File | Before | Now |
|---|---|---|
| finger.hpp | `e7938591c94a8e380ce2eea2b338aaa1d6a196b6a28485b7f88380f4e95f7f39` | `03105aa7574168017e284f4b675d281a2d753b53214d14c081109b881a8ac197` |
| card.py | `22ae5a2631ffabf44b14037370713bb6608b3256b38a27ff044e5a1746808977` | `f3fad6ec82a67e9125098d454c022b4da39cdee6087143d9c39f1a051dbea1ae` |
| second.py | `a717ff7ad68b53b55d0ebc33023b05371d1c5012ffe71cb6abb5dc4a4a44e0f5` | `3c24c4987256d313dc72d1570bb35d7822b1738d5788e1d5418fb1d81f5a7b1e` |
| identity.py | `8096e16ff3846b4d479807690c378df99129fde39595f41dabd220d8d99ef118` | `cf2d5f6ebb3a2c4d3251a1bcb8d99100967e1ecd8ee10e076b0ddd5790fb71d0` |

Pinned digests inside them:

| Pin | Before | Now |
|---|---|---|
| card pairs, in card.py and second.py | `0724eba9bb125061eeddb3f6b26936503b414cfd3d398d5330e643decc3d0f8b` (95 pairs) | `5195855754712d5c41e39fcaeb9f3ef411c1b2d2fccbd6dd5df715be7bd06f1f` (96 pairs) |
| generated input.hpp, in identity.py | `b278e415519385fd195495ae1054b9be3f23843f82bef58d5d2fe901124c6c69` | `cbd2ed70c71f611c820f2b29ae12011ced43d3bddd20681258879fe3d547bdcb` |

In FROZEN.sha256 one line changed: the one of this file, because of this
section. Before it was
`694b07535583ee58ee3210322f4c40faa1db68d3c89344ba6950e4cacc6d63fa`.
A file cannot state its own digest, so the new one stands only in
FROZEN.sha256. The contract, the 12 decks, the two files in negative/ and
FROZEN.utc keep their frozen digests. UPSTREAM.sha256 is unchanged.
