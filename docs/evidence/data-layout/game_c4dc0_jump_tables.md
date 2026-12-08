# US game_C4DC0 command switch tables and constants

`func_15097A8C` applies one script command to an actor. Its `.rodata` is the
first 0x264 bytes of the unit's ROM rodata, at `0x8009DF50`:

| Address | Size | Content |
| --- | --- | --- |
| `0x8009DF50` | 0x238 | `jtbl_8009DF50_game`: 142 targets for commands 1..0x8E |
| `0x8009E188` | 0x10 | `182.04445f`, `-10000.0f`, `20000.0f`, `0.017453292f` (`D_8009E188`..`D_8009E194`) |
| `0x8009E198` | 0x18 | `jtbl_8009E198_game`: six targets for the command 0x78 sub-switch |
| `0x8009E1B0` | 0x4 | `0.01f` (`D_8009E1B0`, command 0x80 speed scale) |

## Placement

All 153 words were compared with the checksum-validated US ROM (game-data
base `0x80082B20`): the 148 table entries equal the compiled `.text`-relative
targets plus `0x15097910`, and the five constants are `0x43360B61`,
`0xC61C4000`, `0x469C4000`, `0x3C8EFA35` and `0x3C23D70A`. IDO emits the main
table, the four constants of the command bodies before the sub-switch, the
sub-switch table and then the `0.01f` of command 0x80, in that order. The
compiled section is 0x270 bytes; its zero tail is trimmed.

The mapping in `config/game/us-rodata.ld` places the section at `0x8009DF50`
as informational data with `SUBALIGN(4)` and an exact 0x264-byte payload
assertion; `config/data/us.json` records the owner at `0x8009DF50`.

`func_15099C14` is still `GLOBAL_ASM` and emits no `.rodata`; its tables
(`jtbl_8009E1B4_game`, `jtbl_8009E340_game`) follow at `0x8009E1B4`. Matching
it grows the object's `.rodata` past the asserted size, so the unit then
needs either a larger single pool (if its tables follow in source order) or a
`scripts/split_game_rodata.py` layout as described in the
[sub-pool record](game_rodata_literal_sub_pools.md).
