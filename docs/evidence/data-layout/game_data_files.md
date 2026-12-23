# US GAME data files of unknown origin

[Data layout index](README.md)

Some GAME tables cannot be given to a source unit by the rules in
[GAME unit data](game_unit_data.md) and
[GAME constant tables](game_rodata_tables.md): their only reader's own
constants and literals stand elsewhere, or several units could have defined
them. A maintainer ruling of 2026-12-23 allows such a table a C file of its
own, marked "original file unknown". This page lists those files.

## How a data file is built and counted

- The file lies in `src/done/game/data/` and holds definitions only, with the
  types the reading code proves. Its header comment gives the ROM range, every
  unit that reads the data, the words "original file unknown" and the candidate
  owners if there are any.
- It has no code, so `config/game/us.yaml` does not list it and it has no entry
  in the function inventory. `scripts/list_integrated_sources.py` adds every C
  file of that directory to the integrated GAME sources after the mapped units,
  and the `Makefile` and `scripts/link_game_data.py` take their object list from
  it.
- `config/game/us-rodata.ld` places its section at the ROM address with an
  exact size assertion, as for a unit's own tables, and
  `scripts/verify_game_rodata.py` compares the linked bytes with the ROM.
- `config/data/us.json` records the file as the owner of the range, and the
  objdiff report compiles that source for its data unit.
- The units that read the data see it through a header, as before.

The route was tried on `game_data_800A3880.c`: both US builds pass with it, the
GAME data linker reports 932 linked payload bytes at `0x800A3880` equal to the
ROM, and the data step of `./conker objdiff report` builds its unit
`data/800A3880` from this source with the same 932 `.rodata` bytes as the
target object. Only the US profile links these files.

A data file does not say which object the bytes came from. Where the position
of a table shows that a unit boundary is probably wrong, the entry says so; the
boundary itself is not changed here.

## Files

| File | Range | Bytes | Read by | Contents |
| --- | --- | ---: | --- | --- |
| `game_data_800A26C0.c` | `0x800A26C0`-`0x800A2C18` | 1,368 | `game_30E90` | 114 `PlacedObjectType` rows: shadow, size, range and flag defaults of each placed-object type |
| `game_data_800A3880.c` | `0x800A3880`-`0x800A3C24` | 932 | `game_15F680` | 233 `s32` bank 09 asset indices, one per model resource number |

`game_data_800A3880.c`: `func_151336A8` of `game_15F680` reads
`D_800A3880[index]` and passes the word to `func_1502B6BC` as an asset index of
bank 09; no other code or data word refers to the range. The table follows
`game_15F680`'s own literals (`0x800A3868`-`0x800A3874`) after 12 zero bytes
and ends 12 zero bytes before the first constant of `effects/blood`
(`0x800A3C30`). IDO writes an object's constants before its literals
([order inside one object](game_rodata_tables.md#order-inside-one-object)), so
the table is not part of `game_15F680`'s object as that unit stands, and
`effects/blood` does not read it. Either a separate object stood between the
two in link order, or `game_15F680` is two objects and the table opens the
second. The count of 233 is the extent; the reading code has no bound.

`game_data_800A26C0.c`: `func_150039E0` of `game_30E90` indexes the table with
the type of a level list entry (stride 12) and copies every member into the
`PlacedObject` it builds; no other code or data word refers to the range. The
reader has no bound. The count of 114 is the number of entries of asset bank
03 (its table ends at offset `0x390`), which the same type selects as the
model, and the function treats type `0x71` (113) as a special case; row 113 is
all zero. The table follows `game_137ED0`'s last literal (`0x800A26B8`) and
ends eight zero bytes before `game_138520`'s first (`0x800A2C20`), which marks
an object end. `game_30E90` links far earlier, so the table is not its own.
`game_138390`, linked between those two units, has no `.rodata` placement and
does not read the table; it is the only unit that could hold it as the units
stand.
