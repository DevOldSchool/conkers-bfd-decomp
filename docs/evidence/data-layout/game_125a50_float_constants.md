# US game_125A50 debris and smoke float constants

`func_150F85A0` and `func_150F892C` load their float operands with `lui`/`lwc1` from `0x800A1C60..0x800A1CB8`, IDO
per-function literals rather than named globals. `func_150F85A0` reads the first four words (`3.07f`, `6.2f`,
`-0.96900004f`, `0.71800005f`) into its particle descriptor; written as literals it stays `CURRENT (0)` and only its
relocation targets change. `func_150F892C` reads the remaining nineteen words (`0.020000001f` ... `-0.16900001f`); it
keeps `0.020000001f` in `$f20` across calls, which an extern read does not reproduce, and with the literals it is
`CURRENT (0)`.

The checksum-validated US game-data archive (game-data base `0x80082B20`) holds, in order from `0x800A1C60`:
`40447AE1 40C66666 BF781063 3F37CEDA 3CA3D70B 3CCCCCCD 3D75C290 3BA3D70A 3C449BA6 C181A3D7 4201A3D7 3EAC8B44 BF96A7F0
3D6147AF 3D4CCCCD BEC624DE 3E89374C 3EAC0832 3E010625 3F834196 3F70563F 3E53F7D0 BE2D0E57`, followed by the zero word
`0x800A1CBC`. Repeated values used by both functions are separate literal slots in the reference assembly and in the
compiled object.

The generated `game_125A50.o` has 0x60 bytes of `.rodata`: the twenty-three constants in ROM order and 4 zero
assembler padding bytes, with no data relocations. `config/game/us-rodata.ld` maps it as an INFO section at
`0x800A1C60` and asserts a 0x5C extent, so `scripts/trim_game_rodata.py` drops the padding at compile time;
`config/data/us.json` records the owner. The words before `0x800A1C60` end the unit's neighbours' constants, and
`0x800A1CC0` onwards (`D_800A1CC0`, read by `game_127060`) is outside this mapping. No reference assembly, compiler
flag or verifier change is involved.
