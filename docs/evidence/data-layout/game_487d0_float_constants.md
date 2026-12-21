# US game_487D0 camera smoothing constants

`func_1501B320`, the first member of the unit, eases a view's smoothed pitch
and heading toward its target angles and stores the resulting direction as
three signed bytes. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_487D0/func_1501B320.s` address four words at
`0x80096910..0x8009691F` (`1501B374`/`1501B378`, `1501B38C`/`1501B3A8`,
`1501B4F4`/`1501B574` and `1501B59C`/`1501B5A0`; unit text offsets 0x54/0x58,
0x6C/0x88, 0x1D4/0x254 and 0x27C/0x280). No other reference function touches
them. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds
these big-endian words, and each round trips as the literal used in the C
source:

| Address | Word | Literal |
| --- | --- | --- |
| `0x80096910` | `3DCCCCCD` | `0.1f` |
| `0x80096914` | `3CF5C28F` | `0.03f` |
| `0x80096918` | `3C8EFA35` | `0.017453292f` (pi / 180) |
| `0x8009691C` | `3C8EFA35` | `0.017453292f` |

The function converts each smoothed angle to radians once, with a call between
the two conversions, so the compiled object holds `0.017453292f` twice, in ROM
order. The two easing rates are each loaded once.

The generated `game_487D0.o` has exactly 0x10 bytes of `.rodata`: the four
constants in this order, no alignment bytes and no data relocations.
`config/game/us-rodata.ld` maps it as an INFO section at `0x80096910` with a
0x10 extent assertion and a 0x10 payload; `config/data/us.json` records the
owner. The words below the mapping (`0x800968F4..0x8009690F`) belong to
`game_476D0` ([view angle constants](game_476d0_float_constants.md)), and the
table at `0x80096920`, read by `func_1501B660` in `game_48B10`, is not part of
it. No reference assembly, compiler flag or verifier change is involved.
