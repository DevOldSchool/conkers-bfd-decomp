# US game_1BB950 strip swing float constants

`func_1518E73C` clamps the strip's swing angle to a quarter turn and scales it to the
byte angle passed to `func_15048A40`/`func_150489B0`. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_1BB950/func_1518E73C.s` (`lui`/`lwc1 $fa1` at `1518E848`/`1518E84C`,
`lui` at `1518E850` with `lwc1 $ft1` at `1518E878`) address `0x800A7B60` and `0x800A7B64`;
no other reference function touches them. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds `3FC90FDB`
(`1.5707964f`, pi/2) and `4222F983` (`40.743664f`, 128/pi) there. As literals
(`if (1.5707964f < speed)`, `angle = speed * 40.743664f`) the function is `CURRENT (0)`.

The generated `game_1BB950.o` has 0x10 bytes of `.rodata`: the 0x8-byte payload and 0x8 zero
alignment bytes, with no data relocations; no other member of the unit emits rodata. The
preceding word `0x800A7B5C` belongs to `func_1518D6E0` of `game_1BA670`, and the following
words `0x800A7B68..0x800A7B7B` are read by `game_1BC650` through externs; neither is part of
this mapping. `config/game/us-rodata.ld` maps it as an INFO section at `0x800A7B60` with a
0x8 extent assertion; `config/data/us.json` records the owner. Only the payload is compared.
No reference assembly, compiler flag or verifier change is involved.
