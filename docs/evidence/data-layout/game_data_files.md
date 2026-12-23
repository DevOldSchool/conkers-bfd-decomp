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

## What the report's reference needs

The report compares each object with a reference built from the disassembly
(`docs/objdiff.md`). For nine of these files the disassembly alone reads the
data differently from the source, so the reference is told two things. Neither
changes an object or a linked byte.

Sizes, in `config/symbols/game-us.txt`, each the size of the definition:

| Symbol | Definition | Size | Why the reference needs it |
| --- | --- | ---: | --- |
| `D_80082FA4` | `s32` | 0x4 | code reads its low half at `+2` |
| `D_80082FA8` | `f32[5]` | 0x14 | follows `D_80082FA4` |
| `D_800895D0` | `u8[9][10]` | 0x5A | two padding bytes follow |
| `D_8008E5F0` | `Game1BA670Point[53]` | 0x350 | pointers enter it past its start |
| `D_8008E940` | `Game1BA670Def[17]` | 0x440 | pointers enter it past its start |
| `D_8008ED80` | `Game1BA670Emitter[24]` | 0x540 | pointers enter it past its start |
| `D_8008F728`, `D_8008F730`, `D_8008F734`, `D_8008F73C`, `D_8008F748`, `D_8008F74C` | `u8[7]`, `u8[1]`, `u8[6]`, `u8[10]`, `u8[2]`, `u8[1]` | 0x7, 0x1, 0x6, 0xA, 0x2, 0x1 | padding follows each |
| `D_8009A42C` | `Game83300Rule[157]` | 0x274 | `D_80086AA0` points into it |
| `D_8009CDD0`, `D_8009CDD8`, `D_8009CDE0`, `D_8009CDE8`, `D_8009CDEC`, `D_8009D910` | `u8[7]`, `u8[6]`, `u8[6]`, `u8[2]`, `u8[3]`, `u8[5]` | 0x7, 0x6, 0x6, 0x2, 0x3, 0x5 | padding follows each |
| `D_800A2248` | `u8[7]` | 0x7 | one padding byte follows |
| `D_800A5E60`, `D_800A5E74`, `D_800A5E78`, `D_800A5E7C`, `D_800A5E80`, `D_800A5E88` to `D_800A5EBC` (14 symbols) | `u8[1]` each | 0x1 | three padding bytes follow each |
| `D_800A5E68`, `D_800A5E84`, `D_800A5EC0` | `u8[9]`, `u8[2]`, `u8[22]` | 0x9, 0x2, 0x16 | padding follows each |
| `D_800A5FCC` | `s16[4]` | 0x8 | the file's last object; the twelve bytes up to `0x800A5FE0` are the padding of its section |
| `D_800AB310` | `u8[13]` | 0xD | three padding bytes follow |
| `D_80090258`, `D_80090260`, `D_80090264`, `D_8009026C`, `D_80090270` | `s32` each | 0x4 | code reads the low half of each at `+2` |
| `D_8009025C`, `D_80090268`, `D_8009030C` | `s32` each | 0x4 | no code and no pointer names them, so the disassembly has no symbol there |
| `D_80090298` | `s32[29]` | 0x74 | code reads twelve elements by their own addresses |
| `D_80090324` | `s32[13]` | 0x34 | a pointer of `D_80089324` enters it at element 5 |
| `D_80090394`, `D_800903A0`, `D_800907D4`, `D_800907E0` | `TextureSource` each | 0xC | no code and no pointer names them |
| `D_8009055C`, `D_8009057C` | `TextureSource[1]`, `TextureSource` | 0xC | code reads the width and height by their own addresses |
| `D_80090B60` | `TextureSource[207]` | 0x9B4 | code names 13 entries and the frames member of the first by their own addresses |
| `D_800917BC` | `s32[7]` | 0x1C | no code and no pointer names it |
| `D_80091948` | `TextureSource` | 0xC | the file's last object; the twelve bytes up to `0x80091960` are the padding of its section |

Words that have the value of an address without being one, in
`config/relocs/game-data-us.txt`. A byte `0x15` followed by three zero bytes
reads as `0x15000000`, the address of the first GAME function:

| Address | Value | Field | Reader |
| --- | --- | --- | --- |
| `0x8009AA98` | `0x15000000` | `D_8009A9F8[4].action` and its three padding bytes (`Game83300Move`) | `game_83300` loads the byte |
| `0x800A94DC` | `0x15000000` | `D_800A92A0[35].joint` and its three padding bytes (`Game1BDC20Point`) | `func_15190898` loads the byte |
| `0x800A981C` | `0x15000000` | `D_800A95E0[35].joint` and its three padding bytes | `func_15190898` loads the byte |

The list holds words of other units too. One of them, `0x80087D58`, is
`D_80087430[117].packed_id` of
`game_C9EC0`'s descriptor table (`game_unit_data.md`). One more word has that
value and is not in the list: `0x800A5E8C` is `D_800A5E8C[0]` (21) of
`game_data_800A5E60.c` and its three padding bytes. `D_800A5E8C` is declared one
byte long (see the sizes above), so the reference holds it as a byte and no
word is there to be named; the report's reference object for the file has no
relocation.

## Files

