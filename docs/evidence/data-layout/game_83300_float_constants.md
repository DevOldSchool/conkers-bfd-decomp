# US game_83300 velocity and landing float constants

`func_1505A770` integrates a velocity at 0x20 into a position at 0x18 in fixed 0.1-second steps. Its raw code loads three per-function rodata constants:

- `D_800994DC` (0.1) once into `$f12`, shared by the step count `D_800D1550 / 0.1f` and the decrement `velocity_scale * 0.1f`.
- `D_800994E0` (0.05) in the peeled remainder iterations of the step loop.
- `D_800994E4` (0.05) in the four-way unrolled body of the same loop.

The two 0.05 words are IDO's per-copy literal loads after it unrolls one source loop, so a single extern symbol cannot reproduce them; the C uses the literals `0.1f` and `0.05f`. The checksum-validated US game-data archive contains big-endian `3DCCCCCD 3D4CCCCD 3D4CCCCD` at 0x800994DC (0.10000000149011612, 0.05000000074505806 twice). ROM SHA1 is `4cbadd3c4e0729dec46af64ad018050eada4f47a`; game-data base 0x80082B20.

The generated `build/us/src/game/game_83300.o` has rodata `3dcccccd3d4ccccd3d4ccccd00000000`: the three constants in load order followed by 4 zero alignment bytes, with no data relocations. The following word `D_800994E8` (0.4) belongs to `func_1505A9AC`, whose pool is described below. The remaining constants in `func_1505A770` (-500.0, 0.5) are `lui` immediates and need no rodata.

The INFO mapping retains linked bytes for verification without appending to the code-only payload. A size assertion detects unexpected constant-pool growth. The function reached full registered CURRENT (0) with focused layout, progress and whitespace checks passed; the clean linked verify-batch result is recorded in the commit that adds this mapping. No reference assembly, compiler flag or verifier changes are involved.

Update: `func_1505F188` added a second pool at 0x8009962C. The unit is now
split, and this pool is mapped as the exact 0xC-byte `.rodata.83300_c`
section (offset 0xC since round 39, 0x30 bytes since round 45) with no payload-size symbol. See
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

The C uses the literals in the same order, so `.rodata.83300_c` is 0x30 bytes at
`0x800994DC`-`0x8009950B`. The words from `0x8009950C` to the `func_1505E874` table at
`0x80099540` are read by later members and keep their extern symbols.
