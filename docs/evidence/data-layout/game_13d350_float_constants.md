# US game_13D350 angle float constants

`func_15111858` loads three per-function constants. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_13D350/func_15111858.s` address `0x800A2F24`, `0x800A2F28` and `0x800A2F2C`; no other
reference function touches them. The checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`,
game-data base `0x80082B20`) holds `3C23D70A 393702D3 3C8EFA35` there, the single-precision values of `0.01f`,
`0.00017453292f` (pi/180 scaled by 0.01) and `0.017453292f` (pi/180). With extern symbols the candidate scored
CURRENT 320; with the literals the function is `CURRENT (0)`.

In round-35 `func_151108C4` matched as a `switch` on `D_800BE9F0` (cases 0..0x41). Its raw dispatch
(`lui`/`lw` of `jtbl_800A2E00_game` at `151108E8`/`151108F0`, text offsets 0xA48/0xA50) addresses `0x800A2E00`; the
66 ROM words there are its case targets. Six constants follow, read only by this function through
`D_800A2F08`..`D_800A2F1C`: `C4898000 C4CE4000 455A7000 458F1000 44984000 44ED8000` (-1100.0f, -1650.0f, 3495.0f,
4578.0f, 1218.0f, 1900.0f); the C writes them as literals. The word at `0x800A2F20` (`469C4000`, 20000.0f) belongs to
the unmatched `func_15110CFC` and separates the two pools.

The generated `game_13D350.o` has 0x130 bytes of `.rodata`: the 0x108-byte table, the 0x18-byte `func_151108C4`
pool, the 0xC-byte `func_15111858` pool and 4 zero alignment bytes. `scripts/split_game_rodata.py` splits it into
`.rodata.13d350_0` (table, `0x800A2E00`), `.rodata.13d350_108` (`0x800A2F08`) and `.rodata.13d350_120`
(`0x800A2F24`); `config/game/us-rodata.ld` places and asserts each payload and `config/data/us.json` records the
owner. The alignment word `0x800A2F30` is the first entry of the jump table that the unmatched `func_15111AF4` reads
through `jtbl_800A2F30_game`; matching that function would append its table to this object and requires growing this
layout. No reference assembly, compiler flag or verifier change is involved; `./conker game-build` reports all three
payloads matching US ROM data.