| File | Range | Bytes | Read by | Contents |
| --- | --- | ---: | --- | --- |
| `game_data_80082FA0.c` | `.data 0x80082FA0`-`0x80084040` | 4,256 | many units (two state words), `game_476D0` (five floats), eight units through segment 8 (tables) | two `s32`, five `f32`, eleven tables of 24 two-command render-mode display lists |
| `game_data_800895D0.c` | `.data 0x800895D0`-`0x8008962A` (placed to `0x80089630`) | 90 | `game_15ABA0` | nine camera shake presets of ten bytes |
| `game_data_80089630.c` | `.data 0x80089630`-`0x80089670` | 64 | `game_157840`, `game_16DC80`, `game_1A11B0`, `game_1AB530` | eight depth ranges: shift and base |
| `game_data_8008D690.c` | `.data 0x8008D690`-`0x8008F840` | 8,624 | `game_1BA670`, through `D_8008D5E0` | 299 points, 17 definitions, 24 emitters, 16 rows of emitter pointers, six id lists, six groups, 16 records |
| `game_data_8008FA70.c` | `.data 0x8008FA70`-`0x8008FAD0`, `.rodata 0x800A92A0`-`0x800A9D68` | 96 + 2,760 | `game_1BDC20` | four emitters, their four tables of joint-relative points (52, 38, 54 and 26) and two delay shapes |
| `game_data_80091AF0.c` | `0x80091AF0`-`0x80091D18` | 552 | `game_2DF70` | two `s32` tables of 69 sizes, one per level |
| `game_data_800990C0.c` | `0x800990C0`-`0x80099100` | 64 | `game_79F10` | two tables of eight `f32` push speeds by slide class |
| `game_data_8009FF40.c` | `0x8009FF40`-`0x8009FFD0` | 144 | `game_E8C10` | three tables of four points |
| `game_data_800A1290.c` | `0x800A1290`-`0x800A12F0` | 96 | `game_114B80` | eight effect positions |
| `game_data_800A1D30.c` | `0x800A1D30`-`0x800A1D60` | 48 | `game_128790` | four joint-space points |
| `game_data_800A21A0.c` | `0x800A21A0`-`0x800A224F` (placed to `0x800A2250`) | 175 | `game_12F400` | seven start points, seven end points, seven styles |
| `game_data_800A5E60.c` | `0x800A5E60`-`0x800A5FD4` (placed to `0x800A5FE0`) | 372 | `game_179F30`, `game_50D80` | 22 rows of action numbers, two action lists of 22 and 28, 28 effect kind records |
| `game_data_800A6080.c` | `0x800A6080`-`0x800A6200` | 384 | display lists of `game_185560` | 24 vertices in five arrays |
| `game_data_8009A220.c` | `0x8009A220`-`0x8009A324` | 260 | `game_75E60`, `game_16EE20`, `game_D4450` | a quarter wave of 65 `f32` |
| `game_data_8009A42C.c` | `.rodata 0x8009A42C`-`0x8009B498`, `.data 0x80086AA0`-`0x80086B80` | 4,204 + 224 | `game_83300` | 157 hit rules, 56 rule counts, move sets of 20 and 68 moves, 56 rule set pointers |
| `game_data_8009CDD0.c` | `0x8009CDD0`-`0x8009D915` (placed to `0x8009D918`) | 2,885 | `game_AEB40`, `game_5D2C0`, `game_981E0`, `game_58F80`, `game_AB760` | five model index lists, 178 sixteen-byte entries behind 175 lists, five list numbers |
| `game_data_800A26C0.c` | `0x800A26C0`-`0x800A2C18` | 1,368 | `game_30E90` | 114 `PlacedObjectType` rows: shadow, size, range and flag defaults of each placed-object type |
| `game_data_800A3880.c` | `0x800A3880`-`0x800A3C24` | 932 | `game_15F680` | 233 `s32` bank 09 asset indices, one per model resource number |
| `game_data_800AB310.c` | `0x800AB310`-`0x800AB31D` (placed to `0x800AB320`) | 13 | `game_1BDC20`, `game_1DD500` | particle kind by material |
| `game_data_80090150.c` | `.data 0x80090150`-`0x80091954` (placed to `0x80091960`) | 6,148 | 74 units | 404 objects: texture id words and lists, 114 single texture records with their frame tables, the table `D_80090B60` of 207 texture records, four resolved textures |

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

`game_data_8008FA70.c`: `func_15190898` of `game_1BDC20` picks one of the four
emitter records at `0x8008FA70` (0x18 bytes each) and walks its point table,
`count` points of 0x10 bytes; it and `func_15191400` index the two delay shapes
at `0x800A9D40` with the record's shape. No other code refers to either range,
and the only data words that point into the `.rodata` are the four table
pointers of the records. The tables stand in address order for emitters 0, 3,
1 and 2 and fill `0x800A92A0`-`0x800A9D40` without a gap. Emitter 0 has a
count of 51 and room for 52 points before the next table; the 52nd has the
layout of a point but no code reaches it. The `.rodata` follows
`game_1D9F10`'s last literal and precedes `game_1DBB60`'s first, and the
`.data` lies between the table `game_1D6570` reads at `0x8008FA60`, which is
not assigned, and `game_1DEF60`'s placed `.data`, so both halves fit
one object linked between `game_1D9F10` and `game_1DBB60`. Those two units are
adjacent in link order and eight zero bytes separate the tables from the
literals of each, so no present unit holds them; `game_1BDC20` links earlier
than all four. The four structures (pair, delay, point, emitter) were private to
`game_1BDC20.c` and are now in `include/game_effects.h`.

