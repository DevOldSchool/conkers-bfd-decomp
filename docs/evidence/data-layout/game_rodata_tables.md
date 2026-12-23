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
