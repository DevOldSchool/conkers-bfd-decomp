# Maintained assembly source for main's original-assembly units

Evidence kind: `structural_analysis`. The 24 US main functions recorded as
`original_asm` are hand-written assembly; see the
[audit](../original_asm_audit.md). This note records how their units get
maintained source, following the debugger's
[`tlb.s`](../../debugger/us_debugger_tlb.md). The routines stay
`original_asm`. They are not matched C and enter no C count.

## Units

One source file per original object, as the audit's object rule shows them.

| Unit | ROM range | Bytes | Source | State |
| --- | --- | ---: | --- | --- |
| `init_8120` | `0x8120:0x8180` | 96 | `src/main/init_8120.s` | maintained |
| `init_5AB0` | `0x5AB0:0x6240` | 1,936 | `src/main/init_5AB0.s` | maintained |
| `init_6240` | `0x6240:0x71D0` | 3,984 | `src/main/init_6240.s` | maintained |
| `init_71D0` | `0x71D0:0x8120` | 3,920 | `src/main/init_71D0.s` | maintained |

## Route

- **Source:** `src/main/<unit>.s` is written and commented by hand and is not
  regenerated from the ROM. It keeps the `func_` and `D_` names, gives every
  interior entry a label, and names constants with `.equ`. CP0 registers are
  named through the macros of `include/cp0.inc`, because the assembler takes
  only numbers for them.
- **Build:** an explicit Makefile rule assembles the file into the object the
  canonical map already links, `build/us/asm/us/<ROM offset>.o`. The map entry
  (`[0x8120, asm]` in `config/profiles/us.yaml`) is unchanged, so the link
  script and every address are unchanged. The build of that object no longer
  reads the extracted `asm/us/<ROM offset>.s`.
- **Scaffold:** `src/main/<unit>.c` keeps its `GLOBAL_ASM` line. It is the
  inventory and `verify-original-asm` reference, not what the image is built
  from.
- **Inventory:** unchanged. The functions stay `original_asm` and the unit
  stays `raw_asm`.

## What the report credits, and when

`scripts/objdiff_original_asm.py` handled the debugger only. It now also
accepts a main unit, under the same checks:

- every member is `original_asm` and the members cover the unit exactly;
- the map entry is the unnamed `asm` entry at the unit's start, and the next
  entry is at its end;
- each member's independent `verify-original-asm` proof is rerun and its span
  hash is unchanged;
- the maintained file is assembled afresh through `make assemble-maintained`
  and is byte-identical to the object the runtime link uses;
- that object, linked alone at its address, equals the ROM over the whole
  unit, padding included. A unit of one routine uses the debugger's check
  (one function and its padding). A unit of several routines is checked as one
  text section of exactly the unit's size, with every registered member
  defined once at its registered offset;
- the fresh proof of the runtime image exists. Main and the debugger are
  linked into one image (`conker.us.elf`); the report rebuilds it and checks it
  against the ROM during debugger data preparation, and a main unit reuses
  that proof.

`scripts/objdiff_report.py` plans a main unit this way only when
`src/main/<unit>.s` exists, so the three units still extracted are reported as
before. A unit that qualifies is labelled `Original assembly`, as `tlb.s` is.
No check was loosened: the debugger path is the same code with the overlay
passed in, and a game unit is still refused.

External symbols in a main file resolve by their address-bearing names
(`D_XXXXXXXX`, `func_XXXXXXXX`, and the raw split's shorter `D_` names for
literal constants) or through `config/symbols/us.txt`; any other
undefined symbol is an error. The linked bytes must still equal the ROM, so a
wrong address fails the proof.

## Data of two units

Decided by the coordinating session on 2026-12-24 under the user's mandate,
following the GAME sine table: original assembly, no C credit.

| File | Section | Range | Bytes | Content |
| --- | --- | --- | ---: | --- |
| `src/main/init_6240.s` | `.rodata` | `0x8002C0C0`-`0x8002C1B0` | 240 | the six tables of the inflate decoder |
| `src/main/init_71D0.s` | `.data` | `0x8002AC70`-`0x8002AE40` | 464 | `__osHwIntTable`, the 8 by 8 font, the fault messages, the display position |

