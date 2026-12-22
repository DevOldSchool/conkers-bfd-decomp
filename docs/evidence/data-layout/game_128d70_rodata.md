# US game_128D70 offset tables and float constants

The unit owns one pool at `0x800A1DD0..0x800A1EDF`. `func_150FB8C0` reads the words up to `0x800A1EAF` and
`func_150FC438` the nine after them; no other reference function reads any of them. The checksum-validated US ROM
(SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds:

| Address | C object or literal | Contents | First HI16/LO16 pair |
| --- | --- | --- | --- |
| `0x800A1DD0` | `u8 [2]` | matrix index per side: 5, 7 | `150FBAD8`/`150FBAE4` |
| `0x800A1DD4` | `Vec3f [2]` | (13, 0, 200), (-13, 0, 200) | `150FBA70`/`150FBA74` |
| `0x800A1DEC` | `Vec3f [2]` | (13, 0, 300), (-13, 0, 300) | `150FBA4C`/`150FBA58` |
| `0x800A1E04` | `Vec3f [2]` | (50, 0, 200), (-50, 0, 200) | `150FBA80`/`150FBA88` |
| `0x800A1E1C` | `Vec3f [2]` | (13, 50, 220), (-13, 50, 220) | `150FBAC0`/`150FBAD4` |
| `0x800A1E34` | `u8 [2]` | matrix index per side, kind `0x23`: 3, 2 | `150FB9D4`/`150FB9F0` |
| `0x800A1E38` | `Vec3f [2]` | (0, 0, 200) twice | `150FB978`/`150FB988` |
| `0x800A1E50` | `Vec3f [2]` | (0, 0, 300) twice | `150FB9B0`/`150FB9B4` |
| `0x800A1E68` | `Vec3f [2]` | (50, 0, 200), (-50, 0, 200) | `150FB998`/`150FB99C` |
| `0x800A1E80` | `Vec3f [2]` | (0, 50, 220) twice | `150FB9D0`/`150FB9E8` |
| `0x800A1E98` | `0.003968254f` | `3B820821` | `150FBDF8`/`150FBDFC` |
| `0x800A1E9C` | `2.4350002f` | `401BD70B` | `150FBFDC`/`150FBFE0` |
| `0x800A1EA0` | `3.5340002f` | `40622D0F` | `150FBFE4`/`150FBFE8` |
| `0x800A1EA4` | `43.4f` | `422D999A` | `150FBFFC`/`150FC000` |
| `0x800A1EA8` | `48.4f` | `4241999A` | `150FC004`/`150FC008` |
| `0x800A1EAC` | `1497.0f` | `44BB2000` | `150FC124`/`150FC128` |

The nine words of `func_150FC438` are the effect values it stores in order: `3E4A71DE` (`0.1977f`), `3E703AFB`
(`0.2346f`), `3E22680A` (`0.1586f`), `3F11A9FC` (`0.569f`), `3F3851EC` (`0.72f`), `3F93126F` (`1.149f`), `3FF17C1B`
(`1.8865999f`), `3FFEDFA4` (`1.9912f`) and `3FA0A090` (`1.2549f`), at `0x800A1EB0..0x800A1ED3`.

The generated `game_128D70.o` has 0x110 bytes of `.rodata`: 0x104 of payload in source order and a 12-byte alignment
tail, zero in the ROM as well. There is no jump table and no data relocation. `config/game/us-rodata.ld` maps the pool as an INFO section at
`0x800A1DD0` and asserts its extent; `config/data/us.json` records the owner. The pool of
[game_127060](game_127060_float_constants.md) (0x64 bytes from `0x800A1D60`) ends before it, and the data of
`game_129EE0` starts at `0x800A1EE0`.
