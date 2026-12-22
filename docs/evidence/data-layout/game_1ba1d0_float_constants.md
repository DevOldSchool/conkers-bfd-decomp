# US game_1BA1D0 ring burst constants

`func_1518CD20` scatters points on a ring and then spawns particles from them. Its raw
HI16/LO16 pairs in `asm/nonmatchings/game_1BA1D0/func_1518CD20.s` (`1518CE20`/`1518CE24`,
`1518CEC8`/`1518CECC`, `1518CED0`/`1518CED4`, `1518CF74`/`1518CFB8`) address the four
words 0x800A7450..0x800A745F; no other reference function touches them. The
checksum-validated US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base 0x80082B20) holds
`40490FDB 3F85315D 3F5A772D 3A83126F` there, exactly `3.1415927f`, `1.040569f`,
`0.853381f` and `0.001f`, the literals of the C source in that order.

The generated `game_1BA1D0.o` has 0x10 bytes of `.rodata`: the four constants in ROM
order with no alignment padding and no data relocations. `config/game/us-rodata.ld`
maps it as an INFO section at 0x800A7450 with a 0x10 extent assertion;
`config/data/us.json` records the owner. The range follows the
[game_1B9210 constant](game_1b9210_float_constant.md) at 0x800A7440 and its zero
alignment words 0x800A7444..0x800A744F. No reference assembly, compiler flag or
verifier change is involved.