`game_data_8009CDD0.c`: three kinds of data that `game_AEB40`'s two pointer
tables and `game_AB760` reach.

- `D_80086CAC` (in `game_AEB40`'s `.data`) points at five `u8` lists of model
  indices. `func_150839B8` stores the pointer and a count in the actor.
  `func_15082A44`, `func_15084044`, `func_150843AC`, `func_15084488`,
  `func_15084558`, `func_150849A0` and `func_15084A18` of `game_AEB40`,
  `func_1506BF5C` of `game_981E0` and `func_1502C6E8` and `func_1502FBE8` of
  `game_58F80` read the bytes. The count is byte 4 plus byte
  `0x38` of the model's stored defaults. Over the 186 stored bank 11 defaults
  the largest counts are 7, 6, 6, 2 and 3 for the lists at `0x8009CDD0`,
  `0x8009CDD8`, `0x8009CDE0`, `0x8009CDE8` and `0x8009CDEC`; the bytes after
  each are zero up to the next list.
- `D_80086CC4` holds 175 pointers with counts (three of 2, the rest 1) to
  16-byte entries. Sorted by address they tile `0x8009CDF0`-`0x8009D910` as 178
  entries without a gap. `func_15083568` of `game_AEB40` reads bytes 0 to 7, 14
  and 15 with unsigned byte loads (`func_150836CC` reads bytes 0 and 3), and when byte 3 is
  not zero `func_15030AF4` of `game_5D2C0` reads the three halfwords at 8, 10
  and 12. The members are typed from those loads and have no names.
- `D_8009D910` is five bytes, `5, 6, 7, 10, 11`, which `func_1507E9F8` of
  `game_AB760` returns with a count of 5.

No other code or data word refers to the range. It follows `game_AEB40`'s last
switch table (which ends at `0x8009CDCC`) and ends eleven zero bytes before
`game_B21B0`'s first list (`0x8009D920`). `game_AEB40` defines the pointer
tables, but an object's constants stand before its switch tables and literals,
so the block is not part of that object as the unit stands, and the two units
are adjacent in link order. In `game_AEB40.c` the pointer tables now cast the
entries to `u8 *`, as their members are declared; the readers still index
bytes.

`game_data_80091AF0.c`: `func_15001A08` of `game_2DF70` reads
`D_80091AF0[D_800BE9F0]` and `func_15001970` reads `D_80091C04[D_800BE9F0]`;
both pass the word to `func_10003C40` as a size (`func_15001A08` doubles it
first when its cartridge check fails). No other code or data word
refers to the range. The index is the level and neither reader bounds it; each
table fills `0x114` bytes, 69 words, and `func_150031EC` of `game_305D0` wraps
a level of `0x45` (69) or more to 0. The tables follow `game_2DF70`'s own
`.rodata`, whose last switch table ends at `0x80091AEC`, and end eight zero
bytes before `game_305D0`'s table at `0x80091D20`. Those two units are
adjacent in link order. Since an object's constants stand before its switch
tables, either a separate object stood between the two, or `game_2DF70` is two
objects and the tables open the second, which then has no literals of its own.

`game_data_8009FF40.c`: `func_150BD740` of `game_E8C10` passes four points of
each table to `func_15143134` in a loop of four (stride three floats); nothing
else refers to the range. The tables follow `game_E8C10`'s `.rodata` placement
(`0x8009FE90`-`0x8009FF40`) and are followed without a gap by six float words
at `0x8009FFD0`-`0x8009FFE7` that the next function, `func_150BD954`, reads
through `extern` declarations, then eight zero bytes. That is the order of a
second object whose first function is at or before `func_150BD740`: constants
first, then its literals. The unit boundary is not changed here; the six float words stay
unassigned.

`game_data_800A21A0.c`: `func_151026BC` of `game_12F400` adds `arg2 * 0xC` to
the two point tables and indexes the style bytes with `arg2`, and passes all
three to `func_15100600` of `game_12DAB0`, which copies the points as `Vec3f`
and takes the style as `u8`. Each point table fills `0x54` bytes, seven rows;
the callers pass 3, 4, 5 and 6. Seven style bytes and one zero byte follow.
The tables follow `game_12CCF0`'s literals (which end at `0x800A219C`) and
stand directly before `game_12DAB0`'s first literal (`0x800A2250`).
`game_12F400`'s own literals stand later, at `0x800A228C`. As the units stand,
the order rule allows `game_12DAB0`'s object or one of the three units linked
before it without `.rodata` (`game_12D630`, `game_12D7E0`, `game_12D7F0`); an
object of its own at that place is as possible. The bytes do not say which,
and none of the four units refers to the tables.

`game_data_800A6080.c`: no code addresses the vertices. Five display lists in
`game_185560`'s `.data` load them with `gsSPVertex` (5, 4, 6, 5 and 4
vertices), and `func_151582C8` submits those lists. The 24 vertices fill the
range exactly. They follow `game_185560`'s one literal (`0x800A6070`) after
twelve zero bytes, so they are not part of that object, and run without a gap
into data that `game_1861B0` reads from `0x800A6200`. `game_186080` and
`game_1861B0` are the units linked next; neither refers to the vertices.

