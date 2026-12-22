# US game_80B80 switch tables and constants

`func_150538CC` updates a thrown or homing object. It switches on the object
mode (`struct127.unk278`) twice: the outer dispatch at `0x15053F78..0x15053F94`
(`addiu t3,v0,-2`, `sltiu at,t3,17`, `sll t3,t3,2`) loads
`jtbl_80099378_game` and the inner one at `0x15054058..0x15054078`
(`addiu t7,v0,-3`, `sltiu at,t7,15`) loads `jtbl_800993C0_game`. Its
non-`lui` float literals surround the tables in use order.

| Address | Word | Content | Use |
| --- | --- | --- | --- |
| `0x80099368` | `3E4CCCCD` | 0.2f | track rate for mode 13 |
| `0x8009936C` | `49742400` | 1000000.0f | squared range limit |
| `0x80099370` | `3E3851EC` | 0.18f | pitch scale |
| `0x80099374` | `3E3851EC` | 0.18f | pitch blend |
| `0x80099378..0x800993B8` | 17 words | outer table, selectors 2-18 | see below |
| `0x800993BC` | `42652EE0` | 57.295776f | radians to degrees |
| `0x800993C0..0x800993F8` | 15 words | inner table, selectors 3-17 | see below |
| `0x800993FC` | `38D1B717` | 0.0001f | zero-length inverse |
| `0x80099400` | `3E99999A` | 0.3f | speed damping on contact |
| `0x80099404` | `3ECCCCCD` | 0.4f | vertical damping for mode 15 |

| Outer selector | Target |
| --- | --- |
| 2, 12, 18 | `0x15053F9C` |
| 3-6, 9-11, 13, 15, 17 | `0x15054034` |
| 7, 8, 14, 16 | `0x15054158` |

| Inner selector | Target |
| --- | --- |
| 3, 6, 11, 17 | `0x150540F4` |
| 4, 5, 9, 10, 13 | `0x15054080` |
| 7, 8, 12, 14-16 | `0x15054158` |

The later functions of the unit add one literal per use:

| Address | Word | Literal | Function |
| --- | --- | --- | --- |
| `0x80099408` | `42652EE0` | 57.295776f | `func_1505528C` (mode 0x42) |
| `0x8009940C` | `42652EE0` | 57.295776f | `func_1505528C` (mode 0x88) |
| `0x80099410` | `C61C4000` | -10000.0f | `func_1505528C` |
| `0x80099414` | `3DCCCCCD` | 0.1f | `func_1505528C` |
| `0x80099418` | `4788B800` | 70000.0f | `func_15055C88` |
| `0x8009941C` | `3F733333` | 0.95f | `func_15055D48` |

All 46 words were compared with the checksum-validated US ROM using
`build/us/manual-attempts/round-44-manual/ref/lit.py` (game-data base
`0x80082B20`). Each relocated table word plus the function text base equals
the ROM word and the 14 literal words are byte-identical. The compiled
`game_80B80.o` has a 0xC0-byte `.rodata` section: 32 R_MIPS_32 relocations
against `.text`, the literals (0xB8 bytes of payload in all), then 8 zero
alignment bytes that `scripts/trim_game_rodata.py` drops. The payload ends at
`0x80099420`, where the next unit's data starts.

`config/game/us-rodata.ld` places this section at `0x80099368` as
informational data with `SUBALIGN(4)` and an exact 0xB8-byte payload
assertion. `config/data/us.json` records the owner. The six later literals
were `extern f32 D_80099408..D_8009941C` reads before the pool was placed;
the three functions compile to the same instructions with the literal form.
