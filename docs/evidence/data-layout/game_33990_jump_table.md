# US switch table for game_33990

`func_15007168` clears the 0x68-byte `D_800BE2F0` block and then initialises ten `D_80082BBC` slot records,
dispatching on the slot index. The raw code bounds the index with `sltiu 10` (scheduled ahead of the index shift)
and loads the target from `jtbl_80095A00_game` (HI16/LO16 at `150071F0` and `150071F8`), so the table holds 10
word-sized targets for selectors 0 through 9 in the separately loaded US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`).

| Selector | Target |
| --- | --- |
| 0 | `0x15007204` |
| 1, 2 | `0x15007214` |
| 3, 4, 6 | `0x1500725C` (no case; falls to the common tail) |
| 5 | `0x15007234` |
| 7 | `0x15007224` |
| 8, 9 | `0x15007250` |

All 10 words were checked against the ROM. The compiler emits 0x28 payload bytes; no other function in the unit
produces rodata. `config/game/us-rodata.ld` maps `game_33990.o(.rodata)` to `0x80095A00` as an informational
section with `SUBALIGN(4)` and an exact 0x28-byte payload assertion, and `config/data/us.json` records the owner.
The words at `0x80095A28..0x80095A2F` are zero in ROM and referenced by no function; the following entrypoint table
starts at `0x80095A30`, and the preceding game_32740 constant pool ends at `0x800959F3`. No reference assembly,
compiler flag or verifier change is involved.
