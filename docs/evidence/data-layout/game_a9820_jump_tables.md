# US actor size switch tables for game_A9820

`func_1507C3E0` picks an actor's height, width and depth from the kind byte at `+0x04`. IDO splits the sparse switch into three
range tables, and one arm loads a float literal. The raw HI16/LO16 pairs in
`asm/nonmatchings/game_A9820/func_1507C3E0.s` address one contiguous range, `0x8009B4A0..0x8009B68B`, which no other
reference function reads:

| Address | Selectors | Entries | Bytes | Index bound |
| --- | --- | ---: | ---: | --- |
| `0x8009B4A0` | `0x75`-`0xBA` | 70 | `0x118` | `sltiu 0x46` at `0x1507C508` |
| `0x8009B5B8` | `0x25`-`0x53` | 47 | `0xBC` | `sltiu 0x2F` at `0x1507C534` |
| `0x8009B674` | `0x00`-`0x04` | 5 | `0x14` | `sltiu 0x05` at `0x1507C554` |
| `0x8009B688` | | | `0x4` | `43808000`, `257.0f`, loaded at `0x1507C6F0`/`0x1507C6F4` |

Selectors without a case go to the default arm at `0x1507C7A4` (51 entries in the first table, 42 in the second). The checksum-validated
US game-data archive (ROM SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds these other targets:

| Target | Selectors |
| --- | --- |
| `0x1507C574` | `0x00`-`0x04`, `0x3B`, `0x75`, `0x80`, `0x82`, `0x88`, `0x90`, `0x96`, `0x98`, `0x9C`, `0x9D`, `0x9F`, `0xA0`, `0xB0`, `0xB1`, `0xB2`, `0xB4` |
| `0x1507C6D4` | `0x25`, `0x2E` |
| `0x1507C6F0` | `0x36` |
| `0x1507C70C` | `0x9A` |
| `0x1507C728` | `0xAC` |
| `0x1507C744` | `0x89`, `0xBA` |
| `0x1507C760` | `0x53` |

The compiled `game_A9820.o` has 0x1F0 bytes of `.rodata`: these 0x1EC bytes in ROM order and 4 zero assembler padding bytes.
`config/game/us-rodata.ld` maps it as an INFO section at `0x8009B4A0` and asserts the 0x1EC payload, so
`scripts/trim_game_rodata.py` drops the padding at compile time; the ROM word there (`0x8009B68C`) is zero too, and the
`game_A9D90` tables start at `0x8009B690`. `config/data/us.json` records the owner. No reference assembly, compiler flag or
verifier change is involved.

The function itself is `MATCH-PENDING`: part of its C is a placeholder for code that the compiler deletes. That code emits no
rodata, so it does not affect this mapping.
