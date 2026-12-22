# US game_142560 sway and return-distance float constants

`func_15115368` loads two per-function constants. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_142560/func_15115368.s` address `0x800A2F90` and `0x800A2F94`; no other reference function
touches them. The checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base
`0x80082B20`) holds `3F20C49C 48742400` there, the single-precision values of `0.628f` (sway phase rate) and
`250000.0f` (squared return distance, 500 units). With extern symbols the product `elapsed * 0.628f` is not shared
across the first `func_15047D60` call and the candidate scores CURRENT 1966; with the literals the function is
`CURRENT (0)`.

The generated `game_142560.o` has 0x10 bytes of `.rodata`: the 0x8-byte payload and 8 zero alignment bytes, with no
data relocations; no other member of the unit emits rodata (`func_151152A8` still reads `0.05f` at `0x800A2F8C`
through the `D_800A2F8C` extern). `config/game/us-rodata.ld` maps it as an INFO section at `0x800A2F90` with a 0x8
extent assertion; `config/data/us.json` records the owner. The following word `0x800A2F98` starts the
[game_142A70](game_142a70_float_constants.md) pool; only the payload is compared. No reference assembly, compiler flag or verifier
change is involved.
