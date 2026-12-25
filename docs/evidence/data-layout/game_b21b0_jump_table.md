# US switch tables for game_B21B0

Since 2026-12-25 the unit ends in front of `func_15084D70`
([boundary](../boundaries/game/game_object_seams.md)). The switch tables and the two literals on this
page belong to `game_B2220`, the model groups to `game_B21B0`.

The unit's `.rodata` holds two adjacent word-sized jump tables in source order,
identified by the raw HI16/LO16 address pairs of their dispatches.

`func_15085710` dispatches selectors 0 through 11 through twelve targets at
`0x8009D970`:

| Selector | Target |
| --- | --- |
| 0 | `0x15085750` |
| 1 | `0x1508576C` |
| 2 | `0x15085788` |
| 3 | `0x150857B8` |
| 4 | `0x15085804` |
| 5 | `0x15085840` |
| 6 | `0x1508585C` |
| 7 | `0x150858A8` |
| 8 | `0x150858EC` |
| 9 | `0x15085908` |
| 10 | `0x15085924` |
| 11 | `0x1508596C` |

`func_150859AC` dispatches selectors 0 through 6 through seven targets at
`0x8009D9A0`, directly after the first table:

| Selector | Target |
| --- | --- |
| 0 | `0x150859F8` |
| 1 | `0x15085A10` |
| 2 | `0x15085A2C` |
| 3 | `0x15085A48` |
| 4 | `0x15085A64` |
| 5 | `0x15085A80` |
| 6 | `0x15085A9C` |

All nineteen relocated words were compared with the checksum-validated US ROM
(game-data base `0x80082B20`). The object contains an 80-byte `.rodata` section:
76 payload bytes and four zero alignment bytes; the ROM word after the second
table at `0x8009D9BC` is also zero. The float literals at `0x8009D960` and
`0x8009D964` belong to the still-raw `func_15084D70` and stay outside this
section until that function is matched.

The mapping in `config/game/us-rodata.ld` places this section at `0x8009D970`
as informational data with `SUBALIGN(4)` and an exact 76-byte payload size
assertion; the zero tail is trimmed by `scripts/trim_game_rodata.py`. The
verifier compares every relocated payload byte against the ROM. No verification
rule is changed. The unchanged game-data archive supplies these bytes at runtime.

Both matched functions take `s16` selector arguments (raw `sll`/`sra` prologue
on both registers); `func_15085710` takes a full-word third argument. The
remaining `game_B21B0` members are `GLOBAL_ASM` and emit no `.rodata`.

## The model groups and two literals (2026-12-24)

`0x8009D920`-`0x8009D95B` holds seven byte lists and their seven sizes (21, 5, 2, 3, 2, 2, 4). Only `func_15084D00`
reads them, the lists through the unit's own pointer table `D_80087240`, and the sizes bound its inner loop, so every
count is the reader's. The lists fill the bytes from a 16-byte address with alignment only. The unit's literals
`0x8009D960` (`1e8f`) and `0x8009D964` (pi) start on the next 16-byte address, not directly after the sizes, and the
switch tables start on the one after that: compiled as one file the object has no such gaps, so the unit holds more
than one original object. It had a split layout of four pieces ([placements](game_rodata_literal_sub_pools.md)) and
no code boundary changed then. The tables, the pointer table and their declarations are `const u8` now.
