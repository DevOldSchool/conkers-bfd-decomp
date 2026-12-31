# US characterflamethrower preset scale constants

`func_1519C9C4` fills a flamethrower preset and starts with two scale factors.
Its raw HI16/LO16 pairs in
`asm/nonmatchings/effects/characterflamethrower/func_1519C9C4.s` load
`0x800A8AFC` and `0x800A8B00`, and no other reference function touches those
words. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds
`3DCCCCCD` (`0.1f`) and `3D4CCCCD` (`0.05f`) there; the C source writes them as
the literals `0.1f` and `0.05f`.

The generated `characterflamethrower.o` has 0x10 bytes of `.rodata`
(`3dcccccd 3d4ccccd 00000000 00000000`): the two constants and 8 zero
alignment bytes, with no data relocations. The alignment bytes fall on
`0x800A8B04..0x800A8B0B` (`0.87f`, ...), which the same function still reads
through extern symbols together with the rest of the preset words up to
`0x800A8B70`; only the 0x8 payload is owned and compared.
`config/game/us-rodata.ld` maps the object as an INFO section at `0x800A8AFC`
with a 0x10 extent assertion and a 0x8 payload; `config/data/us.json` records
the owner. No reference assembly, compiler flag or verifier change is involved.

## func_151987CC sub-pool (round-24)

`func_151987CC` tests the flamethrower's recorded points against every
collision actor and adds `2500.0f` to the squared actor radius. Its raw
HI16/LO16 pair (`0x151987D8`/`0x151987DC`) loads `0x800A8ADC`, which the
checksum-validated archive holds as `451C4000` (2500.0). With the extern symbol
the deferred body scored CURRENT 1088; as a literal the function is
`CURRENT (0)`. Its loop bound is written as the 25-entry `D_800CC2D0` array
instead of the reference's end symbol `D_800D121C`
(`D_800CC2D0 + 25 * 0x32C`); the linked-alias proof resolves that address at
`finish`, so the now-unused `D_800D121C` declaration was removed.

`func_151987CC` precedes `func_1519C9C4`, so the object's `.rodata` is now
`451c4000 3dcccccd 3d4ccccd 00000000` (0x10 bytes, 0xC payload). The words
0x800A8AE0..0x800A8AF8 between the two pools stay extern reads of other members
(`func_15199C34`, `func_1519A9A4`, `func_1519B4B8`), so characterflamethrower
becomes a split unit: `scripts/split_game_rodata.py` splits it into
`.rodata.characterflamethrower_0` (0x4 at 0x800A8ADC) and
`.rodata.characterflamethrower_4` (0x8 at 0x800A8AFC), each with an exact
linker size assertion, as described in
[game rodata literal sub-pools](game_rodata_literal_sub_pools.md). The object
joins `GAME_SPLIT_RODATA_OBJS`, and `config/data/us.json` records both
sections. The earlier string and literal words (`D_800A8A84` and the
`D_800A8AA4..D_800A8AD8` constants) stay extern reads of other members.

## func_1519B4B8 sub-pool (round-27)

`func_1519B4B8` draws the flame trail as a camera-facing strip. Before drawing
it culls the trail's bounding volume with `func_150A6360`, passing `20000.0f`
as its last argument. Its raw HI16/LO16 pair (`0x1519B628`/`0x1519B630`)
loads `0x800A8AF4`, which the checksum-validated archive holds as `469C4000`
(20000.0). No other reference function loads that word. The other float
operands (`0.5f`, `0.0f`) are built with `lui` or `$zero` and need no rodata.

`func_1519B4B8` lies between `func_151987CC` and `func_1519C9C4`, so the
object's `.rodata` is now `451c4000 469c4000 3dcccccd 3d4ccccd` (0x10 bytes,
all payload, no data relocations). The splitter layout becomes three pools:
`.rodata.characterflamethrower_0` (0x4 at 0x800A8ADC),
`.rodata.characterflamethrower_4` (0x4 at 0x800A8AF4, new) and
`.rodata.characterflamethrower_8` (0x8 at 0x800A8AFC, the preset pool formerly
named `_4`), each with an exact linker size assertion and a matching
`config/data/us.json` record. The words 0x800A8AE0..0x800A8AF0 and 0x800A8AF8
stay extern reads of other members (`func_1519A9A4` reads `D_800A8AF0`).

The match also names three fields that the trail reads and that were padding:
`CharacterFlamethrowerState.width` (+0x2C), `alpha3A` (+0x3A) and `texture144`
(+0x144), and the moving point's `alpha` (+0x20) and `texture` (+0x24). The
record sizes do not change.

