# US game_19F150 combine switch table

`func_151720C4` draws one animated emission quad and picks its colour combiner with a six-case switch on
`wantCombine` (0x10, 0x20, ..., 0x60). The raw code subtracts 0x10, bounds the selector with `sltiu 0x51`
(0x1517238C) and loads the target from `jtbl_800A7000_game` (HI16/LO16 at `15172398` and `151723A0`), so the
table holds 81 word-sized targets for selectors 0 through 0x50 in the separately loaded US game-data archive
(ROM SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`).

| Selector (wantCombine - 0x10) | Target |
| --- | --- |
| 0x00 | `0x151723AC` |
| 0x10 | `0x151723D4` |
| 0x20 | `0x151723FC` |
| 0x30 | `0x15172424` |
| 0x40 | `0x1517244C` |
| 0x50 | `0x15172474` |
| the other 75 | `0x15172490` (no case; the common tail) |

All 81 words were checked against the ROM. The compiler emits 0x144 payload bytes; no other matched function in
the unit produces rodata. `config/game/us-rodata.ld` maps `game_19F150.o(.rodata)` to `0x800A7000` as an
informational section with `SUBALIGN(4)` and an exact 0x144-byte payload assertion (`scripts/trim_game_rodata.py`
drops the zero assembler padding), and `config/data/us.json` records the owner. The word at `0x800A7144`
(`3A83126F`) is a literal of the still-unmatched `func_151725FC` and stays external. No reference assembly,
compiler flag or verifier change is involved.
