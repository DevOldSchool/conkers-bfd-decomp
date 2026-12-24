# US game_121A20 streak float constants

`func_150F4DEC` accumulates a spawn budget, then emits pairs of streak endpoints around the camera yaw through
`func_150F4570`. Its raw HI16/LO16 pairs in `asm/nonmatchings/game_121A20/func_150F4DEC.s` address the words
0x800A1A98..0x800A1AAB in first-use order. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds `3D50E561 3E1CAC09 3F360B61 43BE8000
3D99999A` there: the single-precision values of `0.051000003f`, `0.15300001f`, `0.7111111f`, `381.0f` and `0.075f`.

The `381.0f` word comes from the integer literal `381` multiplying the `f32` random value: IDO converts the
constant at compile time and loads it from rodata once, before the loop, for both endpoint radii. `254.0f`, `212.0f`,
`-133.0f`, `180.0f`, `10.0f`, `5.0f` and `1.0f` are built with `lui`. The scale factor `0.075f` is loaded once for
the multiply and the add. With extern symbols the candidate scored CURRENT 961; with the literals the function is
`CURRENT (0)`.

`func_150F4570`, the streak spawner called by `func_150F4DEC`, loads eight words from `0x800A1A64..0x800A1A83` in
first-use order: `40C90FDB 3E4CCCCD 3DA3D70B 40C90FDB 41AF3959 C12F3959 41AF3959 C12F3959`, the values of
`6.2831855f`, `0.2f`, `0.080000006f`, `6.2831855f`, `21.903002f`, `-10.951501f`, `21.903002f` and `-10.951501f`. With
extern symbols the candidate scored CURRENT 300; with the literals, its byte parameters typed `u8` as the raw `lbu`
homes show (also in the local prototype used by `func_150F4DEC`, which stays `CURRENT (0)`) and the descriptor's
`field69` typed `s8`, the function is `CURRENT (0)`.

`func_150F4A38` sets the actor's opacity from 0 at a camera distance of 500 to 255 at 1200:
`(u32) ((f64) (distance - 500.0f) * 0.0014285714285714286 * 255.0)`. Its two doubles are the ROM words
`3F5767DC E434A9B1` at `0x800A1A88` and `406FE000 00000000` at `0x800A1A90`, in that order.

## One whole placement (2026-12-24)

Until 2026-12-24 the unit had a split layout. `func_150F4A38` read the two doubles through the extern symbols
`D_800A1A88` and `D_800A1A90`, the object had 0xB0 bytes of `.rodata` (the four tables, the `func_150F4570` words, the
`func_150F4DEC` words and 8 zero alignment bytes), and `scripts/split_game_rodata.py` cut it into
`.rodata.121a20_0`, `.rodata.121a20_74` and `.rodata.121a20_94`, which `config/game/us-rodata.ld` placed at
`0x800A19F0`, `0x800A1A64` and `0x800A1A98`. The doubles were extern because, before the tables were defined, the
object's `.rodata` began with the `func_150F4570` words, and as literals the doubles would have been 8-aligned at
object offset 0x20, not at the ROM's relative offset 0x24.

With the four tables defined (0x74 bytes, [rows](game_rodata_tables.md)) that reason no longer holds, and the source
now writes the doubles as literals. The object's `.rodata` is 0xC0 bytes with no relocation:

| Object offset | Size | Runtime address | Content |
| --- | --- | --- | --- |
| 0x0 | 0x74 | 0x800A19F0 | the four tables |
| 0x74 | 0x20 | 0x800A1A64 | the eight words of `func_150F4570` |
| 0x94 | 0x4 | 0x800A1A84 | zero word, the compiler's alignment of the first double |
| 0x98 | 0x10 | 0x800A1A88 | the two doubles of `func_150F4A38` |
| 0xA8 | 0x14 | 0x800A1A98 | the five words of `func_150F4DEC` |
| 0xBC | 0x4 | 0x800A1AAC | zero bytes, the section's padding to 16 |

The whole section equals ROM `0x800A19F0`-`0x800A1AB0`, and the unit's code, with the section placed at
`0x800A19F0`, is the ROM's. `game_121A20.o` therefore leaves `GAME_SPLIT_RODATA_OBJS` and
`scripts/split_game_rodata.py` `LAYOUTS`; `config/game/us-rodata.ld` places the whole object `.rodata` at
`0x800A19F0` and asserts its 0xBC payload, and `scripts/trim_game_rodata.py` drops the four zero bytes after it (the
ROM has zero there too; `game_1227F0`'s table starts at `0x800A1AB0`). The three base symbols and the per-range
assertions are gone, the two `extern f64` declarations are removed from `include/globals.h`, and
`config/data/us.json` names one `.rodata` owner. No reference assembly, compiler flag or verifier change is involved.

Checked per object only: the compiled object's code, `.rodata` and `.data` against the ROM at these placements, for
this unit and for `game_127060`, which reads the tables. No link, integrated build or report has run on this state.
