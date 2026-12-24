# US game_83300 velocity, landing and jump float constants

`func_1505A770` integrates a velocity at 0x20 into a position at 0x18 in fixed 0.1-second steps. Its raw code loads three per-function rodata constants:

- `D_800994DC` (0.1) once into `$f12`, shared by the step count `D_800D1550 / 0.1f` and the decrement `velocity_scale * 0.1f`.
- `D_800994E0` (0.05) in the peeled remainder iterations of the step loop.
- `D_800994E4` (0.05) in the four-way unrolled body of the same loop.

The two 0.05 words are IDO's per-copy literal loads after it unrolls one source loop, so a single extern symbol cannot reproduce them; the C uses the literals `0.1f` and `0.05f`. The checksum-validated US game-data archive contains big-endian `3DCCCCCD 3D4CCCCD 3D4CCCCD` at 0x800994DC (0.10000000149011612, 0.05000000074505806 twice). ROM SHA1 is `4cbadd3c4e0729dec46af64ad018050eada4f47a`; game-data base 0x80082B20.

The generated `build/us/src/game/game_83300.o` has rodata `3dcccccd3d4ccccd3d4ccccd00000000`: the three constants in load order followed by 4 zero alignment bytes, with no data relocations. The following word `D_800994E8` (0.4) belongs to `func_1505A9AC`, whose pool is described below. The remaining constants in `func_1505A770` (-500.0, 0.5) are `lui` immediates and need no rodata.

The INFO mapping retains linked bytes for verification without appending to the code-only payload. A size assertion detects unexpected constant-pool growth. The function reached full registered CURRENT (0) with focused layout, progress and whitespace checks passed; the clean linked verify-batch result is recorded in the commit that adds this mapping. No reference assembly, compiler flag or verifier changes are involved.

Update: `func_1505F188` added a second pool at 0x8009962C. The unit is now
split, and this pool is mapped as the exact 0x30-byte `.rodata.83300_40`
section (0xC bytes before round 45, which also moved it to offset 0x28; offset 0x40 since the unit's
tables were defined on 2026-12-24) with no payload-size symbol. See
[literal sub-pools](game_rodata_literal_sub_pools.md).

## func_1505A9AC (round 45)

`func_1505A9AC` settles an actor on the floor height it is given. Its raw code loads nine
rodata constants, each once, in this order. The words directly follow the `func_1505A770`
pool in ROM, and the two functions are adjacent in the unit, so the pools share one range.

| Address | ROM word | Value | `lwc1` | Use |
| --- | --- | --- | --- | --- |
| `0x800994E8` | `3ECCCCCD` | 0.4 | `0x1505AAC4` | speed factor when falling faster than 25 |
| `0x800994EC` | `3F59999A` | 0.85 | `0x1505AAE4` | vertical speed factor below the offset floor |
| `0x800994F0` | `BFF33333` | -1.9 | `0x1505AAF4` | value stored at +0x24 below the offset floor |
| `0x800994F4` | `400CCCCD` | 2.2 | `0x1505AB38` | value stored at +0x24 above it |
| `0x800994F8` | `3FA66666` | 1.3 | `0x1505ACE4` | default animation rate after a long fall |
| `0x800994FC` | `47AFC800` | 90000.0 | `0x1505ADAC` | bound on the height at +0x1CC |
| `0x80099500` | `3F333333` | 0.7 | `0x1505B220` | speed factor on landing |
| `0x80099504` | `3DCCCCCD` | 0.1 | `0x1505B48C` | height kept when flag 8 of +0x100 is set |
| `0x80099508` | `3F19999A` | 0.6 | `0x1505B544` | speed factor when +0x109 is set |

The C uses the literals in the same order, so `.rodata.83300_40` is 0x30 bytes at
`0x800994DC`-`0x8009950B`. The words from `0x8009950C` to the `func_1505E874` table at
`0x80099540` are read by later members and keep their extern symbols.

## func_1505F298 (round 45)

`func_1505F298` handles an actor's jump input. Its raw code loads 22 rodata constants, each
once and in this order. Repeated values have a word each (1.2 three times, 0.6 and 1.4
twice), as IDO emits for literals. The words fill the gap between the `func_1505F188` pool
and the `func_150611E8` pool, which is where the function sits in the unit.