`game_data_8009A220.c` and `game_data_8009A42C.c` are two parts of one run,
`0x8009A210`-`0x8009B498`, between `game_A28B0`'s last literal (which ends at
`0x8009A210`) and `game_A9820`'s first (`0x8009B4A0`, after eight zero bytes).
`game_A9260` is linked between those two units and has no `.rodata` or `.data`
placement; it does not refer to the run. Two parts of the run are not defined,
because no code or data word reaches them and their layout is not proven: the
16 bytes at `0x8009A210` and the 264 bytes at `0x8009A324`-`0x8009A42B`, which
read as 66 floats.

- `0x8009A220`: 65 `f32`. `func_150489B0` of `game_75E60` and `func_151423D8`
  of `game_16EE20` index it with 0 to `0x40` and mirror the index for the
  other three quarters (`table[0x80 - i]`, `table[i - 0x80]`,
  `table[0x100 - i]`); the assembly unit `game_D4450` reads it too. The
  addresses `0x8009A020`, `0x8009A420` and `0x8009A620` that `func_150489B0`
  builds are those mirrored offsets from the one table, not objects;
  `config/relocs/game-us.txt` gives the reference the table and the offset for
  each, so that it does not cut `game_981E0`'s switch table at `0x8009A020`.
- `0x8009A42C`: 157 four-byte hit rules in one run. The `.data` table at
  `0x80086AA0` holds 56 pointers into it and `0x8009A6A0` the 56 rule counts;
  `func_1505C1E4` of `game_83300` indexes both with `hitRuleSet & 0x7F` and
  never reads set 0. Sets 0 and 1 point at the same rule, set `0x18` (count 2)
  runs into the first rule of set `0x19`, and the rules at `0x8009A548` and
  `0x8009A580` lie past the count of their set, so the rules are one array.
- `0x8009A6D8`: 20 moves of `0x28` bytes that the rules switch to
  (`func_1505C1E4`, and `func_1505D2B8` with `arg1 * 0x28`); the extent and the
  rule parameters (0 to 19) give the count.
- `0x8009A9F8`: the default move set that `func_1505C1A4` returns for an actor
  without a set of its own and that `func_1505D024` uses directly. Its 68
  moves are the extent to `0x8009B498`; the readers do not bound the index.

The `.data` table lies between `game_A28B0`'s and `game_A9D90`'s placed
`.data`. The rule and move structures were private to `game_83300.c` and are
now in `include/game_objects.h`.

`game_data_80082FA0.c`: three parts that fit one object, between the `.data`
of `game_45B80` and of `game_48B10`.

- `D_80082FA0` and `D_80082FA4`, two `s32` that start as zero. Many units read
  them; `func_1501A220` of `game_476D0` stores the first, `game_45B80` and
  `game_70200` the second. Five functions (`func_1510FEA0` and `func_15111AF4`
  of `game_13D350`, `func_1512E5F0` of `game_15BAA0`, `func_15173D00` of
  `game_1A11B0`, `func_15184FA4` of `game_1B1600`) load a halfword at
  `0x80082FA6` and pass it to the `s16` parameter of `func_1501A490`. That is
  what IDO emits for passing the `s32` `D_80082FA4` to that parameter: with it
  in place of the former `extern s16 D_80082FA6` all four units compile to the
  ROM's bytes, so there is no separate object at `0x80082FA6`.
- `D_80082FA8`, five `f32` (1.66, 0.83, 1.68, 1.68, 1.66) that
  `func_1501A8C0` of `game_476D0` indexes with the same index as `D_800BE638`
  and `D_800BE650`, which `func_15015FBC` fills in a loop of five. The zero
  word after them, at `0x80082FBC`, is the alignment of the first table.
- Eleven tables at `0x80082FC0`, `0x80083140`,
`0x800832C0`, `0x80083440`, `0x800835C0`, `0x80083740`, `0x800838C0`,
`0x80083A40`, `0x80083BC0`, `0x80083D40` and `0x80083EC0`, `0x180` bytes each.
Every one of the 264 entries is a set-other-mode command (`0xEF`) followed by
an end command (`0xDF000000 0x00000000`), so each table is 24 display lists of
two commands. No code reads an entry: `func_1502CCFC` (`game_58F80`),
`func_150311C4` (`game_5D2C0`), `func_15035D6C` (`game_623D0`),
`func_150911F4` (`game_BC510`), `func_151137D4` (`game_13F9D0`),
`func_15132B80` (`game_15F680`), `func_15157420` (`game_1844C0`) and
`func_151D710C` (`game_204310`) store a table's address in a segment 8
command; the model display lists that call into segment 8 are recorded in
`docs/evidence/assets/models/us_asset_inventory.md`. No data word in the GAME
data image points into the range. The tables end where `game_48B10`'s `.data`
starts. `game_476D0` and `game_487D0` are linked between `game_45B80` and
`game_48B10` without `.data` placements; `game_476D0` reads the five floats
and stores the first word, and every reader of the tables links later.
`game_45B80`'s own `.data` (one static byte) ends 16 bytes before the two
words, and that unit stores the second; whether the words belong to its object
is open.

