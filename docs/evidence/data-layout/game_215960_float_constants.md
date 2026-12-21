# US game_215960 menu float constants

`func_151EC648` draws the multiplayer menu title, the option wheel and the
player slots. Its six HI16/LO16 pairs in the reference function (`151EC830`,
`151EC9CC`, `151ECA2C`, `151ECC1C`, `151ECC2C`, `151ECE2C`) address the words
`0x800ABAEC..0x800ABB03`. No other reference function touches that range. The
checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`,
game-data base `0x80082B20`) holds:

| Address | Word | Literal in the C source |
| --- | --- | --- |
| `0x800ABAEC` | `3F4CCCCD` | `0.8f` (title scale) |
| `0x800ABAF0` | `3F20D97C` | `0.62831855f` (wheel start angle) |
| `0x800ABAF4` | `3F20D97C` | `0.62831855f` (wheel step) |
| `0x800ABAF8` | `3DC90FD0` | `0.09817469f` (pulse phase step) |
| `0x800ABAFC` | `3F490FD0` | `0.7853975f` (pulse phase offset) |
| `0x800ABB00` | `3E124925` | `1.0f / 7.0f` (slot rise) |

The compiler emits exactly these six words, in this order, as the unit's only
`.rodata`: the other float operands are built with `lui`, and the unit's other
members read their constants and format strings (`0x800ABA90..0x800ABAEB`)
through externs, so they add nothing to the section. `config/game/us-rodata.ld`
maps the section as an INFO placement at `0x800ABAEC` with a 0x18 extent
assertion; `scripts/trim_game_rodata.py` drops the assembler's zero padding and
`config/data/us.json` records the owner.

The following word `0x800ABB04` (`C4048000`, -530.0f) belongs to a later
function and stays in the game-data archive. No reference assembly, compiler
flag or verifier change is involved.