| Address | ROM word | Value | `lwc1` | Use |
| --- | --- | --- | --- | --- |
| `0x80099634` | `40533333` | 3.3 | `0x1505F4DC` | value stored at +0x24 when jumping with +0xAD == 1 |
| `0x80099638` | `3F99999A` | 1.2 | `0x1505F5E0` | rate of animation 0x22 |
| `0x8009963C` | `3F99999A` | 1.2 | `0x1505F600` | rate of animation 0xCE |
| `0x80099640` | `3F99999A` | 1.2 | `0x1505F638` | rate of animation 0xD1 |
| `0x80099644` | `3F666666` | 0.9 | `0x1505F66C` | rate of animation 0xCC |
| `0x80099648` | `3E4CCCCD` | 0.2 | `0x1505F67C` | step that lowers +0xC0 |
| `0x8009964C` | `400CCCCD` | 2.2 | `0x1505F780` | rate of animation 0xEA |
| `0x80099650` | `3F4CCCCD` | 0.8 | `0x1505FAFC` | rate of animation 0x37 |
| `0x80099654` | `3FB33333` | 1.4 | `0x1505FB24` | rate of animation 0x19E |
| `0x80099658` | `3F333333` | 0.7 | `0x1505FBC8` | jump speed factor for kind 0xC in +0x184 |
| `0x8009965C` | `3F0CCCCD` | 0.55 | `0x1505FBF0` | jump speed factor for kind 0x13 in +0x184 |
| `0x80099660` | `3F8A3D71` | 1.08 | `0x1505FC58` | rate of animation 0xEB |
| `0x80099664` | `3FB33333` | 1.4 | `0x1505FC88` | factor on +0x20 when `D_800CC27C` is set |
| `0x80099668` | `40733333` | 3.8 | `0x1505FC9C` | value stored at +0x24 when `D_800CC27C` is set |
| `0x8009966C` | `3FA66666` | 1.3 | `0x1505FF58` | rate of animation 0x37 |
| `0x80099670` | `404CCCCD` | 3.2 | `0x1505FF84` | value stored at +0x24 when +0xAD is 0 |
| `0x80099674` | `3F19999A` | 0.6 | `0x1505FF90` | factor on +0x44 in the new speed |
| `0x80099678` | `C61C4000` | -10000.0 | `0x150600A0` | value of +0x118 that blocks animation 0x3B |
| `0x8009967C` | `3E99999A` | 0.3 | `0x150601A8` | speed factor when animation 0xE9 starts |
| `0x80099680` | `3F19999A` | 0.6 | `0x150602FC` | target of the rate at +0x4C |
| `0x80099684` | `3DCCCCCD` | 0.1 | `0x15060308` | fraction of the way the rate moves |
| `0x80099688` | `40C66666` | 6.2 | `0x15060440` | value stored at +0x24 when button 0x8000 is up |

The C uses the literals in the same order, so `.rodata.83300_164` is 0x58 bytes at
`0x80099634`-`0x8009968B`.

## func_15058898 (round 45)

`func_15058898` updates an actor's floor and ground heights and handles a wall contact. Its
raw code loads seven rodata constants, each once and in this order. Repeated values have a
word each, as IDO emits for literals.

| Address | ROM word | Value | `lwc1` | Use |
| --- | --- | --- | --- | --- |
| `0x80099488` | `C61C4000` | -10000.0 | `0x150588B0` | initial ground height |
| `0x8009948C` | `C61C4000` | -10000.0 | `0x150589D4` | thirteenth argument of the first `func_1510E8BC` call |
| `0x80099490` | `3F666666` | 0.9 | `0x15058C74` | speed factor for kind 0x21 |
| `0x80099494` | `3E99999A` | 0.3 | `0x15058C94` | speed factor for kind 0x26 |
| `0x80099498` | `3E99999A` | 0.3 | `0x15058CCC` | speed factor for the other kinds, and for kind 4 when +0x103 is 0 |
| `0x8009949C` | `3F666666` | 0.9 | `0x15058CE4` | speed factor for kind 4 otherwise |
| `0x800994A0` | `C61C4000` | -10000.0 | `0x15058DC4` | thirteenth argument of the second `func_1510E8BC` call |

