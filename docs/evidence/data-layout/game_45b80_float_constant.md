# US game_45B80 average frame time constant

`func_15019F20` averages ten stored frame times: it sums them and multiplies
by `0.1f`. The raw code loads the factor with `lui`/`lwc1` at `0x1501A1BC` and
`0x1501A1C0` from `0x800968D0`; no other reference function reads it.

The checksum-validated US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base 0x80082B20) holds
`3DCCCCCD 00000000 00000000 00000000` at `0x800968D0`. The next pool starts at
`0x800968E0`.

The generated `game_45B80.o` has 0x10 bytes of `.rodata`: the literal, then 12
zero alignment bytes that equal the ROM's, with no data relocations.
`config/game/us-rodata.ld` maps it as an INFO section at `0x800968D0` with a
0x10 extent assertion; `config/data/us.json` records the owner.

The function also owns two statics: see
[unit-defined globals](game_unit_defined_globals.md#entries-with-statics).
