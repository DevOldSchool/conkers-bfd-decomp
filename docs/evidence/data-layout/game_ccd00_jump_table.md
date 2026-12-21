# US format string and switch table for game_CCD00

`func_1509F850` dispatches its event selector 1 through 23 through twenty-three
word-sized jump targets. The raw HI16/LO16 address pair (`jtbl_8009F4A4_game`,
code offsets `0x9F874` and `0x9F87C`) identifies the table at `0x8009F4A4` in
the separately loaded US game-data archive. Case 22 passes the string `"%d"`;
its raw pair at code offsets `0x9FDB8` and `0x9FDBC` loads `D_8009F4A0`, the
word immediately before the table.

| Selector | Target | Selector | Target | Selector | Target |
| --- | --- | --- | --- | --- | --- |
| 1 | `0x1509F908` | 9 | `0x1509FAA8` | 17 | `0x1509FCE8` |
| 2 | `0x1509F888` | 10 | `0x1509FB28` | 18 | `0x1509FD10` |
| 3 | `0x1509F968` | 11 | `0x1509FB38` | 19 | `0x1509FD6C` |
| 4 | `0x1509F9F8` | 12 | `0x1509FBC4` | 20 | `0x1509FD98` |
| 5 | `0x1509F9C0` | 13 | `0x1509FC0C` | 21 | `0x1509FDA8` |
| 6 | `0x1509FA24` | 14 | `0x1509FC1C` | 22 | `0x1509FDB8` |
| 7 | `0x1509FA38` | 15 | `0x1509FC38` | 23 | `0x1509FDD0` |
| 8 | `0x1509FA68` | 16 | `0x1509FC94` | | |

The string word `25640000` (`"%d"` and two zero bytes) and all twenty-three
table words were read from the checksum-validated US ROM (normalized SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`) using `rom_game_data` from
`scripts/verify_game_rodata.py` (game-data base `0x80082B20`); every target lies
inside `func_1509F850`.

`func_1509FE0C` dispatches its query selector 26 through 45 through a second
table of twenty word-sized targets. The raw HI16/LO16 pair
(`jtbl_8009F500_game`, code offsets `0x9FE2C` and `0x9FE34`) identifies it at
`0x8009F500`, directly after the first table.

| Selector | Target | Selector | Target | Selector | Target |
| --- | --- | --- | --- | --- | --- |
| 26 | `0x1509FE40` | 33 | `0x1509FF10` | 40 | `0x150A0020` |
| 27 | `0x1509FE68` | 34 | `0x1509FF1C` | 41 | `0x150A0040` |
| 28 | `0x1509FE80` | 35 | `0x1509FFD0` | 42 | `0x150A0054` |
| 29 | `0x1509FE8C` | 36 | `0x1509FFDC` | 43 | `0x150A0068` |
| 30 | `0x1509FEE8` | 37 | `0x1509FFE8` | 44 | `0x150A0098` |
| 31 | `0x1509FEF8` | 38 | `0x1509FFFC` | 45 | `0x150A00C8` |
| 32 | `0x1509FF04` | 39 | `0x150A0008` | | |

The twenty words were read from the same ROM image; every target lies inside
`func_1509FE0C`. With that function in C the object's `.rodata` is 176 bytes:
the string, the first table and the second table, with forty-three word
relocations against `.text` and no alignment bytes. The section therefore ends
at `0x8009F550`, exactly where `game_CD860` begins.

The mapping in `config/game/us-rodata.ld` places this section at `0x8009F4A0`,
after `game_CBDB0` (`0x8009F43C` to `0x8009F480`), as informational data with
`SUBALIGN(4)` and an exact 0xB0-byte size assertion; `config/data/us.json`
records the owner. The existing verifier compares every relocated payload byte
with the ROM. No padding is added and no verification rule is changed.
Focused matching, source-unit integration and clean batch verification remain
separate required checks.
