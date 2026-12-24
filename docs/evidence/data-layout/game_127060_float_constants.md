# US game_127060 burst and transform float constants

## The unit's `.rodata` since 2026-12-24

The unit defines the tables its functions read. Its compiled `.rodata` is
`0xE0` bytes with no relocation: `0x70` of tables, `0x64` of literals and
twelve zero alignment bytes. In the ROM the two parts are not adjacent:

| ROM range | Bytes | Contents | Read by | Source |
| --- | ---: | --- | --- | --- |
| `0x800A1CC0`-`0x800A1CCC` | 12 | `D_800A1CC0`, a light offset | `func_150F9BB0` | this unit |
| `0x800A1CCC`-`0x800A1CFC` | 48 | `D_800A1CCC`, `D_800A1CD8`, `D_800A1CE4`, `D_800A1CF0`, the ends of two lines | `func_150FA1B8` | this unit |
| `0x800A1CFC`-`0x800A1D20` | 36 | `D_800A1CFC`, three spray positions | `func_150FA520` | this unit |
| `0x800A1D20`-`0x800A1D30` | 16 | initializer of the local `const s16 kinds[8]` | `func_150FAE18` | this unit |
| `0x800A1D30`-`0x800A1D60` | 48 | four joint-space points | `func_150FB324` of `game_128790` | `game_data_800A1D30.c` |
| `0x800A1D60`-`0x800A1DC4` | 100 | literals | `func_150F9BB0`, `func_150FA1B8`, `func_150FA520`, `func_150FAAEC`, `func_150FB188` | this unit |
| `0x800A1DC4`-`0x800A1DD0` | 12 | zero bytes | | not placed |

`scripts/split_game_rodata.py` cuts the section into `.rodata.127060_0`
(object offset 0, `0x70` bytes, one `const` range) and `.rodata.127060_70`
(offset `0x70`, `0x64` bytes, the literal pool); `config/game/us-rodata.ld`
places them at `0x800A1CC0` and `0x800A1D60` with exact extent assertions,
and `config/data/us.json` records two owner rows. `game_127060.o` is in
`GAME_SPLIT_RODATA_OBJS`. The initializer at `0x800A1D20` has no name; the
tool accepts the reference to it because the unit has a single `const` range.
Each piece equals the ROM, and the code is the ROM's with every relocation
resolved at these placements.

The 48 bytes between the pieces stay in the data-only file. The unit holds
two pieces only because of them: with the four points defined in this unit
after `func_150FAE18` (a scratch copy, compiled only), the object's `.rodata`
is one piece of `0x110` bytes equal to `0x800A1CC0`-`0x800A1DD0`. Whether the
points are this unit's globals, the initializers of locals of `func_150FB324`
or another object's is not shown; see the unit's row in
[GAME constant tables](game_rodata_tables.md), which also says what the
tables' counts rest on, and [GAME data files](game_data_files.md).

This is a per-object comparison; no link has run on this state. The sections
below are the records of the rounds that matched the literals' functions.

## Literals

`func_150FB188` stores the same per-function rodata constant `D_800A1DC0` into two transform fields before calling `func_15157DEC`. With the extern symbol IDO allocates the function differently (CURRENT 654); the `0.3f` literal reproduces the raw function (CURRENT 0). The checksum-validated US game-data archive contains big-endian `3E99999A` (0.3) at 0x800A1DC0, followed by zero words.

`func_150F9BB0` spawns a burst owner, two sparks and two glows. Its raw HI16/LO16 pairs in `asm/nonmatchings/game_127060/func_150F9BB0.s` address 13 words at 0x800A1D60..0x800A1D93 in first-use order:

| Address | Word | Literal |
| --- | --- | --- |
| `0x800A1D60` | `4170B96F` | 15.045272f |
| `0x800A1D64` | `40BBC3D6` | 5.8676558f |
| `0x800A1D68` | `4141C87A` | 12.111444f |
| `0x800A1D6C` | `3ECAD752` | 0.396174f |
| `0x800A1D70` | `3DD58454` | 0.1042563f |
| `0x800A1D74` | `3F050D7E` | 0.5197371f |
| `0x800A1D78` | `3EB026C8` | 0.34404588f |
| `0x800A1D7C` | `434F8000` | 207.5f |
| `0x800A1D80` | `42493333` | 50.3f |
| `0x800A1D84` | `41F73333` | 30.9f |
| `0x800A1D88` | `3DCCCCCD` | 0.1f |
| `0x800A1D8C` | `3F333333` | 0.7f |
| `0x800A1D90` | `358637BD` | 0.000001f |

`0.5f`, `160.0f`, `95.0f`, `100.0f` and `1.0f` are built with `lui`. The raw function was never matched before; with these literals and local spark, glow and event records it is `CURRENT (0)`. ROM SHA1 is `4cbadd3c4e0729dec46af64ad018050eada4f47a`; game-data base 0x80082B20.

`func_150FA520` spawns a spray, a splash and a drop. Its raw HI16/LO16 pairs in `asm/nonmatchings/game_127060/func_150FA520.s` address 8 words at 0x800A1D98..0x800A1DB7 in first-use order:

| Address | Word | Literal |
| --- | --- | --- |
| `0x800A1D98` | `407851EB` | 3.8799999f |
| `0x800A1D9C` | `3F31A9FC` | 0.694f |
| `0x800A1DA0` | `3EE66667` | 0.45000002f |
| `0x800A1DA4` | `415E6667` | 13.900001f |
| `0x800A1DA8` | `BFA20C4A` | -1.266f |
| `0x800A1DAC` | `3EEE978E` | 0.46600002f |
| `0x800A1DB0` | `3E99999A` | 0.3f |
| `0x800A1DB4` | `44AB2DC2` | 1369.4299f |

With these literals and local spray, splash and drop records the raw function is `CURRENT (0)` (round-32).

`func_150FA1B8` loads `0x800A1D94` (`3FA72B03`, 1.3060001f) through one HI16/LO16 pair at 0x150FA3C8/0x150FA3D0, and `func_150FAAEC` loads `0x800A1DB8` (`3DA3D70B`, 0.080000006f) and `0x800A1DBC` (`3E3851EC`, 0.18f). With those literals both functions are `CURRENT (0)` (`func_150FA1B8` was the last raw member of the unit), and the unit's literal words now tile `0x800A1D60..0x800A1DC3` without a gap, in function order: `func_150F9BB0` (0x34 bytes), `func_150FA1B8` (0x4), `func_150FA520` (0x20), `func_150FAAEC` (0x8) and `func_150FB188` (0x4).

The generated `game_127060.o` therefore had one contiguous 0x64-byte literal pool with no data relocations, followed by zero alignment bytes (it still has that pool, now after the 0x70 bytes of tables described at the top of this page, and the whole-object placement of this paragraph is replaced by the two pieces named there). At that time the earlier sub-pool split in `scripts/split_game_rodata.py` was removed: `config/game/us-rodata.ld` mapped the whole object `.rodata` as one INFO section at `0x800A1D60` with an exact 0x64 extent assertion, and `config/data/us.json` records one owner. No reference assembly, compiler flag or verifier change is involved.
