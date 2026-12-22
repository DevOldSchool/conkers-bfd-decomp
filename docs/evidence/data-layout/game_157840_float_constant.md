# US game_157840 depth blend constant

`func_1512B1B8` samples a depth row on both sides of a screen column and
blends two owner fields toward the sampled values:
`owner->depthScanRadius += (...) * 0.05f` and `owner->unk_610 += (...) * 0.05f`. The
raw code loads the factor once with `lui`/`lwc1` from `0x800A3678` and keeps it
in a callee-saved float register, an IDO per-function literal rather than a
named global.

| Address | Word | Literal | Use |
| --- | --- | --- | --- |
| `0x800A3678` | `3D4CCCCD` | 0.05f | both blend statements |

The word was read from the checksum-validated US ROM (normalized SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) with
`rom_game_data` from `scripts/verify_game_rodata.py`. No other reference
function reads it. As the extern `D_800A3678` held in a local the deferred body
had the wrong frame and saved-register order; written as the literal twice the
function is `CURRENT (0)`.

## func_1512A390 pool (round-44)

`func_1512A390` writes its constants as literals; IDO emits one pool word per
use site even where uopt then loads a value once, so the pool holds the
`-10000.0f` word seven times.

| Address | Word | Literal | ROM load site |
| --- | --- | --- | --- |
| `0x800A3650` | `C61C4000` | -10000.0f | `0x1512A494` |
| `0x800A3654` | `C61C4000` | -10000.0f | none (uopt shares another load) |
| `0x800A3658` | `C61C4000` | -10000.0f | `0x1512A4F8` |
| `0x800A365C` | `C61C4000` | -10000.0f | `0x1512A538` |
| `0x800A3660` | `C61C4000` | -10000.0f | `0x1512A598` |
| `0x800A3664` | `461C4000` | 10000.0f | `0x1512A5D8` |
| `0x800A3668` | `C61C4000` | -10000.0f | `0x1512A64C` |
| `0x800A366C` | `C61C4000` | -10000.0f | `0x1512A920` |
| `0x800A3670` | `3F59999A` | 0.85f | `0x1512AAA0` |

## func_1512AD54 literal (round-45)

| Address | Word | Literal | ROM load site |
| --- | --- | --- | --- |
| `0x800A3674` | `3F99999A` | 1.2f | `0x1512B018` (`lui` at `0x1512B004`) |

`func_1512AD54` scales its rate and its limit by 1.2f; IDO emits one word for
the two uses. No other function reads it. The function also owns a static:
see [unit-defined globals](game_unit_defined_globals.md#entries-with-statics).

## Placement

The generated `game_157840.o` has rodata of 0x30 bytes: the nine words of
`func_1512A390`, `3f99999a`, `3d4ccccd`, then 4 zero alignment bytes, with no
data relocations. The eleven words are consecutive in the ROM from
`0x800A3650`. The object is still split (`scripts/split_game_rodata.py`,
`game_157840`), as it was while `func_1512AD54` was unmatched; the split also
drops the alignment bytes, where the ROM has `3BA3D70A`.
`config/game/us-rodata.ld` places `.rodata.157840_0` (0x24) at `0x800A3650`
and `.rodata.157840_24` (0x8) at `0x800A3674`, each with a size assertion.

The words from `0x800A367C` (`3BA3D70A` 0.005f, `3DCCCCCD` 0.1f, ...) are read
by later functions of this unit through extern symbols and are not owned by
this mapping.
