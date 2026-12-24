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
(`docs/objdiff.md`). For many of these files the disassembly alone reads the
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
| `D_80084230` | `const u8 *[51]` | 0xCC | the code addresses the word before it, so the disassembly has no symbol at its start |
| `D_80097B70` to `D_80097C70` (51 symbols) | `u8[3]` (38), `u8[5]` (10), `u8[7]` (2), `u8[11]` (1) | 0x3, 0x5, 0x7, 0xB | padding follows each |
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
| `D_8009055C`, `D_8009057C` | `TextureSource` each | 0xC | code reads the width of each by its own address |
| `D_80090B60` | `TextureSource[207]` | 0x9B4 | code names 13 entries and the frames member of the first by their own addresses |
| `D_800917BC` | `s32[7]` | 0x1C | no code and no pointer names it |
| `D_80091948` | `TextureSource` | 0xC | the file's last object; the twelve bytes up to `0x80091960` are the padding of its section |
| `D_800A7460`, `D_800A749C` | `char[58]`, `char[54]` | 0x3A, 0x36 | two padding bytes follow each |
| `D_800A74D8` | `Game1BC650Record[19]` | 0x5F0 | the 19 pointers of `D_8008D630` enter it |
| `D_800A7AC8` to `D_800A7B10` (19 symbols) | `u8[1]` each | 0x1 | three padding bytes follow each |
| `D_80095CC4` | `u8[15]` | 0xF | the file's last object; padding follows |
| `D_80095CE0` | `GroundSpriteTexture[69]` | 0x2B2 | code reads members of an entry by their own addresses; padding follows |
| `D_800A9020` | `Game1D92F0Selection[6]` | 0x1E | code reads the second and fourth byte of a row by their own addresses; two padding bytes follow |
| `D_800A925C`, `D_800A5760`, `D_800A5770`, `D_800A6060`, `D_8008FA60`, `D_8008D684`, `D_80087280`, `D_80087414` | as defined | 0xC, 0x8, 0x8, 0xC, 0x8, 0x8, 0x8, 0x14 | each is its file's last object, and the zero bytes after it are the padding of the section |
| `D_80088C90` | `PlacedObjectBehavior[89]` | 0x42C | its file's last object; four zero bytes of section padding follow |
| `D_8008851C` | `u16[6]` | 0xC | its file's last object; eight zero bytes of section padding follow |
| `D_800A2CD0`, `D_800A2CE8`, `D_800A2CEC`, `D_800A2D04` | `u8[7][3]`, `u8[1][3]`, `u8[7][3]`, `u8[7][3]` | 0x15, 0x3, 0x15, 0x15 | padding follows each |
| `D_8009FC84`, `D_8009FC8C` | `s16[3]`, `s32[3]` | 0x6, 0xC | padding follows the first; code reads the low half of each word of the second |
| `D_800A0938`, `D_800A094C` | `u8[6][3]` each | 0x12 | two padding bytes follow each; nothing names the second |
| `D_8008F9A4` | `Game1D6570Choices` | 0x6 | two padding bytes follow |
| `D_8008FE44` | `s8[16]` | 0x10 | code reads the second and the fifth slot by their own addresses |
| `D_8008FE54`, `D_8008FE6C`, `D_8008FE84` | `s8[23]` each | 0x17 | one padding byte follows each; code reads elements by their own addresses, and the byte after the first and after the third (`0x8008FE6B`, `0x8008FE9B`) is also named by code, the first as the end of a loop over the 23 entries, the second as the element before the next table |
| `D_8008FEC4`, `D_8008FEE4` | `s8[32]`, `s8[8]` | 0x20, 0x8 | code names the last byte of the first (`0x8008FEE3`) as the element before the second, and nothing names the second by its own address |
| 24 of the first 28 variables of `game_data_8008FD70.c` and `D_8008FDE0`, `D_8008FDE4`, `D_8008FE28`, `D_8008FE2C`, `D_8008FE30`, `D_8008FE34`, `D_8008FE40` and `D_8008FEEC` of its second part, `D_80087260` to `D_8008726C`, `D_80088980`, `D_80088984`, `D_80088988`, `D_800886F0` to `D_800886F8`, `D_80088B10` | one, two or three bytes | 0x1, 0x2, 0x3 | alignment bytes follow each |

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
| `game_data_800A1D30.c` | `0x800A1D30`-`0x800A1D60` | 48 | `game_128790` | four joint-space points |
| `game_data_800A21A0.c` | `0x800A21A0`-`0x800A224F` (placed to `0x800A2250`) | 175 | `game_12F400` | seven start points, seven end points, seven styles |
| `game_data_800A5E60.c` | `0x800A5E60`-`0x800A5FD4` (placed to `0x800A5FE0`) | 372 | `game_179F30`, `game_50D80` | 22 rows of action numbers, two action lists of 22 and 28, 28 effect kind records |
| `game_data_800A6080.c` | `0x800A6080`-`0x800A6200` | 384 | display lists of `game_185560` | 24 vertices in five arrays |
| `game_data_8009A220.c` | `0x8009A220`-`0x8009A324` | 260 | `game_75E60`, `game_16EE20`, `game_D4450` | a quarter wave of 65 `f32` |
| `game_data_80084300.c` | `.data 0x80084300`-`0x80084350` | 80 | `game_32200` | `Vtx[5]`; starts and ends on a 16-byte address between the pointers of `game_data_80097B70.c` and `game_63A20`'s `.data`, so whether it is one object with either is not shown |
| `game_data_800A19E0.c` | `0x800A19E0`-`0x800A19EC` | 12 | `game_200930` | one `Vec3f`; `D_8008FC8C` names it beside `game_12CCF0`'s `Vec3f D_800A2130` and `func_151D5A18` takes either, which fixes the type |
| `game_data_80097B70.c` | `.rodata 0x80097B70`-`0x80097C74`, `.data 0x80084230`-`0x800842FC` | 260 + 204 | `game_58F80` | 51 joint remap lists of byte pairs and 51 pointers to them. The count: the pointers end where the next object starts (the word after them is zero, then the vertices at `0x80084300`), the largest `jointTable` among the 186 models is 51, and the reader indexes from 1. `D_8008422C` was the zero word before the list and is no longer named by code |
| `game_data_8009A42C.c` | `.rodata 0x8009A42C`-`0x8009B498`, `.data 0x80086AA0`-`0x80086B80` | 4,204 + 224 | `game_83300` | 157 hit rules, 56 rule counts, move sets of 20 and 68 moves, 56 rule set pointers |
| `game_data_8009CDD0.c` | `0x8009CDD0`-`0x8009D915` (placed to `0x8009D918`) | 2,885 | `game_AEB40`, `game_5D2C0`, `game_981E0`, `game_58F80`, `game_AB760` | five model index lists, 178 sixteen-byte entries behind 175 lists, five list numbers |
| `game_data_800A26C0.c` | `0x800A26C0`-`0x800A2C18` | 1,368 | `game_30E90` | 114 `PlacedObjectType` rows: shadow, size, range and flag defaults of each placed-object type |
| `game_data_800A3880.c` | `0x800A3880`-`0x800A3C24` | 932 | `game_15F680` | 233 `s32` bank 09 asset indices, one per model resource number |
| `game_data_800AB310.c` | `0x800AB310`-`0x800AB31D` (placed to `0x800AB320`) | 13 | `game_1BDC20`, `game_1DD500` | particle kind by material |
| `game_data_80090150.c` | `.data 0x80090150`-`0x80091954` (placed to `0x80091960`) | 6,148 | 74 units | 404 objects: texture id words and lists, 114 single texture records with their frame tables, the table `D_80090B60` of 207 texture records, four resolved textures |
| `game_data_800A7460.c` | `0x800A7460`-`0x800A7B14` | 1,716 | `game_1BB950`, `game_1BC650`, `game_50D80` | two effect names, one effect kind, 19 fire effect records, 19 one-byte lists |
| `game_data_80095BE0.c` | `0x80095BE0`-`0x80095CD3` (placed to `0x80095CE0`) | 243 | `game_36680` | three position lists, eight weight pairs, 32 bytes without a reader, 15 slot bytes |
| `game_data_80095CE0.c` | `0x80095CE0`-`0x80095F92` (placed to `0x80095FA0`) | 690 | `game_36680`, `game_1A89B0` | 69 ground sprite textures |
| `game_data_80095FA0.c` | `0x80095FA0`-`0x800960F0` | 336 | `game_40490` | six emitter templates |
| `game_data_800A9020.c` | `0x800A9020`-`0x800A9268` (placed to `0x800A9270`) | 584 | `game_1D92F0`, `game_1D9A00` | six selection rows and five tables of the surface impact effect |
| `game_data_8008F980.c` | `.data 0x8008F980`-`0x8008FA68` (placed to `0x8008FA70`), `.rodata 0x800A8DF0`-`0x800A8F50` | 232 + 352 | `game_1D5FD0`, `game_1D6510`, `game_1D6570` | three callback tables, three particle kinds, nine emitter presets and their eight emitter records |
| `game_data_800A2CD0.c` | `0x800A2CD0`-`0x800A2D19` (placed to `0x800A2D20`) | 73 | `game_2DDF0` | seven view tint presets and the three tables they name |
| `game_data_800A5760.c` | `0x800A5760`-`0x800A5768` (placed to `0x800A5770`) | 8 | `game_174BF0`, `game_1FA770` | two effect kinds |
| `game_data_800A5770.c` | `0x800A5770`-`0x800A5778` (placed to `0x800A5780`) | 8 | `game_1765E0`, `game_131F30`, `game_1D3FC0` | two effect kinds |
| `game_data_800A6060.c` | `0x800A6060`-`0x800A606C` (placed to `0x800A6070`) | 12 | `game_1844C0`, `game_CA630` | three effect kinds |
| `game_data_800A7230.c` | `0x800A7230`-`0x800A7240` | 16 | `game_1A8060`, `game_AEB40` | two morph vertex sets |
| `game_data_8008D680.c` | `.data 0x8008D680`-`0x8008D68C` (placed to `0x8008D690`) | 12 | `game_1BC650`, `game_1BDA00` | two callback tables of one and two entries |
| `game_data_800A0010.c` | `0x800A0010`-`0x800A0068` | 88 | `effects/sfx_w1_bee_cavern` | ten and one model ids with their scales |
| `game_data_800A08F0.c` | `0x800A08F0`-`0x800A0990` | 160 | `game_FF0E0`, `game_40490`, `game_CA630` | six beam ends, six light colours, six colours without a reader, three placements |
| `game_data_800A1C00.c` | `0x800A1C00`-`0x800A1C60` | 96 | `game_3F1F0`, `game_126BD0` | an 8 by 8 table of object ids, four selector pairs, two beam ends |
| `game_data_8008FD70.c` | `.data 0x8008FD70`-`0x8008FEED` (placed to `0x8008FEF0`) | 381 | `game_20B0D0`, `game_20AE20`, `game_20B050`, `game_215960` and 37 earlier units (named below) | 42 menu variables, the twelve mode callbacks, the 16 player slots, three tables of the 23 options and four tables by page and by team |
| `game_data_80088720.c` | `.data 0x80088720`-`0x80088740` | 32 | `game_E5E90`, `game_E6A10`, `game_35EC0` | two actor pointers, a position, three sound ids |
| `game_data_800886F0.c` | `.data 0x800886F0`-`0x800886FB` (placed to `0x80088700`) | 11 | `effects/light` | three colours |
| `game_data_80087410.c` | `.data 0x80087410`-`0x80087428` (placed to `0x80087430`) | 24 | `game_CCD00` | four bytes, of which one is read, and a string without a reader |
| `game_data_80088B10.c` | `.data 0x80088B10` (placed to `0x80088B20`) | 1 | `game_200930`, through `D_8008FC94` | one byte |
| `game_data_80087260.c` | `.data 0x80087260`-`0x80087288` (placed to `0x80087290`) | 40 | `game_20B0D0`, `game_447B0`, `game_A9D90`, `game_215960`, `game_BC510`, `game_CCD00`, `game_34F20` | four match settings, 16 slot kinds, eight bytes by player count |
| `game_data_80088980.c` | `.data 0x80088980`-`0x80088989` (placed to `0x80088990`) | 9 | `game_10CD70`, `game_10D7B0`, `game_3BA70`, `game_3D9A0` | a flag, three indices, an index |
| `game_data_80089320.c` | `.data 0x80089320`-`0x8008946C` (placed to `0x80089470`) | 332 | `game_143DE0`, `game_1478C0`, `game_1483E0` | two morph animation entries, 24 texture sequences, two scroll records |
| `game_data_80089470.c` | `.data 0x80089470`-`0x800894B4` (placed to `0x800894C0`) | 68 | 15 units (the matrix; named below), `camera/camera`, `game_32740` | the identity matrix and a frame counter |
| `game_data_800859A0.c` | `.data 0x800859A0`-`0x800859E0` | 64 | `game_6EA90`, `game_70200`, `game_6CEA0`, `game_197F20` | the five-command text display list and 24 bytes without a reader |
| `game_data_80088C90.c` | `.data 0x80088C90`-`0x800890BC` (placed to `0x800890C0`) | 1,068 | `game_30E90`, `game_CBDB0` | 89 placed-object behaviours (update and contact callbacks); 87 proven, two by fit |
| `game_data_80088420.c` | `.data 0x80088420`-`0x80088528` (placed to `0x80088530`) | 264 | `game_DAFA0`, `game_C8950`, `game_CD5A0` | four tables of 15 script handlers by descriptor class, and two `u16[6]` counter tables |