The next word, `0x800994A4` (0.6), is `func_15058F24`'s literal, so the two functions share
`.rodata.83300_20`: 0x20 bytes at `0x80099488`-`0x800994A7`.

## Whole placement (2026-12-24)

The section names above (`.rodata.83300_20`, `_40`, `_164` and the others) are those of the split layout the unit
had until 2026-12-24. Since then every float word between the unit's ranges is a literal of its function and the
unit has one whole placement.

The 45 words that were still read through `extern f32` symbols, by reader in code order (all read only by this
unit in the reference assembly; each function's words are contiguous and the groups stand in function order between
the pools the unit already owned):

| Words | Function |
| --- | --- |
| `0x80099440` | `func_15056150` |
| `0x80099444` | `func_15056258` |
| `0x80099448`, `0x8009944C` | `func_150562FC` |
| `0x80099450`-`0x80099464` (6) | `func_15056B08` |
| `0x80099468`-`0x80099474` (4) | `func_1505841C` |
| `0x80099478`-`0x80099484` (4) | `func_150585F0` |
| `0x800994A8`-`0x800994B4` (4) | `func_15059140` |
| `0x800994B8`, `0x800994BC` | `func_1505A184` |
| `0x800994C0`-`0x800994D0` (5) | `func_1505A3A8` |
| `0x800994D4` | `func_1505A5CC` |
| `0x800994D8` | `func_1505A630` |
| `0x8009950C`-`0x80099514` (3) | `func_1505B5F8` |
| `0x80099518` | `func_1505B9C4` |
| `0x8009951C` | `func_1505C7D8` |
| `0x80099520` | `func_1505D34C` |
| `0x80099524`-`0x8009952C` (3) | `func_1505D408` |
| `0x80099530` | `func_1505D6F0` |
| `0x80099534`, `0x80099538` | `func_1505DADC` |
| `0x8009953C` | `func_1505E0C4` |
| `0x80099690` | `func_15061B4C` |

Each is written as the shortest literal that rounds to the ROM word. Forty-three are plain replacements of the
symbol and leave every instruction of their function as it was.

Two are not. `func_1505A184` computed `angle = (f32)arg0 * D_800994BC` and `func_1505D34C` computed
`angle = (arg0 - 90.0f) * D_80099520`, each passing `angle` to the sine and the cosine call. With the literal in
that statement both functions' frames grew by eight bytes (0x30 to 0x38, 0x28 to 0x30) and the saved product moved
to a compiler temporary below the locals; the instructions were otherwise the same. The cause was a local in each
that the ROM never stores: `height` in `func_1505A184` (the product goes straight to `*arg5`) and, in
`func_1505D34C`, a struct of three values whose `output` member only carried the first result to `*arg4`. The
ROM computes each product once (`mul.s` at `0x1505A208`, saved at `0x20(sp)`; `mul.s` at `0x1505D3A8`, saved at
`0x18(sp)`). Written with `f32 sine; f32 cosine; f32 angle;`, the results stored directly and
`angle = ... * literal;` passed to both calls, both functions compile to the ROM's code. Other forms measured:
in `func_1505D34C` the locals declared `angle, sine, cosine` or `cosine, sine, angle` differ in 2 words; the
product written in both calls gives the ROM's code only with a third local kept; in `func_1505A184` a block-scope
`angle` differs in 17 words.

The compiled object's `.rodata` is 0x280 bytes: the three tables (0x18), the literals of `func_15055E50` to
`func_1505E0C4` (0x108), the `func_1505E874` switch table (0xEC), the literals of `func_1505F188` to
`func_150623F4` (0x6C) and eight zero alignment bytes. The first 0x278 bytes equal ROM `0x80099420`-`0x80099697`
with the table's 59 relocations resolved. The unit therefore left the split tool: its `LAYOUTS` entry, its name in
`GAME_SPLIT_RODATA_OBJS`, its sections, base symbols and assertions are replaced by one placement of the whole
`.rodata` at `0x80099420` with a 0x278 extent assertion and one owner row. Checked per object (code and `.rodata`
against the ROM with every relocation resolved); no link or build has run on this state.
