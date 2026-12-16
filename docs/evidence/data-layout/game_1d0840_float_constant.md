# US game_1D0840 trail movement threshold float constant

`func_151A37C0` appends timed trail entries along the path an object moved since the previous update. It
compares the absolute value of each axis of that movement with one threshold before adding the distance to
the state's accumulator. Its raw HI16/LO16 pair in `asm/nonmatchings/game_1D0840/func_151A37C0.s` loads the
word `0x800A8D58` once and keeps it in `$f14` for the three comparisons. The checksum-validated US game-data
archive (game-data base `0x80082B20`), read with `rom_game_data` from `scripts/verify_game_rodata.py`, holds
`38D1B717` (`0.0001f`) at `0x800A8D58`. With the literal the function is `CURRENT (0)`; as an `extern f32`
the load is promoted as a global and takes `$f2` ahead of the axis differences.

The generated `game_1D0840.o` has 0x10 bytes of `.rodata`: the constant and 12 zero assembler padding bytes,
with no data relocations. `config/game/us-rodata.ld` maps it as an INFO section at `0x800A8D58` and asserts a
0x4 extent, so `scripts/trim_game_rodata.py` drops the padding at compile time; `config/data/us.json` records
the owner. The neighbouring words `0x800A8D50`, `0x800A8D54` (read by `func_151A3390`) and
`0x800A8D5C` (read by `func_151A4590`) are loaded by other members of the same unit, which match with
`extern f32` symbols and stay symbolic, so this section holds only the one word; if those members move to
literals the placement and extent must be revised. The layout mirrors
[game_12E540 beam length clamp float constant](game_12e540_float_constant.md). No reference assembly,
compiler flag or verifier change is involved.
