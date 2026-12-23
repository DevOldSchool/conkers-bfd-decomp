# US GAME unit-owned constant tables

[Data layout index](README.md)

These units define the `const` tables at the start of their `.rodata`, beside
the literal pools and switch tables they already owned. Values are the
checksum-validated US ROM's.

## Order inside one object

IDO 5.3 (`-O2 -g3 -mips2`, the project flags) writes one `.rodata` section per
object in this order:

1. `const` definitions, `static const` locals and string literals, in source
   order;
2. every float literal and switch table, in function order.

A test source with a file-scope `const f32[3]`, string arguments, a switch, a
`const u8[5]`, a `static const u8[2]` and a function-scope `static const f32[2]`
gives exactly that order, whatever function each item stands in. Two rules
follow for the GAME data image, which holds every object's `.rodata` in link
order:

- a table between two placed literal pools belongs to the unit whose pool
  follows it, or to a unit linked between the two that has no pool; and
- a table after a unit's last literal is not that unit's.

Inside an object the tables and literals follow each other on their own
alignment, at most 8 bytes. Eight or more zero bytes that reach a 16-byte
boundary, and that no table can hold as values, therefore mark the end of an
object. The absence of such a gap proves nothing: some mapped units are parts
of one original object, so no gap separates them (see "Which object a table
that the unit does not read belongs to" below).

## Tables

| Unit | Extent | Payload | Objects |
| --- | --- | --- | --- |
| `game_305D0` | `0x80091D20`-`0x800959C4` | 15,524 | 7,762 `u16` stored asset sizes |
| `game_AC030` | `0x8009B8B0`-`0x8009BD08` | 1,112 | 70 animation frames, 33 frame sequences, 11 byte strings and their lengths, then the switch table and literals it already owned |
| `game_AE1D0` | `0x8009BD30`-`0x8009CBE0` | 3,760 | 23 model entries, twelve collision-sphere lists, their counts, two literals |
| `game_75C90` | `0x80098E00`-`0x80099020` | 512 new | 256-entry `u16` arcsine table, then the literals it already owned |
| `game_10C170` | `0x800A0D60`-`0x800A0F54` | 420 new | offset, two velocity scales, speed and range index of 15 particles, then the literals it already owned |
| `game_1188E0` | `0x800A1490`-`0x800A1500` | 76 new | two effect positions, four particle positions and their textures, then the literals it already owned |
| `game_119370` | `0x800A1500`-`0x800A1568` | 74 new | two ray segment ends, two muzzle start and end points, two joints, then the literals it already owned |
| `game_168A90` | `0x800A49C0`-`0x800A4A98` | 180 new | centre and vertex range of nine patches, then the literals it already owned |
| `game_19E040` | `0x800A6E90`-`0x800A6FC0` | 240 new | direction, model, position and rotation of six fragments, then the literals it already owned |
| `game_C9EC0` | `0x8009E470`-`0x8009F0C4` | 3,156 | dependency lists (descriptor indices ending with `0xFFFF`), then the descriptor names |
| `game_1DC980` | `0x800A9DF0`-`0x800AA0E8` | 756 new | 27 joint-space lines, then the literals it already owned |
| `game_1E73B0` | `0x800AA590`-`0x800AA834` | 560 new | attachment positions, velocities, angles and scales, two local tables, beam and particle end points, four choices, then every literal |
| `game_1ED0F0` | `0x800AA930`-`0x800AA9C8` | 75 new | three path points, three attachment joints and points, then the literals it already owned |
| `game_1FF760` | `0x800AB0B0`-`0x800AB140` | 104 new | burst textures and scales, debris texture and scale, then the literals it already owned |
| `game_204660` | `0x800AB280`-`0x800AB2F4` | 91 new | seven attachment points and joints, then the literals it already owned |
| `characterflamethrower` | `0x800A8710`-`0x800A8B74` | 916 new | two flame styles, burst and emission presets, seven jet templates, strings, six actor kinds, then the literals it already owned |
| `game_1BF090` | `0x800A8030`-`0x800A8160` | 184 new | offset, colour, size, life and speed parameters of four effect kinds, then the literals it already owned |
| `game_1F3780` | `0x800AAB00`-`0x800AAC24` | 248 new | two matrix offsets, five pairs of attachment points, ten points no code reads, then the literals it already owned |
| `game_68C70` | `0x800986F0`-`0x80098860` | 326 new | segment lengths, damping, bend limits, three curves, two id lists, then the literals it already owned |
| `game_12C1E0` | `0x800A2050`-`0x800A2130` | 192 new | four attachment points and six trail points for each of two variants, then the literals it already owned |
| `game_13D350` | `0x800A2DA0`-`0x800A2F48` | 96 new | size and corner coordinates of six panels, then the switch tables and literals it already owned |
| `game_179F30` | `0x800A58A0`-`0x800A5E60` | 268 new | two attachment points and two beam ends, five `Charactereffect` names, seven more points and beam ends, one more name, then the switch tables and literals it already owned |
| `game_1E6260` | `0x800AA4E0`-`0x800AA568` | 96 new | position and scale of six effect sites, then the literals it already owned |
| `game_1DF510` | `0x800AA320`-`0x800AA390` | 96 new | eight link offsets, then the literals it already owned |
| `game_75FC0` | `0x80099020`-`0x80099078` | 80 new | numerator and denominator coefficients of two rational approximations, whose constant end terms and a last zero word no code reads, then the literals it already owned |
| `game_12BD10` | `0x800A2000`-`0x800A2050` | 48 new | four points of a beam and an effect direction, then the literals it already owned |
| `game_1355D0` | `0x800A2430`-`0x800A2448` | 8 new | one model id and its scale, then the literals it already owned |
| `game_15F680` | `0x800A3860`-`0x800A3874` | 8 new | two effect kinds, then the literals it already owned |
| `game_1B5370` | `0x800A7390`-`0x800A739C` | 8 new | eight flash delays, then the literals it already owned |
| `game_1E37D0` | `0x800AA460`-`0x800AA488` | 16 new | four texture ids, then the literals it already owned |
| `game_DDF10` | `0x8009F860`-`0x8009F898` | 16 new | emission rate and its random part, two entries each, then the literals it already owned; both tables are read on one line that runs only with index 1, so element 0 of each is not shown to be read |
| `game_DBA60` | `0x8009F760`-`0x8009F788` | 20 new | attachment point and kind of five emitters, then the literals it already owned |
| `game_15D730` | `0x800A37F0`-`0x800A3854` | 12 new | three effect kinds, then the switch tables and literals it already owned |
| `game_123FB0` | `0x800A1B80`-`0x800A1BA4` | 24 new | two ends of a line, then the literals it already owned |
| `game_1E26F0` | `0x800AA400`-`0x800AA42C` | 24 new | two beam end points, then the literals it already owned |
| `game_11FF10` | `0x800A1950`-`0x800A1970` | 24 new | start and direction points of an effect, then the literals it already owned |
| `game_DDB60` | `0x8009F810`-`0x8009F860` | 16 new | model id and size factor of two particle bursts, then the literals it already owned |
| `game_E4FF0` | `0x8009FD30`-`0x8009FDA4` | 36 new | three joint-space points, then the literals it already owned |
| `game_12B250` | `0x800A1F70`-`0x800A1FA8` | 36 new | three joint-space points, then the literals it already owned |
| `game_DC6B0` | `0x8009F790`-`0x8009F804` | 40 new | five model ids and their size factors, then the literals it already owned |
| `game_100810` | `0x800A09C0`-`0x800A0A2C` | 40 new | four texture ids and two joint-space points, then the literals it already owned |
| `game_1028F0` | `0x800A0A30`-`0x800A0ACC` | 12 new | three model ids, then the literals it already owned |
| `game_1B0740` | `0x800A72D0`-`0x800A7344` | 26 new | eleven part numbers, three vertex lists, seven list lengths, then the switch table and literals it already owned |
| `game_131F30` | `0x800A2380`-`0x800A2404` | 35 new | three nine-entry choice lists, one model id and its scale, then the literals it already owned |
| `game_19F150` | `0x800A6FD0`-`0x800A7144` | 48 new | three sets of four texture coordinates, then the switch table it already owned |
| `game_1E58B0` | `0x800AA490`-`0x800AA4DC` | 56 new | four corner colours and four texture ids, then the literals it already owned |
| `game_12B7D0` | `0x800A1FB0`-`0x800A1FF8` | 60 new | five joint-space points, then the literals it already owned; only `game_981E0` reads the first two points, whose owner rests on their position |
| `game_12CCF0` | `0x800A2130`-`0x800A219C` | 64 new | four joint-space points and four texture ids, then the literals it already owned; only `game_981E0` reads the third and fourth point, whose owner rests on their position between objects this unit reads |
| `game_BC510` | `0x8009DC90`-`0x8009DE94` | 97 new | positions of the six pieces of the health display, two display positions, ten text formats, then the switch tables and literals it already owned; readers cover all six display-position values (`game_44A90` the first three, this unit the last three); the six piece rows fit exactly, and the loop over them runs to `D_800D2456`, which two units set to 6 and `game_C4DC0` sets from the actor's health |
| `game_19A8B0` | `0x800A6E00`-`0x800A6E88` | 128 new | eleven colour thresholds and colours, six emitter offsets, then the literals it already owned; the colour counts rest on the zero that ends each of the two ramps; callers pass offset indices 0 to 5 (`func_1516ED68` passes 5), and the space up to the literal leaves no room for a seventh; `0x800A6DF0`-`0x800A6DFF` before them has no reader and stays unassigned |
| `game_169510` | `0x800A4AA0`-`0x800A51C4` | 1,764 new | four default corner colours, 28 render-mode pairs, 92 colour-combiner rows, two effect-kind lists, then the switch table and literals it already owned; the last render-mode pair is counted by position, as no code is shown to reach it |
| `light` | `0x800A6690`-`0x800A6AD4` | 899 new | two strings, presets of the light effects, ten sound ids, two offsets, then the switch tables it already owned |
| `game_17CAF0` | `0x800A5FE0`-`0x800A6030` | 15 new | five colours, then the literals it already owned |
| `game_FB600` | `0x800A07F0`-`0x800A0804` | 12 new | one object-space point, then the literals it already owned |
| `game_10E510` | `0x800A0FE0`-`0x800A1028` | 50 new | object ids of two placed objects and two points for each, then the literals it already owned |
| `colourframebuffer` | `0x800A6540`-`0x800A6684` | 286 new | ten strings, a one-entry texture list, then the literals it already owned |
| `game_C2350` | `0x8009DEB0`-`0x8009DEC4` | 16 new | four tables by texel size, then the literals it already owned; the count of four rests on the four `G_IM_SIZ_*` values and the exact fit, as no reader checks the index; `game_215960` also reads them |
| `game_20A290` | `0x800AB550`-`0x800AB568` | 8 new | one texture id and its scale, then the literals it already owned |
| `game_6B320` | `0x80098890`-`0x80098930` | 130 new | parents of 31, 27 and 45 body parts, three part masks, three part counts, then the literals it already owned; the number of masks rests on the three that code names and the exact fit, as script data can also give the index |
| `game_A28B0` | `0x8009A120`-`0x8009A210` | 25 new | a script of five commands, then the literals it already owned; its end rests on the last command, which restarts the script |
| `game_122B60` | `0x800A1B00`-`0x800A1B70` | 60 new | five joint-space points, then the literals it already owned; `0x800A1B30` is read only by `game_123960` and is in this object by alignment: the literal directly after it, `0x800A1B3C`, which `func_150F56B0` loads, does not start on a 16-byte address (see below) |
| `game_1AC2F0` | `0x800A7260`-`0x800A72C4` | 32 new | two effect-level limits, each with four entries by the last player number, then the literals it already owned; `0x800A7250`-`0x800A725D` before them is read only by `game_1AB530`, which defines it (class (a4)) |
| `game_1EBD00` | `0x800AA8B0`-`0x800AA8E0` | 43 new | three shades and ten sprite kinds, then the literals it already owned; `0x800AA8B4` is read only by `game_1EC390` and is in this object by alignment: it does not start on a 16-byte address, so it is in the same object as the shades directly before it (see below) |
| `game_129EE0` | `0x800A1EE0`-`0x800A1F30` | 52 new | direction base and range of three regions, four corner colours, then the literals it already owned; `0x800A1EEC` is read only by `game_12A460` and is in this object by alignment: it does not start on a 16-byte address, so it is in the same object as the directions directly before it (see below) |
| `game_1861B0` | `0x800A6200`-`0x800A63A4` | 416 new | 28 state-change rules, five callback lists, one emitter preset, then the literals it already owned; `0x800A636C` is read only by `game_1865D0` and is in this object by alignment: it does not start on a 16-byte address, so it is in the same object as the last callback list, `0x800A6350`, directly before it (see below) |
| `game_2062D0` | `0x800AB320`-`0x800AB4F8` | 267 new | five tables by material number, fifteen lists of texture numbers, an up vector, then the literals it already owned; the count of 13 materials rests on three 13-entry callback tables with the same index and on the spacing; `0x800AB310`-`0x800AB31C` before them, a 13-byte table that only `game_1BDC20` and `game_1DD500` read, is in `game_data_800AB310.c` ([GAME data files](game_data_files.md)) |
| `game_77BE0` | `0x80099140`-`0x80099204` | 104 new | three values for each of 20 ground materials, 16 strafe angles, six sound ids, then the literals it already owned; the 20 rows rest on the start of the next table, as the index mask allows 32; `0x8009917C` is read only by `game_79F10` and `0x8009919C` only by `game_80B80`, and both are in this object by alignment: neither starts on a 16-byte address, so the first is in the same object as the ground table directly before it and the second in the same object as the first (see below); of the 128 bytes before them, `0x800990C0`-`0x800990FF` is in `game_data_800990C0.c` ([GAME data files](game_data_files.md)) and `0x80099100`-`0x8009913F` has no reader and stays unassigned |
| `game_203E20` | `0x800AB250`-`0x800AB278` | 9 new | two strings, then the literals it already owned; `0x800AB254` is read only by `game_204310` and is in this object by alignment: it does not start on a 16-byte address, so it is in the same object as the string directly before it (see below) |
| `game_130B40` | `0x800A2350`-`0x800A236C` | 8 new | one model id and its scale, then the literals it already owned |
| `game_FBBF0` | `0x800A0810`-`0x800A082C` | 16 new | eight script keys, a script key and two attack settings for two actor types, two bytes no code reads, then the literals it already owned |
| `game_36680` | `0x80095B60`-`0x80095BDC` | 22 new | six byte tables by light-handler slot, then the literals it already owned |
| `game_EC420` | `0x800A0100`-`0x800A01B4` | 16 new | one model id and its scale, two more scales, then the literals it already owned; the 32 bytes before them, `0x800A00E0`-`0x800A00FF`, have no reader and stay unassigned |
| `game_1C1150` | `0x800A8210`-`0x800A870C` | 70 new | three effect names, then the literals it already owned |
| `game_F15D0` | `0x800A0340`-`0x800A03E4` | 107 new | four ids, three points and their joints, four points and their joint arguments, then the literals it already owned |
| `game_11C2B0` | `0x800A15F0`-`0x800A1824` | 540 new | points, joints and part bits of effects on the two sides of an actor, then the literals it already owned; `0x800A1620` is read only by `game_11CC60` and the nine tables from `0x800A1640` to `0x800A1811` only by `game_11D830`; `0x800A1620` and `0x800A1810` are in this object by alignment and the others by enclosure: `func_150EF38C` reads `0x800A15F0` before them and loads the literal `0x800A181C` after them (see below); the previous unit's literals end directly before `0x800A15F0`, its code is padded there and no unit links between the two, so the first table cannot belong to an earlier unit's object; several of the tables start on 16-byte addresses, so an object that holds only data, from `0x800A15F0` to at most `0x800A180F`, is not excluded; no code reads `0x800A1608`-`0x800A161F`, which is in the object by the same test, but its type and count (two points) rest on its position and on values like those of its neighbours |
| `game_1FA770` | `0x800AAEE0`-`0x800AAFF0` | 210 new | three trail textures, seven attachment points, seven resource ids, two beam starts, a beam end, two joints, four more points, then the literals it already owned; the count of `0x800AAEE0` (3) rests on the next object's address, as no code bounds its index; the index of `0x800AAF5C` and `0x800AAF80` is 0 or 1 (`func_151D0058` stores its argument, and its only caller `func_15071628` stands at entries 0x55 and 0x56 of `D_80086150` and passes the entry number less 0x55); `0x800AAEE0` is read by `func_151CDE20` and is the unit's own by the order rule: `effects_sight`'s literals end at `0x800AAEDB`, four zero bytes follow, and no unit links between the two; every later table is read only by `game_1FC830`: `0x800AAF90` and `0x800AAF9C` are in this object by alignment with its first literal; `0x800AAEEC` is in the object of `0x800AAEE0` by alignment, and `0x800AAF40`, `0x800AAF5C`, `0x800AAF74`, `0x800AAF80` and `0x800AAF84`, between the two groups, are in this object by enclosure (see below); from `0x800AAEE0` to `0x800AAF8F` this is a weaker case: the reader of `0x800AAEE0`, `func_151CDE20`, and the loader of the first literal `0x800AAFB4`, `func_151CD4C0`, are different functions and `func_151CDE20` starts on a 16-byte address, so a const-only object holding `0x800AAEE0`-`0x800AAF8F` remains possible |
| `game_113D60` | `0x800A12F0`-`0x800A1340` | 5 new | one particle kind and its scale factor, then the literals it already owned; `0x800A12F0` and `0x800A12F4` are read only by `game_115F30` and are in this object by alignment: neither `0x800A12F4` nor the literal `0x800A12F8` directly after it, which `func_150E68B0` loads, starts on a 16-byte address (see below); the tables at `0x800A1190`-`0x800A128F`, which the unit reads, and the table at `0x800A1290` stand before a 16-byte address where another object can begin, and are not defined here |
| `game_6A3D0` | `0x80098860`-`0x80098890` | 39 new | five lists of model numbers, reached through the unit's `D_80084410`, and their lengths; class (a4): `game_6A3D0` is the only unit that uses these bytes, links between `game_68C70` and `game_6B320`, and its whole `.rodata` section fills `0x80098860`-`0x80098890` exactly; `game_6B280` links in the same gap and could in theory own the bytes, and so could `game_6B320`, the next unit, as only three zero bytes follow the table |
| `game_1227F0` | `0x800A1AB0`-`0x800A1B00` | 68 new | 17 object indices; class (a4): `game_1227F0` is the only unit that uses these bytes, links between `game_121A20` and `game_122B60`, and its whole `.rodata` section fills `0x800A1AB0`-`0x800A1B00` exactly; `game_122650`, `game_122760`, `game_1228D0` and `game_122A40` link in the same gap and could in theory own the bytes |
| `game_1AB530` | `0x800A7250`-`0x800A7260` | 14 new | seven sprite sizes for each of two lens flare kinds, of which the reader uses all of the first row and three of the second; class (a4): `game_1AB530` is the only unit that uses these bytes, links between `game_1A89B0` and `game_1AC2F0`, and its whole `.rodata` section fills `0x800A7250`-`0x800A7260` exactly; no other unit links in that gap, but `game_1AC2F0`, the next unit, could in theory own the bytes, as only two zero bytes follow the table and the ROM does not show an object end there |
| `game_205C90` | `0x800AB300`-`0x800AB310` | 4 new | one effect kind, passed as a list of length 1; class (a4): `game_205C90` is the only unit that uses these bytes, links between `game_204660` and `game_2062D0`, and its whole `.rodata` section fills `0x800AB300`-`0x800AB310` exactly; no other unit links in that gap; the 13-byte table at `0x800AB310` stands between this object and `game_2062D0`'s own first table |
| `game_111A00` | `0x800A1070`-`0x800A1170` | 188 new | what a hit throws up on each of 20 surface materials (the index is not checked, and two of the three callers mask it with `0x1F`; the count is the one that fits exactly up to the next table), the size and the particle factor of three impact strengths (the callers pass 0 or 1; three rows are what fits), then every literal, of which `0x800A1128` was an `extern`; the unit is the second object of the former `game_111670` ([boundary](../boundaries/game/game_object_seams.md)) |
| `game_215960` | `0x800ABA90`-`0x800ABB0C` | 72 new | four team colours, four bytes each (the readers take the first three as red, green and blue and loop over the number of teams; the fourth byte, 255 in every row, is not read, and the count of four is the one that fits up to the first string), thirteen score formats and one-character labels written as string literals in ROM order, then the literals it already owned; the unit's own code reads every one, the table starts on a 16-byte address directly after `game_20B0D0`'s last literal |
| `game_1BDC20` | `0x800A8010`-`0x800A8024` | 4 new | one effect kind, which `func_15191B8C` copies to a local and passes as a list of length 1, then the literals it already owned; class (a), the unit's own leading object: the word starts on a 16-byte address after the eight zero bytes that end the object of `game_1BC650`'s literals, the unit's code reads it, and the unit's first literal `0x800A8014`, which `func_15190898` loads, follows it off a 16-byte address, so both are in one object; the count of 1 is the length the reader passes on |
| `game_1D6E80` | `0x800A8F70`-`0x800A9014` | 4 new | the joint numbers of four impact kinds, which `func_151AABC4` indexes with the 0 to 3 its callers pass, then the literals it already owned; class (a), the unit's own leading object: `game_1D6570`'s literals end at `0x800A8F70`, a 16-byte address, the unit's code reads the four bytes, and the unit's first literal `0x800A8F74`, which `func_151A99D0` loads, follows them off a 16-byte address, so both are in one object |
| `game_1CA420` | `0x800A8B80`-`0x800A8CC0` | 320 new | the settings of five particle trail kinds (the count is the highest constant index, 4, and the space up to the next object; `func_1519E464` passes an index from effect data); class (a4): `game_1CA420` is the only unit that uses these bytes, links between `effects/characterflamethrower` and `game_1CBE20`, and its whole `.rodata` section fills `0x800A8B80`-`0x800A8CC0` exactly; no other unit links in that gap, but `game_1CBE20`, the next unit, could in theory own the bytes, as no zero bytes follow the table and the ROM does not show an object end there |
| `game_1897A0` | `0x800A64A0`-`0x800A6520` | 128 new | the settings of two emitter kinds, of which the first is all zero (`func_1515D088` creates the effect only for selector 0 or 1); class (a4): `game_1897A0` is the only unit that uses these bytes, links between `game_188440` and `game_18A8F0`, and its whole `.rodata` section fills `0x800A64A0`-`0x800A6520` exactly; `game_188F90` and `game_1890A0` link in the same gap and could in theory own the bytes, and so could `game_18A8F0`, the next unit, as no zero bytes follow the table; the 40 bytes at `0x800A6470` before it, a copy of the colours at `0x800A4AA0` that no code reads, end with eight zero bytes on a 16-byte address and stay unassigned |
| `game_1FFF60` | `0x800AB140`-`0x800AB170` | 44 new | the point set resource id of each of 20 character models (the count is the highest model number that reaches the reader, 19, and the space up to the next object; no caller passes 19 as a constant: `func_1518F5D0` of `game_1BC650` passes the `model` member of the fire record it copied, and the 19 records that `D_8008D630` points at hold the numbers 0 to 5 and 7 to 19, while `game_E2880` passes 6) and one effect kind, copied to a local and passed as a list of length 1; class (a4): `game_1FFF60` is the only unit that uses these bytes, links between `game_1FF760` and `game_200930`, and its whole `.rodata` section fills `0x800AB140`-`0x800AB170` exactly; `game_1FFB70` links in the same gap and could in theory own the bytes, and so could `game_200930`, the next unit, as only four zero bytes follow |
| `game_182140` | `0x800A6030`-`0x800A6040` | 16 new | two copies of a pair of effect kinds, each copied whole to a local of one function, in the order of the two functions; class (a4): `game_182140` is the only unit that uses these bytes, links between `game_17CAF0` and `game_183640`, and its whole `.rodata` section fills `0x800A6030`-`0x800A6040` exactly; `game_182C30` links in the same gap and could in theory own the bytes, and so could `game_183640`, the next unit, as no zero bytes follow |
| `game_1D2480` | `0x800A8D70`-`0x800A8D80` | 4 new | one effect kind, copied to a local and passed as a list of length 1; class (a4): `game_1D2480` is the only unit that uses these bytes, links between `game_1D0840` and `game_1D2B10`, and its whole `.rodata` section fills `0x800A8D70`-`0x800A8D80` exactly; no other unit links in that gap |
| `game_3CE80` | `0x80096320`-`0x800963A0` | 120 new | the upper and lower end of five hanging lines, each copied whole into a request (the fourth is copied and not passed on); class (a4): `game_3CE80` is the only unit that uses these bytes, links between `game_3C740` and `game_3DF10`, and its whole `.rodata` section fills `0x80096320`-`0x800963A0` exactly, up to the table of `game_3D5C0`; `game_3D2E0` links between this unit and `game_3D5C0` and could in theory own the bytes |
| `game_3D5C0` | `0x800963A0`-`0x80096430` | 144 new | the upper and lower end of six hanging lines (the reader's loop bound); class (a4): `game_3D5C0` is the only unit that uses these bytes, links between `game_3C740` and `game_3DF10` after `game_3CE80`, whose table ends with eight zero bytes at `0x800963A0`, and its whole `.rodata` section fills `0x800963A0`-`0x80096430` exactly, up to the table of `game_3DC30`; `game_3D2E0`, `game_3D6F0`, `game_3D770`, `game_3D780`, `game_3D9A0`, `game_3DB30`, `game_3DB50`, `game_3DB60` and `game_3DB80` link in the same gap and could in theory own the bytes, and so could `game_3DC30`, as no zero bytes follow the table |
| `game_3DC30` | `0x80096430`-`0x80096450` | 24 new | the upper and lower end of one hanging line; class (a4): `game_3DC30` is the only unit that uses these bytes, links between `game_3C740` and `game_3DF10` after `game_3D5C0`, and its whole `.rodata` section fills `0x80096430`-`0x80096450` exactly; the nine units named in the row above link between `game_3CE80` and this unit and could in theory own the bytes, and so could `game_3D5C0`, whose table ends at `0x80096430` with no zero byte before this one |
| `game_48B10` | `0x80096920`-`0x80096960` | 41 new | the number of colour stops of five vertex groups and four colour ramps of 4, 3, 3 and 2 stops, reached through the unit's `D_80084040` (the ramp lengths are the counts; with a value of 1.0 the reader also takes the stop after the last with a weight of 0); class (a4): `game_48B10` is the only unit that uses these bytes, links between `game_487D0` and `game_48FD0`, and its whole `.rodata` section fills `0x80096920`-`0x80096960` exactly; no other unit links in that gap |
| `game_6CEA0` | `0x80098930`-`0x80098960` | 38 new | three strings of the task list as named arrays: their ROM order is not the order of their use, and the dot is used at three places and stored once; the strings are `const`, and the three functions the unit passes them to (`func_150428D4` and `func_150417AC` of `game_6EA90` and `func_10022EEC`) only read their text and now take it as `const`, so no call casts a string; class (a4): `game_6CEA0` is the only unit that uses these bytes, links between `game_6B320` and `game_6D800`, and its whole `.rodata` section fills `0x80098930`-`0x80098960` exactly; `game_6C960` and `game_6CCB0` link in the same gap and could in theory own the bytes |
| `game_AD6B0` | `0x8009BD10`-`0x8009BD30` | 20 new | a cycle of five values (the reader wraps the index at 5); class (a4): `game_AD6B0` is the only unit that uses these bytes, links between `game_AC030` and `game_AE1D0`, and its whole `.rodata` section fills `0x8009BD10`-`0x8009BD30` exactly; `game_AD9B0` links in the same gap and could in theory own the bytes |
| `game_E1280` | `0x8009FBF0`-`0x8009FC20` | 36 new | one trail preset (the reader does not bound the row; one is what fits before the twelve zero bytes that end the object); class (a4): `game_E1280` is the only unit that uses these bytes, links between `effects/pipeexplode` and `game_E2880`, and its whole `.rodata` section fills `0x8009FBF0`-`0x8009FC20` exactly; `game_E0F60` links in the same gap, but its own point and literals stand at `0x8009FBC0`-`0x8009FBE4` and end with twelve zero bytes on a 16-byte address, so its object ends before this table; that point and those literals are not placed yet |
| `game_10B7D0` | `0x800A0D00`-`0x800A0D58` | 72 new | two particle kinds, from which `func_150DE7C0` of `game_10BC70` picks one at random after copying both to a local, and two lists of eight ids, of which `func_150DEC28` of `game_10C090` passes the low byte of one entry each (the list length of eight is the space up to the next object; the reader has no bound), then the literals it already owned; class (a3): this unit reads none of the three tables, and they are in its object by alignment: neither `0x800A0D08`, `0x800A0D28` nor the unit's first literal `0x800A0D48`, which `func_150DE6D8` loads, starts on a 16-byte address (see below); the tables start on the 16-byte address `0x800A0D00` after the eight zero bytes that end `game_10A350`'s object; the literals of `game_10BC70` follow this unit's at `0x800A0D58` off a 16-byte address, which shows `game_10B7D0` and `game_10BC70` as parts of one original object; for `game_10C090` only its reading of the two lists speaks, so the three units are read as one original object, of which the part `game_10B7D0` with `game_10BC70` is shown, and the tables are those of its later parts. `D_800A0D00` has the type `Game10BC70Pair` that its reader copies, now in `include/game_objects.h`; `func_150DEC28` of `game_10C090` keeps a copy local with a `RULE-EXCEPTION` note (`MATCH-PENDING`) |
| `game_64120` | `0x80097D90`-`0x800986F0` | 1,193 new | the look-at tables: 24 lists of animation ids reached through the unit's `D_80084380`, the group of each of 187 model types, the 24 list lengths, 13 rows of yaw and pitch limits (six floats each; the typedef had four of them as bytes) and 11 rows of turn rates, then the switch tables and literals it already owned; the unit's own code reads every table. Counts that rest on fit: 187 is the number of model types, as in the per-type tables of `globals.h`, since the index is an unchecked byte (the last non-zero byte is index 179, and at most 188 bytes fit); the 13 limit rows and 11 rate rows are the largest row a caller passes (12 and 10) plus one, and each ends exactly where the next object starts. The list at `0x80097F74` holds eleven ids by fit and its length byte says ten, so the eleventh is stored and never compared; the zero halfword after it, at `0x80097F8A`, is taken as padding and could be a twelfth. The literal `0x80098250`, which `func_15036C70` loads through an `extern`, follows the tables and is not defined here; twelve zero bytes at `0x80097D84` end the object before; all tables stand directly before the unit's first literal, so the unit may be one object; it keeps a split layout because of its literal pieces |
| `blood` | `0x800A3C30`-`0x800A49B8` | 1,497 new | two runs of tables of the fragment and burst effects, the two strings of `func_15135670` between them, then the switch tables and literals it already owned; the unit's own code reads every one (`game_1028F0` also reads the id lists and their lengths). `0x800A3C30`-`0x800A3FB4`: 15 fragment scales, 20 lists of fragment model ids reached through the unit's `D_80089A20`, their 20 lengths and 20 variants, indexed by the profile number of `func_15134070`. `0x800A4118`-`0x800A4350`, in the order of the functions that read them: model ids and part masks of `func_15138424`, and for six burst functions the masks of the parts that stay on, two lists of model ids and the joint-space points, with a four-entry sound lookup and two short id and scale lists between them. Not defined: the 20 fragment profiles at `0x800A3FD8`-`0x800A4118`, which stand between the runs, after the strings. The profiles stay an `extern` because eight of their elements are named by symbols of their own (`D_800A3FF8` and seven more) that matched code compares with `&D_800A3FD8[i]`; spelled as elements of the array, IDO shares the base address and `func_15136C3C` and `func_15138120` change; the two strings, `"power"` and `"../Effects/Blood/blood.c"` (36 bytes at `0x800A3FB4`), are string literals of `func_15135670` in a plain range of their own between the two runs; a string literal is refused only where its address falls inside a `const` range. Count that rests on fit: the 15 scales are the space up to the first id list, all 1.0; the readers pass at most 12. The length of every other table is a loop bound, a list length from `D_800A3F14` or the range of a random index. 38 literal words between the unit's pieces are loaded through `extern f32` and are not defined; all tables, with the strings and profiles between the two runs, stand directly before the unit's first switch table, so the unit may be one object; it keeps a split layout because of its literal pieces |
| `game_20B0D0` | `0x800AB570`-`0x800ABA90` | 948 new | three runs of tables of the multiplayer menus, then the strings, switch tables and literals it already owned; the unit's own code reads every table (`game_BC510` also reads the team colours). `0x800AB570`-`0x800AB7D4`: page order, 22 playable characters, ten team colours, the option menu script, 13 rule sets, five team layouts, two rows of player limits, ten match flag words and two lists of ten flags, two lists of six selections. `0x800AB804`: the number of scenes in each of nine chapters. `0x800AB908`-`0x800AB960`: six and eight camera travel sounds and four character positions. The five symbols `D_800AB690` to `D_800AB694` were members of the first rule set and are now read as members of `D_800AB68C[rules]`. The 55 format strings at `0x800AB7D4`-`0x800AB804`, `0x800AB810`-`0x800AB89C` and `0x800AB8CC`-`0x800AB908` (248 bytes), which this unit's functions pass to the text routines, are string literals in the calls, in function order, like the eleven at `0x800AB89C` that were literals before; each run has a plain range of its own, since a string literal is refused only inside a `const` range. Counts that rest on the stored values or on fit and not on a reader's bound: the page order has ten entries, a permutation of 0 to 9, and the readers reach eight; the colours are ten rows because the colour numbers in the team layouts run 0 to 9; the menu script is 61 bytes because walking it with the option maxima of `D_8008FE84` ends there; 13 rule sets is the sum of `D_8008FE9C`; the team layouts are five and the selections six because the rule sets name no higher row, and each table ends exactly where the next starts; the three ten-entry tables are indexed by a rule-set member that runs 0 to 9. The other counts are bounds in the code. Three literal words at `0x800ABA2C` are loaded through `extern f32` and are not defined; all tables and strings, defined or not, are one block `0x800AB570`-`0x800AB960` directly before the unit's first switch table, so the unit may be one object; it keeps a split layout because of its literal pieces |
| `game_981E0` | `0x80099AD8`-`0x8009A114` | 346 new | where each of 19 thrown or fired objects leaves its joint (the largest row a caller passes is 18, and the rows end exactly at the next object), three pairs of ray ends, four joint numbers, the initialiser of a `const u8[4]` local of `func_150718E4` (the ROM copies it to the stack as one word and reads a byte of the copy by a random index of 0 to 3), one joint-space point, three more of which one is picked, six debris models and their sizes (the count the reader passes), then the name `mvmt_imp_set_up_smoke` as a string literal of `func_15074E04`, then the switch tables and literals it already owned; the unit's own code reads every one. Not defined: the unit's five tables before them at `0x80099A30`-`0x80099AD8`. `func_1506B3B8` reads the turn table `0x80099A3C` through the address of the table before it (`D_80099A30[index + 12]`) and through two symbols for single elements, and `game_AEB40` compares `&D_80099AC4[arg2]` with a symbol for element 13; spelled as elements of the arrays, IDO shares the base address and the code of `func_1506B3B8` and of `game_AEB40` changes, so the three tables stay `extern`, and the two eight-entry tables between them stay out with them so that the unit keeps one `const` range. `0x80099A3C` is also read by `game_83300` and `game_A28B0`. 56 literal words (`0x80099C34`-`0x80099C4C`, three groups between the unit's pieces and 32 words after its last switch table) are loaded through `extern f32` and are not defined; all tables stand directly before the unit's first literal, so the unit may be one object; it keeps a split layout because of its literal pieces |
| `game_16EE20` | `0x800A5200`-`0x800A56CC` | 444 new | two runs, then the switch tables and literals it already owned. `0x800A5200`: six ids, which `func_151420F8` copies whole and passes on with a count of 6; they stand directly before the unit's first switch table. `0x800A5480`-`0x800A5624`: a zero vector and the height of a quarter circle in 102 steps, which `func_15145A0C` reads. Only other units read the zero vector (39 of them copy or pass it); it is in this object by alignment: the table after it, `0x800A548C`, which the unit reads, does not start on a 16-byte address, and neither does the literal `0x800A5624` after the table, which `func_15142A80` loads. The count of 102 rests on fit: the one caller (`effects_sight`) passes products from 0 to 1 and so reaches element 100; the 102nd word, 0.0, is the last before the literal, and a float table leaves no room for padding. 16 literal words (`0x800A5470`, `0x800A5474`, `0x800A5624`, `0x800A5628`, three groups of one, three and four words between the unit's pieces, of which `0x800A5644` is the first, and four words after its last literal piece) are loaded through `extern f32` and are not defined. Eight zero bytes at `0x800A5478` reach a 16-byte address and end an object before the zero vector; the unit has a split layout and holds more than one original object; the boundary is not known |
| `effects_sight` | `0x800AAC30`-`0x800AAEDC` | 324 new | two runs, then the switch table and literals it already owned; the unit's own code reads every table. `0x800AAC30`: two sound ids for the actor a beam hits, picked by a flag that is 0 or 1; they stand directly before the unit's first literal. `0x800AAC80`-`0x800AADBC`: the parameters of five sight overlays that `func_151C9F38` builds (its callers pass sights 0 to 4, and every table ends exactly where the next starts): one colour, two colours per sight, depth, size and position per sight, and two tables with a value per sight and display state. The four symbols `D_800AAD84`, `D_800AAD8C`, `D_800AADAC` and `D_800AADB4` were rows 3 and 4 of the last two tables and are now read as such. 13 literal words (`0x800AAC38`, `0x800AAC3C`, `0x800AAC7C` directly before the second run, three groups of two, one and five words between the unit's pieces, among them `0x800AAE88`, and two words after its last literal piece) are loaded through `extern f32` and are not defined; the unit has a split layout and holds more than one original object; the boundary is not known |
| `game_F9430` | `0x800A0640`-`0x800A06FC` | 132 new | three ground spray emitters of 44 bytes, which `func_150CBF80` selects by the 0, 1 or 2 that `game_981E0` passes, then the literals it already owned; the unit's own code reads every member, and the three rows end exactly at the unit's first literal; the table starts on a 16-byte address after the twelve zero bytes that end the object `game_F8590` reads. The typedef named its three alignment gaps as byte members; they are gone, and the layout is the same. Nine literal words (`0x800A06CC` and eight after the unit's last literal piece) are loaded through `extern f32` and are not defined, nor are the literals of `game_F5D80` and the two points and literals of `game_F8590` at `0x800A05AC`-`0x800A0634`, which are those units' own; all tables stand directly before the unit's first literal, so the unit may be one object; it keeps a split layout because of its literal pieces |
| `camera_camera` | `0x800A34B0`-`0x800A35B0` | 32 new | target distance and default height of four distance presets, which `func_15124B18` reads by `Camera.distancePreset`, then the literals it already owned. The count of four rests on fit: the presets in use are 1 to 3, the index has no check, and the eight words fill the space from the 16-byte address after the twelve zero bytes that end the object `game_14F8F0` reads up to the unit's first literal; `func_15124B18` turns preset 0 into 4 and then reads a fifth row, which is the unit's first two literals (`0x800A34D0`, loaded by `func_15122AE0`, and `0x800A34D4`, by `func_15122C5C`), so the table does not reach there. 38 literal words (`0x800A34D0`-`0x800A352C`, two groups between the unit's pieces and four words after its last literal piece) are loaded through `extern f32` and are not defined, nor are the 20 literals of `game_14EE80`, `game_14F130`, `game_14F580` and `game_14F8F0` at `0x800A3430`-`0x800A34A4`, which are those units' own; all tables stand directly before the unit's first literal, so the unit may be one object; it keeps a split layout because of its literal pieces |
| `game_F5D80` | `0x800A0500`-`0x800A05AC` | 40 new | the cross-section of the ring effect, five (along, lift) pairs of `f32`, which `func_150C8DB8` scales by the effect's size, then the literals it already owned. The unit reaches the pairs through its own `D_80088820 = { 5, D_800A0500 }` in `.data`; the count is that record's first word, which bounds both reading loops, and the 40 bytes start on the 16-byte address after `game_F5BE0`'s last literal. The record's pointer member stays `u8 *` (the function indexes the pairs as bytes, see its note), so the initialiser carries a `(u8 *)` cast. 25 literal words of this unit are loaded through `extern f32` and are not defined (`0x800A0528`, between the table and the first literal piece, twelve at `0x800A0570`-`0x800A059C` and twelve at `0x800A05AC`-`0x800A05D8`), nor are the fifteen of `game_F8590` at `0x800A05F8`-`0x800A0630`; `game_F8590`'s two points at `0x800A05E0` and `0x800A05EC` (24 bytes after a zero word, on a 16-byte address) are that unit's own and are not defined here; the table stands before the unit's first literal with one of its own literal words between, so the unit may be one object; it keeps a split layout because of its literal pieces |
| `game_83300` | `0x80099420`-`0x80099698` | 24 new | three tables, then the switch table and literals it already owned; the unit's own code reads every table. `0x80099420`: the run time of four animations of character `0x92` as `u16`, which `func_1505E0C4` reads by the animation id less 20 (the reader had named the address 40 bytes below, inside `game_80B80`'s switch table; written as an index less 20 it compiles to the same code). The count of four rests on fit and on the animation records of [us_residual_animation_clips.md](us_residual_animation_clips.md), which name ids 20 to 23: the index has no check, and the four entries fill the space from the 16-byte address after `game_80B80`'s last literal to the next table. `0x80099428`: a list of animation ids as `u16`, ended by 0, which `func_1505F298` hands to the sound callback `D_1000EFB4`; the callback walks it to the 0, so its two entries are read whole. `0x8009942C`: the eye texture of each of three blink steps of character `0x5B`, which `func_15061B4C` reads by `blinkCode`; `game_58F80` keeps a step at 0 to 2, and the three words end exactly at the unit's first literal. 45 literal words (`0x80099440`-`0x80099484`, `0x800994A8`-`0x800994D8`, `0x8009950C`-`0x8009953C` and `0x80099690`, between the unit's pieces) are loaded through `extern f32` and are not defined; all tables stand directly before the unit's first literal, so the unit may be one object; it keeps a split layout because of its literal pieces |
| `game_121A20` | `0x800A19F0`-`0x800A1AAC` | 114 new | the particle kinds (`u16`) and their scales (`f32`) of the two rows of the unit's own `D_80088B20` in `.data`, three and sixteen choices, then the literals it already owned. `func_150F4DEC` here and `func_150FAAEC` of `game_127060` pick an index below the row's count, which is the row's first byte, so every entry is reachable and the counts are the rows' own; the four tables run from a 16-byte address exactly to the unit's first literal, with the two alignment bytes after the first list. `ParticleChoices` now has `const` pointers; both readers keep their code. Not defined: the three floats 6, 0, 59 and a zero word at `0x800A19E0` (16 bytes), which only `game_200930` reaches, through its pointer list `D_8008FC8C`; they start on a 16-byte address after eight zero bytes and the unit's tables start on the next one, so neither the alignment nor the enclosure test ties them to this unit. The two `f64` literals at `0x800A1A88` and `0x800A1A90`, between the unit's pieces, are loaded through `extern f64` and are not defined; all tables stand directly before the unit's first literal, so the unit may be one object; it keeps a split layout because of its literal pieces |

## Which object a table that the unit does not read belongs to

Some tables are read only by another unit. Position alone does not give such a
table to the unit whose literals follow it. Two facts about the compiler and
the linker turn position into proof in part of the cases; both were tested
with scratch sources compiled with the project flags.

1. Inside one object the `const` objects follow each other on their own
   alignment, with no padding to 16 bytes between them. A source with
   `const f32 a[3]`, `const f32 b[3]`, `const u8 c[5]`, `const f32 d[3]`, three
   functions and one float literal gives `.rodata` offsets `0x0`, `0xC`, `0x18`,
   `0x20` and the literal at `0x2C`; its functions start at `.text` offsets `0x0`,
   `0x28` and `0x3C`.
2. Every object's `.text` and `.rodata` are 16-byte aligned sections, padded to a
   multiple of 16 (`0x60` and `0x30` for that source). Linked after it, a
   second object with one `const f32 e[3]` and one function starts both
   sections on the next 16-byte address (`e` at `0x30`, the function at `0x60`).

Does the GAME image keep that alignment? An earlier page,
[game_rodata_word_packing.md](game_rodata_word_packing.md), saw that 70 mapped
units' `.rodata` starts off a 16-byte address and read it as packing by a later
build step. The code decides between the two readings. An object's `.text` is
padded to 16 bytes as well, so zero words after a unit's last function (past
the delay slot of its last `jr $ra`) mark an object end in the code.
`python3 scripts/game_unit_padding.py` takes the pairs of units that are
adjacent in link order, both with placed `.rodata` and no unassigned non-zero
bytes between them, and counts where the second unit's `.rodata` starts:

| Code between the two units | on a 16-byte address | directly after the first, off a 16-byte address | after zero bytes, off a 16-byte address |
| --- | ---: | ---: | ---: |
| padded (one or more zero words) | 113 | 0 | 1 |
| not padded | 42 | 42 | 0 |

The one padded pair off a boundary is `game_6EA90`, `game_70200`: `game_70200`'s
`.rodata` is placed from `0x80098B98`, but its code also reads the two zero
words at `0x80098B90`, so its object starts on the 16-byte address too. (The
pair `game_DB750`, `game_DBA60` is not counted: the reference has no code file
under `game_DB750`'s own offset.) Under 4-byte packing a padded pair would
start on a 16-byte address one time in four; all of them do. So the data keeps
the compiler's alignment, and the 42 pairs that follow each other off a
16-byte address, with no padding in the code either, are one original object
mapped as two units. The trimming step stays necessary for those units,
because each is compiled alone here.

So an original object can begin only on a 16-byte address, in the code and in
the data, and the objects stand in the same order in both. From that:

- **Alignment.** A data object that does not start on a 16-byte address is in
  the same original object as the data object directly before it. A table
  read only by another unit therefore belongs with a table or literal that
  the unit's own code reads when such steps join the two: going up in
  address, no object after the lower one, up to and including the higher one,
  starts on a 16-byte address. The lower one may itself start on one.
- **Enclosure.** Data that stands between two pieces of one original object
  is in that object. A literal is always in the object of the function that
  loads it, so a table between an object's own table and that object's
  literals is in the object.

The gap in the second test: "code of the unit reads both sides" does not
prove that the two sides are in one original object. A mapped unit can hold
two original objects, and a function can read a table that another object
defines. The test needs the lower side to be the object's own. That holds by
the alignment test, or by the order rule at the top of this page when two
more facts rule out an earlier object: directly before the lower table stand
the previous unit's own literals or an object end, so it is not the tail of
that object; and no unit without literals of its own links between that unit
and this one, so no other object can stand there. What then remains possible
is an object that holds only data. Where a unit without literals does link
between (`game_113D60`, `game_127060`), the test fails and the tables between
are not given to the unit; two of them, at `0x800A1290` and `0x800A1D30`, are in
[data-only files](game_data_files.md). Where neither test applies, ownership rests on
position alone. Such a table is not given to
the unit; if another unit reads it, it gets a typed data-only file marked
"original file unknown".

**Only reader (class (a4)).** A table can also stand alone between two placed
literal pools, next to no other data of its reader. It is given to that
reader when three things hold: no other unit's code or pointer table uses the
bytes; the run starts on a 16-byte address and the reader's own whole compiled
`.rodata`, padded to 16 bytes by the compiler, fills it exactly up to the next
object, with nothing trimmed; and the reader links between the two pools. This
is weaker than the two tests above: it does not exclude that another unit
linked in the same gap, or an object that holds only data, defined the bytes,
or, where fewer than eight zero bytes follow the table, the unit whose pool
comes next. Each row names the units that remain possible.

Tables in this page's list that only another unit reads:

| Unit | Table | Read by | Test |
| --- | --- | --- | --- |
| `game_12B7D0` | `0x800A1FB0`, `0x800A1FBC` | `game_981E0` | alignment: `0x800A1FBC` and `0x800A1FC8` do not start on a 16-byte address, and `func_150FE49C` reads `0x800A1FC8` |
| `game_12CCF0` | `0x800A2148`, `0x800A2154` | `game_981E0` | alignment: neither starts on a 16-byte address, so both are in the same object as `0x800A213C`, which `func_150FF840` reads. Enclosure agrees: `func_150FFD84` reads `0x800A2160` after them, and no function of the unit after `func_150FF840` starts on a 16-byte address |
| `game_122B60` | `0x800A1B30` | `game_123960` | alignment: the literal `0x800A1B3C` directly after it, loaded by `func_150F56B0`, does not start on a 16-byte address |
| `game_1EBD00` | `0x800AA8B4` | `game_1EC390` | alignment: it does not start on a 16-byte address; `func_151BE850` reads `0x800AA8B0` before it and the literal `0x800AA8DC` after it |
| `game_129EE0` | `0x800A1EEC` | `game_12A460` | alignment: it does not start on a 16-byte address; `func_150FCBC0` reads `0x800A1EE0` before it and the literal `0x800A1F14` after it |
| `game_1861B0` | `0x800A636C` | `game_1865D0` | alignment: it does not start on a 16-byte address, so it is in the object of `0x800A6350`, which `func_15158D2C` reaches through the unit's own `D_8008B02C[4]`. The unit's literal `0x800A63A0` starts on a 16-byte address, so nothing ties the table to it |
| `game_203E20` | `0x800AB254` | `game_204310` | alignment: it does not start on a 16-byte address; `func_151D6BFC` reads `0x800AB250` before it |
| `game_77BE0` | `0x8009917C`, `0x8009919C` | `game_79F10`, `game_80B80` | alignment: neither starts on a 16-byte address; `func_1504BA38` reads `0x80099140` before them and `func_1504A730` the literal `0x800991A8` after them |
| `game_113D60` | `0x800A12F0`, `0x800A12F4` | `game_115F30` | alignment: neither `0x800A12F4` nor the literal `0x800A12F8` directly after it, which `func_150E68B0` loads, starts on a 16-byte address, so both tables are in the object of that literal |
| `game_11C2B0` | `0x800A1620` | `game_11CC60` | alignment: `0x800A1638` and `0x800A163C` after it do not start on a 16-byte address, and `func_150EEE00` and `func_150EF38C` read both. Enclosure agrees: `func_150EF38C` reads `0x800A15F0` before it and loads the literals `0x800A181C` and `0x800A1820` after it |
| `game_11C2B0` | `0x800A1640`, `0x800A1658`, `0x800A1670`, `0x800A1674`, `0x800A1680`, `0x800A168C`, `0x800A174C`, `0x800A180C` | `game_11D830` | enclosure: `func_150EF38C` reads `0x800A15F0`, `0x800A1638` and `0x800A163C` before them and loads the literals `0x800A181C` and `0x800A1820` after them. `0x800A15F0` is the unit's own by the order rule: the literals of `game_11A680`, the unit linked directly before, end at `0x800A15EF`, and one zero word pads its code, so this unit's object starts there. `0x800A1640`, `0x800A1670` and `0x800A1680` start on 16-byte addresses, so an object that holds only data, from `0x800A15F0` to at most `0x800A180F`, is not excluded |
| `game_11C2B0` | `0x800A1810` | `game_11D830` | alignment: the literal `0x800A1814` directly after it, loaded by `func_150EEF80`, does not start on a 16-byte address |
| `game_1FA770` | `0x800AAEEC` | `game_1FC830` | alignment: it does not start on a 16-byte address, so it is in the same object as `0x800AAEE0`, which `func_151CDE20` reads. It shares the caveat of the next row |
| `game_1FA770` | `0x800AAF40`, `0x800AAF5C`, `0x800AAF74`, `0x800AAF80`, `0x800AAF84` | `game_1FC830` | enclosure, a weaker case: they stand between `0x800AAEE0`, read by `func_151CDE20`, and the literal `0x800AAFB4`, loaded by `func_151CD4C0`. The two functions differ and `func_151CDE20` starts on a 16-byte address, so an object that holds only data, from `0x800AAEE0` to `0x800AAF3F`, `0x800AAF7F` or `0x800AAF8F`, remains possible. `0x800AAEE0` is the unit's own by the order rule: `effects_sight`'s literals end at `0x800AAEDB`, three zero words pad its code, and no unit links between the two |
| `game_1FA770` | `0x800AAF90`, `0x800AAF9C` | `game_1FC830` | alignment: neither `0x800AAF9C` nor the literal `0x800AAFB4`, which `func_151CD4C0` loads, starts on a 16-byte address, so both are in the object of that literal |
| `game_10B7D0` | `0x800A0D00`, `0x800A0D08`, `0x800A0D28` | `game_10BC70` (the first), `game_10C090` | alignment: neither `0x800A0D08`, `0x800A0D28` nor the literal `0x800A0D48` directly after them, which `func_150DE6D8` loads, starts on a 16-byte address, so all three tables are in the object of that literal. The two lists count as one object each: the reader has no bound, and eight words each is what fits |
| `game_16EE20` | `0x800A5480` | 39 units, among them `game_1188E0` and `game_124920` | alignment: `0x800A548C` directly after it, which `func_15145A0C` reads, does not start on a 16-byte address, and neither does the literal `0x800A5624` after that table, which `func_15142A80` loads, so the zero vector is in the object of that literal. It starts on a 16-byte address after the eight zero bytes that end the object of the unit's earlier literals |


`game_AE1D0`: only this unit reads the extent, by code or through its own sphere
list table at `0x80086C60`. `game_AD6B0`'s table ends at `0x8009BD24`, `game_AD9B0`, linked
between, has no reference to the extent, and this
unit's first entry is on the next 16-byte boundary. `func_1508108C` searches 23
(`0x17`) entries, which end where the first sphere list starts. Each list
ends where the next starts, after at most two zero alignment bytes. The counts in
`D_8009CBCC` are the lengths of the lists in `D_80086C60`'s order.
`func_15080D20` loads the degree-to-radian factor at `0x8009CBD8` and
`0x8009CBDC`, one literal per use, and `game_AEB40`'s pool starts at
`0x8009CBE0`.

`game_AC030`: only this unit reads the extent, by code or through its pointer
tables at `0x80086BA0` and `0x80086C24`. The frames end where the first
sequence starts. Each sequence ends with frame 0, and `D_8009BBF0` gives the
length of each byte string. The last length is at `0x8009BBFA`; one alignment
byte precedes the unit's switch table. No code reads `unk_5` of a frame, though some
frames set it. `game_AB760`, linked before, has one literal at `0x8009B8A0`;
the 12 zero bytes after it reach the boundary where the frames start.

`game_1E73B0`: `func_151BA518` and `func_151BC074` read the tables up to
`0x800AA778`, around the unit's two function-scope tables at `0x800AA718`. The
last 64 bytes, `0x800AA778`-`0x800AA7B8`, are read by `game_1E9A30` and
`game_1EB6C0`, but the unit's literals follow at `0x800AA7B8`, so by the order
above they are definitions of this object. They follow function order across the three units,
which suggests one original source file; no merge is proposed here.

`characterflamethrower`: only this unit reads the extent. The strings name its own source
file, `../Effects/CharacterFlameThrower/characterflamethrower.c`.

`game_179F30`: the strings are arguments of `func_1518D1C0` calls in this unit. Four
points precede every string and seven stand between the fifth and the last, where
the source order of the functions that use them puts them.

`game_C9EC0`: the descriptors in this unit's `.data`
([game_unit_data.md](game_unit_data.md), ruling of 2026-12-23) are the only
references to the extent. Defining the lists in address order and then the
descriptors, whose names are string literals, compiles to the 3,156 ROM bytes,
which is consistent with lists, names and descriptors being one object. It lies between `game_C98F0`'s
switch table and `game_CA630`'s first literal, and only `game_C9EC0` links
between them; it is also the only reader of the descriptors. No descriptor
names the lists at `0x8009E5F0` and `0x8009E614`; each holds `{62, 0xFFFF}`.
