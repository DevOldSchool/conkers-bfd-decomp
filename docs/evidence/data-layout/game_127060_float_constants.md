# US game_127060 burst and transform float constants

`func_150FB188` stores the same per-function rodata constant `D_800A1DC0` into two transform fields before calling `func_15157DEC`. With the extern symbol IDO allocates the function differently (CURRENT 654); the `0.3f` literal reproduces the raw function (CURRENT 0). The checksum-validated US game-data archive contains big-endian `3E99999A` (0.3) at 0x800A1DC0, followed by zero words.

`func_150F9BB0` spawns a burst owner, two sparks and two glows. Its raw HI16/LO16 pairs in `asm/nonmatchings/game_127060/func_150F9BB0.s` address 13 words at 0x800A1D60..0x800A1D93 in first-use order:

| Address | Word | Literal |
| --- | --- | --- |
| `0x800A1D60` | `4170B96F` | 15.045272f |
| `0x800A1D64` | `40BBC3D6` | 5.8676558f |
| `0x800A1D68` | `4141C87A` | 12.111444f |
| `0x800A1D6C` | `3ECAD752` | 0.396174f |
| `0x800A1D70` | `3DD58454` | 0.1042563f |
| `0x800A1D74` | `3F050D7E` | 0.5197371f |
| `0x800A1D78` | `3EB026C8` | 0.34404588f |
| `0x800A1D7C` | `434F8000` | 207.5f |
| `0x800A1D80` | `42493333` | 50.3f |
| `0x800A1D84` | `41F73333` | 30.9f |
| `0x800A1D88` | `3DCCCCCD` | 0.1f |
| `0x800A1D8C` | `3F333333` | 0.7f |
| `0x800A1D90` | `358637BD` | 0.000001f |

`0.5f`, `160.0f`, `95.0f`, `100.0f` and `1.0f` are built with `lui`. The raw function was never matched before; with these literals and local spark, glow and event records it is `CURRENT (0)`. ROM SHA1 is `4cbadd3c4e0729dec46af64ad018050eada4f47a`; game-data base 0x80082B20.

`func_150FA520` spawns a spray, a splash and a drop. Its raw HI16/LO16 pairs in `asm/nonmatchings/game_127060/func_150FA520.s` address 8 words at 0x800A1D98..0x800A1DB7 in first-use order:

| Address | Word | Literal |
| --- | --- | --- |
| `0x800A1D98` | `407851EB` | 3.8799999f |
| `0x800A1D9C` | `3F31A9FC` | 0.694f |
| `0x800A1DA0` | `3EE66667` | 0.45000002f |
| `0x800A1DA4` | `415E6667` | 13.900001f |
| `0x800A1DA8` | `BFA20C4A` | -1.266f |
| `0x800A1DAC` | `3EEE978E` | 0.46600002f |
| `0x800A1DB0` | `3E99999A` | 0.3f |
| `0x800A1DB4` | `44AB2DC2` | 1369.4299f |

With these literals and local spray, splash and drop records the raw function is `CURRENT (0)` (round-32).

`func_150FA1B8` updates the two sparks and glows from their owner's transform. Its raw HI16/LO16 pair in `asm/nonmatchings/game_127060/func_150FA1B8.s` addresses the single word `0x800A1D94` (`3FA72B03`, 1.3060001f), between the two pools above. As a float literal it lands at object offset 0x34, so the `func_150FA520` words move to object offset 0x38 and the first 0x58 object bytes are contiguous at `0x800A1D60..0x800A1DB7`. With that literal and one further named local (the reference frame has 31 named-home words) it is `CURRENT (0)`.

The generated `game_127060.o` has 0x60 bytes of `.rodata` with no data relocations: the `func_150F9BB0` words at object offset 0, the `func_150FA1B8` word at object offset 0x34, the `func_150FA520` words at object offset 0x38, the `func_150FB188` word at object offset 0x58 and 4 zero alignment bytes. Outside these ROM ranges lie `0x800A1DB8..0x800A1DBF` (`3DA3D70B 3E3851EC`), read through externs by another member (`D_800A1DB8`, `D_800A1DBC`); the game-data archive still supplies them. `scripts/split_game_rodata.py` therefore cuts the object pool into `.rodata.127060_0` (0x58 bytes) and `.rodata.127060_58` (0x4 bytes), and `config/game/us-rodata.ld` maps them as INFO sections at `0x800A1D60` and `0x800A1DC0` with exact extent assertions and per-range base symbols, as described in [game rodata literal sub-pools](game_rodata_literal_sub_pools.md). `config/data/us.json` records both owners. No reference assembly, compiler flag or verifier change is involved.
