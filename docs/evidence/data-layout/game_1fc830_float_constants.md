# US game_1FC830 impact burst constants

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

The unit's other literals (`0x800AB028..0x800AB068`) belong to the unmatched `func_151CFA4C` and `func_151D014C` and
are still reached through externs, so `game_1FC830.o` has only these fifteen constants in its `.rodata`, followed by
four zero alignment bytes, with no data relocations. `config/game/us-rodata.ld` maps it as an INFO section at
`0x800AB06C` with a 0x3C payload assertion (scripts/trim_game_rodata.py drops the zero tail);
`config/data/us.json` records the owner. When either earlier function is matched, the unit's `.rodata` must be split
(docs/evidence/data-layout/game_rodata_literal_sub_pools.md). No reference assembly, compiler flag or verifier change
is involved.
