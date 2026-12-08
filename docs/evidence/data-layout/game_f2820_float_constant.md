# US game_F2820 trail-width constant

`func_150C56A4` scales the trail's side normal to a fixed half width. Its raw HI16/LO16 pair in
`asm/nonmatchings/game_F2820/func_150C56A4.s` (`150C59AC`/`150C59B0`) addresses the word at `0x800A0400`.
No other reference function touches it.
The checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds this big-endian word, and it round trips as the literal used in the C source:

| Address | Word | Literal |
| --- | --- | --- |
| `0x800A0400` | `41066666` | `8.4f` |

The generated `game_F2820.o` has 0x10 bytes of `.rodata`: the constant and 12 zero alignment bytes, with no data
relocations. `config/game/us-rodata.ld` maps it as an INFO section at `0x800A0400` and asserts the 0x4 payload;
the zero tail (`0x800A0404..0x800A040F`, zero in ROM and unreferenced) is trimmed by `scripts/trim_game_rodata.py`.
`config/data/us.json` records the owner. No reference assembly, compiler flag or verifier change is involved.
