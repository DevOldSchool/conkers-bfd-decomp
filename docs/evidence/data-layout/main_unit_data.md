# Main unit initialized data

Reviewed `.data` and `.rodata` ownership for eleven completed main source units. Each extent
is mapped in `config/main/private-data.json` (INFO placement, original bytes
stay the ROM backing) and in `config/data/us.json`. The checksum-validated US
ROM (SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`) supplies every payload;
each SHA-256 in the manifest covers the whole extent, compiler padding included.

## Ownership rule

Main links its objects in code order (`config/profiles/us.yaml`), and IDO
aligns each object's `.data` to 16 bytes, so the GAME rule in
[game_unit_data.md](game_unit_data.md#ownership) applies unchanged, including
the maintainer rulings of 2026-12-07 (an extent with both ends fixed is owned
even if other units read globals inside it; the owner defines them, the
others keep `extern`) and 2026-12-12 (one end fixed: the open end goes at the
nearest 16-byte boundary that keeps only the unit's own objects inside).
Main `.data` runs from `0x8002AAD0`; `xprintf.o`'s placed data is at
`0x8002AAF0` and `init_2DB0`'s at `0x8002AB40`-`0x8002AB50` (see
[main_ai_private_data.md](main_ai_private_data.md)).
References below are the raw `%lo` instructions in `reference/us/asm` and
`reference/game/us/asm`; computed (indexed) accesses are not claimed absent.

| Unit | Extent | Payload | Objects |
| --- | --- | --- | --- |
| `init_1050` | `0x8002AAD0`-`0x8002AAF0` | 32 | ROM range table, two flags, two framebuffer pointers (partial evidence) |
| `init_30A0` | `0x8002AB50`-`0x8002AB70` | 32 | PI device manager (28 bytes), PI handle table pointer |
| `init_34E0` | `0x8002AB70`-`0x8002AB90` | 28 (32) | VI device manager |
| `init_39C0` | `0x8002AB90`-`0x8002AC30` | 160 | two 80-byte VI modes (NTSC, MPAL) |
| `init_3C40` | `0x8002AC30`-`0x8002AC50` | 26 (32) | largest free block size, two `s16[5]` alignment tables |
| `init_49E0` | `0x8002AC50`-`0x8002AC70` | 29 (32) | three task pointers, five scheduler flags/values |
| `init_8F90` | `0x8002AE40`-`0x8002B070` | 548 (560) | five audio counters, the two 66-word effect parameter sets |
| `init_B1B0` | `0x8002B070`-`0x8002BA10` | 2,452 (2,464) | sequence count word, 150 sequence entries, two message tables |
| `init_11FA0` | `0x8002BA10`-`0x8002BA20` | 16 | two `f32[2]` selector pairs |
| `init_A420` | `0x8002C200`-`0x8002C220` | 32 | `.rodata`: five float and double literals |
| `init_EB00` | `0x8002C240`-`0x8002C410` | 456 (464) | `.rodata`: sound variant table, 20 halfwords, four float literals |

All objects are zero or plain integers/floats, except the pointer words that
two sections list in the manifest: 16 in `init_B1B0`'s and two in
`init_1050`'s ([contract](../../main-private-data.md)).
Matched C is unchanged apart from replacing each `extern` with its definition
(and completing `struct VideoMode`); the build proves every linked byte of
each whole unit against the ROM.

## init_1050 (start of `.data`)

Decided by the coordinating session on 2026-12-24 under the user's mandate,
as a partial extent under the 2026-12-12 ruling. The evidence is weaker than
for the other units, and this section says where.

The range is the start of main `.data`; `xprintf.o`'s placed data follows at
`0x8002AAF0`. Three objects are linked before `xldtob.o`: the entry stub at
`0x1000`, `init_1050` and `init_1420`.

| Address | Definition | Evidence |
| --- | --- | --- |
| `0x8002AAD0` | `RomRange gGameArchiveRanges[2] = { { (s32)&D_42450, (s32)&D_19EA88 } }` (`include/rom_range.h`) | GAME `func_15116EA4` takes the address and reads a start and an end for a bank number |
| `0x8002AAE0` | `u8 D_8002AAE0 = 0` | `sb`/`lbu` in `50A0` and `5AB0` |
| `0x8002AAE4` | `u8 gControllersInitialized = 0` | `lbu` in `50A0`, `sb` in GAME `61B0` |
| `0x8002AAE8` | `u16 *D_8002AAE8[2]` | `init_1050` stores the two framebuffers it allocates; read by `39C0`, `71D0`, the debugger and GAME |

- **For `init_1050`:** it is the only one of the three objects that refers to
  the range at all (`0x8002AAE8`). The two words at `0x8002AAD0` are the linker
  addresses `D_42450` and `D_19EA88`, the ROM start of the GAME archive index
  and of the debugger; `init_1050` uses the same two symbols in its own code
  to load the GAME data. The end is the fixed one (`xprintf.o` at
  `0x8002AAF0`), and the unit's own object lies in the last 16 bytes, so only
  `0x8002AAE0`-`0x8002AAF0` is certain. That the unit also owns the first 16
  bytes rests on the next point.
- **The entry stub** (80 bytes of handwritten code) clears `.bss`, sets the
  stack pointer and jumps to `0x80005AB0`. It refers to no initialized data.
  That it has no `.data` section is an inference from this, not a proof.
- **`init_1420`** refers to nothing in the range. If the stub has no data and
  `init_1050` ended at `0x8002AAE0`, the last 16 bytes would be `init_1420`'s;
  that would leave `init_1050` without the one object it refers to.
- The second range of the table is zero. Its size of two entries is what the
  bytes allow, not a bound read from code.

The two flags and the pointer pair are read and written by other units, which
keep `extern`. The manifest lists the two pointer words. Compiled and linked
alone at its addresses, the unit equals the ROM in its 976 text bytes and 32
data bytes.

## init_30A0 (PI manager)

`func_800030A0` is the Rare build of libultra `osCreatePiManager`. The pinned
`lib/ultralib/src/io/pimgr.c` (version G: no `__osCurrentHandle`) defines, in
order, `OSDevMgr __osPiDevMgr = { 0 }` (28 bytes) and
`OSPiHandle *__osPiTable = NULL`: 32 bytes. The unit takes the address of
`0x8002AB50` at `0x800030AC` (`addiu $s0, %lo(D_8002AB50)`) and fills all seven
fields. SDK readers keep their own names: `pidma` (`0x80024928`) and
`pigetcmdq` (`0x800275F4`, `0x8002760C` reads the queue field `0x8002AB58`)
read the manager, and `leodiskinit` loads and stores `__osPiTable` at
`0x8002AB6C` (`0x800278C8`, `0x800278E0`). The start follows `init_2DB0`'s
placed extent; the end is fixed by `init_34E0`'s `0x8002AB70`
(`0x800034EC`). `init_3220`, linked between them, cannot start a 16-byte
aligned object inside the manager, so it has no `.data` here. ROM bytes are
all zero.

## init_34E0 (VI manager)

`func_800034E0` is the Rare build of libultra `osCreateViManager`; the pinned
`lib/ultralib/src/io/vimgr.c` defines `OSDevMgr __osViDevMgr = { 0 }`, 28
bytes. The unit takes the address `0x8002AB70` at `0x800034EC` and fills the
fields; no other code refers to the range. Both ends are fixed by the placed
extents of `init_30A0` and `init_39C0`. ROM bytes are all zero.

The unit also has private `.bss` (the VI stack and queues, placed by
`config/main/us-vi-bss.ld`; see [the VI layout](main_init_vi_layout.md)). Its
manifest entry records that `.bss`, so the focused proof places data and
`.bss` in one link. Compiled and linked alone the unit equals the ROM in its
784 text bytes and 32 data bytes, with `.bss` still `0x1070` bytes.

## init_39C0 (VI modes)

`func_800039C0` passes `0x8002ABE0` (MPAL, `osTvType == 2`) or `0x8002AB90`
to `osViSetMode` (`0x80003A84`, `0x80003A90`). Each record is an 80-byte
`OSViMode` (type byte, nine common registers, two five-word field register
sets); the second record ends exactly at `0x8002AC30`, the first address
`init_3C40` reads (`0x80003D5C`). `init_34E0`'s VI device manager occupies
`0x8002AB70`-`0x8002AB8C`, so the start is the only boundary after it.
`init_3BD0`, linked between the two units, has no room for `.data`.
The values are the ROM words: type 0 and `0x1C`, width `0x124` (292) as in
the unit's framebuffer setup, NTSC and MPAL burst/sync/leap words.

## init_3C40 (allocator)

Both ends are fixed: `init_39C0`'s second VI mode ends at `0x8002AC30` and
`init_49E0`'s extent starts at `0x8002AC50`. Only this unit refers to the
range.

| Address | Definition | Evidence |
| --- | --- | --- |
| `0x8002AC30` | `s32 D_8002AC30 = 0x10000000` | `lw` at `0x80003D5C`, address at `0x80004208`, `sw` at `0x80004458` |
| `0x8002AC34` | `s16 offsets[5] = { 3, 7, 0xF, 0x3F, 0x1FFF }` | local of `func_80003C6C`; address at `0x80003C90` |
| `0x8002AC40` | `s16 masks[5] = { ~3, ~7, ~0xF, ~0x3F, ~0x1FFF }` | local of `func_80003C6C`; address at `0x80003C9C` |

`func_80003C6C` copies ten bytes from each table to its frame and then indexes
the copies, which is what IDO emits for an initialized local array: the
initial image goes to `.data` in function order, after the file-scope
definition. The earlier C copied two `extern` structures that wrapped the
arrays; the local arrays give the same text. IDO starts each object on a
four-byte boundary, which gives the two zero bytes at `0x8002AC3E`, and pads
the section to 16 bytes (`0x8002AC4A`-`0x8002AC50`).

## init_49E0 (scheduler)

Both ends are fixed. `init_3C40`'s last reference is `0x8002AC40`
(`0x80003C9C`), leaving `0x8002AC50` as the only boundary; `0x8002AC70` is
libultra `__osHwIntTable` (`sethwinterrupt` stores it at `0x80026AF8`), the
first `.data` word of a later exception-handling object, and the unit's last
reference is `0x8002AC6C`.

| Address | Definition | Evidence |
| --- | --- | --- |
| `0x8002AC50` | `SchedulerTask *D_8002AC50 = 0` | `lw` at `0x80004DF4`, `0x8000502C`; address at `0x80004A6C` |
| `0x8002AC54` | `SchedulerTask *D_8002AC54 = 0` | address at `0x80004A68` |
| `0x8002AC58` | `SchedulerTask *D_8002AC58 = 0` | `sw` at `0x80004F4C` |
| `0x8002AC5C` | `u8 D_8002AC5C = 0` | `lbu` here (`0x80004D50`), in `init_1050`, `init_8F90`, the debugger and `save_slots_and_settings`; `sb` in `50A0` |
| `0x8002AC60` | `s8 D_8002AC60 = 1` | `sb` only, in `game_main_loop` (`0x15018740`, `0x150187C8`) |
| `0x8002AC64` | `s16 D_8002AC64 = 800` | `sh` only, in `game_main_loop` (`0x15018750`, `0x150187D4`) |
| `0x8002AC68` | `s32 D_8002AC68 = -1` | not referenced by native code |
| `0x8002AC6C` | `s8 D_8002AC6C = 0` | `lb`/`sb` at `0x80004B34`, `0x80004BCC`, `0x80004D08` |

Under the 2026-12-07 ruling the unit defines the globals other units read
(`D_8002AC5C`, `D_8002AC60`, `D_8002AC64`); they keep `extern`. The word
`0xFFFFFFFF` at `0x8002AC68` lies inside the fixed extent and no code refers
to it; its definition only reproduces the ROM word and its original type is
unknown. IDO starts each object on a four-byte boundary, which reproduces the
padding after the byte at `0x8002AC5C`; no padding object was added. The
unit's switch table at `0x8002C0A0` is linked from the unit's `.rodata` by
the canonical map.

## init_8F90 (audio driver)

`init_71D0`'s last reference is the word `0x8002AE34` (`0x80007DFC`,
`0x80007EB0`, `0x800080FC`), so `0x8002AE40` is the only boundary before the
unit's first object. The unit reads and writes `0x8002AE40` (`sb`/`lbu` at
`0x8000939C`, `0x800093D8`), `0x8002AE44`, `0x8002AE48`, `0x8002AE4C` and
`0x8002AE50` (19 `%lo` rows in `8F90.s`), and copies the parameter block at
`0x8002AE54` by value: the copy loop starts at `%lo(gAudioEffectParameters)`
(`0x80009050`) and ends at `$t0 + 0x210` (`0x80009094`), so the object is
528 bytes (`s32 [2][66]`) and ends at `0x8002B064`. Each set is a libultra
reverb description (section count, length, then eight words per section):
eight sections, then one. The remaining 12 zero bytes are compiler padding up
to `0x8002B070`, the first address `init_B1B0` reads (`0x8000C818`; its
sequence words follow at `0x8002B074`-`0x8002B080`). `init_A420`, linked between
the two units, cannot start a 16-byte aligned object before `0x8002B070`, so
it has no `.data`. ROM words `0x8002AE40`-`0x8002AE53` are zero.

## init_B1B0 (sequence table)

Both ends are fixed: `init_8F90`'s extent ends at `0x8002B070` and
`init_11FA0`'s starts at `0x8002BA10`. `init_A420`, linked between
`init_8F90` and this unit, refers to nothing here, and `init_EB00`, linked
after it, refers to nothing before `0x8002BA10`.

| Address | Definition | Evidence |
| --- | --- | --- |
| `0x8002B070` | `s32 D_8002B070 = 0` | address at `0x8000C818`, `sw` at `0x8000E764` |
| `0x8002B074` | `SequenceVolumeEntry D_8002B074[150]` (2,400 bytes) | fields read at `+0` (`lhu`), `+4`, `+8` (`lw`) and `+0xC` (`lbu`) with a 16-byte stride; bound `slti 0x96` at `0x8000B33C`, `0x8000DCD4`, `0x8000E134` |
| `0x8002B9D4` | `s32 D_8002B9D4[8] = { 1 }` | address taken at `0x8000B378`, `0x8000DD08` and stored in each record; `func_8000CEAC` indexes it by a bit number below 16 |
| `0x8002B9F4` | `u16 D_8002B9F4[8] = { 1, 3, 4, 8, 16, 32 }` | address taken at `0x8000B37C`, `0x8000DD0C`; `func_8000CEAC` indexes it by `message & 7` |

Entry 149 ends at `0x8002B9D4`, so nothing separates the table from the word
table. The eight words end at `0x8002B9F4` and the eight halfwords at
`0x8002BA04`; the last 12 bytes are section padding. The count of eight words
is what fits between the two tables: the code tests up to 16 bits, but the
ROM has room for eight words only. The 16 bytes `0x8002B9D0`-`0x8002B9E0`
were once placed as SDK `syncputchars` data; see the
[withdrawal](../libraries/libultra_us_data_object_bounds.md#withdrawn-syncputcharso-data-at-0x2b9d0).

Sixteen entries hold a callback. All are functions of this unit, stored at
the address the image runs them at. For example, the table points to
`music_update_cue_and_cavern_runtime` at `0x1000B638` for the function
`music_update_cue_and_cavern` linked at `0x8000B638`. The manifest lists
the 16 words by address. See the [runtime callback names](../names/music_sequence_runtime_callbacks_names.md).

**Report reference.** The reference built from the disassembly read this
range differently from the source: it typed the table's rows as bytes (after
the byte load at `0x8002B080`) and split it at each address the code names, so
the 16 callback words were plain bytes and none of the 2,464 bytes counted as
matched. Two inputs of the reference are corrected; the object and the linked
bytes are unchanged.

- `config/symbols/us.txt` gives the four definitions their sizes
  (`0x4`, `0x960`, `0x20`, `0x10`), and the table the type `u32` so that its
  rows are words.
- `config/relocs/main-data-us.txt` lists the 16 callback words by ROM address
  and target, spelled `D_1000xxxx` as in the manifest. The report uses the
  function name recorded at that exact runtime address in `config/symbols/us.txt`
  when the original word agrees. Without a recorded name the address label
  stays. Without a relocation row the disassembler names the word
  `func_1000xxxx`.

A single-unit comparison with the pinned objdiff shows 2,464 of 2,464 bytes
matched. It drops to 0 for each of three damaged cases: the first callback
pointing to the second function, one changed volume byte, and a reference
built without one of the 16 rows. Each case damages one word; objdiff scores a
data section as a whole. The code reference now spells the field addresses
`D_8002B074 + 0x4`, `+ 0x8` and `+ 0xC`; `func_8000CDA0`, `func_8000D2F8` and
`func_8000E134`, which use them, still give `CURRENT (0)`. The image was not
rebuilt after this change; the next build splits the raw data again with the
new sizes and must still equal the ROM.

The earlier C read the flags, callback and marker fields through three more
`extern` arrays that started 4, 8 and 12 bytes into the table. With the table
defined, the code indexes the one table and the text is unchanged. Compiled
and linked alone at its addresses, the unit equals the ROM in its 14,672 text
bytes, the 2,464 data bytes and the 32-byte literal pool.

## init_11FA0 (selector pairs)

`func_80012020` copies two eight-byte `f32[2]` pairs by value from
`0x8002BA10` (`0x80012044`) and `0x8002BA18` (`0x8001205C`): `{0, 0}` and
`{11025, 11025}`. No other code refers to them. The end is fixed: the
`n_sndplayer.o` library placement starts at `0x8002BA20`. The start has one
end open (2026-12-12 ruling): `init_B1B0` reads the halfword table at
`0x8002B9F4` (`0x8000B37C`, `0x8000DD0C`), so references alone leave the start
at `0x8002BA00` or `0x8002BA10`; the extent is placed at `0x8002BA10`, the
nearest boundary that keeps only this unit's objects. The table at
`0x8002B9F4` has eight halfwords and ends at `0x8002BA04`, which settles the
question: the 16 bytes at `0x8002BA00` are the end of `init_B1B0`'s section. The unit's `.rodata` pool at
`0x8002C410` keeps its existing contract.

## init_A420 and init_EB00 (`.rodata` literals and tables)

Main `.rodata` follows the same link order: `init_49E0`'s switch table at
`0x8002C0A0`, `init_B1B0`'s pool at `0x8002C220`
([record](main_b1b0_literal_pool.md)) and `init_11FA0`'s pool at `0x8002C410`
were placed earlier. Inside an object IDO emits `const` definitions in source
order before every float literal and switch table
([rule](game_rodata_tables.md)).

`init_A420`: `0x8002C200`-`0x8002C220`. The start is the end of the placed
exception tables (`0x8002C1B0`-`0x8002C200`); the end is `init_B1B0`'s pool.
`func_8000A420` reads `0x8002C200` (`lwc1` at `0x8000A528`), `0x8002C208`
(`ldc1` at `0x8000A588`) and `0x8002C210` (`0x8000A600`); `func_8000B060`
reads `0x8002C214` (`0x8000B074`) and `0x8002C218` (`0x8000B0B4`).
Nothing else refers to the range. The values are `0.01f`, `128 / pi` as a
double (`40.74366543152521`), `256 / 360` as a float and again `0.01f` and
`128 / pi`: literals in function order, each double on an eight-byte boundary.
The C had read them through `extern` names; with the literals written in place
the text is the same and the pool is these 32 bytes.

`init_EB00`: `0x8002C240`-`0x8002C410`. Both ends are fixed by the two placed
pools.

| Address | Definition | Evidence |
| --- | --- | --- |
| `0x8002C240` | `const SoundVariant D_8002C240[20][5]` (400 bytes) | address at `0x80011EE4` in `func_80011EB8`, indexed by group (20 bytes) and variant (4 bytes) |
| `0x8002C3D0` | `const u16 D_8002C3D0[20]` (40 bytes) | no reference in main, GAME or debugger assembly |
| `0x8002C3F8` | `0.01f`, `0.1f` | `lwc1` at `0x8000F278`, `0x8000F298` |
| `0x8002C400` | `367.0f`, `0.3f` | `lwc1` at `0x80011A48`, `0x80011A98` |

The 40 bytes at `0x8002C3D0` lie between the unit's table and its first
literal, so by the order rule they are a `const` object of this unit. No
`%lo` row in the main, GAME or debugger reference names them; their type is
unknown beyond halfwords. The zero halfword at `0x8002C3F4` is not padding,
because a literal could start there; the one at `0x8002C3F6` may be a 20th
element or alignment, so the count is 19 or 20. The definition only
reproduces the ROM bytes.

The 20 rows of the variant table are not a proven bound. The index is
`func_8510F8CC(arg0)`, which is `arg0 & 0x1F` in GAME, so rows 20 and 21 are
reachable in principle, and 40 bytes are exactly two rows. Read as rows they
make no sense, though: the first sounds would be 7500, 9000, 22000 and 16382,
above the limit `0x6E2` that `func_8000F568` checks, and the fifth variant
would not be the `{ 683, 4 }` of every other used row. The last eight bytes
(`0x8002C408`-`0x8002C410`) are section padding.

Each of the three units was compiled with the pinned flags and linked alone at
its ROM addresses: the whole text and the whole section equal the ROM
(`init_3C40` 2,096 + 32 bytes, `init_A420` 3,472 + 32, `init_EB00`
13,472 + 464).

## Not mapped

- `0x8002AC70`-`0x8002AE40` and `0x8002C0C0`-`0x8002C1B0` are the data of the
  maintained assembly units `init_71D0` and `init_6240`; see
  [maintained assembly](../boundaries/main/main_maintained_assembly.md#data-of-two-units).
- `0x8002BBE0`-`0x8002BC10` is the `.data` of the SDK member `n_drvrNew.o`; see
  [SDK data objects](../libraries/libultra_us_data_object_bounds.md).
- `0x8002C930`-`0x8002C960` (48 bytes) has no owner among main's units. It
  holds five display-list commands (clear and set geometry mode, set other
  mode, pipe sync, end of list) and eight zero bytes, the last bytes of main
  `.rodata` after `libm_vals.o`. Only GAME `func_1501A39C` takes the address
  (it writes a display-list call to it); no main object refers to it. The
  coordinating session allowed a typed data-only file "original file unknown"
  for it on 2026-12-24, under the user's mandate. The file is
  `src/main/data/main_data_8002C930.c` (`const Gfx gViewSetupDL[5]`). IDO
  puts the 40 bytes in `.rodata` and pads the section to 16, which gives the
  48 bytes; the canonical map links that section from the file's own object,
  and the ROM comparison of the build is the check. The file names no original
  file. The range lies after the `.rodata` of main's units and of its SDK
  members (`libm_vals.o` is the last) and before the RSP data, so its object
  was linked after them: an object of its own, or a library member that has
  not been identified; nothing in the ROM decides. `config/data/us.json` records the
  file as the owner, and `config/symbols/us.txt` gives `gViewSetupDL` its 40
  bytes, so that the report's reference ends the symbol where the object does
  and leaves the eight alignment bytes unnamed.