`game_data_800A1290.c` is no longer in this list: its eight effect positions are
defined in `game_113D60` since the units `game_113D60` to `game_115F30` were
merged ([GAME constant tables](game_rodata_tables.md)).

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

`game_data_80097B70.c` holds the joint remap lists and their pointer list
(2026-12-24). `func_1502DB84` of `game_58F80` takes
`D_80084230[model->jointTable - 1]` when `jointTable` is not 0 and copies the
pairs of the list (an index into its `0x44`-byte table, then the value) up to
an index byte of `0xFF`. The reader indexes from 1: the address its code
builds is the list minus one word, `0x8008422C`, which is the last padding
word of `game_5D2C0`'s `.data` and zero. Until this file existed the source
named that word (`D_8008422C[jointTable]`); no source names it now. The
function's code is the same either way. The reference disassembly still
labels the address the two instructions build as `D_8008422C`: a relocation
override naming `D_80084230 - 4` leaves that symbol undefined in the
reference's link, because no instruction names `0x80084230` itself, and the
report compares a function's relocations by type, so the label does not
matter to it.
No other code names either run.

- `0x80084230`: 51 pointers. All 51 words point into
  `0x80097B70`-`0x80097C70`, each at a different list, and the word after them
  is zero. No code bounds the index; the models do. `jointTable` is byte
  `0x29` of a model's defaults record in bank `0x11`
  ([record](us_character_defaults.md)): over the 186 records the largest
  value is 51 (one model) and 77 are not zero. Nine values occur in no model
  (1, 4, 7, 8, 15, 17, 19, 29, 34), so nine pointers and their lists
  (`D_80097BAC`, `D_80097B80`, `D_80097BA8`, `D_80097B8C`, `D_80097BC0`,
  `D_80097BCC`, `D_80097BD8`, `D_80097BA4`, `D_80097C14`; 36 and 33 bytes) are
  selected by nothing in the ROM. They are elements inside the indexed list
  and stay defined with it.
