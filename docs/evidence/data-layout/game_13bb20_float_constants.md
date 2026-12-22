# US game_13BB20 surface height constants

The surface queries of this unit use `-10000.0f` for "no floor found" and
`20000.0f` for "no ceiling found". The pool is the twenty consecutive words
`0x800A2D50..0x800A2D9F`. Raw HI16/LO16 pairs in this unit address all of them
except `0x800A2D68`-`0x800A2D74`, which no instruction loads. The checksum-validated US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds:

| Address | Word | Value | Function |
| --- | --- | --- | --- |
| `0x800A2D50` | `C61C4000` | `-10000.0f` | `func_1510E82C` |
| `0x800A2D54` | `469C4000` | `20000.0f` | `func_1510E82C` |
| `0x800A2D58` | `C61C4000` | `-10000.0f` | `func_1510E8BC` |
| `0x800A2D5C` | `469C4000` | `20000.0f` | `func_1510E8BC` |
| `0x800A2D60` | `C61C4000` | `-10000.0f` | `func_1510E950` |
| `0x800A2D64` | `469C4000` | `20000.0f` | `func_1510E950` |
| `0x800A2D68`-`0x800A2D74` | `C61C4000` (4 words) | `-10000.0f` | `func_1510E950`, emitted but not loaded |
| `0x800A2D78`-`0x800A2D90` | `C61C4000` (7 words) | `-10000.0f` | `func_1510E950` |
| `0x800A2D94` | `461C4000` | `10000.0f` | `func_1510E950` |
| `0x800A2D98` | `C61C4000` | `-10000.0f` | `func_1510F648` |
| `0x800A2D9C` | `3CA3D70A` | `0.02f` | `func_1510F820` |

The words follow the functions' order in the unit. The four unloaded words are
occurrences of `-10000.0f` whose value the compiler already held in a register;
it still emits one pool word for each. The generated
`game_13BB20.o` has 0x50 bytes of `.rodata`: these constants in ROM order, with
no alignment word and no data relocations. `config/game/us-rodata.ld` maps the
pool as an INFO section at `0x800A2D50` and asserts the 0x50 payload;
`config/data/us.json` records the owner. The two words before it,
`0x800A2D48`-`0x800A2D4F`, are the zero alignment after the
[game_13AE20 pool](game_13ae20_float_constants.md), and `0x800A2DA0` starts the
panel table `D_800A2DA0` that `game_13D350` reads. No reference assembly,
compiler flag or verifier change is involved.
