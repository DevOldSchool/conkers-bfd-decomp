# US GAME unit-owned initialized data

[Data layout index](README.md)

These units define their complete `.data` section in their own source. Units
that still contain `GLOBAL_ASM` functions can own their data too: the retained
assembly references the C definitions by symbol. `./conker data-owners` lists
the extents the rules below fix.
Each section is placed by a `.game_rodata_<unit>_data` INFO output section in
`config/game/us-rodata.ld`; the GAME data image takes the bytes from the linked
object. The method and the first unit are described in
[game_185560_data.md](game_185560_data.md).

## Ownership

The GAME data image holds every object's `.data` in link order, then every
object's `.rodata` in the same order. IDO aligns each object's `.data` to 16
bytes. A unit's extent is therefore fixed when:

- the previous unit's last referenced address leaves only one 16-byte boundary
  before this unit's first referenced address, which becomes the start;
- this unit's last referenced address leaves only one 16-byte boundary before
  the next unit's first referenced address, which becomes the end; and
- every referenced address in the extent is referenced only by this unit.

Bytes between the last object and the end are zero (object alignment).

| Unit | Extent | Payload | Objects |
| --- | --- | --- | --- |
| `game_35D20` | `0x80082BD0`-`0x80082BE0` | 8 | two `func_150089D0` callbacks |
| `game_36680` (partial) | `0x80082BE0`-`0x80082D90` | 428 | four packed index groups, an 89-entry callback table, an 8-entry callback table and three `f32` table pointers into later `.rodata` |
| `game_42DD0` | `0x80082F80`-`0x80082F90` | 8 | one ROM range |
| `game_6CEA0` (partial) | `0x80084480`-`0x800844B0` | 34 (36) | `s16` flag, `func_1503F9F0`'s static `s16` countdown 5, two `s32` and three byte state words, the string `"ERROR"` |
| `game_90840` (partial) | `0x80086100`-`0x80086110` | 8 | `s32[2]` `{57, 53}`: the initializer of a local array in `func_15065A5C` |
| `game_BC510` (partial) | `0x80087390`-`0x800873D0` | 60 | one display list and five byte tables |
| `game_E3C90` (partial) | `0x80088710`-`0x80088720` | 4 | `s32` 999 |
| `game_F2820` (partial) | `0x80088760`-`0x800887D0` | 112 | callback tables and two unreferenced display lists |
| `game_F3270` | `0x800887D0`-`0x800887E0` | 12 | zero vector |
| `game_F52B0` | `0x80088800`-`0x80088810` | 4 | zero word |
| `game_F5800` | `0x80088810`-`0x80088820` | 8 | pointer pair into `0x80090230` |
| `game_F5D80` (partial) | `0x80088820`-`0x80088870` | 72 | count/pointer pair, two unreferenced display lists, callback tables |
| `game_FD1D0` (partial) | `0x800888A0`-`0x800888C0` | 24 | entry and per-state callback tables |
| `game_108320` | `0x80088910`-`0x80088950` | 60 | one-entry beam parameter tables |
| `game_10B7D0` | `0x80088950`-`0x80088960` | 16 | two 8-byte lookups |
| `game_1136E0` (partial) | `0x80088A10`-`0x80088A20` | 4 | callback table |
| `game_115D70` | `0x80088A80`-`0x80088A90` | 8 | pair `{25, 72}` |
| `game_118670` | `0x80088A90`-`0x80088AA0` | 4 | zero flag |
| `game_126BD0` | `0x80088B50`-`0x80088B60` | 1 (4 word-rounded) | `u8` 23 |
| `game_12BD10` | `0x80088BA0`-`0x80088BB0` | 1 (4) | `u8` 9 |
| `game_12D7F0` | `0x80088BC0`-`0x80088BD0` | 5 (8) | five-byte copy source |
| `game_1570E0` (partial) | `0x80089560`-`0x80089590` | 48 | three zero `f32[4]` |
| `game_1861B0` | `0x8008AFD0`-`0x8008B040` | 112 | 23-entry callback table, five rule pointers |
| `game_1897A0` (partial) | `0x8008B080`-`0x8008B090` | 12 | update and action callback tables |
| `game_18A8F0` (partial) | `0x8008B090`-`0x8008B0D0` | 60 | 12-entry and 3-entry callback tables |
| `effects/colourframebuffer` | `0x8008B0D0`-`0x8008B0F0` | 32 | three callback tables |
| `game_19EDA0` | `0x8008CC20`-`0x8008CC30` | 3 (4) | `u8[3]` `{0x45, 0x53, 0x68}`: the initializer of the local `colors` array in `func_151718F0` |
| `game_1B5CC0` (partial) | `0x8008D580`-`0x8008D5A0` | 24 | three two-entry callback tables |
| `game_1B74A0` (partial) | `0x8008D5A0`-`0x8008D5B0` | 16 | four-entry callback table |
| `game_1B7870` | `0x8008D5B0`-`0x8008D5C0` | 16 | two index pairs |
| `game_1B7EC0` | `0x8008D5C0`-`0x8008D5D0` | 12 | callback table |
| `game_1B9F30` | `0x8008D5D0`-`0x8008D5E0` | 8 | callback table |
| `game_1BA670` (partial) | `0x8008D5E0`-`0x8008D630` | 80 | 16 pointers to 12-byte records in a later unit's `.data`, two two-entry callback tables |
| `effects/characterflamethrower` (partial) | `0x8008F870`-`0x8008F8D0` | 88 | 15 callback tables and a three-id group |
| `game_1CDEC0` (partial) | `0x8008F8D0`-`0x8008F8E0` | 2 (4) | `u8[2]` `{0x80, 0x80}` |
| `game_1E26F0` | `0x8008FB80`-`0x8008FB90` | 5 (8) | two `u8` 1, each 4-byte aligned by IDO |
| `game_1E37D0` (partial) | `0x8008FB90`-`0x8008FBA0` | 12 | two callback tables |
| `game_1FC830` (partial) | `0x8008FC30`-`0x8008FC40` | 12 | position callback table |
| `game_1FFF60` | `0x8008FC40`-`0x8008FC70` | 44 | eight callback tables |

