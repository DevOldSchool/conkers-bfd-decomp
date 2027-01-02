# US GAME unit-defined globals

[Data and section layout](README.md) · [Evidence index](../README.md)

Reviewed manifest: `config/game/us-defined-globals.json`. Tool:
`scripts/game_defined_globals.py`. Tests: `tests/test_game_defined_globals.py`.

## What the assembly shows

Several GAME functions store to neighbouring words or bytes of one global
through a single `lui $at`:

| Function | Unit | Shared `lui` | Stores through it |
| --- | --- | --- | --- |
| `func_151DD970` | `options_and_menu_dma` | `0x151DD988` | `D_800E0BE2`, `D_800E0BE1`, `D_800E0BE0` at `0x151DD9A4`–`0x151DD9AC` |
| `func_151E50C8` | `menu_and_match_flow` | `0x151E50E8` | `D_800E0BE2`, `D_800E0BE1`, `D_800E0BE0` at `0x151E5104`–`0x151E510C` |
| `func_151E81EC` | `menu_and_match_flow` | `0x151E81EC`, `0x151E81F8` | `D_800E0BA4`/`D_800E0BA0`, then `D_800E0BA8`/`D_800E0BAC` |
| `func_15007778` | `save_slots_and_settings` | `0x150077FC` | `D_800BE3DB` down to `D_800BE3D8` at `0x15007810`–`0x1500781C` |
| `func_15020EC4` | `cutscene_tracks` | `0x150212EC`, `0x15021380` | `D_800C3620`, `D_800C3624` at `0x150212F0`, `0x15021324` and at `0x15021390`, `0x150213C4` |
| `func_1503A830` | `actor_look_targets` | `0x1503A850`, `0x1503ADA0` | `D_800C3FE8`, `D_800C3FEC` at `0x1503A860`, `0x1503A870` and at `0x1503ADA4`, `0x1503ADAC` |
| `func_1509BE40` | `task_scripts` | `0x1509BE8C` | `D_800D2F60`, `D_800D2F64` at `0x1509BEA0`, `0x1509BEB0` |
| `func_1509BFB0` | `task_scripts` | `0x1509BFFC` | `D_800D2F60`, `D_800D2F64` at `0x1509C010`, `0x1509C020` |
| `func_150A00F0` | `event_counters` | `0x150A0128` | `D_800D3020`, `D_800D3024` |
| `barn_overlay_start` | `barn_overlay` | `0x150B6CF0` | `gBarnOverlayImages`, `D_800D989C` at `0x150B6D04`, `0x150B6D08` |

## What the compiler does

IDO 5.3 (`-G 0 -non_shared -O2 -g3 -mips2`, the project flags) compiles an
uninitialised file-scope definition such as `s8 D_800E0BE0[23];` to
`.globl D_800E0BE0` plus `.lcomm D_800E0BE0 23`: a global object in the
object's own `.bss`, not a COMMON symbol. An `extern` declaration compiles to
`.extern D_800E0BE0 23`.

as1 expands each unrolled store to a symbol-plus-offset address. It reuses one
`lui` for consecutive stores only when the symbol is defined in the same
object. With the `extern` declaration every store gets its own `lui`; the
round-35 and round-36 ledgers record natural C scoring between 435 and 1145
for these functions. With the definition in the unit each function differs
from the reference only in relocation spelling (`D_800E0BE0 + 2` against
`D_800E0BE2`), and the linked bytes equal the ROM.

