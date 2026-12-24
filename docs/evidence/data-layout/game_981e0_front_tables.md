# US game_981E0: the five front tables and the names of three elements

Evidence kind: `structural_analysis`. ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`; GAME data base `0x80082B20`.

## The tables

`src/done/game/game_981E0.c` defines five byte tables in front of the ones it
already had. They fill `0x80099A30`-`0x80099AD8`: the first starts on the
16-byte address after `game_97AA0`'s last literal and a zero word, and the
last ends at the unit's `D_80099AD8`.

| Address | Definition | Read by | What fixes the extent |
| --- | --- | --- | --- |
| `0x80099A30` | `const u8 D_80099A30[9]` | `func_1506AD30` | event ids; the loop stops at the 0, the ninth byte. Three alignment bytes follow |
| `0x80099A3C` | `const u8 D_80099A3C[12][10]` | `func_1506B3B8` (row 0), `game_83300`, `game_A28B0` | the readers scale the row by 10; twelve rows fill the bytes up to the next referenced address, so the count of rows rests on fit |
| `0x80099AB4` | `const u8 D_80099AB4[8]` | `func_1506B634` | animation ids; the callers pass 8 and 2 as the bound of the random index |
| `0x80099ABC` | `const u8 D_80099ABC[8]` | `func_1506B634` | as above |
| `0x80099AC4` | `const u8 D_80099AC4[19]` | `func_1506C460`, `game_AEB40` | one byte for each of the 19 objects of `D_80099AD8`, which the same index selects; one alignment byte follows |

Owner: `0x80099A30`, `0x80099AB4` and `0x80099ABC` are read by this unit only
and enclose the turn table; the move numbers stand between the last of them
and the unit's own `D_80099AD8`.

## The names, and the read past the first table

Three elements also have a name of their own. Each is a declaration without a
definition in `include/globals.h`, which the link places at the address in the
name:

| Name | Element | The ROM loads its address at |
| --- | --- | --- |
| `D_80099A3E` | `D_80099A3C[0][2]` | `0x1506B470` |
| `D_80099A43` | `D_80099A3C[0][7]` | `0x1506B454` |
| `D_80099AD1` | `D_80099AC4[13]` | `0x150824A8` (`game_AEB40`) |

`func_1506B3B8` reads row 0 of the turn table four times, and the ROM builds
the address four times: three direct reads with a `lui` each (`0x1506B448`
for column 0, `0x1506B454` for 7, `0x1506B470` for 2) and one indexed read
with another (`0x1506B408`, `0x1506B4C4`, `0x1506B4C8`). The source writes the
indexed read as `D_80099A30[index + 12]`. That names the id list and runs past
its end and its three alignment bytes into row 0 of the turn table; it reads
the element `D_80099A3C[0][index]`.

One object that covers both tables was tried first, because it would need
neither the names nor that subscript. Words of `func_1506B3B8` that differ
from the ROM, relocation fields left out:

| Form | Differing words |
| --- | ---: |
| all four reads as elements of `D_80099A3C` | 56 |
| all four reads as elements of one flat array from `0x80099A30` | 56 |
| all four reads through one `struct { u8 ids[12]; u8 turn[12][10]; }` | 56 |
| only the indexed read as `D_80099A3C[0][index]`, `(&D_80099A3C[0][0])[index]` or `*(D_80099A3C[0] + index)` | 25 each |
| the names and `D_80099A30[index + 12]` | 0 |

With any two of the reads through one symbol the compiler builds the address
once and keeps it in a register. The ROM's code needs a different symbol for
each of the four.

`game_AEB40` compares the address of an element with `D_80099AD1`:
`D_80099AD1 == &D_80099AC4[arg2]`. The ROM loads that address, so
`arg2 == 13`, which compiles to a compare with a constant, is not what the
source had, and `&D_80099AC4[13]` changes the function, again by sharing the
table's address.

The names are a stand-in to replace if a natural form is found that gives the
ROM's address loads. They are the three the code already used; none is added.
The same form is used for `blood`'s fragment profiles
([record](game_blood_fragment_profiles.md)) and nowhere else.

## Check

`scripts/game_element_names.py` lists both tables and the three names;
`tests/test_game_element_names.py` takes each element from the address in the
name and refuses a wrong note or a further name inside a table.

Compared on the compiled objects (2026-12-24): `game_981E0`, `game_83300`,
`game_A28B0` and `game_AEB40` against the ROM's code, and every placed piece of
their data. The unit keeps its split layout of fifteen pieces, because two of
its literal words are still extern reads; its first piece now starts at
`0x80099A30` (`0x204` bytes) and the later ones keep their addresses.