`game_data_800895D0.c`: `func_1512D748` of `game_15ABA0` takes
`D_800895D0 + preset_index * 10` and converts the ten bytes, unsigned, to the
four frequencies, four times and two levels of a `CameraShake`. Callers pass 0,
6, 7 and 8 as constants and other values from data; nine presets fit before
the depth table, and a tenth would run into it. Six zero bytes follow the
ninth. The 16 bytes before the presets (`0x800895C0`, four words 0, 1, 0, 0)
are read by no code and are not defined.

`game_data_80089630.c`: eight `DepthEncoding` rows (`shift`, `base`).
`func_1512B1B8` of `game_157840`, `func_151408A4` of `game_16DC80`,
`func_151742EC` of `game_1A11B0` and `func_1517EC1C` of `game_1AB530` index it
with a 16-bit value shifted right by 13, so with 0 to 7, and the eight rows end
where `game_15D6E0`'s `.data` starts. It begins on a 16-byte boundary after
the six zero bytes that follow the presets, which is why the two have a file
each: in one object the table would follow the presets after two bytes. None
of the units linked from `game_157840` to `game_15D6E0` has `.data` here, and
none of the readers stands in that stretch except `game_157840`, whose own
`.data` ends 16 bytes before the presets.

`game_data_8008D690.c` (ruling of 2026-12-24, this block only): no code
addresses the block. `func_1518D6E0` of `game_1BA670` reaches it through that
unit's own table: `table = D_8008D5E0[state->table]`, then
`row = table->unk_0 + owner->unk_1C8 * (table->unk_4 + 2)`, an emitter out of
that row (the entry whose id group holds the owner's id, else the default
entry `row[count]`, or `row[count + 1]` for an owner without bones or with
all four low bits of its `flags74` set), and from
the emitter its points (`emitter->points[index]`) and its definition
(`emitter->def`). The only words outside the block that point into it are the
16 pointers of `D_8008D5E0`; inside it every pointer leads to another part of
the block, and the parts fill it, with zero alignment bytes after the id
lists only:

| Range | Contents |
| --- | --- |
| `0x8008D690`-`0x8008E940` | 299 points of 0x10 bytes in eight arrays (52, 29, 72, 57, 14, 11, 11 and 53) |
| `0x8008E940`-`0x8008ED80` | 17 definitions of 0x40 bytes |
| `0x8008ED80`-`0x8008F2C0` | 24 emitters of 0x38 bytes, each in at least one row |
| `0x8008F2C0`-`0x8008F728` | 16 pointer arrays, six rows of `unk_4 + 2` emitter pointers each |
| `0x8008F728`-`0x8008F750` | six lists of owner ids (7, 1, 6, 10, 2 and 1 bytes) |
| `0x8008F750`-`0x8008F780` | six id groups of 8 bytes |
| `0x8008F780`-`0x8008F840` | the 16 records of 12 bytes |

The array bounds of the points come from the emitters' pointers and counts.
The structures are those `game_1BA670.c` had; they are now in
`include/game_effects.h`, and that unit is byte-identical. Members no code
reads are marked there (`unk_E` of a point, `unk_1A` of an emitter, `unk_2` of a
group, `unk_6` of a record).

Limits of the evidence, also in the file's header comment:

- No code found selects table index 0 (`func_1518D1C0` sets modes 1 to 15 and
  the callers of `func_1518E37C` pass 2, 3, 5 or 6), so the record at
  `0x8008F780`, its rows at `0x8008F2C0`, the first emitter and the first
  definition are pointed at but not reached.
- The point at `0x8008D9C0`, the last of the first array, is covered by no
  emitter count (the four emitters that use the array all have a count of
  51).
- One emitter points at `0x8008E5F0` with a count of 72, but only 53 points
  fit before the definitions; as coded, indexes 53 to 71 read the first
  definitions as points. The ROM's values are kept.
- Six rows for each record is the extent of its pointer array. The reader
  indexes the row with the owner's `unk_1C8` and does not bound it by six.

The block stands 16 bytes after `game_1BC650`'s `.data` (those 16 bytes,
`0x8008D680`, are two callbacks that `game_1BC650` and `game_1BDA00` read) and
ends where `game_1BFCB0`'s `.data` starts. The chain proves the reader, not the
unit that defined the data.

`game_data_800A5E60.c`: `func_1514CA80` of `game_179F30` sets up to three
indices for a new actor from its ids and the level, and `func_1514D15C` turns them
into entries of the action table `D_8008AA70`. `D_800A5ED8[third]` has 28
entries for the indices 0 to 27 and `D_800A5EC0[second]` 22 for 0 to 21; all 22 are
zero, which means no action. `D_8008AB90[second][first]` points at 22 rows,
which `func_1514CA80` indexes with 0 to 3 (row 0), 0 to 8 (row 1), 0 and 1 (row 7)
and 0 (rows 4 to 6 and 8 to 21). It sets no `first` for rows 2 and 3, so no code
reads `0x800A5E74` and `0x800A5E60`; they are pointed at, and their count of one
rests on the space (one to four bytes fit). The 28 records of four `s16` are the
targets of `D_8008ABE8`, one each, and fill `0x800A5EF4`-`0x800A5FD4`.
`game_179F30` reads all four members and `func_150265CC` of `game_50D80` the
third. The block starts where `game_179F30`'s literals end, on a 16-byte
address, and twelve zero bytes after it reach `0x800A5FE0`, so an object ends
there. The block is not `game_179F30`'s, even if that unit were two objects:
its last function, `func_1514F5CC`, loads the unit's last literal, `0x800A5E5C`,
directly before the block, and an object's tables stand before its literals.
It is not `game_17CAF0`'s either: `func_1514FF44` loads that unit's literal
`0x800A5FF0`, no function before it in the unit starts on a 16-byte address, and
the unit's data starts at `0x800A5FE0`, after the object end. What remains is an
object that held only data and stood between the two units.

