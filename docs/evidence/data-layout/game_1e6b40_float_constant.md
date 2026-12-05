# US game_1E6B40 degree-to-radian float constant

`func_151B9690` turns its randomised heading (degrees) into radians before the
`func_15047D60`/`func_15047C00` calls. Its raw HI16/LO16 pair in
`asm/nonmatchings/game_1E6B40/func_151B9690.s` (`lui` at `151B96D0`, `lwc1 $ft3` at
`151B96E8`) addresses `0x800AA580`; no other reference function touches it. The
checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base
`0x80082B20`) holds `3C8EFA35` there, the single-precision value of `0.017453292f` (pi/180).
The deferred body read it through the `D_800AA580` extern; as a literal
(`angle = arg6 * 0.017453292f`) the function is `CURRENT (0)`. The other constant,
`180.0f`, is `lui`-loaded and emits no rodata.

The generated `game_1E6B40.o` has 0x10 bytes of `.rodata`: the 0x4-byte payload and 0xC zero
alignment bytes, with no data relocations; no other member of the unit emits rodata. The
following words `0x800AA584..0x800AA58F` belong to the unmatched `func_151B9964` (the
`D_800AA584`/`D_800AA588`/`D_800AA58C` externs of its deferred candidate) and are not part of
this mapping. `config/game/us-rodata.ld` maps it as an INFO section at `0x800AA580` with a 0x4 extent assertion; `config/data/us.json` records the owner. Only the
payload is compared. No reference assembly, compiler flag or verifier change is involved.
