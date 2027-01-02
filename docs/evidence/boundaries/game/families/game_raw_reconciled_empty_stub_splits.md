# Reconciled US empty-stub source families

Evidence kind: `structural_analysis`. Six otherwise complete raw-map families
initially disagreed with the independent US function CSV because the generated
assembly folded an eight-byte `jr $ra; nop` function into a neighbor. Explicit
raw-map splits now regenerate each empty body independently. Raw assembly and
CSV membership therefore agree exactly for every range below.

All outer endpoints are 16-byte aligned, no conditional branch crosses an
endpoint, and every member remains raw assembly.

| Source | US range | Entries | Bytes | Selected | Local edges | Debug strong/mapped | ECTS strong/mapped | Range SHA-1 |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: | --- |
| `src/game/ui/menu_and_match_flow.c` (first seven members; [now extended](#merged-object-at-0x1ddc200x1e84b0)) | `0x1DDC20:0x1DE8F0` | 7 | 3,280 | 4 | 1 | 1/3 | 0/1 | `f8a19829a4c6b3f1ae1cff5c4de0ae85c279493c` |
| `src/game/game_1E30A0.c` | `0x1B5BF0:0x1B6010` | 4 | 1,056 | 2 | 0 | 1/2 | 0/1 | `8ad695a355baed1e4b5e106c88a93788f3d0c4d5` |
| `src/game/game_1890A0.c` | `0x15BBF0:0x15C2F0` | 11 | 1,792 | 6 | 0 | 3/8 | 3/6 | `d8676ceaeb3045b0c78e95ad43df409692788f00` |
| `src/game/ui/text_boxes.c` | `0x16AA70:0x16D400` | 11 | 10,640 | 2 | 4 | 8/9 | 3/5 | `a22d00fa16b83e892dff85af4ec7292670c00b5d` |
| `src/game/game_B4080.c` | `0x86BD0:0x8EF80` | 68 | 33,712 | 0 | 37 | 22/31 | 31/37 | `520b0360123b1c5d26354660d0de72499dac6ea6` |
| `src/game/game_C1D70.c` | `0x948C0:0x94EA0` | 4 | 1,504 | 0 | 1 | 3/4 | 0/0 | `4ca2421127ed45f69df0a39cef0dcc908fb39065` |

The reconciled empty entries are `func_151DE6CC`, `func_151B5E8C`,
`func_1515BE48`, `func_1516D2D8`, `func_15086C68`, and
`func_15094E98`. The regenerated raw files prove each exact two-instruction
body without changing the ROM or hand-writing assembly.

The large `0x86BD0:0x8EF80` controller family contains 37 direct local edges
spanning the range and 31 strong ECTS correlations. The `0x16AA70:0x16D400`
family links its two selected entry points to four later members. The remaining
ranges have exact selections or direct calls plus preserved beta order.

## Merged object at `0x1DDC20:0x1E84B0`

The first reviews registered three adjacent units: `game_20B0D0`
(`0x1DDC20:0x1DE8F0`), `game_20BDA0` (`0x1DE8F0:0x1E24F0`) and `game_20F9A0`
(`0x1E24F0:0x1E84B0`). The two boundaries between them are wrong. The three
ranges are one original object and are now one unit, `src/game/ui/menu_and_match_flow.c`:
57 entries, 43,152 bytes, range SHA-1
`408da2c6b451c0f603932448bdd602086b508f6e`.

The compiler aligns every object's `.data` and `.rodata` to 16 bytes, and it
writes an object's string literals first and its constants and jump tables after
them, each in function order (`game_215960` shows the same order: strings from
`0x800ABAA0`, floats from `0x800ABAD8`). The ROM data of the three ranges fits one
object and not three. In this section, "first", "second" and "third" name the old
units in address order.

- **The strings and constants are interleaved.** The reference reads the
  literals in this order, with one reading function each and no other reader:

  | US range | Contents | Read by functions of |
  | --- | --- | --- |
  | `0x800AB7D4..0x800AB7FF` | strings | first |
  | `0x800AB800..0x800AB89B` | strings and the count table `D_800AB804` | second |
  | `0x800AB89C..0x800AB907` | strings | third |
  | `0x800AB908..0x800AB95F` | three tables | third |
  | `0x800AB960..0x800AB9E3` | jump tables, one float | second |
  | `0x800AB9E4..0x800ABA8F` | floats, jump tables | third |

  The second unit's constants follow the third unit's strings, so neither can
  have a `.rodata` section of its own. The changes of reader at `0x800AB89C` and
  `0x800AB9E4` are also not 16-byte aligned, and the first unit's strings start
  unaligned at `0x800AB7D4`.
- **Two 16-byte blocks of `.data` are shared across the old boundaries.** Four
  functions reproduce the ROM only when a variable is a function-scope static,
  which puts that variable in the function's own object:

  | Function (old unit) | Static | Score as a static | Score as a global |
  | --- | --- | ---: | ---: |
  | `func_151DDC20` (first) | `0x8008FEF4` | 0 | 4200 |
  | `func_151DE8F0` (second) | `0x8008FEFC` | 30 | 3340 |
  | `func_151DF574` (second) | `0x8008FF08..0x8008FF30` | 0 | 12690 |
  | `func_151E43DC` (third) | `0x8008FF3C` | 10 | 650 |

  The scores 30 and 10 are differences in relocation names only. `0x8008FEF4`
  and `0x8008FEFC` lie in one 16-byte block, and so do `0x8008FF30` and
  `0x8008FF3C`, so in each pair the two objects are the same one.
- **The callback table agrees.** The twelve words at `0x8008FDEC..0x8008FE1B`,
  which `func_151E51EC` calls through, are functions of all three old units and
  of no other unit.
- **`.text` has no sign of the old boundaries.** `0x1DE8F0` and `0x1E24F0`
  directly follow a `jr $ra` and its delay slot, with no padding. Both functions
  happen to end on a 16-byte boundary, so this agrees with one object but does
  not prove it.

Limits of this evidence:

- `func_151DDC20`, `func_151DE8F0` and `func_151DF574` were still raw assembly
  when the units were merged. Their scores come from trial C bodies compiled in
  the merged file. All three have since been matched in the merged unit with their
  statics at function scope. The `.rodata` order does not depend on them.
- The start at `0x1DDC20` still rests on the first review. The preceding unit
  `game_20B050` ends without padding and has no `.rodata` or static of its own, so
  it is not excluded that it belongs to this object too.
- The end at `0x1E84B0` is supported by the two padding words after
  `func_151E83E8`, and by the 16-byte aligned `0x800ABA90` and `0x8008FFC0`, where
  the data of `game_215960` starts.

All 51 functions that were matched before the merge keep their focused scores,
and the linked game image still equals the ROM. The first reviews of the other two
ranges are in
[the dispatch controller core](game_raw_dispatch_controller_core.md) and
[the extended code-selected groups](game_raw_extended_code_selected_groups.md#0x1e24f00x1e84b0).
The data extents are described in
[the unit data review](../../../data-layout/game_unit_data.md).

## Durable boundaries after C integration

When a whole source unit becomes one C range, its internal raw-ASM navigation
splits no longer appear in `config/game/us.yaml`. The six registered empty bodies
above therefore also have explicit `type:func` entries in
`config/symbols/game-us.txt`. The [US names](../../../names/empty_entries_and_reset_state.md)
preserve all six boundaries on a fresh split without specifying sizes.

Without these declarations, a fresh split absorbs `func_15086C68` into the
preceding `func_15086BD0` assembly fallback. The separate C empty body then adds
those eight bytes a second time. Every subsequent `game_B4080` function moves by
eight bytes and the two linked jump tables fail ROM verification. Previously
cached raw references retain the earlier split and can hide this defect.
