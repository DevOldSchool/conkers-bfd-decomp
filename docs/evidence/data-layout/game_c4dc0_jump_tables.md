# US game_C4DC0 command switch tables and constants

`func_15097A8C` applies one script command to an actor and `func_15099C14`
answers one script query about an actor. Their constants form one contiguous
0x4F0-byte ROM pool at `0x8009DF50`, in source order:

| Address | Size | Function | Content |
| --- | --- | --- | --- |
| `0x8009DF50` | 0x238 | `func_15097A8C` | `jtbl_8009DF50_game`: 142 targets for commands 1..0x8E |
| `0x8009E188` | 0x10 | `func_15097A8C` | `182.04445f`, `-10000.0f`, `20000.0f`, `0.017453292f` (`D_8009E188`..`D_8009E194`) |
| `0x8009E198` | 0x18 | `func_15097A8C` | `jtbl_8009E198_game`: six targets for the command 0x78 sub-switch |
| `0x8009E1B0` | 0x4 | `func_15097A8C` | `0.01f` (`D_8009E1B0`, command 0x80 speed scale) |
| `0x8009E1B4` | 0x18C | `func_15099C14` | `jtbl_8009E1B4_game`: 99 targets for queries 0x91..0xF3 |
| `0x8009E340` | 0xFC | `func_15099C14` | `jtbl_8009E340_game`: 63 targets for the query 0xD3 sub-switch, values 3..0x41 |
| `0x8009E43C` | 0x4 | `func_15099C14` | `-10000.0f` (`D_8009E43C`, query 0xD7) |

## Placement

All 316 words were compared with the checksum-validated US ROM (game-data
base `0x80082B20`): the 310 table entries equal the compiled `.text`-relative
targets plus `0x15097910`, and the six constants are `0x43360B61`,
`0xC61C4000`, `0x469C4000`, `0x3C8EFA35`, `0x3C23D70A` and `0xC61C4000`. IDO
emits each function's main table, the constants of the bodies before its
sub-switch, the sub-switch table and then the later constants, in that order.
The compiled section is exactly 0x4F0 bytes, with no zero tail; the next owner,
`game_C98F0`, starts at `0x8009E440`.

The mapping in `config/game/us-rodata.ld` places the section at `0x8009DF50`
as informational data with `SUBALIGN(4)` and an exact 0x4F0-byte payload
assertion; `config/data/us.json` records the owner at `0x8009DF50`.
