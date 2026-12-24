# US game_10D7B0 float constants

`func_150E03F8` builds a random velocity with `func_15143794`, scales it, and
spawns a particle through `func_151A26EC`. It loads five per-function rodata
constants with `lui`/`lwc1` pairs: `D_800A0FBC` scales the random launch speed,
`D_800A0FC0` and `D_800A0FC4` form the velocity scale, and `D_800A0FC8` and
`D_800A0FCC` form the spin term. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`) contains big-endian
`40BBD70A 3E2D0E57 3E3E76C9 3E6B851F BEAC8B44` at `0x800A0FBC`, exactly the
single-precision values of `5.87f`, `0.16900001f`, `0.186f`, `0.23f` and
`-0.337f`; the game-data base is `0x80082B20`.

With extern symbols the best candidate reached CURRENT (1008). The literals in
load order, with the first random scale and the second random integer computed
before their calls (the same shape as `func_151B86F4` in game_1E58B0), reproduce
the raw function (CURRENT 0). The generated `build/us/src/game/game_10D7B0.o`
has the 32-byte `.rodata`
`40bbd70a3e2d0e573e3e76c93e6b851fbeac8b44000000000000000000000000`: the five
constants in load order followed by twelve zero alignment bytes, with no data
relocations. The preceding words `D_800A0FB4` and `D_800A0FB8` are loaded by
`func_150E0348` through extern symbols; neither is owned by this mapping.

`config/game/us-rodata.ld` places this pool in an INFO section at the original
address with `SUBALIGN(4)`, an exact 32-byte extent assertion and a 24-byte
payload-size symbol (see the `func_150E05F8` section below). `config/data/us.json` records the source owner and its
completed-path alias. The original data archive supplies the runtime bytes.

The function passed independent full-span `CURRENT (0)`, layout, progress and
whitespace checks. Clean batch verification remains the linked integration gate.
No reference assembly, compiler options or verifier rules changed.

## func_150E05F8 literal

`func_150E05F8` maps a distance onto a 0..255 fade between two thresholds. Its
first `lui`/`lwc1` pair addresses `0x800A0FD0`, which the US ROM holds as
`4520A000` (`2570.0f`). Written as the C literal `2570.0f`, IDO emits it as the
next word of this unit's `.rodata`, offset 0x14, i.e. exactly `0x800A0FD0`,
and the function reaches full-span `CURRENT (0)`. With the extern it stayed at
265 (the reference loads the constant at the very top). The object's `.rodata`
is now `40bbd70a3e2d0e573e3e76c93e6b851fbeac8b444520a0000000000000000000`: 0x18
payload bytes and eight zero alignment bytes, so the 32-byte extent is
unchanged and the payload-size symbol grows from 0x14 to 0x18.

The upper threshold at `0x800A0FD4` (`4570A000`, `3850.0f`) was an extern until 2026-12-24: written in place as
`1 / (3850.0f - 2570.0f)` the compiler folds the quotient into one constant (`3A4CCCCD`), which the ROM does not
have; the ROM loads the word once (`lui` at `0x150E0628`, `lwc1` at `0x150E0678`), compares with it and subtracts
`2570.0` from it in code. A local initialised with the literal, `f32 fadeEnd = 3850.0f;`, used in the comparison
and in the difference, compiles to the ROM's code, and the literal is the next word of the pool. The local is not
the only form: `fadeStart = 2570.0f` as the only local, both bounds as locals in either order, and an assignment in
place of the initialiser give the same code. The ROM shows only that one bound was not a literal operand of both
uses.

`10.900001f` is one unit in the last place above `10.9f`. `109.0f * 0.1f` and `10900 * 0.001f` both fold to the
word with the same code, so the factor is not determined and the literal is kept.

## The whole pool (2026-12-24)

`func_150E0348` read `0x800A0FB4` (`412E6667`) and `0x800A0FB8` (`3E6CC250`) through extern symbols (`lwc1` at
`0x150E03A8` and `0x150E03B0`). They are its literals `10.900001f` and `0.23121f`, the shortest spellings that round
to the two words; the function compiles to the same code. No other reference code names the three addresses.

The unit's literals now stand in function order from `0x800A0FB4` to `0x800A0FD8`: two of `func_150E0348`, five of
`func_150E03F8`, two of `func_150E05F8`. The object's `.rodata` is these nine words and twelve zero bytes, with no
relocation; `config/game/us-rodata.ld` places it at `0x800A0FB4` with a 0x24 extent assertion. Measured on the
compiled object (`romcheck`): the code of the five functions equals the ROM with every literal load resolved at
this placement, and the 36 bytes equal the ROM. The link, the full build and the report have not been run with this
change.

The two zero words after the pool, `0x800A0FD8` and `0x800A0FDC`, are read by no code; `game_10E510`'s tables start
at `0x800A0FE0`. The words before the pool, `0x800A0FA0`-`0x800A0FB4`, are `game_10D080`'s
([record](game_rodata_extern_float_literals.md)).

## The two tables (2026-12-24)

`func_150E06D8` addresses two tables: `0x800A0F70` (`lui`/`addiu` at `0x150E06F8`/`0x150E0714` and at
`0x150E07C0`/`0x150E07FC`) and `0x800A0F88` (`0x150E07E8`/`0x150E07F8`), each indexed by `arg1 * 12`. The ROM holds
`17, 0, 90`, `-17, 0, 90` at the first and `17, 0, 150`, `-17, 0, 150` at the second. The unit defines them as
`const Vec3f D_800A0F70[2]` and `const Vec3f D_800A0F88[2]` (they were `extern u8 []`). The count of two rests on fit
and on the mirrored values, not on a bound in the code ([row](game_rodata_tables.md)).

Spellings of the three uses compiled against the ROM, with the typed tables:

| First use (`source`) | Call arguments | Result |
| --- | --- | --- |
| `(s32 *)((u8 *)D_800A0F70 + arg1 * sizeof(Vec3f))` | `(s32)&D_800A0F70[arg1]`, `(s32)&D_800A0F88[arg1]` | 45 code words differ |
| same | `(s32)(D_800A0F70 + arg1)`, `(s32)(D_800A0F88 + arg1)` (kept) | equal |
| same | `(s32)&((Vec3f *)D_800A0F70)[arg1]`, `(s32)&((Vec3f *)D_800A0F88)[arg1]` | equal |
| `(s32 *)&D_800A0F70[arg1]` or `(s32 *)&D_800A0F70[arg1].x` | `(s32)&D_800A0F70[arg1]`, `(s32)&D_800A0F88[arg1]` | 45 code words differ |
| `(s32 *)(D_800A0F70 + arg1)` | `(s32)(D_800A0F70 + arg1)`, `(s32)(D_800A0F88 + arg1)` | 93 code words differ apart from relocation fields (the frame is 8 bytes larger) |

The compiler writes the tables before the unit's literals, so the object's `.rodata` is 0x60 bytes: 0x30 of tables,
the nine literals and twelve zero bytes. In the ROM `game_10D080`'s five words (`0x800A0FA0`-`0x800A0FB4`) stand
between the two parts, so the unit has a split layout of two pieces
([placements](game_rodata_literal_sub_pools.md)): `.rodata.10d7b0_0` at `0x800A0F70` and `.rodata.10d7b0_30` at
`0x800A0FB4`, each with an exact extent assertion. `game_10D080`'s last literal (`0x800A0FB0`) is followed
by this unit's first (`0x800A0FB4`) off a 16-byte address, which only one object gives: the functions of
`game_10D080` and `game_10D7B0` were compiled together. The tables start and end on 16-byte addresses, so their
place in front agrees with that without showing it. The units are not merged here; compiled as one file with the
tables defined before `game_10D080`'s pair, the object's `.rodata` is the ROM's `0x800A0F70`-`0x800A0FD8` and
eight zero bytes, so the zero bytes `0x800A0FD8`-`0x800A0FE0` are that object's padding.

Measured on the compiled object: `romcheck` (the code of the five functions with every relocation resolved at the
two placements, and both pieces against the ROM) and the split tool on the object (`split ok`, two placements
accepted by the order check). The link, the full build and the report have not been run with this change. The
eight zero bytes before the tables, `0x800A0F68`-`0x800A0F70`, are read by no code.
