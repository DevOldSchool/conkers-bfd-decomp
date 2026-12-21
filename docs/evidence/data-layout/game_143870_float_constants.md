# US game_143870 spinner damping and sound float constants

`func_1511650C` loads six per-function constants. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_143870/func_1511650C.s` address `0x800A2FB8` (ldc1), `0x800A2FC0`, `0x800A2FC4`,
`0x800A2FC8`, `0x800A2FCC` and `0x800A2FD0`; no other reference function touches them. The checksum-validated
US ROM holds `BF6A36E2 EB1C432D 3DCCCCCD 46477C00 469C4000 3C23D70A 3C23D70A` there: the double `-0.0032`
(speed damping) and the singles `0.1f`, `12767.0f`, `20000.0f` (pitch scale and base) and `0.01f` twice (the
two velocity thresholds, one literal per use). `1.0f` and `500.0f` are `lui` immediates.

The generated `game_143870.o` has 0x20 bytes of `.rodata`: the 0x1C-byte payload and 4 zero alignment bytes, with
no data relocations; no other member of the unit emits rodata (`func_151163C0` still reads `0x800A2FB0` and
`0x800A2FB4` through extern symbols). `config/game/us-rodata.ld` maps it as an INFO section at `0x800A2FB8` with a
0x1C extent assertion (scripts/trim_game_rodata.py drops the zero tail); `config/data/us.json` records the owner.
The following word `0x800A2FD4` belongs to another pool and is not described by this mapping.
