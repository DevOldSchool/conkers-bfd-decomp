# US game_BC510 float constants and switch tables

`func_15090630` draws the active entries of `D_800D2460` in two passes. In the first pass each entry in state 1 or 2
is stretched by a wave value: width `size * (0.2f * wave + 1.0f)` and height `size * (-0.2f * wave + 1.0f)`. Its raw
HI16/LO16 pairs in `asm/nonmatchings/game_BC510/func_15090630.s` load the words `0x8009DD20` and `0x8009DD24` once,
before the entry loop. No other reference function touches them. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds `BE4CCCCD` (`-0.2f`) at `0x8009DD20` and
`3E4CCCCD` (`0.2f`) at `0x8009DD24`; `1.0f` is built with `lui`. With the two literals the function is `CURRENT (0)`.

`func_1508F0D4` steps the falling nodes, the bar slide and six fade values. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_BC510/func_1508F0D4.s` load `0x8009DD04`..`0x8009DD18` once each, in that order. The same ROM
holds `3F59999A BDCCCCCD 3C23D70A 3DCCCCCD 3CF5C28F 3CF5C28F` there (`0.85f`, `-0.1f`, `0.01f`, `0.1f`, `0.03f`,
`0.03f`); `5.0f`, `50.0f` and `1.0f` are built with `lui`. With these six literals the function is `CURRENT (0)`.

With these two pools `game_BC510.o` had 0x20 bytes of `.rodata`, with no data relocations: the six `func_1508F0D4`
words at offset 0x0, then the two `func_15090630` words at 0x18. In ROM the word between them, `0x8009DD1C`
(`344.7f`), is read by `func_150900F0` through the extern `D_8009DD1C`, so one contiguous placement would misplace
the second pool. `scripts/split_game_rodata.py` splits the object into `.rodata.bc510_0` (0x18 bytes) and
`.rodata.bc510_18` (0x8 bytes), and `config/game/us-rodata.ld` maps them as INFO sections at `0x8009DD04` and
`0x8009DD20` with exact extent assertions, as described in
[game rodata literal sub-pools](game_rodata_literal_sub_pools.md). `config/data/us.json` records both owners. No
reference assembly, compiler flag or verifier change is involved.

`func_1509093C` morphs, colours and bobs the model of display list `0xB9` as the level `D_800CC2D0[0].unk_B2` rises.
Its raw HI16/LO16 pairs, at `0x150909A0`..`0x15091070`, load `0x8009DD28`..`0x8009DD3C` once each, in that order, and
no other reference function touches them. The same ROM holds `3CA3D70A 404CCCCD 3E4CCCCD 3E4CCCCD 3F19999A 3E4CCCCD`
there: the first blend speed `0.02f`, the first drift speed `3.2f`, the two `0.2f` margins below and above the progress
value, the minimum bob speed `0.6f` and the restart bob speed `0.2f`. `720.0f`, `-22.0f` and `0.25f` are among the
constants built with `lui`. The pool follows the `func_15090630` words directly in both the object and the ROM; it is
its own range, `.rodata.bc510_20` (0x18 bytes at object offset 0x20), mapped at `0x8009DD28` with an exact extent
assertion and recorded as owned in `config/data/us.json`. The function's former externs for these words are gone.

`func_150911F4` builds the overlay model matrix with `func_15043D90`. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_BC510/func_150911F4.s` load `0x8009DD40`, `0x8009DD44` and `0x8009DD48` once each, in that
order, and no other reference function touches them. The same ROM holds `4081999A 4426C000 C4D08000` there (`4.05f`,
`667.0f`, `-1668.0f`); `-11.0f`, `-1.0f` and `152.0f` are built with `lui`. `scripts/split_game_rodata.py` places the
pool in `.rodata.bc510_38` (0xC bytes at object offset 0x38), mapped at `0x8009DD40` with an exact extent assertion and
recorded as owned in `config/data/us.json`. It follows the `func_1509093C` pool directly in both the object and the ROM.

`func_15093B58` draws the round radar of each player view and the coloured dots on it. Its raw HI16/LO16 pairs, at
`0x15093BA8`..`0x15094144`, load `0x8009DE7C`..`0x8009DE90` once each, in that order, and no other reference function
touches them. The same ROM holds `3C5D2F1A 3FAA1CAD 3CA5E354 3F5BA5E4 3F952F24 3C8EFA2E` there: the range scale
`0.013499999f`, the zoomed dot scale `1.3290001f`, the wider range scale `0.02025f`, the zoomed size factor
`0.85800004f`, the zoomed texture step factor `1.1655011f` and the degree-to-radian factor `0.01745328f` (one ROM word
that differs from the usual `0.017453292f`, `3C8EFA35`). `3136.0f`, `7744.0f` and `1.0f` are built with `lui`. The
pool is `.rodata.bc510_174` (0x18 bytes at object offset 0x174), mapped at `0x8009DE7C` with an exact extent assertion
and recorded as owned in `config/data/us.json`. The ROM words `0x8009DE94`..`0x8009DE9C` after it are zero, and
`0x8009DEA0` is read by `game_C1D70`.

`func_150918EC` draws the race HUD. It owns two switch tables and four float literals, which fill the ROM between the
`func_150911F4` and `func_15093B58` pools without a gap:

| Object offset | Size | Address | Content |
| --- | --- | --- | --- |
| 0x44 | 0xE4 | `0x8009DD4C` | 57 targets for the model kind less 9 (cases 0x9..0x41), bound `sltiu 0x39` at `0x15092160`, dispatch at `0x1509216C`/`0x15092174` |
| 0x128 | 0x3C | `0x8009DE30` | 15 targets for the model kind less 0x30 (cases 0x30..0x3E), bound `sltiu 0xF` at `0x150927A0`, dispatch at `0x150927B0`/`0x150927B8` |
| 0x164 | 0x10 | `0x8009DE6C` | `3C54FDF4 3FC7AE14 4059999A 40666666`: map scale `0.013f`, its factor `1.56f` when `D_8008FE1C` is not 1, dot offsets `3.4f` and `3.6f` |

Every table word points into `func_150918EC`. The literals are loaded once each, in that order, at
`0x150930B8`..`0x15093568`, and no other reference function touches them. The four ranges `.rodata.bc510_44`, `_128`,
`_164` and `_174` have exact extent assertions and are recorded as owned in `config/data/us.json`. The object's
`.rodata` now has 0x18C bytes of payload and 4 zero alignment bytes (extent 0x190). The function's former externs for
the literals are gone.