`static` storage is not the same thing: it is reached through the `.bss`
section symbol and scored 40 for `func_151DD970`, against 65 for the global
definition. Units that do need statics are reviewed separately; see
[Static storage](#static-storage).

## More than one defining unit

`D_800E0BE0` needs the definition in two units, `options_and_menu_dma` and
`menu_and_match_flow`. `options_and_menu_dma` ends with an alignment word after
`func_151DDB94` (12 bytes for an 8-byte body), so it is an object of its own.
Each object therefore carried its own `.bss` copy
of the array, as a header that defines the global would produce, and the
original link accepted the duplicate. Which object's copy was the live one is
not recoverable from the ROM: `.bss` has no ROM bytes, and both functions
address `0x800E0BE0`.

This is an inference from the generated code. No original header, map file or
linker log supports it directly.

## How the build models it

The integrated GAME link has no `.bss` layout. Every `D_<address>` label is an
absolute address taken from its name. A global with a reviewed name takes its
address from `config/symbols/game-us.txt`, and the manifest must state the same
one. A unit-defined global follows the same rule:

1. The manifest lists the global, its address, its size and the units allowed
   to define it. Entries are sorted, disjoint and inside the startup-cleared
   interval `[0x800B0DC0, 0x800E9D00)`.
2. After compiling a listed unit, `scripts/game_defined_globals.py OBJECT`
   checks the object's `.bss` against the manifest and makes the reviewed
   definitions weak, so two defining units do not collide at link time.
3. The generated `build/game-integrated/us/defined-globals.ld` assigns each
   address outright (`D_800E0BE0 = 0x800E0BE0;`). The assignment replaces the
   weak definitions. `PROVIDE` would not: GNU ld keeps a weak object definition
   over a `PROVIDE`, and the symbol would land in the unit's `.bss`.
4. `game-integrated-raw` runs `--verify` over every linked C object. It fails
   on any allocated storage the manifest does not cover: an unlisted global, a
   wrong size, a unit that is not listed, a `static` or function-local object
   without a [reviewed section](#static-storage), an unweakened definition, or
   a listed unit that no longer defines the global.

The units' `.bss` sections still link, after the image, as dead storage
(`game_BSS_SIZE`); nothing refers to them and the image bytes are unchanged.

The focused proof (`scripts/linked_aliases.py`, `prepare_game`) applies the
same manifest check to the candidate object, resolves a reviewed global to its
reviewed address, and still requires the linked function and the complete
unit text to equal the ROM. Storage that fails the check leaves the ordinary
symbolic comparison in place.

## Static storage

A file-scope or function-local `static` has no symbol in the object. IDO
addresses it as the `.bss` section symbol plus an offset, so no per-symbol
address assignment can place it: the address of the unit's whole `.bss` does.
The manifest's `static_storage` list reviews that section, one entry per unit:

```json
{"unit": "game_45B80", "address": "0x800BE5E0", "size": 52,
 "evidence_reference": "docs/evidence/data-layout/game_unit_defined_globals.md",
 "globals": ["D_800BE5E0"],
 "statics": [{"name": "history", "address": "0x800BE5E8", "size": 40},
             {"name": "accumulated", "address": "0x800BE610", "size": 4}],
 "gaps": [{"address": "0x800BE5E1", "size": 7, "evidence": "..."}]}
```

- `address` is on a 16-byte boundary, as as1 aligns `.bss`. `size` ends with
  the last object. as1 pads the section to 16 bytes, but the ROM can keep
  other units' globals in those bytes (`D_800BE614` follows the entry above),
  so the compile step trims the section to `size`.
- `globals`, `statics` and `gaps` cover the section exactly. `globals` names
  every reviewed global inside it, which must be all the globals the unit
  defines. A gap needs its evidence, and the section cannot start or end with
  one.
- Entries are sorted, disjoint from each other and from every other reviewed
  global, inside the startup-cleared interval, and name recorded evidence.

The object check then requires:

- the reviewed section size, or that size rounded up to 16 bytes before the
  trim, and 16-byte alignment;
- each global at the offset its address gives;
- **the unit's statics to be exactly the listed ones, by name, offset and
  size.** A static has no ELF symbol, but IDO's `-g3` table (`.mdebug`) names
  every one, file-scope or function-local, referenced or not, with its `.bss`
  offset and type. An extra static in a gap or in as1's tail padding changes
  neither the code, the relocations nor the rounded section size, so only this
  table shows it. An object without a readable table fails. The same table
  rejects any static in a unit that is listed for globals only;
- every relocation against the section inside a listed static. Addends come
  from `R_MIPS_HI16`/`LO16` pairs and from `R_MIPS_32` words. Relocations do
  not say which `lui` a low half uses, so each low half is checked with every
  high half the object uses for `.bss`.

A reference to a gap, to a global through the section symbol, to the tail
padding or beyond is rejected, and so is a listed static that nothing reaches.
A pointer one past an object passes only if another listed static starts
there, which is the case for the limit of `history` above. That pointer also
counts as reaching the static that starts there: the relocation is the same for
both, so for such a static the last rule is weaker than for others.

Common storage (`SHN_COMMON` and the MIPS small variants) is rejected in every
unit.

`defined-globals.ld` places the section in a NOLOAD output section at the
reviewed address, with an `ASSERT` on its address and size. The script comes
before the integrated one, so the unit's `.bss` no longer reaches the dead
storage after the image. A listed unit without that storage fails the build as
stale. `--verify` also rejects any linked GAME object, C or assembly, that
names an address inside a static or a gap (`D_800BE5EC`) or reaches one from a
neighbouring name plus an addend (`D_800BE5D8[14]`): a static is private to its
unit, and a gap is only a gap while nothing refers to it. A name that states no
address counts with the address `config/symbols/game-us.txt` records for it,
read as the link reads that file (the later of two records).

asm-differ ignores the operand of a `.bss` relocation, so a wrong static offset
still scores `CURRENT (0)` there. `finish` therefore accepts a function that
reads a static only through the linked proof, which links the unit's `.bss` at
the reviewed address and compares the complete unit with the ROM.

### Reviewed sections

| Unit | `.bss` | Globals | Statics | Gap |
| --- | --- | --- | --- | --- |
| `game_main_loop` | `0x800BE5E0`, `0x34` bytes | `D_800BE5E0` (`u8`) | `func_15019F20`: `history` (`f32[10]`) at `0x800BE5E8`, `accumulated` (`u32`) at `0x800BE610` | 7 bytes at `0x800BE5E1` |
| `camera_obstacle_scan` | `0x800DC1F0`, `0x10` bytes | `gCameraTargetScreenX`, `gCameraTargetScreenY`, `gCameraTargetDepth` (`f32`) | `func_1512AD54`: `height_offset` (`f32`) at `0x800DC1FC` | none |

`camera_obstacle_scan` needs the three globals defined in the unit as well: alone, the
static sits at offset 0 and would link at `0x800DC1F0`. That object also scores
`CURRENT (0)` in asm-differ, and the linked proof rejects it. The references
behind each entry are [below](#entries-with-statics).

With both units in place the integrated code image and the GAME data image equal
the ROM. In the code link every allocated section kept its address and size, and
the only new allocated ones are the two NOLOAD ones. That does not hold for the
sections that carry constants: each function also brings a literal into its
unit, so `.game_rodata_157840_24` grew by one word, `.game_rodata_45b80` is new,
and in the data link the preserved gap ranges around both pools were cut to match.

## Entries

Sizes come from the C type that reproduces the reference code and are bounded
by the next directly referenced label.

| Global | Size | Type | Units | Extent evidence |
| --- | ---: | --- | --- | --- |
| `D_800BE3D8` | 4 | `s8[4]` | `save_slots_and_settings` | `func_15007778` stores `-1` to four bytes; `D_800BE3DC` (`s16`) follows. |
| `D_800BE5E0` | 1 | `u8` | `game_main_loop` | `func_150186D0` and `func_15019F20` access it with `sb`/`lbu` only; see [below](#entries-with-statics). |
| `D_800C3600` | 56 | `CameraPacket` | `cutscene_tracks` | `func_15020EC4` fills the record from offset 0 to the float at 0x34 and passes its address to `func_1512D560`; `D_800C3638` is the next referenced label. |
| `D_800C3FE8` | 12 | `f32[3]` | `actor_look_targets` | `func_1503A830` copies three floats into it from `D_800C3FD0` and passes its address to `func_150379DC`, which fills three floats; `D_800C3FF4` (`s16`) is the next referenced label. |
| `D_800D2F60` | 80 | `s32[20]` | `task_scripts` | `func_1509BE40` and `func_1509BFB0` store a descriptor, a first argument and `count` further words; `D_800D2FB0` is the next referenced label. |
| `D_800D3010` | 120 | `GameCD5A0Record[10]` | `event_counters` | `func_150A00F0` clears ten 12-byte records up to `D_800D3088`; `func_150A019C` loops over the same ten. |
| `gBarnOverlayImages` | 40 | `void *[10]` | `barn_overlay` | `barn_overlay_start` clears ten words and `barn_overlay_clear` walks them; both stop at `D_800D98C0`. The unit's other functions index slots 0 to 9. |
| `gCameraTargetScreenX`, `gCameraTargetScreenY`, `gCameraTargetDepth` | 4 each | `f32` | `camera_obstacle_scan` | `func_1512AD54` passes the three addresses to `view_project_to_viewport` as `f32 *` outputs (`0x1512AD84`, `0x1512ADEC`, `0x1512ADE4`) and reads each back with `lwc1`. |
| `D_800E0BA0` | 16 | `struct127 *[4]` | `menu_and_match_flow` | `func_151E81EC` clears four words; `D_800E0BB0` is the next referenced label. |
| `D_800E0BE0` | 23 | `s8[23]` | `options_and_menu_dma`, `menu_and_match_flow` | Both copy loops move 23 bytes from `D_8008FE54` (limit `D_8008FE6B`); `func_151DD9E4` range-checks indices 0 to 22. The next referenced label is `D_800E0BFC`. |

## Entries with statics

Every address the US code forms with a `lui` and a 16-bit displacement (also
through one `addiu`), and every word of the GAME data and of the three code
images, was searched for the ranges below.

`game_main_loop`, `0x800BE5E0`-`0x800BE613`. Apart from the `u8` at the start only
`func_15019F20` refers to any of these bytes, and no data word points there.

| Object | Address | References |
| --- | --- | --- |
| `D_800BE5E0` | `0x800BE5E0` | `func_150186D0`: `0x150186F8` (`sb`); `func_15019F20`: `0x15019F6C`, `0x1501A048`, `0x1501A078`, `0x1501A08C`, `0x1501A094` (`sb`, `lbu`) |
| gap | `0x800BE5E1`-`0x800BE5E7` | none |
| `history`, static `f32[10]` | `0x800BE5E8`-`0x800BE60F` | `0x1501A120` (`swc1`, indexed by `D_800BE619`), `0x1501A174`, `0x1501A178` and the loop at `0x1501A194` (`lwc1`) |
| `accumulated`, static `u32` | `0x800BE610` | `0x15019F80` (`lw`), `0x1501A024`, `0x1501A02C` (`sw`) |

- `history` has ten elements: `0x1501A130` wraps the index `D_800BE619` at 10,
  and the loop starts at element 2 and ends at `0x800BE610` (`0x1501A188`).
  That limit is the address of `accumulated` but not a use of it.
- `accumulated` is a function-local static: as an extern or a file-scope static
  the closest C scores 2275. `history` is a static: an extern scores 425 and a
  global defined in the unit scores 25. The ROM does not show whether it is
  local to the function or to the file.
- The section must start at `0x800BE5E0`: `history` is at an address of 8
  modulo 16, and as1 aligns `.bss` to 16. `D_800BE5E0` defined in the unit
  gives exactly the ROM's three offsets, 0, 8 and 0x30.
- `D_800BE614` to `D_800BE61A` follow directly. Other units use them, and
  defining them here does not reproduce their addresses, so they stay `extern`
  and the section is trimmed to 0x34 bytes.

`camera_obstacle_scan`, `0x800DC1F0`-`0x800DC1FF`. Only `func_1512AD54` refers to any
of the 16 bytes, and no data word points there.

| Object | Address | References |
| --- | --- | --- |
| `gCameraTargetScreenX` | `0x800DC1F0` | `0x1512AD84` (`addiu`), `0x1512AE2C` (`lwc1`) |
| `gCameraTargetScreenY` | `0x800DC1F4` | `0x1512ADEC` (`addiu`), `0x1512AE94` (`lwc1`) |
| `gCameraTargetDepth` | `0x800DC1F8` | `0x1512ADE4` (`addiu`), `0x1512AE18` (`lwc1`) |
| `height_offset`, static `f32` | `0x800DC1FC` | `0x1512AF8C` (`addiu`, third argument of `func_1512B730`), `0x1512B0AC` (`lwc1`) |

`func_1512B730` ignores its third argument, so no known code writes
`height_offset`. It is a function-local static because every other form
(`extern`, file-scope definition, file-scope static, block-scope `extern`)
leaves six different float-register lines after `0x1512B0A8`. The three
globals are defined in the unit because the static alone would be at `.bss`
offset 0, that is at `0x800DC1F0`, and the ROM reads `0x800DC1FC`.

The order of these four objects depends on how many symbols the file declares,
modulo 256, as it does for the scheduler unit
([main unassigned code owners](../boundaries/main/main_unassigned_code_owners.md)).
While the unit included `globals.h` and `game_functions.h`, its object changed
when `globals.h` held 141 to 145 more declarations than main's. It now includes
`types.h`, `game_functions.h`, `game_render_view.h`, `game_main_loop.h` and its
own `include/game_157840.h`, which declares the globals it took from `globals.h`
(17 at first, nine since its eight pool words became literals); `globals.h` includes that header. The object is identical to the
one before the change. Compiled with 0 to 255 extra declarations at the end of
`globals.h` it is the same every time.

`game_functions.h` has to stay in view: the unit calls three functions that
header owns, and `tests/test_overlay_headers.py` requires the direct include
and forbids local prototypes for them. Its size therefore still counts. With 84
to 88 extra declarations at the end of `game_functions.h` the object changes,
which is 168 to 172 fewer in the other direction (76 to 80 and 176 to 180
before the eight pool words left the header); the unit's note and the
header record that. Without `game_functions.h` and with the three prototypes in
the file, the object was the same for all 256 counts of that header too, so
only that convention keeps the unit exposed.

## Limits

- The manifest records an address and a size, not an original `.bss` order or
  an owning object. It makes no claim about either.
- The names of statics are the ones the C source uses: the ROM holds none. Their
  extents are those of the C types, which the object check enforces; that the
  C types are the original ones rests on the references.
- The search for outside references resolves `D_` names, the names
  `config/symbols/game-us.txt` records for an address, and their relocation
  addends. It does not see the addend of a jump or call, a bare literal address
  in raw assembly, a displacement the code adds to a base address it already
  loaded, an index known only at run time, or a name that neither states an
  address nor is recorded there.
- A static-owning unit must have no `GLOBAL_ASM` member left. asm-processor adds
  its own local `.bss` symbols (`history:1`) to such an object, and the check
  rejects them.
- Only uninitialised storage in the GAME startup-cleared interval is covered.
  Initialised data keeps the reviewed `.data` placements.
- Other units still declare some of these globals `extern`, which is
  consistent with the header reading but not evidence for it.
- A definition added to help one function can change `lui` sharing in every
  other function of the unit. `finish` compares the complete unit text with
  the ROM, so such a change cannot land unnoticed.