`game_data_800AB310.c`: `func_15190898` of `game_1BDC20` and `func_151B0B88` of
`game_1DD500` load `D_800AB310[material]` into the kind byte of a particle; no
other code or data word refers to the range. Neither reader bounds the index.
The count of 13 rests on the space (three zero bytes follow) and on the three
13-entry callback tables of `game_2062D0` with the same index. The table follows
the object end at `0x800AB310` (`game_205C90`'s list and twelve zero bytes) and
stands before the table at `0x800AB320` that `game_2062D0` reads, which starts on
a 16-byte address, so nothing ties the two together. `game_2062D0` does not read
it, and `game_205C90` and `game_2062D0` are adjacent in link order: either
`game_2062D0`'s object starts here or an object of its own stood between them.

`game_data_800990C0.c`: `func_15051558` of `game_79F10` reads one of the two tables
with the slide class `D_800CC27C`, the second when `unk_110` of the actor is set;
no other code or data word refers to the range. It sets the class to 1 just
before, so only entry 1 of each table is read. The count of the first table is
the space up to the second. The count of the second rests on the first table's
size and on the values, which change from 1.0 to 0.75 at `0x80099100`; no code
bounds it. The 64 bytes from there to `0x80099140`, which read as sixteen floats,
have no reader and are not defined. The tables follow the literals of the library
function `logf` (`0x800990B0`-`0x800990C0`). `game_77BE0`, linked directly after it,
reads its own table from `0x80099140`, a 16-byte address, so nothing ties the
range to it. Either its object starts here or an object of its own stood between
them; `game_79F10` links later.

`game_data_800A1290.c`: `func_150E81A8` of `game_114B80` copies `D_800A1290[arg0]` after
a check that `arg0` is 4, 5, 6 or 7; no other code or data word refers to the
range. Eight rows end at `0x800A12F0`, where `game_115F30`'s first table starts;
rows 0 to 3 are not read. The table follows the line segments that `game_113D60`
reaches through its pointers and precedes its literals, but it starts and ends
on 16-byte addresses, so the alignment test does not reach it. The enclosure
test ([which object a table belongs to](game_rodata_tables.md#which-object-a-table-that-the-unit-does-not-read-belongs-to))
fails because `game_113480` and `game_1136E0` link between `game_112F90` and
`game_113D60` without `.rodata`, so the tables before it could be another
object's. Those two units, `game_113D60` or an object of its own could have
defined it; `game_114B80` links later.

`game_data_800A1D30.c`: `func_150FB324` of `game_128790` copies the four points into
locals; no other code or data word refers to the range. They fill it exactly.
They follow `game_127060`'s last table and end at its first literal
(`0x800A1D60`), both on 16-byte addresses, and `game_126BD0`, `game_126ED0` and
`game_126F60` link before that unit without `.rodata`, so both tests fail as for
`game_data_800A1290.c`. Those three units, `game_127060` or an object of its own
could have defined the points; `game_128790` links later.

`game_data_80090150.c`: the texture numbers and texture records of the whole
game, 404 objects that fill `.data` `0x80090150`-`0x80091954` without a gap.
Twelve zero bytes follow up to `0x80091960`. A record is a `TextureSource`
(`include/types.h`): `func_15095060` of `game_C2350` loads its image word, takes
it as a texture id when it is below `0x10000000` and otherwise reads
`table[frame >> 8]` from it, and loads the width, height, format, size and
frame count. 255 of the 321 records hold the address of such a frame table.
The frame tables are `u32` arrays, as the `table` member is; the id lists
whose words go to an `s32` parameter (`func_1510D0EC`, `func_15195AA8`,
`func_15195FB0`) are `s32`. A word load does not show the sign. The four
`ResolvedTexture` records (`include/game_objects.h`) are the form
`func_150950D4` draws.

| Range | Contents | Read by |
| --- | --- | --- |
| `0x80090150`-`0x800901F0` | four id lists, each ended by 0 | `game_305D0`, through its pointer table `D_80082B20` |
| `0x800901F0`-`0x80090204` | frame table of `D_80090B60[113]` | the table's readers |
| `0x80090204`-`0x80090230` | two rows of two ids, five ids, two ids | `game_10B7D0`, `game_50D80`, `game_5D2C0` |
| `0x80090230`-`0x80090258` | two lists of five ids | `game_F5800`, `game_104AE0`, through `D_80088810` and `D_80088900` |
| `0x80090258`-`0x80090274` | seven ids | `game_BC510` (five of them) |
| `0x80090274`-`0x80090298` | nine ids | `game_122B60` |
| `0x80090298`-`0x8009030C` | one object of 29 ids | `game_3D5C0`, `game_105760`, `game_1AC2F0` from its address; `game_3C3D0`, `game_3C6C0`, `game_EC420`, `game_5D2C0`, `game_1483E0`, `game_3D2E0`, `game_3D6F0`, `game_3F120`, `game_3BA70`, `game_3D780` by element |
| `0x8009030C`-`0x80090324` | six ids | `game_3E460`, `game_3E5A0`, `game_3BA70` (five; the first is not read) |
| `0x80090324`-`0x80090358` | one object of 13 ids | `game_12D7F0`, `game_10D080` from its address; `game_1478C0` through `D_80089324[23]` |
| `0x80090358`-`0x80090818` | 64 single records with their frame tables, one resolved texture, and ten frame words of `D_80090B60` entries | `game_1944C0` (its pointer table `D_8008CA4C` names 50 of the records), `game_1AB530`, `game_63A20`, `game_109220`, `game_BC510`, `game_193430`, `game_193E50`, `game_197F20`, `game_1A7490`, `game_108E90`, `game_111A00`, `effects/characterflamethrower` |
| `0x80090818`-`0x80090B60` | frame tables of `D_80090B60` entries | the table's readers |
| `0x80090B60`-`0x80091514` | `TextureSource D_80090B60[207]` | with an index from data: `game_10A350`, `game_15D730`, `game_15F680`, `game_169510`, `game_16EE20`, `game_182140`, `game_1890A0`, `game_1CE2F0`, `game_1D9F10`, `game_1FA770`; one entry by a constant index: `game_1CA420`, `game_1D0840`, `game_1E37D0`, `game_1E9A30`, `game_204660`, `game_133190`, `game_1D4E00`, `game_F2820`, `game_1DFE00`, `effects/holtenrope`, `game_1CC440`, `game_1897A0`, `game_F5D80`, `game_1E26F0`, `effects/characterflamethrower`, `game_100810`, `game_1FC830`, `game_E1280`, `game_105FC0`, `game_1FEA80` |
| `0x80091514`-`0x800915D8` | three resolved textures, 16 ids, frame tables of twelve `D_80090B60` entries | `game_16EE20`, `game_175250`, `effects/characterflamethrower`; the table's readers |
| `0x800915D8`-`0x80091770` | 20 records with their frame tables (font icons) | `game_6EA90` |
| `0x80091770`-`0x800917E4` | three ids, a list of 15, one id, seven ids, a list of three | `game_13AE20`; `game_1478C0` through `D_80089324` (the two lists); `game_3D2E0`, `game_139410` (the one id); the seven are not read |
| `0x800917E4`-`0x800917EC` | frame tables of `D_80090B60[3]` and `[21]` | the table's readers |
| `0x800917EC`-`0x80091834` | six records | `game_215960` (all six), `game_137DE0`, `game_1228D0` |
| `0x80091834`-`0x800918DC` | 14 records | `game_1944C0` (13, through `D_8008CA4C`), `game_BC510`, `game_111A00`, `game_1CDEC0` |
| `0x800918DC`-`0x80091954` | ten records | `game_E4070` (seven), `game_1228D0` (three) |

Ownership. The block stands directly after `game_215960`'s placed `.data`
(`0x8008FFC0`-`0x80090150`, whose last object ends at `0x80090148`) and before
16 zero bytes at `0x80091960`, which are where the `.data` of `controller.o`
falls in link order; `random.o`'s `.data` follows at `0x80091970`. No unit
linked before `game_215960` can own it, and nothing after it but those two
objects has data before `0x80091990`. Two readings fit, and the bytes do not
decide between them:

- It is the rest of `game_215960`'s `.data`. Then the two zero words at
  `0x80090148` are variables that nothing reads, not padding: an `s32` list
  starts at `0x80090150`, and nothing inside one object would put eight bytes
  of padding before it.
- It is one or several objects that hold only data, linked after
  `game_215960` and before the SDK objects. Then the two zero words are
  `game_215960`'s padding and the twelve bytes at `0x80091954` this block's. An
  object starts on a 16-byte address, and 97 of the 404 objects do; a boundary
  at one of them needs no padding, so nothing shows or excludes it, except
  inside `D_80090298`, `D_80090324` and `D_80090B60`, which are one object each.

Nothing shows a boundary inside the block. Every zero byte that precedes a
16-byte address in it is a member a reader uses (the 0 that ends a list, the
size member of a record, the low byte of an id), so none is padding. The parts
refer to each other in both directions: `D_80090B60` holds the addresses of
frame words before and after itself, and `D_8008CA4C` names records on both
sides of it. That is allowed between objects too. `game_215960` takes the
addresses of six records (`func_151EBB50`, `func_151EC1F0`, `func_151ED09C`,
each for `func_151ED430`) and reads nothing else of the block, 72 of its 6,148
bytes, and it keeps a copy of the ten digit ids of its own (`D_80090074`) that
the block holds as the frame words of `D_80090B60[196]` to `[205]`. An address
taken with `lui`/`addiu` looks the same for a global of the same file and for
one of another, so these reads name no owner. The file is one file because the
range is one run; it is not a claim that the bytes were one object.

What the readers' code decides. In most readers a word read by its own address
compiles the same as a variable and as an array element with a constant index,
so the id words and lists before `0x80090358` are split where the readers name
them. Four cases are decided:

- `D_80090298` and `D_80090324` are one object each: units load the object's
  address into a register and read at offsets (`game_3D5C0`, `game_105760`,
  `game_1AC2F0`; `game_12D7F0`, `game_10D080`), which IDO does only inside one
  variable.
- `D_80090258` to `D_80090270` are seven `s32` variables. `func_1509093C` of
  `game_BC510` loads the low halves of five of them (`lhu` at `+2`) into a `u16`.
  Written as elements of one array (`D_80090258[5]`, with or without a `(u16)`
  cast, or through a `u16` pointer) the function compiles to other code than
  the ROM's; written as variables (`id = D_8009026C`) it gives the ROM's bytes.
  The type stays `s32` by the zero high halves and the neighbouring lists;
  `u16` pairs would be read the same way.
- `D_8009055C` is an array of one record. `game_197F20` reads its width and
  height 13 times in three functions. Written `D_8009055C.width`, six of the
  reads (four in `func_1516B6BC`, two in `func_1516CC58`) compile to other code
  than the ROM's; written as reads of an array element, `D_8009055C[0].width`,
  all 13 give the ROM's bytes. `D_8009057C`, read beside it, is a plain record:
  declared as an array of one, its read in `func_1516D0CC` compiles to other
  code.

Counts that rest on fit, 348 bytes. The type comes from a reader; the count is
the space up to the next object:

- `D_80090204`, `s32[2][2]`: two ids of a row are read; two rows fit, and
  `game_10B7D0` does not bound the row.
- `D_80090214`, `s32[5]`: the index comes from data (`game_50D80`).
- `D_800909A0`, `D_800909A8`, `D_800909AC`, `D_800909B0`, `D_800909B4`,
  `u32[1]` each: `D_80090B60[95]` to `[99]` have three frames and point at
  these words, four or eight bytes apart, so their frames run across the
  words after them, which entries 128, 100 and 114 point at too. The nine words
  `0x800909A0`-`0x800909C4` are split at every word an entry points at.
- `D_80090B60[189]` to `[206]`, 216 bytes: the table has 207 entries by exact
  fit up to `D_80091514` and by the record form. Readers with an index from
  data have no bound, and the highest constant index is 188. The 18 frame
  words `0x80090B18`-`0x80090B60` that those entries point at are reached
  only through them.
- `D_80091564`, `s32[16]`, and `D_80091770`, `s32[3]`: the indices come from
  data.

Frame tables have the count of the frames member of their record, which is
also the space up to the next table everywhere but in the five words above
and in four font icon tables: `D_800916AC`, `D_800916C8`, `D_800916E4` and
`D_80091700` say three frames, but `func_150417AC` of `game_6EA90` asks for
frame `(D_800CBD4E >> 8) & 3`, so their tables have four words. The first nine
font icons have a frames member of 0 and are drawn with frame 0.
`D_80090B60[55]` holds a texture id in place of a table, and entry 94 has an
image word of 0 and 22 frames; nothing names that entry.

Bytes no code reads, 156. They are defined, as their form shows them, because
they lie inside the run:

| Address | Bytes | What |
| --- | ---: | --- |
| `0x8009025C`, `0x80090268` | 8 | two of the seven ids at `0x80090258` |
| `0x80090298`, `0x800902E0`, `0x800902F0`-`0x800902FC` | 20 | elements 0, 18, 22, 23 and 24 of `D_80090298`, inside a proven object |
| `0x8009030C` | 4 | one id before `D_80090310` |
| `0x80090394`, `0x800903A0` | 24 | two records that no instruction and no data word names; the first has the bytes of `D_800903D4` |
| `0x800907AC`-`0x800907EC` | 64 | two records of five frames and their frame tables; the same ten ids are the frame tables of `D_80090B60[102]` and `[103]` |
| `0x80091518`-`0x80091520` | 8 | the members of `D_80091514` after its image word, which `func_1514306C` of `game_16EE20` reads |
| `0x800917BC`-`0x800917D8` | 28 | seven ids that continue the number of `D_800917B8` (`0x14D` to `0x153`) |

The other 5,644 bytes have type and count from a reader. Not traced further:
the records that a unit only stores in an effect or particle descriptor
(`game_E4070`, `game_1228D0`, `game_137DE0`, `game_109220`, `game_111A00`,
`game_1CDEC0`, `game_108E90`, `effects/characterflamethrower`, `game_1CE2F0`)
are `TextureSource` by their 12-byte form and by the effect systems' own
members, not by a traced draw call; and the twelve zero bytes after
`D_80091948` are taken as padding, though they are also the size of one more
all-zero record that nothing reads.

`include/globals.h` declared 136 of the objects, 105 of them with a
placeholder type, and 33 names for addresses inside an object. The
declarations now have the types of the definitions, and the 33 names are
gone: their readers name the object (`D_80090298[8]`, `&D_80090B60[31]`,
`D_80090B60[i].frames`, `*D_80090B60[67].image.table`, `D_8009057C.width`). All 74
readers compile to the ROM's code.