- `0x80097B70`: 51 lists, each defined through its `0xFF` byte: 38 of 3 bytes,
  10 of 5, two of 7 and one of 11.
  Each list starts where exactly one pointer names it, the 51 lists with their
  zero alignment bytes tile the 260 bytes without a gap, and the largest index
  byte is 44, inside the reader's table. The bytes after a list's `0xFF` are
  taken as alignment; nothing reads them.
- Owner: the lists start on the 16-byte address after `game_5D2C0`'s last
  literal (`0x80097B68`) and a zero word, so they are not the tables of the
  object that holds those literals (the compiler writes tables before
  literals), and twelve zero bytes follow
  them up to `game_61490`'s jump table at `0x80097C80`, so they are not that
  object's tables either (its table would follow them directly). The pointers
  start on the 16-byte address after `game_5D2C0`'s `.data`. The compiled
  file's sections, padded to 16 bytes by the assembler (`.rodata` `0x110`,
  `.data` `0xD0`), equal the ROM over their whole length, as the sections of an
  object of its own would. Which source file that object was is not known.
  Fifteen functions of `game_5D2C0` follow the last one that reads a literal
  (`0x15033440`-`0x15033FE0`); none reads `.rodata`, and three start on a
  16-byte address with no padding before them (`0x15033440`, `0x15033E00`,
  `0x15033F70`), so a second object beginning at one of them, with these
  tables and this `.data`, can be neither shown nor excluded. The other
  candidate is an object without code. No unit boundary is changed. The five vertices at
  `0x80084300`, which `game_32200` reads, follow the pointers and are not
  defined here.
- The reader sees the definition through `include/globals.h`
  (`extern const u8 *D_80084230[51];`); the compiler folds the `- 1` into the
  relocation's addend.
- Checked on the object alone: `.rodata` against the ROM, `.data` with its 51
  relocations resolved against the ROM, and the trim tool.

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

