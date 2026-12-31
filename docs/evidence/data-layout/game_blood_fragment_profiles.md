# US blood: the fragment profile table and the names of eight of its elements

Evidence kind: `structural_analysis`. ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`; GAME data base `0x80082B20`.

## The table

`0x800A3FD8`-`0x800A4118` holds 20 records of 16 bytes (`FragmentProfile`,
`include/game_objects.h`): three `f32` (the origin of the fragments), a `u16`
model selector, a `u8` variant and a zero byte. `func_15134070` of `blood`
maps an actor's model to one of the 20; `blood`'s functions index the table by
that number, and `game_1C1150`, `game_1DD500` and `game_1E2180` read
`gFragmentProfiles[n].variant`. The 320 bytes stand between the two strings of
`func_15135670` (which end at `0x800A3FD8`) and the unit's second run of
tables (`0x800A4118`), so they are enclosed by `blood`'s own objects.

`src/game/effects/blood.c` defines `const FragmentProfile gFragmentProfiles[20]`
after `func_15135670`. With it the compiled object's `.rodata` is `0xD90`
bytes, `0xD88` equal to the ROM at `0x800A3C30`-`0x800A49B8` and eight zero
bytes; the unit has one whole placement and left the split tool.

## The eight names

Eight elements also have a name of their own, the address of the element:

| Name | Element | The ROM loads its address at |
| --- | ---: | --- |
| `gTedizFragments` | 2 | `0x15136DA0`/`0x15136DE4`, `0x15136E54`, `0x15136EF4` |
| `gUgaAndPunkFragments` | 4 | `0x15138730` |
| `gHatVillagerFragments` | 5 | `0x1513873C`/`0x1513881C` |
| `gBonnetVillagerFragments` | 6 | `0x15138824`/`0x151388E8` |
| `gDressZombieFragments` | 8 | `0x15138190` |
| `gSuitZombieFragments` | 9 | `0x151381C4` |
| `gBroadTedizFragments` | 15 | `0x15136E10`, `0x15136E68`, `0x15136F08`, `0x15138534` |
| `gModel171Fragments` | 18 | `0x15136E1C`, `0x15136E74` |

Each is a declaration without a definition (`extern const FragmentProfile
gTedizFragments;` in `include/globals.h`). The link places it at the address
in `config/symbols/game-us.txt`, the start of that element.
The code compares addresses with them: `&gTedizFragments == &gFragmentProfiles[kind]`.

Why the names stay. At each of the fourteen places above the ROM builds the
element's address with a `lui`/`addiu` pair of its own, beside the pair for
the table's base that the indexed operand uses. Written `&gFragmentProfiles[2]` and
so on (all fourteen uses, compiled on 2026-12-24), the compiler keeps the
table's address in a register and adds the element's offset: the unit's code
is `0x7550` bytes where the ROM has `0x7570`, and `func_15136C3C` differs from
`0x15136D5C` on. With the names the unit compiles to the ROM's code with the
table defined or not, because the definition does not change what the names
are to the compiler.

What this is not. The names are not objects of their own: nothing but the
table's definition supplies their bytes. One object has more than one name
here, and a source with one array would say `&gFragmentProfiles[2]`. The form is a
stand-in to replace if a natural one is found that gives the ROM's address
loads. It is used for this table and for `game_981E0`'s front tables
([record](game_981e0_front_tables.md)) and nowhere else, and no name is added
beyond the eight the code already used.

## Check

`scripts/game_element_names.py` keeps the original table and element
addresses. It looks up each C name in `config/symbols/game-us.txt` and
checks the declarations, element boundaries and index notes. It also
rejects extra labels inside the table. See `tests/test_game_element_names.py`
and the [names and their evidence](../names/actor_table_elements_names.md).

Compared on the compiled object (2026-12-24): `blood`'s code with every
relocation resolved at the placements and its `.rodata` against the ROM, and
`game_1C1150`, `game_1DD500` and `game_1E2180`, which read the table through
the header's `const` declaration, against the ROM's code.
