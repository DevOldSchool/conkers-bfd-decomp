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
object. The absence of such a gap proves nothing: some objects are packed on
4-byte boundaries ([game_rodata_word_packing.md](game_rodata_word_packing.md)).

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
| `game_1AC2F0` | `0x800A7260`-`0x800A72C4` | 32 new | two effect-level limits, each with four entries by the last player number, then the literals it already owned; `0x800A7250`-`0x800A725D` before them is read only by `game_1AB530` and stays unassigned, as the ROM does not show whether an object ends there |
| `game_2062D0` | `0x800AB320`-`0x800AB4F8` | 267 new | five tables by material number, fifteen lists of texture numbers, an up vector, then the literals it already owned; the count of 13 materials rests on three 13-entry callback tables with the same index and on the spacing; `0x800AB310`-`0x800AB31C` before them, a 13-byte table that only `game_1BDC20` and `game_1DD500` read, stays unassigned |
| `game_130B40` | `0x800A2350`-`0x800A236C` | 8 new | one model id and its scale, then the literals it already owned |
| `game_FBBF0` | `0x800A0810`-`0x800A082C` | 16 new | eight script keys, a script key and two attack settings for two actor types, two bytes no code reads, then the literals it already owned |
| `game_36680` | `0x80095B60`-`0x80095BDC` | 22 new | six byte tables by light-handler slot, then the literals it already owned |
| `game_EC420` | `0x800A0100`-`0x800A01B4` | 16 new | one model id and its scale, two more scales, then the literals it already owned; the 32 bytes before them, `0x800A00E0`-`0x800A00FF`, have no reader and stay unassigned |
| `game_1C1150` | `0x800A8210`-`0x800A870C` | 70 new | three effect names, then the literals it already owned |
| `game_F15D0` | `0x800A0340`-`0x800A03E4` | 107 new | four ids, three points and their joints, four points and their joint arguments, then the literals it already owned |

`game_305D0`: `func_15003570` walks `D_80091D20` with `i < 0x1E52` and adds each
size to the ROM address `D_1A37E0`. The assets are packed at byte addresses; for an
odd one the function reads from the even address below it and skips a byte.
The count gives the end, `0x800959C4`; the next 12 bytes are zero up to `game_30E90`'s
first literal at `0x800959D0`. `game_2DF70`, linked before, ends its `.rodata`
with switch tables at `0x80091A50`-`0x80091AEC`, so the table is not its own, and
`game_30E90` reads nothing here. `game_139FC0` also reads the sizes; it links
much later and uses the header's `extern`. `0x80091AF0`-`0x80091D1F` holds two
`s32` tables that only `game_2DF70` reads, but they follow its switch tables, so by
the order above they are not its own. They stay unassigned.

`light`: the two strings are arguments in `func_15160600` and come first in the ROM, so
the tables are defined below that function.

`game_100810`: with `D_800A09C0` defined at the top of the file, or directly above
`func_150D4300`, the code of `func_150D4300` changes. The tables are defined above
`func_150D4AE0`, which reads the two points, and the unit's code equals the ROM.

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