`game_data_800A1D30.c`: `func_150FB324` of `game_128790` copies the four points into
locals; no other code or data word refers to the range. They fill it exactly.
The file stands between `game_127060`'s tables and its literals: that unit
defines `0x800A1CC0`-`0x800A1D30` (its tables, the last of them the
initializer of a local array of `func_150FAE18` at `0x800A1D20`) and its
literals start at `0x800A1D60`, so its `.rodata` is placed in two pieces
around this file ([its row](game_rodata_tables.md)). Both ends of the file
are 16-byte addresses, so the alignment test does not reach the points, and
`game_126BD0`, `game_126ED0` and `game_126F60` link before `game_127060`
without `.rodata`, so the tables before them could be another object's and the
enclosure test ([which object a table belongs to](game_rodata_tables.md#which-object-a-table-that-the-unit-does-not-read-belongs-to))
fails. Whose the points are is not shown. Three readings remain:

- `game_127060`'s own globals, defined after `func_150FAE18`. Then that unit's
  `.rodata` is `0x800A1CC0`-`0x800A1DD0` in one piece (a scratch copy with the
  points defined there compiles to exactly those bytes), it may be one object,
  and `game_128790` reads them from another object, as it does now.
- The initializers of four `const` locals of `func_150FB324`. A local's
  initializer stands in its function's object, after that object's tables and
  before its literals, so `game_127060`, `game_1286F0` and `game_128790` would
  be one object.
- Another object's: one of the three units above or an object that holds only
  data. Then the tables before the points are not in the object of
  `game_127060`'s literals either.

The position speaks for the first two. If the 16 bytes at `0x800A1D20` are
the initializer of the local that `game_127060`'s source now writes, they
stand in `func_150FAE18`'s object, and the points lie between two pieces of
that object: they are then that unit's globals or initializers of a later
function of the same object, and the third reading needs `0x800A1D20` and the
tables before it to be the other object's globals. That the 16 bytes are a
local's initializer rests on fit, so this suggests, and does not prove, that
the points are `game_127060`'s.

Both ways of writing `func_150FB324` give the ROM's code: copying a global
`const` into a plain local, as the source does now, and a `const` local with an
initializer. The bytes are the same in every reading, so the file keeps the
points and its reader stays as it is.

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
linked before `game_215960` can own it; after it stand those two objects and
16 more zero bytes without an owner (`0x80091980`). Two readings fit, and the bytes do not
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
16-byte address in it is part of an object (the 0 that ends a list, the size
or padding member of a record, the low byte of an id), so none is padding
between objects. The parts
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
- `D_8009055C` is a plain record like its four neighbours. `game_197F20` reads
  its width and height 13 times in three functions. Written
  `D_8009055C.width`, four reads in `func_1516B6BC` compile to other code
  (1,770 words) and two in `func_1516CC58` swap two registers (44 words); the
  operand order and `(&D_8009055C)->width` do not change that. Written with
  the record subscripted, `(&D_8009055C)[0].width`, the six reads give the
  ROM's code. The ROM reads this record and `D_8009057C` in the same way, so
  the subscript says nothing about the data: the six reads carry a
  `RULE-EXCEPTION` note and both functions count as `MATCH-PENDING`
  (`func_1516B6BC` already did). A union of the record and its halfwords was
  tried and withdrawn: both members are the same halfword read, which is not
  the two-width form accepted on 2026-12-23.

Counts that rest on fit, 420 bytes (the frame tables `D_80090B18` to
`D_80090B5C` of the table's last 18 entries, 72 bytes, are by fit with those
entries). The type comes from a reader; the count is the space up to the next
object:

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

The other 5,572 bytes have their type and count from a reader or, for the
records named next, from their form. Not traced further:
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

`game_data_800A7460.c`: the constants of the "fire on a character" effect.
`func_1518E66C` and `func_1518E6D4` of `game_1BB950` pass the two names to
`func_1518D1C0`. `func_1518F45C` of `game_1BC650` copies the word at
`0x800A74D4` to a local and passes it as a list of length 1. The 19 records
are the targets of `game_1BC650`'s pointer table `D_8008D630`;
`func_1518F51C` adds `arg1 * 0x50` to a pointer, `func_1518FDC4` lets only
`arg1` 0 through, and `func_1518F5D0` copies the 0x50 bytes into the effect,
where `func_1518F7C4`, `func_1518F89C`, `func_1518F8E0` and `func_1518FC84`
read every member but two runs of padding. The record type,
`Game1BC650Record`, was a block of 20 words in `game_1BC650.c` and is now in
`include/game_effects.h` with the members those loads show. `func_1519003C`
returns one of the 19 one-byte lists with a count of 1; its callers in
`game_50D80` load `list[n]` as a byte, so each list is one byte and three bytes
of alignment, not a word. All 19 bytes are zero.
The block starts on a 16-byte address where `game_1BA1D0`'s literals end and
runs without a zero gap into `game_1BA670`'s switch table at `0x800A7B14`,
that unit's literal at `0x800A7B5C`, and the literals of `game_1BB950`
(`0x800A7B60`) and `game_1BC650` (`0x800A7B68`-`0x800A8008`); eight zero
bytes then reach `0x800A8010`. An object writes constants before literals and
switch tables, so `0x800A7460`-`0x800A8010` is the `.rodata` of one original
object that is mapped as `game_1BA670`, `game_1BB950`, `game_1BBFC0` and
`game_1BC650`: no code padding separates those units, and `game_1BA670`'s
`.data` table `D_8008D5E0` holds two functions of `game_1BB950`. The alignment
test alone ties only the last list, at `0x800A7B10`, to the switch table,
because five of the lists start on 16-byte addresses. No present unit can
take the block: `game_1BA670`, whose placement would have to grow over it,
reads none of it. Merging the four units would give it an owner.

`game_data_80095BE0.c`, `game_data_80095CE0.c` and `game_data_80095FA0.c`: the
tables after `game_36680`'s own `.rodata`, which ends at `0x80095BDC` with its
switch table and nine literals. `func_1500B3B0` reads the three position lists
through `game_36680`'s `D_80082D80`, each a count word and that many pairs;
four creator functions walk the weight pairs at `0x80095C64`, at most eight;
`func_1500AD84` reads `D_80095CC4[slot]` for the 15 slots its caller passes.
The 32 bytes at `0x80095CA4` have no reader and are defined as bytes. The 69
texture records at `0x80095CE0` are read by `func_1500AC14`, `func_1500AD84`
and `func_1500AF08` and by `game_1A89B0`; the index is a level's resource id,
and the count is what stands before the zero bytes. `func_150139AC` of
`game_40490` takes one of the six templates at `0x80095FA0` by a level
object's word; six is what fits before `game_39750`'s data.
An object's tables stand before its literals. `game_36680`'s last literal is
loaded by `func_1500A990`, and every reader of these tables in the unit is
`func_1500AC14` or later, so the unit holds two original objects. The second
starts at `func_1500ABA0`, the first ground sprite function: it is the only
function on a 16-byte address after `func_1500A990` and not after
`func_1500AD84`, which reads `D_80095CC4`. `func_1500B3B0`, `func_1500BE40`
and `func_1500BEC0` also start on 16-byte addresses, but a start at one of
them would leave `func_1500AD84` in the first object, which could then reach
`D_80095CC4` only as an `extern` of another object; a later start is possible
only in that case. The second object's `.data` would be `D_80082D80` at
`0x80082D80`. The unit is not split here. Thirteen zero bytes after
`0x80095CD3` and fourteen after `0x80095F92` reach 16-byte addresses, which
is what the end of an object looks like, so the run is three files: the
bytes do not say whether the textures and the templates belong to that second
object, to objects of their own or, for the templates, to `game_39690`, the
only unit that links before `game_39750`. The `.rodata` placements of the
first two files run to those 16-byte addresses and so count zero bytes beyond
the definitions: 13 after `D_80095CC4` (`0x80095CD3`-`0x80095CE0`) and 14
after `D_80095CE0` (`0x80095F92`-`0x80095FA0`). They are alignment, not data.

`game_data_800A9020.c`: the tables of the surface impact effect.
`func_151ABE40` of `game_1D92F0` takes `D_800A9020[kind]`, a row of five
signed bytes, and with them a row of the two burst tables at `0x800A9040` and
`0x800A9158` and of the shake table at `0x800A925C`; `func_151AC078` takes
the particle style `D_800A9068[row.firstStyle]`, and `func_151AC61C` of
`game_1D9A00` the emitter `D_800A9180[row.secondStyle]`. The callers pass
kinds 1 to 5 (`game_1D6E80`, `game_1ED0F0`, `effects/sight`, `game_1DBB60`),
which gives six selection rows; the rows of the other tables are the ones the
selection rows name, 0 to 4, and each table also ends where the next begins.
The shake table has one row because every selection row names row 0. The five
types were in the two readers and are now in `include/game_effects.h`; the two
names `D_800A9021` and `D_800A9023` for the second and fourth byte of a
selection row are gone, and the readers name the members.
The block is 0x248 bytes on 16-byte addresses at both ends, with eight zero
bytes before `game_1D9F10`'s data: one object's whole `.rodata`. The placement
is 0x250 bytes and counts those eight zero bytes (`0x800A9268`-`0x800A9270`)
beyond the definitions; they are alignment. The emitter
table of `game_1D9A00` stands between two tables of `game_1D92F0`, so either
the two units are one original object or one of them reads the other's tables;
`game_1D92B0`, which links between `game_1D8DE0` and `game_1D92F0`, is the
third unit that could hold an object here. Neither reader loads a literal,
which agrees with no pool following the tables.

`game_data_8008F980.c`: the rest of the particle emitter data after
`game_1D5FD0`'s placed table `D_8008F970`. `func_151A8CEC` of `game_1D5FD0`
calls `D_8008F980[testCallback]`, a single null entry; `func_151A9060` of
`game_1D6510` calls `D_8008F984[index]` for an index of 0 to 7;
`func_151A91AC` of `game_1D6570` copies the three kinds at `0x8008F9A4`,
`func_151A9390` reads `D_8008F9AC[preset]` for a preset below 9, and
`func_151A9834` calls `D_8008FA60[kind]`, two entries by content. Each preset
points at one of eight 0x2C-byte records in `.rodata`
(`0x800A8DF0`-`0x800A8F50`), which `func_151A9390` copies into the effect and
`func_151A9634` reads there; no code names them, so they are eight objects of
one record. The preset's pointer was `const void *` and is now a pointer to
that record; the three types are in `include/game_effects.h`.
Each of the three callback tables has one declaration, in `include/globals.h`,
with a type from `include/game_effects.h` that the definition and the reader
both use; the readers' own `extern`s are gone. The type is what the callees
declare where they agree and what the reader's call passes where they do not,
and the effect is a pointer to the reader's structure through its tag.
`D_8008F980` (`Game1D5FD0TestCallback`) has no callee and no cast.
`D_8008F984` (`Game1D6510Callback`) returns nothing, as its three callees do
and as the reader, which uses no result, now declares; all eight entries are
cast, because the callees do not agree on the first parameter
(`func_151A90C0` of `game_1D6570` and `func_15012020` of `game_3F4D0` declare
an `s32`, `func_1515A974` of `game_1865D0` a `void *`) and the table has the
reader's effect pointer there. `D_8008FA60` (`Game1D6570LandCallback`) takes
`(f32 *, s32, s32, u8, s32)`: the callees agree on the second, fourth and
fifth parameter; on the first (`f32 *` in `func_151DBBD4` of `game_2062D0`,
`Vec3f *` in `func_150DF4B8` of `game_10C170`) and the third (`u8 *` and
`s32`) the table has what `func_151A9834` passes, so both entries are cast,
and the reader casts the surface pointer it passes second to the callees'
`s32`. These ten casts and that one are the only ones.
The data layout is the evidence that the three units are one original object:
their references share 16-byte blocks of this `.data`, and in `.rodata` the
eight records, which `game_1D6570`'s presets name, stand directly before
`game_1D5FD0`'s two literals at `0x800A8F50` and `game_1D6570`'s six at
`0x800A8F58`. The code does not decide it: `game_1D5FD0` and `game_1D6510`
each end on a 16-byte address, so no padding would separate them as objects
of their own either (one padding word follows `game_1D6570`). That literal starts on a 16-byte address,
so the alignment test does not tie the records to it, and `game_1D5FD0`, whose
placement would have to grow over them, reads none; hence a file and not the
unit. Merging the three units would give both pieces an owner. The eight zero
bytes at `0x8008FA68` have no reader and are the file's padding.

`game_data_800A2CD0.c`: `func_15000940` of `game_2DDF0` takes
`D_800A2CD0[D_800B0DF0->viewTint]`, three bytes that name a row of the tables
at `0x800A2CE8`, `0x800A2CEC` and `0x800A2D04`, and copies those rows of three
bytes into the view tint arrays. No other code or data word refers to the
range, and the reader has no bound. The first column is 0 in all seven rows,
so the first target table has one row; the other columns run 0 to 6, and each
table ends where the next begins after its alignment bytes. The block starts
on a 16-byte address after `game_139410`'s literal and twelve zero bytes, and
ends with seven zero bytes before `game_13AE20`'s first literal: an object
that holds only tables. The placement is 0x50 bytes and counts those seven
zero bytes (`0x800A2D19`-`0x800A2D20`) beyond the definitions; they are
alignment. `game_139FC0`, `game_13AAE0` and `game_13ABD0` link
between those two units without `.rodata` and read none of it; one of them, or
an object of its own, defined it. `game_2DDF0` links far earlier.

`game_data_800A5760.c`, `game_data_800A5770.c`, `game_data_800A6060.c` and
`game_data_800A7230.c`: four small tables, each the whole `.rodata` of one
object and each standing where exactly one reader links. `func_15147D64` of
`game_174BF0` passes `D_800A5760` with a length of 2 to `func_15169260`, and
`func_151CE634` of `game_1FA770` indexes it with a loop bound of 2;
`func_151494E0` of `game_1765E0` passes `D_800A5770` the same way, and
`game_131F30` and `game_1D3FC0` index it; `func_15158078` of `game_1844C0`
passes `D_800A6060` with a length of 3, and `func_1509DBBC` of `game_CA630`
indexes it below 3; `func_1517ABB0` and `func_1517AD00` of `game_1A8060` and
`func_15082A44` of `game_AEB40` loop over the two rows of `D_800A7230`, whose
type, `Game1A8060Config`, moved from `game_1A8060.c` to
`include/game_objects.h`. In each case the reader that links at the table's
place fits the "only reader" rule of
[GAME constant tables](game_rodata_tables.md#which-object-a-table-that-the-unit-does-not-read-belongs-to)
in everything but its first condition: another unit reads the bytes too. That
unit links elsewhere and cannot own them, so the second reader does not make
another owner likely; the rule is kept as written, and the tables are in data
files. `game_175250` links between `game_174BF0` and `game_1765E0` and reads
neither of the first two lists; no other unit links at the places of the last
two. The placements of the first three files are 16 bytes each and count zero
bytes beyond the definitions: eight after `D_800A5760`
(`0x800A5768`-`0x800A5770`), eight after `D_800A5770`
(`0x800A5778`-`0x800A5780`) and four after `D_800A6060`
(`0x800A606C`-`0x800A6070`). They are alignment.

`game_data_8008D680.c`: two callback tables of the "fire on a character"
effect in one 16-byte block of `.data`. `func_1518F858` of `game_1BC650`
calls `D_8008D680[index]` for the effect's byte `0x89`, and `func_15190550` of
`game_1BDA00` calls `D_8008D684[index]` for its byte `0x8A`; both bytes come
from arguments of `func_1518F5D0`, which every caller gives as 0 or -1 and as
0 or 1, so the tables have one and two entries. Neither reader tests the
index. The entries are `func_151906C4` of `game_1BDA00` and, after a null
entry, `func_151906E0` of `game_1BDB90`; the zero word at `0x8008D68C` may be
a third entry and is left to the file's padding. `D_8008D684` has one
declaration, in `include/globals.h`, with the reader's type
`Game1BDA00Callback`, now in `include/game_effects.h`. Two casts remain in the
file: on `func_151906E0`, which declares the effect and the event as `u8 *`
where the reader's call passes its effect structure and a `void *`; and on
`func_151906C4` in `D_8008D680`, which takes the effect where the reader's
call, as written, passes nothing and leaves the effect in the argument
register. The block stands between
`game_1BC650`'s placed `.data`, whose end at `0x8008D680` is the nearest
boundary of the one-end ruling, and the point records of
`game_data_8008D690.c`. It is the tail of the object that holds
`game_1BC650`'s data, or the whole `.data` of an object that holds
`game_1BDA00`; `game_1BD880`, `game_1BD8B0` and `game_1BD940` link between
the two readers and refer to nothing here.

`game_data_8009FC30.c` is no longer in this list. `func_150B60E0` of
`game_E2E00` passes the point at `0x8009FC30` to `func_15143134`, and
`func_150B648C` of `game_E3900` reads the six tables after it with its spawn
kind (a 12-byte position, three `f32`, one `s16` and the low half of one
`s32`, which it passes as an `s16`). The kind is a byte of a level record and
the code branches on 0, 1 and anything else; three rows are the space from
each table to the next. Since `game_E2E00`'s nine literals at
`0x8009FC98`-`0x8009FCBC` are literals of its functions and placed, the
alignment test of [GAME constant tables](game_rodata_tables.md) gives the
tables to that unit's object: the point starts on a 16-byte address and is
read by `game_E2E00`, none of the six tables after it starts on one, and the
literal `0x8009FC98` directly after them, which `func_150B5950` loads, does
not either. `game_E2E00` defines the seven objects in front of its literals,
and its `.rodata` is one placement, `0x8009FC30`-`0x8009FCBC`. The literals
run on into the placed literals of `game_E35C0` and `game_E3900` with no
16-byte start, up to `0x8009FCE8`, so the three units are parts of one
original object; their boundaries are not changed.

`game_data_800A0010.c`: `func_150BE494` of `effects/sfx_w1_bee_cavern` passes
`D_800A0010` and `D_800A0038` with a count of 10 to `func_1515080C`, and
`D_800A0060` and `D_800A0064` with a count of 1 to `func_15152190`: model ids
and scales, the form other units define for those two spawners. Both
spawners only read the two lists, and their definitions in `game_17CAF0` and
every unit's declaration of them now take the lists as `const`. The unit is
the only one linked between `game_EB020` and `game_EBD00` and the only reader,
so the owner is not in doubt; what keeps the tables out of it is the layout.
Two literals of `func_150BDF0C` stand at `0x800A0000`, eight zero bytes
follow, then the tables, then fifteen literals of `func_150BE2E8` and
`func_150BE494`. Tables cannot follow literals inside one object, so the unit
is two original objects, split at `func_150BE150` or `func_150BE210`; the data
does not say which, and neither has padding before it. The unit is not split
here and its literals stay unplaced; with a split, the tables are the second
object's own.

`game_data_800A08F0.c`: the tables of the six-beam light effect of
`game_FF0E0`. `func_150D1C30` of that unit reads the six beam ends,
`func_15014B60` of `game_40490` the six light colours for the lights it
creates with the effect, and `func_1509D8FC` of `game_CA630` sends one of
three placements to the effect after a check that the index is 0 to 2. That
call casts the constant row to `void *`: `func_151494E0` of `game_1765E0`
hands its message on to the event callbacks, which take it without `const`,
so its parameter cannot be `const`. The 18
bytes at `0x800A094C`, a second set of six colours by their form, have no
reader and are defined as such. `GameFF0E0Placement` moved from
`game_FF0E0.c` to `include/game_effects.h`. The block is 0xA0 bytes on
16-byte addresses at both ends with no zero run inside, so nothing shows
where its object ends: `game_FF0E0`'s whole `.rodata`, the head of
`game_FFBA0`'s, or an object of its own are all possible.

`game_data_800A1C00.c`: `func_15011D60` of `game_3F1F0` reads one column of
the 8 by 8 id table in a loop over its rows; `func_150F9720` of `game_126BD0`
reads the two bytes of `D_800A1C40[n]`, and `func_150F97EC` passes the two
points to the beam spawner. `Game126BD0LookupRecord` moved from
`game_126BD0.c` to `include/game_objects.h`; the points were declared `s32`
and are `Vec3f`. The tables stand directly before `game_125A50`'s literals,
and `game_126BD0` links right after that unit, which fits one original object
of the two units. The first literal starts on a 16-byte address, though, so
the alignment test does not join tables and literals, and an object of
tables only is as possible.

`game_data_8008FD70.c`: the variables and tables of the multiplayer and
options menu, `0x8008FD70`-`0x8008FEF0`, between `game_2062D0`'s placed
`.data` and `game_20B0D0`'s, which the one-end rule starts at `0x8008FEF0`
([GAME unit data](game_unit_data.md)). Original file unknown.

The first part, `0x8008FD70`-`0x8008FDDF`, is 28 single variables: flags and
counters of one or two bytes, one word, two floats' worth of state, the
`MenuState` pointer `D_8008FDD4` and a byte pointer. The width of each is that
of its loads and stores in the readers, and the bytes after a short one are
alignment. `game_20B0D0` reads or writes every one and is the only unit to use
16 of them; `game_20B050` stores to three. Twelve of the variables have a reader besides `game_20B0D0`: the
player count `D_8008FD8C` (30 units in all) and eleven others. Those readers
are `game_20B050`, `game_215960` and 37 units that link before `game_20B050`:
`game_2DF70`, `game_3BA70`, `game_43820`, `game_43D00`, `game_48FD0`,
`game_49D30`, `game_70200`, `game_71820`, `game_77BE0`, `game_7FC10`,
`game_80B80`, `game_83300`, `game_981E0`, `game_A9820`, `game_A9D90`,
`game_AC030`, `game_AEB40`, `game_B21B0`, `game_B4080`, `game_BC510`,
`game_C4DC0`, `game_C8950`, `game_CB3D0`, `game_CCD00`, `game_CD860`,
`game_FBBF0`, `game_100810`, `game_1028F0`, `game_11A680`, `game_144C70`,
`game_147470`, `game_1483E0`, `game_14EE80`, `game_1C1150`, `game_1E30A0`,
`game_1E73B0` and `game_1ED0F0`; the file's header gives the readers of each
variable.

The second part, `0x8008FDE0`-`0x8008FEEC`, was given to `game_20B0D0` for a
time and is back here, defined with the same types in address order; that
unit reads it through `include/globals.h` again and its code is the ROM's.
It holds three variables, the mode callback table `D_8008FDEC`, two scale
factors, eight variables, the 16 player slots, the default, lowest and highest
value of each of the 23 options, four tables by page and by team, and one
last byte variable. `game_20B0D0` uses all of it but the two `f32` at `0x8008FE1C` and
`0x8008FE20`, which it never reads; their readers are `game_70200`,
`game_BC510` and `game_215960`. Besides it, `game_20AE20` reads the three
option tables, `game_215960` and `game_AEB40` the slot table,
`game_215960` also `0x8008FDE8`, `0x8008FE2C` and `0x8008FE40`, and
`game_33990` stores to `0x8008FE30`. Counts that rest on the space up to the
next referenced address, with no bound in a reader: the twelve mode
callbacks, the eight page counts at `0x8008FE9C`, and the eight rows of the
team tables at `0x8008FEA4`, `0x8008FEC4` and `0x8008FEE4` (their index
reaches 7 through the team byte of one rule record, and row 6 has no record).
The rows of `0x8008FEC4` are four bytes, read with the index shifted by two,
and the definition keeps the flat form of the readers. `func_151E1214` reads
the last table as `D_8008FEE4[-team - 1]`. The 23 entries of the option tables
are the readers' loop bound.

Possible owners: `game_20B0D0`, if its mode callback table at `0x8008FDEC`,
twelve of its own functions, is defined in its object; only this unit reads
that table (`func_151E51EC` calls `D_8008FDEC[mode]`), which is the form of a
unit's own mode table, but the bytes do not prove where it was defined. Or
`game_20AE20` or `game_20B050`, which link directly before `game_20B0D0` and
touch the stretch, for a part that ends on a 16-byte address; or an object
that holds only data. Objects start on 16-byte addresses at every one from
`0x8008FD70` to `0x8008FDE0` and at `0x8008FE20`, `0x8008FE30`, `0x8008FE40`
and `0x8008FEF0`, so an object boundary at any of these is not excluded, and
nothing in the bytes decides at which variable `game_20B0D0`'s object starts.
The other readers link outside the neighbours and cannot own any of it.

The compared payload is 0x180 bytes: it counts three zero bytes beyond the
last definition, the byte `D_8008FEEC` (`0x8008FEED`-`0x8008FEF0`), which are
alignment.

`game_data_80088720.c`: `func_15008A10` of `game_35EC0` clears two actor
pointers and the position between them at the start of a scene, and
`func_150B963C` of `game_E6A10` keeps them up to date; `func_150B89E0` and
`func_150B8F44` of `game_E5E90` play `D_80088734[random & 1]` and then
`D_8008873C`. The ids of `game_E5E90`, the earlier unit, stand after
`game_E6A10`'s pointers and before its own sound id at `0x80088740`, which
`game_E6A10` owns by the one-end rule. Interleaved variables, literals that
follow each other off a 16-byte address and code without padding between show
the two units as one original object; as they are mapped, no unit can take
`0x80088720`-`0x8008873F`.

`game_data_800886F0.c`: `func_151645C4` of `effects/light` copies the three
bytes at `0x800886F0`, `0x800886F4` and `0x800886F8` for scenes 6, 7, `0xC`
and `0x39`. They stand on a 16-byte address after `game_DBA60`'s block and
before `effects/pipeexplode`'s data; the units linked between
(`game_DC360` to `game_DF930`) refer to none of them, and `effects/light`
links far later. The compared payload is 12 bytes: it counts one zero byte
beyond the last definition (`0x800886FB`), which is alignment, as is the byte
after each of the first two colours.

`game_data_80087410.c`: `func_1509F850` of `game_CCD00` tests and clears the
byte at `0x80087411`; the three bytes around it have no reader and are defined
as the rest of that word. The word follows `game_C2350`'s two display lists; it
rests on position. The 20-byte string `"<NO TASK NAME SET!>"` at `0x80087414`
has no reader either: no code or data word refers to it. It is defined and
marked "not read". An earlier revision left them undefined; the GAME link then
fails, because the file's section is padded to the next 16-byte address and the
link check refuses non-zero ROM bytes under padding. Whether unread bytes may
be defined is an open question for the maintainer. The eight zero bytes after
the string, up to `game_C9EC0`'s table, are the padding of the file's section.

`game_data_80088B10.c`: one byte, 9, at a 16-byte address, which nothing
names but the pointer `D_8008FC94[1]` of `game_200930`; `func_151D57F8`
passes the byte it points at to `func_151D5A18`. Its partner in the table
beside it is the 16-byte block at `0x800A19E0`, which belongs to
`game_1218A0` or `game_121A20` by position, and so does this byte. The
compared payload is four bytes: it counts three zero bytes beyond the
definition (`0x80088B11`-`0x80088B14`), which are alignment.

`game_data_80087260.c`: the match settings that `game_20B0D0` writes: four
bytes (`game_447B0` and `game_A9D90` pass two of them to each player), the
character kind of each of 16 slots (`game_447B0` loops over 16), and eight
bytes that `func_15007A70` of `game_34F20` indexes with the player count,
of which entries 1 to 4 are known to be read. They follow `game_B21B0`'s
block and end eight zero bytes before `game_B3020`'s; neither unit reads them.

`game_data_80088980.c`: one 16-byte block that two units share:
`func_150E0300` of `game_10D7B0` sets the flag at `0x80088980` once
(`game_3BA70` and `game_3D9A0` clear it), `func_150DF8C0` of `game_10CD70`
copies the three bytes at `0x80088984` to a local, and `func_150E06D8` of
`game_10D7B0` reads the byte at `0x80088988`. `game_10CD70` links before
`game_10D7B0`, so as two objects its bytes could not stand between that
unit's two variables: `game_10CD70`, `game_10D080`, `game_10D280` and
`game_10D7B0`, which no code padding separates, are one original object.
`Game10CD70Indices` moved from `game_10CD70.c` to `include/game_objects.h`.
The compared payload is 12 bytes: it counts three zero bytes beyond the last
definition (`0x80088989`-`0x8008898C`), which are alignment.

`game_data_80089320.c`: three tables of the placed-object code.
`func_15116EA4` of `game_143DE0` reads `D_80089320[id]`, two bytes, with an
`id` it does not bound; two entries, both zero, are the four bytes before the
next table. `func_1511A494` of `game_1478C0` searches the 24 sequences at
`0x80089324` in a loop that ends at `0x80089444`; each names a list of frames
in `game_data_80090150.c` (`D_8009177C`, `D_800917D8` or the sixth word of
`D_80090324`). `func_1511D394` of `game_1483E0` takes `D_80089444[n]` for an
unchecked byte and counts in the record; two records are what fits before the
matrix. The three types were in the readers and are now in
`include/game_objects.h`. The tables do not start on 16-byte addresses, so
they are one object's, and they follow `game_143DE0`'s sound table without a
gap. Their readers are three of the 14 units from `game_142560` to
`game_14C3F0`, which no code padding separates and whose literals form one
run in `.rodata`; `game_143DE0` owns the sound table by the one-end rule
([GAME unit data](game_unit_data.md)), and the rule gives it nothing after
`0x80089320`, where `game_1478C0`'s table shares its block.

`game_data_80089470.c`: the identity matrix that `game_3F670` copies and
whose address 14 more units use, most of them in display lists (`game_45B80`,
`game_63A20`, `game_F4B20`, `game_FECC0`, `game_138B40`, `game_13AE20`,
`game_13D350`, `game_13F9D0`, `game_1844C0`, `game_193E50`, `game_1944C0`,
`game_1A1E50`, `game_1B5CC0` and `game_215960`), and a frame counter that `camera/camera` counts up and `game_32740` clears. Both
start on 16-byte addresses. The four zero bytes before the matrix are what
its 8-byte alignment leaves after the scroll records of
`game_data_80089320.c`, so it may close that object; no unit between
`game_142560` and `game_14F8F0` reads either, and the twelve zero bytes after
the counter are left to the file's padding.

`game_data_800859A0.c`: the display list that `func_150417AC` of `game_6EA90`,
`func_15043384` of `game_70200`, `func_1503FB40` of `game_6CEA0` and
`func_1516C934` of `game_197F20` call before drawing text: pipe sync, other
mode, tile, combine, end. Its count is its end command. The 24 bytes after it,
`0x800859C8`-`0x800859E0`, are read by no code or data word: four words
`0x45800000` (`4096.0f` if they are floats) at `0x800859C8` and the bytes `10
1F` with six zero bytes at `0x800859D8`. They are defined and marked "not
read". An earlier revision left them undefined; the GAME link then fails,
because the file's section is padded to the next 16-byte address and the link
check refuses non-zero ROM bytes under padding. Whether unread bytes may be
defined is an open question for the maintainer. The list starts on the 16-byte
address where `game_6EA90`'s block ends, after eight zero bytes, and
`game_70200`'s placed data starts at `0x800859E0`; the two units are adjacent
objects. The zero bytes look like `game_6EA90`'s end padding, which would make
the list the start of `game_70200`'s `.data`, but an unread 8-byte variable in
their place would keep it in `game_6EA90`'s; all 64 bytes rest on position.

`game_data_80088C90.c`: the table `D_80088C90` of 12-byte
`PlacedObjectBehavior` records (`update`, `contact`, and a word that says
whether contact is tested for all actors). `func_150039E0` of `game_30E90`
indexes it with the handler id of a level placement record, where an id of
`0xFFFF` or more is a direct pointer instead, and `func_1509E900` of
`game_CBDB0`, case 10, indexes it with a script argument. Neither tests the
index against a count, and no other code or data word refers to the range.

The count is 89 by fit, decided by the coordinating session on 2026-12-24
under the user's mandate. What the ROM shows:

- 87 elements are proven. The largest handler id in the ROM's placement
  records is 86: all 727 records of the 54 bank-0B placement lists and all
  511 bank-0C child records were read, 69 different ids. In the decoded
  event programs, 17 calls with a literal class-3 descriptor and literal
  command 10 pass 0 (14 calls), 29 (one) and 74 (two). Two command-10 calls
  with a run-time descriptor pass 23. In six calls the descriptor and the
  command are run-time values; whether they reach case 10 cannot be read.
- Elements 87 and 88 (`0x800890A4`-`0x800890BB`) are all zero and rest on
  fit: 89 elements end at `0x800890BC`, and four zero bytes reach
  `game_13AE20`'s data at `0x800890C0`. With 87 elements the 28 zero bytes
  after them would be 12 bytes of padding and a 16-byte zero object that
  nothing reads; with 88, the same 16 bytes remain. All-zero elements also
  occur inside the proven part (0, 15 and 35), and seventeen ids up to 86
  have no user in the data, so unused elements are normal in this table.

The owner is not shown. Neither reader links here. In link order the range
lies between `game_1368C0`, whose tables end at `0x80088C6C`, and
`game_13AE20`; twelve units link there (those two and `game_137D20`,
`game_137DE0`, `game_137ED0`, `game_138390`, `game_138520`, `game_138B40`,
`game_139410`, `game_139FC0`, `game_13AAE0`, `game_13ABD0`), and the table
could be one of theirs or an object of a file of its own between them. None
reads it, and none of the ten between has placed `.data`. The one-end
rule gives the range to neither neighbour.

The file starts at the table. The two identical 16-byte records in front of
it, at `0x80088C70` and `0x80088C80`
(`E7 FF FF 00 86 6B 1C 00 7D 00 00 00 32 00 00 00`), have no reader and are
not defined; the placement does not need them.

22 of the 82 update functions (83 entries; `func_150BFA7C` fills two) are
defined with a unit-local type for the object (a struct of their own,
`void *`, `u8 *` or `f32 *`) instead of `PlacedObject *`, and the initialiser
casts each. The five contact functions (nine entries) have the member's
type. The compared payload is 1,068 bytes; the placement
counts the four zero bytes up to `0x800890C0`.

`game_data_80088420.c`: the four handler tables of the script interpreter and
two tables of `game_CD5A0`'s counters.

The handler tables `D_80088420`, `D_8008845C`, `D_80088498` and `D_800884D4`
hold 15 entries each. The native script functions 3 to 6 of `game_DAFA0`
(maintained assembly, from ROM `0x150AE0F8`) take bits 12-15 of a
descriptor as its class, return 0 for class 0, and call entry class - 1 with
the descriptor without its class; 3 and 4 pass the address of the script's
argument words, 5 and 6 a command word and that address, and the script gets
`$v0`. `func_1509BE40` and `func_1509BFB0` of `game_C8950` call
`D_80088498[type]` and `D_800884D4[type]` from C with `D_800D2F60` (`s32[20]`)
as the argument words and return the result. No C code calls the first two.
So the first two are `s32 (*[15])(s32, s32 *)` and the last two
`s32 (*[15])(s32, s32, s32 *)` (decided as option A2 by the coordinating
session on 2026-12-24 under the user's mandate).

The owner is not shown. Neither reader links here: `game_C8950` precedes
`game_C9EC0`, and `game_DAFA0`'s data is at `0x800885C0`. The tables follow
`game_C9EC0`'s descriptor table (owned to `0x80088420` by the ruling of
2026-12-23) and end at `0x80088510`, where the first `u16` table of
`game_CD5A0` starts, so, if `game_CD5A0` defines those tables, one of the
eleven units from `game_C9EC0` to `game_CD5A0` defined them (`game_CA630`, `game_CB1C0`, `game_CB3D0`,
`game_CBAF0`, `game_CBBE0`, `game_CBDB0`, `game_CC4A0`, `game_CCCB0` and
`game_CCD00` link between). The 39 handlers are functions of fourteen units,
from `game_C3E20` to `game_CD860`.

`D_80088510` and `D_8008851C` are read by `func_150A019C` of `game_CD5A0`
alone: a counter of kind `k` goes up by one every `D_80088510[k]` units of
`D_800BE9E4` and starts again from zero at `D_8008851C[k]`, unless that is 0.
`game_CD5A0` links here, but the one-end rule of 2026-12-12 does not give it
the range, because neither end is fixed. What is missing:

- The start. The handler tables end on the 16-byte address `0x80088510` with
  no padding, so nothing separates them from the `u16` tables; if they are
  `game_CD5A0`'s, its object starts at `0x80088420`, and if they are an earlier
  unit's, at `0x80088510`. The bytes do not say which.
- The end. The second table ends at `0x80088528` (six entries), eight zero
  bytes follow, and at `0x80088530` stands the string `"%d\n"` with twelve
  zero bytes up to `game_D5650`'s data at `0x80088540`. No code or data word
  refers to the string, and 20 units link between `game_CD5A0` and
  `game_D5650`, so the object could end at `0x80088530` or at `0x80088540`.

So the two tables are in this file with the handler tables, and no unit
boundary is changed. The counts of six rest on fit: the kind is a 4-bit field
(`game_CD5A0.c`, `GameCD5A0Record.kind`) that the reader does not bound;
the first table has six entries up to the address of the second, and the
second is written with six like it. Its sixth entry is zero, and the eight
zero bytes after it could be four more entries. The fifth period, 20864, is
`0x5180`.

The string at `0x80088530` and the zero bytes around it are not defined and
stay unowned. The file's section is padded from `0x80088528` to `0x80088530`,
over zero bytes only, so the link check has no need of the string. The
compared payload is 264 bytes.

Thirteen handlers had their parameter lists changed to the table's in their
definitions; they have no other declaration and no direct caller. Each unit
compiles to the same sections and relocation targets as before, which equal
the ROM's code; the symbol tables differ only in the undefined entries of
the six tables:

| Function | Unit | Was | Now | What the function does with the parameter |
| --- | --- | --- | --- | --- |
| `func_15097910` | `game_C4DC0` | `s32 (s32, u8)` | `s32 (s32, s32 *)` | does not use it |
| `func_150979CC` | `game_C4DC0` | `s32 (s32, void *)` | `s32 (s32, s32 *)` | reads argument word 1, now as `arg1[1]` |
| `func_1509D780` | `game_CA630` | `s32 (s32, u8 *)` | `s32 (s32, s32 *)` | reads argument word 1 and passes it on as `s32`, `s16` or `u8`; now `arg1[1]` in all five places, where it was `*(s32 *)(arg1 + 4)`, `*(s16 *)(arg1 + 6)` and `arg1[7]` |
| `func_1509DFB4` | `game_CB3D0` | `void (s32, s32)` | `void (s32, s32 *)` | empty body: it uses no parameter and sets no result |
| `func_1509C7C8` | `game_C98F0` | `s32 (s32, s32, s32)` | `s32 (s32, s32, s32 *)` | does not use it |
| `func_1509E6F0` | `game_CBAF0` | `s32 (s32, s32, s32)` | `s32 (s32, s32, s32 *)` | does not use it |
| `func_1509F33C` | `game_CC4A0` | `s32 (s32, s32, s32)` | `s32 (s32, s32, s32 *)` | does not use it |
| `func_1509E8A0` | `game_CBBE0` | `s32 (s32, s32, s32)` | `s32 (s32, s32, s32 *)` | does not use it |
| `func_150A0374` | `game_CD5A0` | `s32 (s32, s32, s32)` | `s32 (s32, s32, s32 *)` | does not use it |
| `func_1509F800` | `game_CCCB0` | `s32 (s32, s32, s32)` | `s32 (s32, s32, s32 *)` | does not use it |
| `func_1509DBBC` | `game_CA630` | `s32 (s32, s32, s32)` | `s32 (s32, s32, s32 *)` | does not use it |
| `func_1509F818` | `game_CCCB0` | `s32 (s32, s32, s32)` | `s32 (s32, s32, s32 *)` | does not use it |
| `func_150A03B0` | `game_CD860` | `s32 (s32, u32, void *)` | `s32 (s32, s32, s32 *)` | switches on the command, cases 0 to 5; reads argument words 2 to 6, now as `arg2[2]` to `arg2[6]`; where a callee takes an `s16` or `u16`, its parameter type narrows the word, as in `func_1509D780` |

`func_1509DFB4` stays `void`. Its body is empty: the ROM code stores the two
arguments to their homes and returns (`0x1509DFB4`-`0x1509DFC0`), and the
script gets whatever `$v0` held. `s32` without a `return` would compile to the
same code, but it would claim a result the ROM does not show, so the entry is
cast instead, like its sibling `func_1509DF20`.

Fourteen entries are still cast in the initialisers, because the definition
differs from the table's type:

| Table, entry | Function | Definition |
| --- | --- | --- |
| `D_80088420[7]` | `func_1509DD50` | `s32 (s32, GameCB1C0Record *)` |
| `D_80088420[13]` | `func_1509D180` | `s32 (s32, GameCA630Command *)` |
| `D_80088420[14]` | `func_1509DF20` | `void (s32, GameCB3D0Record *)` |
| `D_8008845C[7]` | `func_1509DDC4` | `s32 (s32, u16)` |
| `D_8008845C[14]` | `func_1509DFB4` | `void (s32, s32 *)` |
| `D_80088498[2]` | `func_1509ED74` | `s32 (s32, s32, GameCBDB0Query *)` |
| `D_80088498[3]` | `func_150A04D8` | `s32 (s32, u32, GameCD860Query *)` |
| `D_80088498[7]` | `func_1509DEC4` | `s32 (s32, s32, struct215 *)` |
| `D_80088498[14]` | `func_1509E3DC` | `s32 (s32, u32, GameCB3D0Query *)` |
| `D_800884D4[2]` | `func_1509E900` | `s32 (s32, s32, GameCBDB0Query *)` |
| `D_800884D4[7]` | `func_1509DDFC` | `s32 (s32, s32, struct215 *)` |
| `D_800884D4[9]` | `func_1509E730` | `s32 (s32, u32, GameCBBE0Args *)` |
| `D_800884D4[13]` | `func_1509D8FC` | `s32 (s32, s32, GameCA630Input *)` |
| `D_800884D4[14]` | `func_1509DFC4` | `s32 (s32, u32, GameCB3D0Query *)` |

Twelve of them take a struct of their own unit laid over the argument words;
these were not rewritten. `func_1509DDC4` assigns the descriptor to its `u16`
parameter (`or $a1,$a0,$zero` at `0x1509DDCC`) and was left as it is.
