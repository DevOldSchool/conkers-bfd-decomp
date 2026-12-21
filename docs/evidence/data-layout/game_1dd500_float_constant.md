# US game_1DD500 particle and quarter-turn constants

The unit's `.rodata` is one contiguous pool of four words at `0x800AA2F0..0x800AA2FF`, in source order:

| Address | Word | Literal | Reference use |
| --- | --- | --- | --- |
| `0x800AA2F0` | `3F34BC6B` | `0.70600003f` | `func_151B118C` previous-position blend (`151B11D4`/`151B12CC`) |
| `0x800AA2F4` | `3FD9999A` | `1.7f` | `func_151B118C` `func_151D9B8C` effect scale (`151B13D0`/`151B13D8`) |
| `0x800AA2F8` | `3F2E147B` | `0.68f` | `func_151B118C` `func_151DAB58` effect scale (`151B1424`/`151B1428`) |
| `0x800AA2FC` | `3FC90FDB` | `1.5707964f` | `func_151B14AC` quarter-turn offset (`151B15C0`/`151B15C4`) |

The HI16/LO16 pairs above are in `asm/nonmatchings/game_1DD500/`. No other reference function touches these
words. The checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base
`0x80082B20`) holds the listed words. `func_151B118C` scores `CURRENT (0)` with its three literals in the C source
(with `extern f32` symbols the blend is reloaded after every store and the function does not match);
`func_151B14AC` scores CURRENT 330 with `extern f32 D_800AA2FC` and `CURRENT (0)` with its literal.

The generated `game_1DD500.o` has exactly 0x10 bytes of `.rodata` (the four words, no alignment tail) and no data
relocations. `config/game/us-rodata.ld` maps it as an INFO section at `0x800AA2F0` with a 0x10 payload assertion;
`config/data/us.json` records the owner. The preceding words `0x800AA28C..0x800AA2EC` stay `extern f32` symbols
of the functions before `func_151B118C`. No reference assembly, compiler flag or verifier change is
involved.
