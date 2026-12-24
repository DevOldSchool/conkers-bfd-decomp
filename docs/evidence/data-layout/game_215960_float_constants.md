# US game_215960 float constants

Five functions of the unit load float literals from one contiguous pool,
`0x800ABAD8..0x800ABB0B`. Their thirteen HI16/LO16 pairs in the reference code
are the only ones in the US game image that address the range. The
checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`,
game-data base `0x80082B20`) holds:

| Address | Word | Literal in the C source | Function | HI16 at |
| --- | --- | --- | --- | --- |
| `0x800ABAD8` | `4ABEBC20` | `6250000.0f` (squared distance limit) | `func_151E89A0` | `151E8BDC` |
| `0x800ABADC` | `469C4000` | `20000.0f` (`func_151EF954` argument) | `func_151EB06C` | `151EB650` |
| `0x800ABAE0` | `3E8A3D70` | `0.26999998f` (`func_151EDBDC` argument) | `func_151EB06C` | `151EB6F4` |
| `0x800ABAE4` | `3E99999A` | `0.3f` (`func_151EDBDC` argument) | `func_151EB06C` | `151EB740` |
| `0x800ABAE8` | `3F666666` | `0.9f` (`func_150432BC` argument) | `func_151EBB50` | `151EBEA4` |
| `0x800ABAEC` | `3F4CCCCD` | `0.8f` (title scale) | `func_151EC648` | `151EC830` |
| `0x800ABAF0` | `3F20D97C` | `0.62831855f` (wheel start angle) | `func_151EC648` | `151EC9CC` |
| `0x800ABAF4` | `3F20D97C` | `0.62831855f` (wheel step) | `func_151EC648` | `151ECA2C` |
| `0x800ABAF8` | `3DC90FD0` | `0.09817469f` (pulse phase step) | `func_151EC648` | `151ECC1C` |
| `0x800ABAFC` | `3F490FD0` | `0.7853975f` (pulse phase offset) | `func_151EC648` | `151ECC2C` |
| `0x800ABB00` | `3E124925` | `1.0f / 7.0f` (slot rise) | `func_151EC648` | `151ECE2C` |
| `0x800ABB04` | `C4048000` | `-530.0f` (`func_15043E68` argument) | `func_151EE184` | `151EE8F4` |
| `0x800ABB08` | `469C4000` | `20000.0f` (`func_15048134` argument) | `func_151EE184` | `151EE960` |

`0x800ABAE0` is one unit below the nearest float to 0.27 (`3E8A3D71`), so the
source spells it `0.26999998f`.

The compiler emits exactly these thirteen words, in this order, as the unit's
literals: the other float operands are built with `lui`. Since 2026-12-24 the
unit also defines the colour table and writes the format strings before the
pool (`0x800ABA90..0x800ABAD7`), which it used to read through externs, so its
`.rodata` is those 72 bytes and then the thirteen words.
`config/game/us-rodata.ld` maps the section as an INFO placement at
`0x800ABA90` with a 0x7C extent assertion; `scripts/trim_game_rodata.py` drops the assembler's zero padding and
`config/data/us.json` records the owner.

The following word `0x800ABB0C` is zero, has no HI16/LO16 reference in the image
and stays in the game-data archive. No reference assembly, compiler flag or
verifier change is involved.
