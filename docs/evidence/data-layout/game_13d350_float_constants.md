# US game_13D350 switch tables and float constants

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
4578.0f, 1218.0f, 1900.0f); the C writes them as literals. The word at `0x800A2F20` belongs to
`func_15110CFC`, which follows it in the text (see below).

In round-45 `func_15111AF4` matched as a `switch` on the panel index (cases 0..5). Its raw dispatch (`lui`/`lw` of
`jtbl_800A2F30_game` at `1511204C`/`15112054`, text offsets 0x21AC/0x21B4) addresses `0x800A2F30`; the six ROM words
there are its case targets: `15112060 151120B4 151120F8 15112128 15112158 15112188`. Two zero alignment words follow at
`0x800A2F48`, before `game_13F9D0`'s literals at `0x800A2F50`.

Later in round-45 `func_15110CFC` matched with the constant `20000.0f`, the last argument of its call to the
visibility test `func_150A6210`. The ROM word at `0x800A2F20` is `469C4000`, exactly that value, and no other function
reads it. With it the object's payload has no gap:

| Offset | Size | US address | Contents |
| --- | --- | --- | --- |
| 0x0 | 0x108 | 0x800A2E00 | switch table (`func_151108C4`) |
| 0x108 | 0x18 | 0x800A2F08 | six constants (`func_151108C4`) |
| 0x120 | 0x4 | 0x800A2F20 | `20000.0f` (`func_15110CFC`) |
| 0x124 | 0xC | 0x800A2F24 | three constants (`func_15111858`) |
| 0x130 | 0x18 | 0x800A2F30 | switch table (`func_15111AF4`) |

The object `.rodata` is 0x150 bytes: this 0x148 payload and two zero alignment words, which are trimmed. The unit was
split into four ranges while the `func_15110CFC` word was missing; `config/game/us-rodata.ld` now maps the whole section
at `0x800A2E00` with a 0x148 extent assertion, `config/data/us.json` records one owner, and `game_13D350.o` is no longer
in `GAME_SPLIT_RODATA_OBJS` or `scripts/split_game_rodata.py`. No reference assembly, compiler flag or verifier change is
involved; `./conker game-build` compares all 328 linked payload bytes with the ROM.