`game_1861B0` does not meet the end rule on references alone: its last
referenced address is `0x8008B02C`. The five-entry table there points at the
unit's own rule arrays at `0x800A62E0`-`0x800A6350` and fills the extent to
`0x8008B040`, the first address referenced by `game_1865D0`.

Payload sizes are rounded up to whole words, as the linker scripts require.
Trailing zeros inside a table (for example the last word of `game_1B7EC0`)
are counted as alignment.

`game_6CEA0` does not meet the start rule on references alone: `game_6B320`
indexes the pointer table at `0x8008446C` with an entry at `0x80084474`, so
the next object starts at `0x80084480`. `func_1503F9F0` reads its countdown at
`0x80084484` as a function-scope static (an `extern` scores 1785), so the
half-word at `0x80084480` that `game_45B80` and `camera_camera` test is this
unit's first definition.

`game_19EDA0` is placed by its one reference and its object size: IDO emits the
three-byte initializer of `func_151718F0`'s local `Game19EDA0Color colors[]` as
the unit's whole `.data` (0x10 bytes with alignment). The words at
`0x8008CC10`-`0x8008CC17` are non-zero, so the previous object ends after
`0x8008CC18` and `0x8008CC20` is the first possible start; `0x8008CC23`-`0x8008CC2F`
are zero. The display list at `0x8008CC30` is unreferenced and left to a later unit.

`game_1897A0` and `game_188F90` each index an update and an action table with
the byte fields at `0x38` and `0x39` of their state; `game_188F90`'s pair ends
at `0x8008B080`, where `game_1897A0`'s begins. `game_36680`'s callback table
has 89 entries, one per index its bounds check allows (`1`-`88`, plus `0`).

## Deferred

- `game_1865D0`, `game_188440` and `game_188F90`: the unreferenced display
  lists at `0x8008B050`-`0x8008B077` could belong to any of these units.

## Verification

`make game-integrated-raw`: every placement's payload matches the US ROM, the
alignment bytes are zero, the GAME data image matches with 39,340 linked bytes,
and `conker.game.us.integrated.bin` is unchanged (OK).
