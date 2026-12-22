# US game_1FEA80 trail constants

`func_151D15D0` appends a point to a ribbon trail and turns the middle point of the last three towards the bend. It
addresses two consecutive words at `0x800AB0A8..0x800AB0AF`; no other reference function reads them. The
checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds:

| Address | ROM word | C literal | HI16/LO16 pair | Use |
| --- | --- | --- | --- | --- |
| `0x800AB0A8` | `41AECCCD` | `21.85f` | `151D16B0`/`151D16C8` | texture advance per unit of point length |
| `0x800AB0AC` | `38D1B717` | `0.0001f` | `151D18BC`/`151D1900` | smallest squared normal that is normalised |

`0.0f`, `1.0f`, `100.0f` and `8192.0f` need no rodata. The unit's other functions own no literal here.

The generated `game_1FEA80.o` has 0x10 bytes of `.rodata`: the 0x8-byte payload in source order and 8 zero alignment
bytes, with no data relocations. `config/game/us-rodata.ld` maps the payload as an INFO section at `0x800AB0A8` and
asserts its 0x8-byte extent; `config/data/us.json` records the owner. The preceding word `0x800AB0A4` ends the
`func_151D09A8` pool of [game_1FC830](game_1fc830_float_constants.md). The following word `0x800AB0B0` (`0000003F`)
starts a table that `game_1FF760` reads through an extern, so the alignment bytes are not part of the placement.

## Source layout of func_151D197C

The line layout of `func_151D197C` affects the code generated for `func_151D1C98`, the next function in the unit. The
code generator (ugen) reuses expression-tree nodes between functions without clearing their memory type, and each source
line that holds code adds a node. In `func_151D1C98` the node of one `vtx++` (the add of 16) must not inherit the type
that `func_151D15D0` left in the same slot, or the reloads of `vtx` after it disappear. `func_151D197C` overwrites that
slot only when it builds enough nodes: with `inverse` written as a ternary it does not, and `func_151D1C98` stops
matching. Recheck `func_151D1C98` after any edit or reformatting of `func_151D197C`.