## func_1519A9A4 sub-pool (round-33)

`func_1519A9A4` advances the flame jet, wraps its phase with `16383.0f` and
spawns sparks whose packet scales are `24.222889f` and `3.4404585f`. Its raw
HI16/LO16 pairs (`0x1519ADBC`/`0x1519ADC0`, `0x1519B0B8`/`0x1519B128`,
`0x1519B168`/`0x1519B170`) load `0x800A8AE8`, `0x800A8AEC` and `0x800A8AF0`,
which the checksum-validated archive holds as `467FFC00`, `41C1C87A` and
`405C3079`. No other reference function loads those words. The words
`0x800A8AE0` (`3D03126F`, 0.032) and `0x800A8AE4` (`C61C4000`, -10000.0) stay
extern reads of the still-raw `func_15199C34`, and `0x800A8AF8` stays an extern
read of `func_1519C9C4`.

`func_1519A9A4` lies between `func_151987CC` and `func_1519B4B8`, so the
object's `.rodata` is now `451c4000 467ffc00 41c1c87a 405c3079 469c4000
3dcccccd 3d4ccccd 00000000` (0x20 bytes, 0x1C payload, no data relocations).
The splitter layout becomes four pools: `.rodata.characterflamethrower_0`
(0x4 at 0x800A8ADC), `.rodata.characterflamethrower_4` (0xC at 0x800A8AE8,
new), `.rodata.characterflamethrower_10` (0x4 at 0x800A8AF4, formerly `_4`)
and `.rodata.characterflamethrower_14` (0x8 at 0x800A8AFC, formerly `_8`),
each with an exact linker payload assertion and a matching
`config/data/us.json` record; the zero tail is dropped by the game data link.

The match also types `func_1513D2F0`'s packet and texture arguments as
`void *` in its definition (`src/game/effects/quad_and_beam_effects.c`), as its body already
uses them; that change is byte-neutral for `quad_and_beam_effects.c`.

## func_15198110 pool (round-35)

`func_15198110` spawns one flame particle packet per unit of accumulated
emission and copies its motion template into the new particle. Its raw
HI16/LO16 pairs load the eleven words 0x800A8AB0..0x800A8AD8, which the
checksum-validated archive holds as `46C46200 45D26800 3F53F7CF 3F40C49C
BC449BA6 41F0B96F 4192D784 407D8D26 403AD3CC 4101DD62 3F4CCCCD` (25137.0,
6733.0, 0.828, 0.753, -0.012, 30.090544, 18.355232, 3.96174, 2.919177,
8.116549, 0.8). No other reference function loads them; the `1.0f`, `0.5f`
and `0.0f` operands are built with `lui` or `$zero`.

`func_15198110` precedes `func_151987CC` in the source, and its pool ends at
0x800A8ADC, where the `func_151987CC` word starts. The first sub-pool therefore
grows to `.rodata.characterflamethrower_0` (0x30 at 0x800A8AB0), and the later
pools move to object offsets 0x30, 0x3C and 0x40
(`.rodata.characterflamethrower_30`, `_3c`, `_40`) at unchanged addresses. The
object's `.rodata` is 0x50 bytes (0x4C payload). `config/data/us.json` and
the linker size assertions follow the new section names.

## func_15199C34 pool merge (round-36)

`func_15199C34` updates the flame jet: it offsets the nozzle point along the
owner's facing by `0.032f` and gives each smoke puff a `-10000.0f` motion
limit. Its raw HI16/LO16 pairs (`0x15199D58`/`0x15199D5C` and
`0x1519A184`/`0x1519A1A4`) load `0x800A8AE0` and `0x800A8AE4`, which the checksum-validated
archive holds as `3D03126F` (0.032) and `C61C4000` (-10000.0). No other
reference function loads those words.

`func_15199C34` lies between `func_151987CC` and `func_1519A9A4`, so its two
words fill the gap between the first two sub-pools and the pools up to
`func_1519B4B8` become contiguous: the object's `.rodata` is `46C46200 ...
451C4000 3D03126F C61C4000 467FFC00 41C1C87A 405C3079 469C4000 3DCCCCCD
3D4CCCCD` (0x50 bytes, all payload, no data relocations). The splitter layout
shrinks to two pools: `.rodata.characterflamethrower_0` (0x48 at 0x800A8AB0)
and `.rodata.characterflamethrower_48` (0x8 at 0x800A8AFC, formerly `_40`);
`0x800A8AF8` stays an extern read of `func_1519C9C4`. Both sections keep an
exact linker payload assertion and a `config/data/us.json` record.