**Owners.** Main links its objects in code order, and `.data` and `.rodata`
follow that order ([rule](../../data-layout/main_unit_data.md#ownership-rule)).

- `0x8002C0C0`: between `init_49E0`'s switch table (ends `0x8002C0C0`) and the
  exception tables at `0x8002C1B0`. Only `func_80006424`, `func_80006E00` and
  `func_8000709C` of `init_6240` refer to the six addresses. The values are
  the mask, length, distance and order tables of the public inflate decoder,
  which is what the routines implement. The last four bytes are zero
  alignment.
- `0x8002AC70`: both ends are fixed, by `init_49E0`'s extent and by
  `init_8F90`'s. `func_80007A38` takes the font's address, `func_80007DAC` and
  `func_80007F70` take the messages' and load and store the word at
  `0x8002AE34`; all are in `init_71D0`. The first 20 bytes are the SDK's
  `__osHwIntTable` (five words; only `sethwinterrupt` at `0x80026AF8` stores to
  it). The font follows at `0x8002AC84` with no 16-byte gap, so the table is
  in the same object; that object holds the exception code, which the pinned
  `exceptasm.s` also pairs with this table. The five units linked between
  `init_49E0` and this one (`init_50A0`, `init_5570`, `init_57E0`, `init_5AB0`,
  `init_6240`) refer to nothing in the range. The font
  has 45 glyphs: space, `(` to `9`, `A` to `Z`. The message `"CHECKING"` has
  no reader. Bytes after the last message and after the word are zero
  alignment.

**Route.** The canonical map links both sections from the files' own objects
(`{start: 0x2C0C0, type: .rodata, name: 6240}` and
`{start: 0x2AC70, type: .data, name: 71D0}` in `config/profiles/us.yaml`); no
extracted data lies behind them, and the build's comparison of the whole ROM
checks every byte. (They were first placed as non-allocated copies by
`config/main/us-rodata.ld` and compared by `scripts/verify_main_rodata.py`;
both are gone since main links its data from the units' own sections, see
[private data](../../../main-private-data.md#units-linked-from-their-own-sections).)
The files write each table by its meaning, the messages as strings and the
font one row a byte; there is no `.incbin`.

**Report.** `scripts/objdiff_original_asm.py` reads the two placements from
the canonical map. A unit with data is linked alone with its text and its data
at their addresses; the text and every data byte must equal the ROM, and an
allocated section without a placement is refused, as for GAME.

Assembled and linked alone, `init_6240.s` equals the ROM in its 3,984 text
and 240 data bytes, `init_71D0.s` in its 3,920 text and 464 data bytes.

## The four files

| File | Routines | Interior labels kept | What it is |
| --- | ---: | --- | --- |
| `src/main/init_8120.s` | 1 | none | writes TLB entry 1 |
| `src/main/init_5AB0.s` | 5 | `func_80005B3C`, `func_80005D20`, `func_800060F0`, `func_80006138` | fixed mapping of the main code, page pool, TLB-miss handler that loads a game code page, TLB range invalidation |
| `src/main/init_6240.s` | 10 | `func_800062F0`, `func_80006418`, `func_80006750`, `func_8000681C`, `func_80006C40`, `func_80006CB8`, `func_80006CBC`, `func_80006D48`, `func_80006D74`, `func_80006DBC`, `func_80006E2C`, `func_80006E30` | deflate unpacker and fixed-table setup |
| `src/main/init_71D0.s` | 8 | `func_800077B8`, `func_80007CC4`, `func_80007D28`, `func_80007F70`, and local labels for the entries reached through tables or aliases (`0x71E0`, the nine interrupt handlers, `0x78B4`, `0x7BF8`, `0x7C04`) | exception entry, interrupt dispatch, thread queue and switch, fault display |

Each file has a header with purpose, inputs, outputs and clobbered registers
per routine, named constants for frame offsets, record fields, CP0 registers
and hardware registers, and comments on the steps. A second reader compared
each family's comments with its code before it was committed; 9, 10 and 11
statements were corrected. Statements the code does not show are marked as
such in the files.

`init_71D0.s` follows `lib/ultralib/src/os/exceptasm.s` block for block and
marks Rare's changes. No text or name was taken from another game's
decompilation.

## Verification on `e1f8d351`

- **Each file, assembled and linked alone at its address** with only its
  address-named externals defined, equals the ROM over its whole range: 96,
  1,936, 3,984 and 3,920 bytes.
- **`./conker build`:** passes; the image check reports
  `build/us/original-assets/conker.us.z64: OK` with the four objects built
  from the maintained files.
- **`./conker game-build`:** passes (`conker.game.us.integrated.bin: OK`).
- **`./conker verify-original-asm <id> --check`:** all 24 main routines report
  `VERIFIED_ORIGINAL_ASM`.
- **Fresh copy:** in `git archive HEAD` unpacked to an empty directory, with no
  `asm/`, no `build/` and no ROM, `make` builds the four objects from the
  maintained files alone.
- **`./conker verify-batch`** on the 24 routines: `BATCH_COMPLETE`, with the
  full test suite (4,037 tests, 44 skipped) passing. An earlier full-suite run
  in this worktree had shown 14 errors; it ran before the worktree's stale
  build outputs were regenerated, and no error remains.
- **`./conker objdiff report`** (at the commit that records this): passes its
  validation.

  | Measure | Before (`main`) | With the four files |
  | --- | ---: | ---: |
  | Matched code bytes | 2,129,728 | 2,139,628 |
  | Complete code bytes | 2,104,712 | 2,114,612 |

  The difference is 9,900 bytes in both rows: the four units, each matched
  and complete in full (88 of 88, 1,924 of 1,924, 3,976 of 3,976 and 3,912 of
  3,912 function bytes; 1, 5, 10 and 8 functions). They are labelled
  `Original assembly`, as `debugger/tlb.s` is. Compared unit by unit with a
  report whose code total is the baseline's, no code unit fell; the only
  units that differ are these four, now named `.s`. Against a report from
  plain `main` (`f8d461e6`) the data total is equal, 64,882,259 bytes, and no
  unit is lower.

  Earlier runs on this branch failed and were fixed before this result: no
  main data proof to reuse; a linked-bytes check that admitted one function
  per unit; and six operands written as constants where the report's target
  keeps symbol references, which left three routines at 99.5% to 99.97% in
  the native comparison although their linked bytes were identical. Those six
  operands are written through the reference's symbols (`D_10001050`,
  `D_80000FF0`, `D_63FFFF`, `D_19EA88`, `D_1A33E8`, `D_80004000`), each with a
  comment giving its value.

## Reproduction

```sh
./conker build
./conker verify-original-asm func_80008120 --check
./conker test tests.test_objdiff_original_asm tests.test_objdiff_report
./conker objdiff report
```
