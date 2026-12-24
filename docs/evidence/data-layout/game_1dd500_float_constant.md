# US game_1DD500 particle and quarter-turn constants

The unit's `.rodata` is one section of 0x1E0 bytes at `0x800AA120..0x800AA2FF`: three tables, then 29 literal
words in function order. The last four words were the first to be placed:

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

## The tables and the 25 words before the pool (2026-12-24)

Only `game_1DD500`'s reference code (`1B0050.s`) addresses `0x800AA120..0x800AA2EF`.

| Address | Object | Reference use |
| --- | --- | --- |
| `0x800AA120` | `f32[3]`, `{ 0, -12, 96 }` | `func_151B01B8` passes its address to `func_15143134` (`151B027C`) |
| `0x800AA12C` | 11 rows of joint (`u8`, three zero bytes) and point (`Vec3f`) | `func_151B0B88` indexes it by the node number in a loop of 11 (`151B0C74`, `151B0CCC`) and by a node index (`151B0F68`) |
| `0x800AA1DC` | 11 rows of the same shape | `func_151B0B88` uses it in place of the first for an owner of kind `0x36` (`151B0C8C`, `151B0CB4`) |

The two row counts are the loop bound, and each table ends where the next object starts. The unit defines the
three objects as `static const` before the functions that use them; as `const` definitions they precede every
literal of the object.

| Address | Word | Literal | Function | Load |
| --- | --- | --- | --- | --- |
| `0x800AA28C` | `40A9999A` | `5.3f` | `func_151B0050` | `151B0080` |
| `0x800AA290` | `408CCCCD` | `4.4f` | `func_151B0050` | `151B0088` |
| `0x800AA294` | `3F2E147B` | `0.68f` | `func_151B0050` | `151B00E4` |
| `0x800AA298` | `40151EB8` | `2.33f` | `func_151B0050` | `151B0110` |
| `0x800AA29C` | `40D66666` | `6.7f` | `func_151B0050` | `151B0128` |
| `0x800AA2A0` | `40E70A3D` | `7.22f` | `func_151B01B8` | `151B02A4` |
| `0x800AA2A4` | `40428F5C` | `3.04f` | `func_151B01B8` | `151B02AC` |
| `0x800AA2A8` | `3F4F5C2A` | `0.81000006f` | `func_151B01B8` | `151B02B4` |
| `0x800AA2AC` | `3ECF5C2A` | `0.40500003f` | `func_151B01B8` | `151B02BC` |
| `0x800AA2B0` | `415E6667` | `13.900001f` | `func_151B01B8` | `151B02D4` |
| `0x800AA2B4` | `40A28F5C` | `5.08f` | `func_151B03B8` | `151B0414` |
| `0x800AA2B8` | `404147AE` | `3.02f` | `func_151B03B8` | `151B0424` |
| `0x800AA2BC` | `3F4E978E` | `0.80700004f` | `func_151B03B8` | `151B0434` |
| `0x800AA2C0` | `3F3374BD` | `0.70100003f` | `func_151B03B8` | `151B043C` |
| `0x800AA2C4` | `413CCCCD` | `11.8f` | `func_151B03B8` | `151B0450` |
| `0x800AA2C8` | `C61C4000` | `-10000.0f` | `func_151B03B8` | `151B0520` |
| `0x800AA2CC` | `40BCCCCD` | `5.9f` | `func_151B03B8` | `151B0738` |
| `0x800AA2D0` | `40C33333` | `6.1f` | `func_151B03B8` | `151B0740` |
| `0x800AA2D4` | `C61C4000` | `-10000.0f` | `func_151B03B8` | `151B0814` |
| `0x800AA2D8` | `3A83126F` | `0.001f` | `func_151B03B8` | `151B08F8` |
| `0x800AA2DC` | `3727C5AC` | `0.00001f` | `func_151B03B8` | `151B0910` |
| `0x800AA2E0` | `43998000` | `307.0f` | `func_151B0B88` | `151B0DEC` |
| `0x800AA2E4` | `3A83126F` | `0.001f` | `func_151B0B88` | `151B0DF4` |
| `0x800AA2E8` | `C42FC000` | `-703.0f` | `func_151B0B88` | `151B1014` |
| `0x800AA2EC` | `3A83126F` | `0.001f` | `func_151B0B88` | `151B1020` |

The words stand in address order in the order of their four functions, each function's words together, directly
before the `func_151B118C` words. They were `extern f32` reads; each is now the shortest literal that rounds to
the ROM word, and the four functions compile to the same code. The ROM has `-10000.0f` twice in `func_151B03B8`
and `0.001f` twice in `func_151B0B88`, and the compiler emits each use as its own word here. Five words
(`0.81000006f`, `0.40500003f`, `13.900001f`, `0.80700004f`, `0.70100003f`) are one unit above the float nearest
to a two- or three-digit decimal; whether the original source wrote expressions that fold to them is not known.

The generated `game_1DD500.o` has exactly 0x1E0 bytes of `.rodata` (no alignment tail) and no data relocations.
`config/game/us-rodata.ld` maps it as an INFO section at `0x800AA120` with a 0x1E0 extent assertion;
`config/data/us.json` records the owner. Checked per object: the unit's code equals the ROM with every relocation
resolved at this placement, and the 0x1E0 bytes equal ROM `0x800AA120..0x800AA2FF`. No reference assembly,
compiler flag or verifier change is involved.
