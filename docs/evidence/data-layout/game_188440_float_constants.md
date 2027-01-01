# US game_188440 smoke emitter constants

`func_1515B21C` emits smoke puffs with random size, wobble and spin. Its raw HI16/LO16
pairs in `asm/nonmatchings/game_188440/func_1515B21C.s` (`1515B338`/`1515B33C`,
`1515B340`/`1515B344`, `1515B3C0`/`1515B3C4`, `1515B3C8`/`1515B3CC`,
`1515B3D0`/`1515B3D4`, `1515B400`/`1515B404`, `1515B54C`/`1515B550`,
`1515B560`/`1515B564`) address the eight words 0x800A6438..0x800A6457; no other
reference function touches them. The checksum-validated US game-data archive (ROM
SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base 0x80082B20) holds
`3F99999A 3F555555 3D75C28F 3D8F5C29 3E19999A 3DCCCCCD 447B4000 3A83126F` there,
exactly `1.2f`, `0.8333333f`, `0.06f`, `0.07f`, `0.15f`, `0.1f`, `1005.0f` and
`0.001f`. With `extern f32` symbols the deferred body scored CURRENT 5086; as
literals the function is `CURRENT (0)`.

The matching body passes the particle address to `func_151303BC` without an integer
cast. The file-local prototype now reads `void *func_151303BC(void *, u8, s32)`, and
the matched definition in `src/game/effects/sprite_effects.c` takes `void *arg0` (casting it to
`s32` for `func_15130374`); that definition stays `CURRENT (0)`.

`func_1515B674` spawns a burst of ten smoke particles. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_188440/func_1515B674.s` address the five words
0x800A6458..0x800A646B, which hold `44C56000 3C23D70A 3A83126F 43F48000 43968000`:
exactly `1579.0f`, `0.01f`, `0.001f`, `489.0f` and `301.0f`. Written as those
literals (and with `count = (func_150ADA20() % 1U) + 10`, the RAND_RANGE form already
used in `game_115F30.c` (now part of `tracer_streams_and_blasts.c`) and `twin_gun.c`, which keeps the reference's `divu` and
`count--` guard) the deferred body (CURRENT 5500) reaches `CURRENT (0)`.

The generated `game_188440.o` has 0x34 payload bytes of `.rodata`: the eight
`func_1515B21C` constants then the five `func_1515B674` constants in ROM order, with
no data relocations, padded to a 0x40 object extent. `config/game/us-rodata.ld` maps
it as an INFO section at 0x800A6438 with a 0x40 extent assertion and a 0x34 payload;
`config/data/us.json` records the owner. The word at 0x800A646C is zero in ROM; the
alignment tail beyond it is not part of the owned payload. The words
0x800A6420..0x800A6437 stay extern reads of the deferred `func_1515AF90`. No
reference assembly, compiler flag or verifier change is involved.

## The six words of func_1515AF90 (2026-12-24)

The paragraphs above describe the placement at `0x800A6438`. `func_1515AF90`, the unit's first function, is
matched, and the six words it reads are now literals, so the placement starts at `0x800A6420`. No other function
reads these words, and they stand in the order the function uses them:

| Address | Word | Literal | Load at |
| --- | --- | --- | --- |
| `0x800A6420` | `3F360B61` | `0.7111111f` | `0x1515AFF4` |
| `0x800A6424` | `44EDE000` | `1903.0f` | `0x1515B038` |
| `0x800A6428` | `46985800` | `19500.0f` | `0x1515B0B0` |
| `0x800A642C` | `C61C4000` | `-10000.0f` | `0x1515B0BC` |
| `0x800A6430` | `C61C4000` | `-10000.0f` | `0x1515B11C` |
| `0x800A6434` | `3A83126F` | `0.001f` | `0x1515B190` |

The unit stood among the units not converted because the plain literal form changed the code size: the source
had `func_150ADA68(); packet.scale = 195.0f * D_800A6434;`, and `195.0f * 0.001f` folds into the single constant
`3E47AE15` (one unit in the last place above `0.195f`), so the multiply at `0x1515B19C` disappears (589 code words differ). The ROM calls
`func_150ADA68` at `0x1515B17C`, drops the result and multiplies `195.0f` by the `0.001f` word at run time.
`func_1515B21C` and `func_1515B674` of this unit scale a random value with a base in one form:
`(func_150ADA68() * 105.0f + 105.0f) * 0.001f`. Written in that form with a range of zero,
`(func_150ADA68() * 0.0f + 195.0f) * 0.001f`, the function compiles to the ROM's code; that statement replaces the
bare call. It is not the only form that does: with the bare call kept, a local that holds `0.001f` or the base, and
`packet.scale = 195.0f; packet.scale *= 0.001f;`, give the same code. The range of zero is used because it accounts
for the dropped call and the unfolded product in one statement of the unit's own form. `* 0`, `* 0.0`, a
block-scope local and `/ 1000.0f` do not give the ROM's code. `game_1C0B10` has the same form
([record](game_1c0b10_float_constants.md)).

The object's `.rodata` is now `0x50` bytes: `0x4C` bytes equal to the ROM at `0x800A6420`-`0x800A646C` (the six
words, then the thirteen it already owned) and four zero padding bytes, zero in the ROM too. The placement is at
`0x800A6420` with a `0x4C` extent assertion, and `config/data/us.json` records the owner at that address.

Measured on the object alone. No link, integrated build or report has run on this state.
