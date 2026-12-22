# US game_50D80 command switch tables and constants

The two cutscene command functions, `func_1502460C` and `func_150265CC`, are the only readers of this pool,
`0x80096A20`-`0x80096DD3` in the separately loaded US game-data archive (checksum-validated US ROM, SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`). It is one contiguous `.rodata` section. The compiler writes the string and
`const` array data of both functions first, then each function's switch tables and float literals.

| Address | Bytes | Reader | Contents |
| --- | ---: | --- | --- |
| `0x80096A20` | 28 | `func_1502460C` | `ids[4]` = 18, 19, 20, 21; string `"Cutscene 1"` |
| `0x80096A3C` | 12 | `func_150265CC` | string `"Cutscene 2"` |
| `0x80096A48` | 156 | `func_150265CC` | id `0x5F` mode 10: three, four and six XYZ offsets (`small`, `medium`, `large`) |
| `0x80096AE4` | 12 | `func_150265CC` | id `0x5F` mode 10: `joints[3]` = 21, 32, 3 |
| `0x80096AF0` | 16 | `func_150265CC` | id `0x5F` mode 11: `zones[4]` = 6, 7, 8, 9 |
| `0x80096B00` | 24 | `func_150265CC` | id `0x5F` mode 18: two XYZ offsets |
| `0x80096B18` | 104 | `func_150265CC` | id `0x5F` mode 19: eight XYZ points, then `bones[8]` = 7, 8, 9, 10, 13, 14, 15, 16 |
| `0x80096B80` | 96 | `func_1502460C` | 24 targets: value `0x6C`, `field4` 0 to 23 |
| `0x80096BE0` | 4 | `func_1502460C` | -10000.0 |
| `0x80096BE4` | 20 | `func_150265CC` | 5 targets: id `0x1B`, `value` 0 to 4 |
| `0x80096BF8` | 8 | `func_150265CC` | 475.0, 0.01 |
| `0x80096C00` | 104 | `func_150265CC` | 26 targets: id `0x65`, `variant` 1 to 26; 14 goes to the common return |
| `0x80096C68` | 40 | `func_150265CC` | ten float words: 0.00071, 0.006125 (three), -10000.0, 0.020000001, 0.09, 0.00043999997, 0.00087999995, 0.001 |
| `0x80096C90` | 92 | `func_150265CC` | 23 targets: id `0x5F`, `mode` 0 to 22 |
| `0x80096CEC` | 148 | `func_150265CC` | 37 targets: id `0x5F` mode 2, actor `id` `0x74` to `0x98` |
| `0x80096D80` | 84 | `func_150265CC` | 21 float words: 0.01, 0.35, 4.7000003, 24.800001, 0.26700002, 0.24300002, -2.0410001, 151.5, 15.1, 25.2, 0.388, 0.24300002, -1.0200001, 2.9, 0.577, 20.2, 0.7111111, 0.1, 0.05, 0.1 (two) |

The C reproduces all 237 words in the unit's `.rodata`, and each address above is reached by the function named
there. `config/game/us-rodata.ld` maps the section at `0x80096A20` as informational data and asserts the exact
`0x3B4`-byte extent; `config/data/us.json` records the owner. The assembler pads the section to `0x3C0`, and the ROM
words under that padding, `0x80096DD4`-`0x80096DDF`, are zero.
