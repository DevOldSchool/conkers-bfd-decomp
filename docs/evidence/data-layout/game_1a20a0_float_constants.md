# US game_1A20A0 float constants

`func_1517725C` swings two pairs of model vertices by converting degrees to radians four times. Its raw HI16/LO16
pairs in `asm/nonmatchings/game_1A20A0/func_1517725C.s` address four consecutive words at
`0x800A71AC..0x800A71BB` (`15177294`/`15177298`, `151772C4`/`151772D0`, `1517730C`/`15177344`,
`1517735C`/`15177368`). No other reference function touches them. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds `3C8EFA35` in each word, the
single-precision value of `0.017453292f` (pi / 180). IDO emits a separate pool word for each written use of the
literal, so the four `0.017453292f` multiplications in the C source produce exactly these four words in load order.

With `extern f32 D_800A71AC..D_800A71B8` the deferred body scored CURRENT 1884; as literals the function is
`CURRENT (0)`.

`func_15174BF0` spawns leaf actors and scales a random yaw step by `0.01f`. Its raw HI16/LO16 pair
(`15174CC4`/`15174CD4` in `asm/nonmatchings/game_1A20A0/func_15174BF0.s`) addresses `0x800A7174`, which holds
`3C23D70A` (0.01) in the same ROM. No other reference function touches that word; the identical value at
`0x800A7178` is the `0.01f` literal of `func_15175390` (below). The byte table at `0x800A7170`, which three members read,
is defined in the unit since 2026-12-24 ([rows](game_rodata_tables.md)). With `extern f32 D_800A7174` the deferred body scored CURRENT 2285; as a literal the function is
`CURRENT (0)`.

`func_15175958` (round-37) loads twelve words at `0x800A717C..0x800A71AB` through raw HI16/LO16 pairs to
`D_800A717C`..`D_800A71A8` in `asm/nonmatchings/game_1A20A0/func_15175958.s`: `C5596000 45712000 3FC90FDB
3C3C6A7F 3E4CCCCD 3E199999 3BAA10E0 404CCCCD C5596000 45712000 C541C000 3C8EFA35` (-3478, 3858, 1.5707964,
0.0115, 0.2, 0.14999999, 0.00519, 3.2, -3478, 3858, -3100, 0.017453292) in the same ROM. As C literals in load
order the function is text `CURRENT (0)`; the pool ends exactly where the radian pool starts.

`func_15175390` scales a random yaw step by `0.01f` as well. Its HI16/LO16 pair ending at `15175764` addresses
`0x800A7178` (`3C23D70A`), and no other reference function touches that word. `func_15175390` stands between
`func_15174BF0` and `func_15175958`, so the word is where the object puts that function's literal. Written as
`0.01f` instead of `extern f32 D_800A7178` (2026-12-24) the function compiles to the same code; the declaration,
which nothing else used, is removed from `include/globals.h`.

The generated `game_1A20A0.o` has rodata of the four-byte table, `3c23d70a` (`func_15174BF0`), `3c23d70a`
(`func_15175390`), the twelve `func_15175958` words, then the four radian constants (function order) and 4 zero
alignment bytes, 0x50 in all, with no data relocations. It equals ROM `0x800A7170`-`0x800A71C0` as one piece, so the
unit is no longer a split unit: `config/game/us-rodata.ld` places the whole `.rodata` at `0x800A7170` with a 0x4C
extent assertion (the payload up to the end of the last literal; the four bytes after it are zero in the ROM and
`game_1A48C0`'s placement starts at `0x800A71C0`), and `config/data/us.json` records one owner. Checked on the
object alone (code and whole `.rodata` against the ROM); no link has run on this placement. No reference assembly,
compiler flag or verifier change is involved.
