# US game_1FC830 impact burst and debris constants

`func_151D09A8` spawns a dust burst, a spray and five to ten sparks at an actor's impact point. Its raw HI16/LO16
pairs in `asm/nonmatchings/game_1FC830/func_151D09A8.s` address fifteen words at `0x800AB06C..0x800AB0A7`, and no
other reference function touches them. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds these big-endian words, and each one
round trips as the literal used in the C source:

| Address | Word | Literal |
| --- | --- | --- |
| `0x800AB06C` | `443B8000` | `750.0f` |
| `0x800AB070` | `3D23D70A` | `0.04f` |
| `0x800AB074` | `3CF5C28F` | `0.03f` |
| `0x800AB078` | `BFBBC6A9` | `-1.4670001f` |
| `0x800AB07C` | `3F418938` | `0.75600004f` |
| `0x800AB080` | `43C98000` | `403.0f` |
| `0x800AB084` | `43E38000` | `455.0f` |
| `0x800AB088` | `3FA0624E` | `1.253f` |
| `0x800AB08C` | `3F52B021` | `0.823f` |
| `0x800AB090` | `3D0F5C29` | `0.035f` |
| `0x800AB094` | `3D03126E` | `0.031999998f` |
| `0x800AB098` | `461C4000` | `10000.0f` |
| `0x800AB09C` | `C0150E56` | `-2.329f` |
| `0x800AB0A0` | `3FAB851F` | `1.34f` |
| `0x800AB0A4` | `3D4CCCCC` | `0.049999997f` |

`0.0f`, `1.0f`, `10.0f`, `25.0f` and `1000.0f` are `lui` immediates and need no rodata. `0x800AB0A8` (`21.85f`)
belongs to the next object.

`func_151CFA4C` (impact debris particles, spray and burst) addresses ten words at `0x800AB028..0x800AB04F`, which
the same ROM holds as:

| Address | Word | Literal |
| --- | --- | --- |
| `0x800AB028` | `3F2624DE` | `0.64900005f` |
| `0x800AB02C` | `BFC4FDF4` | `-1.539f` |
| `0x800AB030` | `3F049BA6` | `0.518f` |
| `0x800AB034` | `418770A4` | `16.93f` |
| `0x800AB038` | `41373333` | `11.45f` |
| `0x800AB03C` | `C11E0419` | `-9.876f` |
| `0x800AB040` | `419E0419` | `19.752f` |
| `0x800AB044` | `3F4CCCCD` | `0.8f` |
| `0x800AB048` | `3ECCCCCD` | `0.4f` |
| `0x800AB04C` | `43BB8000` | `375.0f` |

`1.0f`, `0.5f`, `8.0f`, `13.0f`, `20.0f`, `23.0f`, `40.0f`, `7.0f`, `200.0f` and `2000.0f` are `lui` immediates.
The C literals are required: as `extern f32` loads IDO reloads each value inside the spawn loop instead of keeping it in
`$f20..$f30`, and the frame shrinks from 0x248 to 0x218.

The words between those two pools (`0x800AB050..0x800AB06B`) are the seven literals of `func_151D014C`
(`1/6`, `0.02`, `0.6`, `0.6`, `pi/6`, `1024/3`, `1/6`, in first-use order), so the object's `.rodata` (0x80 bytes, no
alignment padding) is split by `scripts/split_game_rodata.py` into `.rodata.1fc830_0` at `0x800AB028`,
`.rodata.1fc830_28` at `0x800AB050` and `.rodata.1fc830_44` at `0x800AB06C`
(docs/evidence/data-layout/game_rodata_literal_sub_pools.md). `config/game/us-rodata.ld` maps all three as INFO
sections with exact payload assertions (0x28, 0x1C and 0x3C); `config/data/us.json` records the owner of each. The unit's
other literals (`0x800AB020..0x800AB024`, `func_151CF898`) are still reached through externs. No reference assembly,
compiler flag or verifier change is involved.
