# Maintained assembly source for the GAME's original-assembly units

Evidence kind: `structural_analysis`. The GAME routines recorded as
`original_asm` are original assembly, proven or likely; see the
[audit](../original_asm_audit.md). This note records how their units get
maintained source, in the way main's did
([main note](../main/main_maintained_assembly.md)). The routines stay
`original_asm`. They are not matched C and enter no C count. No routine's
state or span changes. Two unit boundaries do, by maintainer rulings of
2026-12-23: `game_DAFA0` was split at `0xAE2A0` (see below), and
`game_D5650` now runs on to `0xAA470` to take the sine table that ends its
object
([ruling](mapping/game_reconciled_text_data_tail_aa470.md#owner-of-d_150a9c40-maintainer-ruling-2026-12-23)).

## Route

Here `<unit>` includes the folders below `src/game/`, for example
`math/matrix_rotate`. The linker still selects `*matrix_rotate.o` by basename.

- **Source:** `src/game/<unit>.s`, one file per source unit, written and
  commented by hand and not regenerated from the ROM. It keeps the `func_` and
  `D_` names, gives every interior entry a label and names constants with
  `.equ`. Every operand the reference writes through a symbol keeps that
  symbol, so that the object has the relocations of the report's target.
- **Build:** the unit's map entry stays `c, game/<unit>` in
  `config/game/us.yaml`. A static pattern rule in the Makefile
  (`GAME_MAINTAINED_ASM`) assembles `src/game/<unit>.s` into the object the
  integrated GAME link already takes for that unit,
  `build/game-integrated/us/src/game/<unit>.o`, in place of compiling the C
  scaffold. The link script and every address are unchanged, except that
  `animation_joint_matrices.o` now supplies `0xA9C40:0xAA470` in place of a separate data
  object.
- **Scaffold:** `src/game/<unit>.c` keeps its `GLOBAL_ASM` lines. It is the
  inventory and `verify-original-asm` reference.
- **Only units whose members are all `original_asm`** can take this route.
  `game_DAFA0` held matched C as well until it was split at `0xAE2A0` on
  2026-12-23 (a maintainer ruling, recorded in
  [the unit's boundary evidence](families/game_raw_exception_entry_family.md#split-at-0xae2a0-maintainer-ruling-2026-12-23));
  its two routines now take this route and the C functions are
  `src/game/effects/model_sway_and_beam_billboard.c`. `game_215960` also holds matched C and is
  left as it is.
  The four units of the five float helpers were left out until 2026-12-24, when
  the maintainer decided to count them as original assembly, likely rather than
  proven ([review](families/game_float_leaf_function_review.md)).

## What the report credits, and when

`scripts/objdiff_original_asm.py` accepts a GAME unit under the checks it
applies to main and the debugger:

- every member is `original_asm` and the members cover the unit exactly, or
  stop exactly where the map records data that ends the unit's own text
  (one unit, `game_D5650`; the entry must directly follow the unit's `c`
  entry and the data must start at a label);
- the map entry at the unit's start is the `c` entry of the unit's own source,
  and the next entry is at its end;
- each member's independent `verify-original-asm` proof is rerun and its span
  hash is unchanged;
- the maintained file is assembled afresh through `make assemble-maintained`
  and is byte-identical to the object the integrated link uses;
- that object, linked alone at its address, equals the ROM over the whole
  unit, with every member at its registered offset;
- a fresh proof of the GAME code image exists: the report refreshes the
  integrated GAME build, which stops unless its code equals the ROM's, and
  then compares the linked code with the checksum-validated GAME code itself.

`scripts/objdiff_report.py` plans a GAME unit this way only when
`src/game/<unit>.s` exists. A qualifying unit is labelled
`Original assembly`. No check was loosened for any unit without such a map
entry; the one extension above was made for the ruling on `D_150A9C40`.

## First unit: `game_D4C20`

`func_150A7770` (28 bytes of instructions, 4 of padding) fills a run of
bytes. With `src/game/system/memory_fill_bytes.s`:

- the integrated object is byte-identical to the assembled maintained file;
- `./conker game-build` passes (`conker.game.us.integrated.bin: OK`);
- `./conker verify-original-asm func_150A7770 --check` passes;
- `./conker objdiff report` passes. The unit is matched and complete, 28 of
  28 function bytes, labelled `Original assembly`. Matched code is 2,139,656
  bytes, 28 more than before; matched data is unchanged at 64,882,259.

## All units

31 units have maintained source: the 30 whose members were all original
assembly, and `game_DAFA0` after its split. They hold 74 routines (42,784
registered bytes) and the sine table of `game_D5650` (2,096 bytes). Each
file was written by one author and checked against the instructions by a
different reader; every finding was applied. The report counts a routine's
bytes without the zero padding outside its symbol.

| Unit | US range | Routines | Report: matched of counted code bytes |
| --- | --- | ---: | ---: |
| [`game_45880`](../../../../src/game/rendering/visibility_row_index.s) | `0x183D0:0x186D0` | 2 | 760 of 760 |
| [`game_D0F20`](../../../../src/game/collision/collision_surfaces.s) | `0xA3A70:0xA50C0` | 6 | 5,700 of 5,700 |
| [`game_D2570`](../../../../src/game/rendering/visibility_triangle_filter.s) | `0xA50C0:0xA5B90` | 5 | 2,756 of 2,756 |
| [`game_D3040`](../../../../src/game/rendering/shadow_receivers.s) | `0xA5B90:0xA6210` | 3 | 1,664 of 1,664 |
| [`game_D36C0`](../../../../src/game/rendering/view_box_and_visibility.s) | `0xA6210:0xA6860` | 5 | 1,608 of 1,608 |
| [`game_D3D10`](../../../../src/game/rendering/upright_sprite_draw.s) | `0xA6860:0xA6FA0` | 1 | 1,848 of 1,848 |
| [`game_D4450`](../../../../src/game/rendering/vertex_waves.s) | `0xA6FA0:0xA7770` | 6 | 1,988 of 1,988 |
| [`game_D4C20`](../../../../src/game/system/memory_fill_bytes.s) | `0xA7770:0xA7790` | 1 | 28 of 28 |
| [`game_D4C40`](../../../../src/game/math/matrix_to_fixed.s) | `0xA7790:0xA7960` | 1 | 460 of 460 |
| [`game_D4E10`](../../../../src/game/math/matrix_points_and_multiply.s) | `0xA7960:0xA7B80` | 4 | 536 of 536 |
| [`game_D5030`](../../../../src/game/math/matrix_identity_fixed.s) | `0xA7B80:0xA7BC0` | 1 | 56 of 56 |
| [`game_D5070`](../../../../src/game/math/matrix_identity.s) | `0xA7BC0:0xA7C10` | 1 | 76 of 76 |
| [`game_D50C0`](../../../../src/game/math/matrix_scale_fixed.s) | `0xA7C10:0xA7CB0` | 1 | 148 of 148 |
| [`game_D51B0`](../../../../src/game/math/matrix_translate_fixed.s) | `0xA7D00:0xA7DA0` | 1 | 148 of 148 |
| [`game_D5250`](../../../../src/game/math/matrix_translate.s) | `0xA7DA0:0xA7DF0` | 1 | 76 of 76 |
| [`game_D52A0`](../../../../src/game/math/matrix_rotate_fixed.s) | `0xA7DF0:0xA8050` | 1 | 600 of 600 |
| [`game_D5500`](../../../../src/game/math/matrix_rotate.s) | `0xA8050:0xA81A0` | 1 | 332 of 332 |
| [`game_D5650`](../../../../src/game/animation/animation_joint_matrices.s) | `0xA81A0:0xAA470` | 5 | 8,912 of 8,912 |
| [`game_D7920`](../../../../src/game/collision/collision_box_face_outcode.s) | `0xAA470:0xAA4D0` | 1 | 96 of 96 |
| [`game_D7980`](../../../../src/game/collision/collision_box_and_triangle_tests.s) | `0xAA4D0:0xAB1F0` | 7 | 3,352 of 3,352 |
| [`game_D86A0`](../../../../src/game/collision/actor_triangle_push_and_ledge.s) | `0xAB1F0:0xAC9C0` | 3 | 6,088 of 6,088 |
| [`game_D9E70`](../../../../src/game/collision/collision_raycast.s) | `0xAC9C0:0xAD770` | 2 | 3,492 of 3,492 |
| [`game_DAC20`](../../../../src/game/system/game_raise_syscall.s) | `0xAD770:0xAD780` | 1 | 4 of 4 |
| [`game_DAC30`](../../../../src/game/math/math_sin_cos.s) | `0xAD780:0xAD8B0` | 2 | 292 of 292 |
| [`game_DAD60`](../../../../src/game/math/vector_cross.s) | `0xAD8B0:0xAD900` | 1 | 76 of 76 |
| [`game_DADB0`](../../../../src/game/math/vector_dot_and_magnitude.s) | `0xAD900:0xAD960` | 2 | 92 of 92 |
| [`game_DAE10`](../../../../src/game/math/approximate_distance.s) | `0xAD960:0xAD9A0` | 1 | 56 of 56 |
| [`game_DAE50`](../../../../src/game/math/random_and_approximate_length.s) | `0xAD9A0:0xADAF0` | 4 | 324 of 324 |
| [`game_DAFA0`](../../../../src/game/events/event_script_interpreter.s) | `0xADAF0:0xAE2A0` | 2 | 1,960 of 1,960 |
| [`game_DF260`](../../../../src/game/effects/screen/grayscale_from_green.s) | `0xB1DB0:0xB1E20` | 1 | 112 of 112 |
| [`game_128970`](../../../../src/game/rendering/sky_visible_points.s) | `0xFB4C0:0xFB8C0` | 1 | 1,012 of 1,012 |
| 31 units | | 74 | 44,652 of 44,652 |

`game_D5070`, `game_D5250`, `game_DAD60` and `game_DADB0`, the units of the five
float helpers, were added on 2026-12-24: 336 registered bytes, of which 320 are
counted and 16 are zero padding. `./conker objdiff report`
at `272f22de`, which joins that change with other work, passes with code at
2,246,328 of 2,246,328 bytes and 5,919 of 5,919 functions matched.

Left out: `game_215960`, where the 64 zero bytes of `func_151EF000` shared a unit
with matched C.

Checks on 2026-12-23, before the float helpers were added, at the tip that
merges `origin/main` `48f16b19`, with main and GAME objects rebuilt from nothing:

- `./conker build`, `./conker game-build` and `./conker build --all --assets`
  pass;
- `./conker test` in four parts: 4,091 tests pass, 44 skipped;
- `./conker objdiff report` passes: code 2,246,000 of 2,246,388 bytes matched
  (2,191,768 before this work), data 64,985,950 of 65,120,512 (unchanged);
  the `original_assembly` category is 54,924 of 54,924. No unit scores lower
  than in the reports of the two branches the baseline was merged from;
- `./conker verify-batch` on the 24 main routines, the 69 GAME routines and
  the three C functions of `game_DB750`: `BATCH_COMPLETE`;
- `./conker rules` on the 32 changed C files: 3 functions with matching
  bytes, 2 matched under the rules, the 16 R4 findings `func_150AE36C` had
  before the split, nothing new.

The 388 code bytes that report left unmatched were the five float
helpers (76, 76, 76, 48 and 44), `func_151EF000` (64) and the four counted
bytes of main's zero words at `0x226B0`.

## Constants the routines load

Eleven of these units load constants from the GAME data image: ten float runs at
`0x8009F680`-`0x8009F744` and two 64-bit masks at `0x8009F8D0`. Until now no
source defined those bytes. Each run is now the `.rodata` of the maintained file
whose routines load it, and `config/game/us-rodata.ld` places that section at the
ROM address with a size assertion.

| Unit | `.rodata` | Bytes | Padding | Values | Loaded at |
| --- | --- | ---: | ---: | --- | --- |
| [`game_D0F20`](../../../../src/game/collision/collision_surfaces.s) | `0x8009F680` | 4 | 12 | pi/180 (`0x3C8EFA35`) | `0x150A45A4` |
| [`game_D2570`](../../../../src/game/rendering/visibility_triangle_filter.s) | `0x8009F690` | 4 | 12 | 0.1 (`0x3DCCCCCD`) | `0x150A5698` |
| [`game_D36C0`](../../../../src/game/rendering/view_box_and_visibility.s) | `0x8009F6A0` | 4 | 12 | 0.70710677 (`0x3F3504F3`) | `0x150A6240` |
| [`game_D52A0`](../../../../src/game/math/matrix_rotate_fixed.s) | `0x8009F6B0` | 4 | 12 | pi/180 | `0x150A7E14` |
| [`game_D5500`](../../../../src/game/math/matrix_rotate.s) | `0x8009F6C0` | 4 | 12 | pi/180 | `0x150A8074` |
| [`game_D5650`](../../../../src/game/animation/animation_joint_matrices.s) | `0x8009F6D0` | 4 | 12 | pi/180 | `0x150A9B1C` |
| [`game_D7980`](../../../../src/game/collision/collision_box_and_triangle_tests.s) | `0x8009F6E0` | 4 | 12 | 0.005 (`0x3BA3D70A`) | `0x150AA824` |
| [`game_D86A0`](../../../../src/game/collision/actor_triangle_push_and_ledge.s) | `0x8009F6F0` | 20 | 12 | pi/180, 0.9, 90000, 441, 57.29578 | `0x150AB614`, `0x150AC534`, `0x150AC648`, `0x150AC858`, `0x150AC920` |
| [`game_DAC30`](../../../../src/game/math/math_sin_cos.s) | `0x8009F710` | 48 | 0 | pi/2; coefficients of x^9, x^7, x^5, x^3; 1/pi; pi; 3.178651e-8; the four coefficients again | `0x150AD784`, then `0x150AD7B8` to `0x150AD878` in the order of the words |
| [`game_DAE50`](../../../../src/game/math/random_and_approximate_length.s) | `0x8009F740` | 4 | 12 | 1.5259022e-5 (`0x37800080`, 1/65535) | `0x150ADAB8` |
| [`game_DF260`](../../../../src/game/effects/screen/grayscale_from_green.s) | `0x8009F8D0` | 16 | 0 | `0x07C007C007C007C0`, `0x07C107C107C107C1` | `0x150B1DBC`, `0x150B1DC4` (`ld`) |

Why each run is taken as its reader's own section:

- **One reader.** A scan of the whole GAME code of the ROM for a `lui` of
  `0x8009` or `0x800A` and a later instruction that uses the register as a base
  finds each of the 25 float words and both masks read at exactly one place,
  the address in the table, one instruction after its `lui`, and each place lies in the unit named.
  No aligned word of the GAME data image holds an address in either range. The scan
  does not follow an address that is computed in another way.
- **Start.** Every run starts on a 16-byte address, where an assembled or
  compiled object's section starts
  ([alignment test](../../data-layout/game_rodata_tables.md#which-object-a-table-that-the-unit-does-not-read-belongs-to)).
- **End.** Every run that is not a multiple of 16 bytes is followed by zero
  bytes up to the next 16-byte address, and the next run or the next placed
  section starts there.
- **Order.** The runs stand in the link order of their units, and the units
  between them (`game_D3040`, `game_D3D10` to `game_D5250`, `game_D7920`,
  `game_D9E70`, `game_DAC20`, `game_DAD60` to `game_DAE10`) load nothing from
  this part of the image. `game_D0960`'s literals end at `0x8009F67C` before the
  first run, and `game_DB750`'s start at `0x8009F750` after the tenth. The masks
  of `game_DF260` stand between the literals of `game_DE5A0` (to `0x8009F8D0`)
  and of `game_DF2D0` (from `0x8009F8E0`), as the unit does in the link order.

That shows an object of each unit with these bytes as its `.rodata`. It does not
show how the original file wrote them.

`game_D7980` loads its word with a number, `lwc1 $f8, -0x920($at)`, because the
extracted listing gives that routine as data words; the instruction is unchanged
and the file labels the word `D_8009F6E0` all the same. Every other load keeps
the symbol and the relocation it had.

Zero bytes inside these placements: the twelve after each of the eight one-word
runs and the twelve after `game_D86A0`'s five words (`0x8009F704`-`0x8009F710`),
108 bytes, the padding `.balign 16` puts at the end of the section as the
assembler of an object pads it. Each such placement states its payload size in
the link script, so the padding belongs to the section and not to the owned
range. The four zero bytes at `0x8009F67C`, between `game_D0960`'s literals and
the first run, are in no section of these files.

Each scaffold repeats its constants in C for the report's data comparison, as
`const` arrays of one element (the compiler puts a `const` array in `.rodata`
and a `const` scalar elsewhere); `include/globals.h` declares them so.
`objdiff_original_asm.own_data_placement` now reads a unit's `.rodata` placement
beside its `.data` placement, so the object is linked alone with both.

Checks made, single files only (no image was linked and no report was run):

- each of the eleven files assembles with the Makefile's command to a `.text`
  byte-identical to the one it gave before, with the same number of relocations;
- its `.rodata` equals the ROM over the whole asserted size;
- the object, linked alone with `.text` at the unit's address and `.rodata` (and
  `.data`) at the placements, gives the ROM's code and the ROM's data;
- the scaffold, compiled without its `GLOBAL_ASM` lines, has the same `.rodata`
  bytes.

## Reproduction

```sh
./conker game-build
./conker verify-original-asm func_150A7770 --check
./conker test -p 'test_objdiff_original_asm.py'
./conker objdiff report
```
