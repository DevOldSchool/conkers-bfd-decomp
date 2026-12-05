# US game_139410 phase-angle float constant

`func_1510C8A8` loads one per-function constant. Its raw HI16/LO16 pair in
`asm/nonmatchings/game_139410/func_1510C8A8.s` addresses `0x800A2CC0`; no other reference function touches it. The
checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds
`38C90FDB` there, the single-precision value of `0.0000958738f` (2π / 65536, converting the `u16` phase to radians).
With the `D_800A2CC0` extern the function scores CURRENT 1180; with the literal it is `CURRENT (0)`.

The generated `game_139410.o` has 0x10 bytes of `.rodata`: the 0x4-byte payload and 12 zero alignment bytes, with no
data relocations; no other member of the unit emits rodata. `config/game/us-rodata.ld` maps it as an INFO section at
`0x800A2CC0` with a 0x4 extent assertion; `config/data/us.json` records the owner. The words `0x800A2CB8`-`0x800A2CBC`
before it and `0x800A2CC4`-`0x800A2CCC` after it are zero in the ROM; only the payload is compared. No reference
assembly, compiler flag or verifier change is involved.
