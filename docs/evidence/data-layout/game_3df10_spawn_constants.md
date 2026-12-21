# US game_3DF10 spawn constants

`func_15010A60` spawns six emitters at fixed positions and adds a model and a
light at three of them. The raw function addresses one per-function rodata pool
through HI16/LO16 pairs:

| Address | Words | Contents |
| --- | --- | --- |
| `0x80096450` | 18 words | `positions[6]` (Vec3f): (3432, 593, -255), (3627, 593, 291), (3065, 593, 290), (2984, 593, -274), (2489, 593, 298), (2519, 593, -261) |
| `0x80096498` | `01000100 00010000` | `enabled[6]` = 1, 0, 1, 0, 0, 1, then two zero alignment bytes |
| `0x800964A0` | `3D4CCCCD` | 0.05f |
| `0x800964A4` | `3DE147AF` | 0.11000001f |
| `0x800964A8` | `40733334` | 3.8000002f |
| `0x800964AC` | `40490FDB` | 3.1415927f |
| `0x800964B0` | `37800080` | 0.000015259022f |

The words were read from the checksum-validated US ROM with
`rom_game_data` (game-data base `0x80082B20`). The two tables are function-local
`static const` arrays and the five floats are literals, emitted by IDO in this
order: a 0x64-byte payload followed by zero alignment words up to
`0x800964C0`, where the `game_3E890` pool starts. With extern symbols the
deferred body scored CURRENT 5702; with the local tables and literals the
function is `CURRENT (0)`.
