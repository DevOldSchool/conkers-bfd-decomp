# Owners of the code ranges the progress report called unassigned

Evidence kind: `structural_analysis`

[Main boundary review](README.md) · [Residual frontier](main_boundary_residual_frontier.md)

On 2026-12-23 the report listed 3,900 code bytes in units named `unassigned`.
This record settles who owns each range. Every statement about bytes refers to
the US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. "IDO" means
the pinned compiler with the project flags.

| Range | Bytes | Owner | Result |
| --- | ---: | --- | --- |
| main `0x38C0:0x38E0` | 32 | C object with one empty varargs function | unit `init_38C0.c` |
| main `0x39B0:0x39C0` | 16 | C object with one empty function | unit `init_39B0.c` |
| main `0x50A0:0x5570` | 1,232 | one C object, six functions, own `.bss` | unit `init_50A0.c`, [below](#0x50a00x5570-scheduler-start-and-reset-thread) |
| main `0x290D0:0x292F0` | 544 | RSP code built by `librsp` | [below](#0x290d00x292f0-rsp-code) |
| main `0x226B0:0x226F0` | 64 | zero words, no routine | [below](#0x226b00x226f0-zero-words) |
| GAME `0xA9C40:0xAA470` | 2,096 | data of a handwritten assembly object | part of `src/game/game_D5650.s` by a maintainer ruling of 2026-12-23, [below](#game-0xa9c400xaa470-sine-table-and-format-strings) |

## How an object end is recognised

IDO packs the functions of one object without gaps and pads only the end of
the object's `.text` with zero words, up to 12 bytes for a 16-byte boundary.
Zero words after a `jr $ra` and its delay slot therefore mark an object end.
The [motor unit](main_allocator_transfer_controller_boundaries.md#motor-packets-and-initialization-0x55700x5ab0)
was split on the same evidence. No caller is needed for this argument, so the
exhausted selector scans are not repeated and stay negative: neither stub has
a known caller.

## The two stubs

| Address | Words |
| --- | --- |
| `0x800038B0` | `jr $ra`, `nop` (delay slot), **`nop`, `nop`** (end padding of `init_37F0`) |
| `0x800038C0` | `addiu $sp, -8`, four argument stores, `jr $ra`, `addiu $sp, 8`, **`nop`** (end padding) |
| `0x800038E0` | first instruction of `init_38E0` |
| `0x800039A0` | `jr $ra`, `nop` (delay slot), **`nop`, `nop`** (end padding of `init_3930`) |
| `0x800039B0` | `jr $ra`, `nop` (delay slot), **`nop`, `nop`** (end padding) |
| `0x800039C0` | first instruction of `init_39C0` |

Both stubs start directly after the end padding of one object and finish with
end padding of their own, so each is a complete object with one function.

- `void func_800038C0(const char *format, ...) {}` compiles to all 32 bytes.
  The 8-byte frame together with four homed argument registers is what IDO
  gives a function with `...`: four named parameters give no frame. The type
  and name of the first parameter are not known; the bytes only show that the
  function is variadic. It has the shape of a disabled print function.
- `void func_800039B0(void) {}` compiles to all 16 bytes. Its real parameters
  are unknown.

The record claims no purpose, caller or original file name for either.

## `0x50A0:0x5570`: scheduler start and reset thread

This is one IDO C object with six functions. It ends at `0x5560` with
`jr $ra`, the delay slot and two zero words of end padding. The motor unit
follows at `0x5570`.

| Function | Bytes | Content |
| --- | ---: | --- |
| `func_800050A0` | 296 | creates the scheduler queues and starts its thread, with entry `0x100049E0` |
| `func_800051C8` | 32 | puts a client at the head of the list `D_8003B234` |
| `func_800051E8` | 48 | sends the message `D_8003B240` to the queue `D_8003B230` |
| `func_80005218` | 128 | creates the pre-NMI queue and starts its thread, with entry `0x100052A0` |
| `func_80005298` | 8 | empty function |
| `func_800052A0` | 712 | pre-NMI thread: stops audio, video and motors, then waits for the reset |

A C source for the whole object compiles to `0x4D0` bytes of text. Linked with
its text at `0x800050A0` and its `.bss` at `0x8003B260`, it equals all 1,232
ROM bytes, relocated fields included. Its `.bss` is `0x9D0` bytes, and the
linker puts every object at the address the ROM code uses:

| Address | Object |
| --- | --- |
| `0x8003B260` | scheduler stack, 1,024 bytes |
| `0x8003B660`, `0x8003B670`, `0x8003B680` | messages of the three scheduler queues |
| `0x8003B6A0` | scheduler thread, `0x230` bytes |
| `0x8003B8D0` | pre-NMI stack, 256 bytes |
| `0x8003B9D0`, `0x8003B9E8` | pre-NMI queue and its messages |
| `0x8003B9F0` | pre-NMI thread, `0x230` bytes |
| `0x8003BC20` | function-local `static u64`, the time of the reset |

Only this unit refers to these addresses, so the source defines them `static`,
as the [VI unit](../../data-layout/main_init_vi_layout.md) does. Two facts tie
the six functions into one object: the text has no end padding inside the
range, and the compiler output depends on the storage being defined in the same
file. With `extern` declarations the address loads differ.

`config/main/us-sched-bss.ld` places the unit's `.bss` at `0x8003B260` inside
the original main BSS, and `scripts/verify_main_sched_bss.py` checks the
placement and compares the linked code with the ROM. The focused diff does not
compare `.bss` operands, so that link is what proves the addresses.

### The storage order depends on how many symbols the file declares

IDO 5.3 finishes a file's uninitialised `static` definitions at the end of the
translation unit, and the order in which it then lays them out in `.bss`
depends on the number of symbols the file has declared by then, modulo 256.
For most counts the ten objects (nine at file scope and the function-local
`static u64` of `func_800052A0`) come out in source order, which is the ROM's.
For 43 consecutive counts of every 256 the last ones are emitted first. In the
compiled objects the store to the `static u64` goes to offset 0 where the ROM
has `0x9C0`, and the first array moves up by 8 bytes, then by `0x238`, `0x258`,
`0x358`, `0x5A8` and `0x5C8` as the count goes through the range.

While the unit included `globals.h`, every `extern` in that header counted. With
main's header the unit was 27 declarations short of the range. A branch that
turned pool `extern`s into literals took 712 declarations out of `globals.h`
(4,331 to 3,619) and landed inside it: the main build failed in
`scripts/verify_main_sched_bss.py`, with the wrong addresses in every load and
store of the unit's storage. The unit therefore includes only
`types.h`, `libultra_os.h` and `include/main_sched.h`, which declares the 21
globals and the one type it uses. `globals.h` and `game_objects.h` include that
header, so a unit that includes `globals.h` sees the same declarations as
before. Three units include `game_objects.h` without `globals.h`
(`game_1045D0`, `game_105A40`, `game_1E67C0`) and now see the 21 globals as
well; none of them defines storage, and the integrated game build is unchanged. Its
`hoist-externs: leave` note keeps the tool from moving them back
(`docs/code-rules.md`, "A unit with a `hoist-externs: leave` comment").

Compiled with 0 to 255 extra declarations at the end of `globals.h`, the object
is now the same every time. The same test on the earlier source gives ten
different objects, with the wrong ones at 27 to 69 extra declarations. The
unit's own count is still near a range: with four to 46 more declarations in
`main_sched.h` the storage moves, with up to three more or up to 209 fewer it
does not. `types.h`, `libultra_os.h`, the SDK headers they include and the
unit's own prototypes count in the same way.

The same test was run on the nine other units whose objects have a `.bss` of
their own and that include `globals.h` (`game_157840`, `game_20AE20`,
`game_20B0D0`, `game_33990`, `game_49D30`, `game_64120`, `game_C8950`,
`game_CD5A0`, `game_E4070`). Eight give one object for all 256 counts.
`game_157840.c` does not: with 141 to 145 more declarations in `globals.h` its
object changes. It has the same treatment now:
[game unit-defined globals](../../data-layout/game_unit_defined_globals.md). `init_34E0.c` and
`game_45B80.c` already carry the note and do not include `globals.h`.

### The empty function at `0x5298`

`0x80005298` holds a second `jr $ra` and `nop` after the complete epilogue of
`func_80005218`, eight bytes before the next function. Nothing calls it. Two
sources could give such a tail, and both were compiled:

| Source at the end of `func_80005218` | Flags | Bytes at `0x5298` |
| --- | --- | --- |
| `}` followed by `void func_80005298(void) {}` | `-O2 -g3` (project) | `jr $ra`, `nop`: equal to the ROM |
| explicit `return;` and no further function | `-O2 -g3`, `-O2`, `-O1`, `-g` | nothing; `func_800052A0` starts 8 bytes early |
| no `return` and no further function | the same four | nothing; `func_800052A0` starts 8 bytes early |

An explicit `return;` leaves no second epilogue here under any of the four flag
sets. The case of `alCSPGetState`, where `return value;` compiled with plain
`-g` leaves unreachable epilogues, does not apply: with `-g` the whole function
is longer than the ROM's, and one object has one set of flags. The two forms do
not give the same bytes, so the unit has six members. The reference label
`func_80005298` with `size:0x8` in `config/symbols/us.txt` records this; without
it splat ends `func_80005218` at `0x52A0`.

The shape of the reset thread, a function-local `static u64` that is compared in
two empty wait loops, was recognised from `src/lib/reset.c` of the Perfect Dark
decompilation (MIT licence). The code here was written from the Conker bytes.

## `0x290D0:0x292F0`: RSP code

These 544 bytes are not CPU code. `rspboot.o` fills `0x290D0:0x291A0`, and the
first 336 bytes of `asp_overlay0.o` fill `0x291A0:0x292F0`. The build already
assembles both from `src/rsp` into `librsp.a`, and the canonical link takes them
from there; see the
[RSP boundaries](../../libraries/libultra_us_vi_rsp_boundaries.md).

The objdiff report skipped `librsp`, so it had no candidate for them. It now
compares the archive members the link uses. The main range still ends at
`0x292F0`, so the total number of code bytes does not change. Symbols cover 540
of the 544 bytes, and all 540 match in six functions.

## `0x226B0:0x226F0`: zero words

The range is 64 zero bytes between `n_resample.o` and `bzero.o`, and the
[zero-tail record](../../data-layout/main_text_zero_tail_226b0.md) already
classifies it. IDO pads an object with at most 12 bytes, so the range is not
the end of a C object. The report counts 4 bytes because splat ends `func_800226B0` at its first `nop`.

GAME has the same 64 zero bytes before the SDK object `piread`, recorded as
original assembly `func_151EF000`. The same treatment is possible here, but it
needs a `size:0x40` label for `func_800226B0` and the maintainer's approval of
the state. Until then the 4 bytes stay unassigned.

## GAME `0xA9C40:0xAA470`: sine table and format strings

This is data, not code:

| Range | Content |
| --- | --- |
| `0xA9C40:0xAA440` | 512 floats, `sin((i + 1) * pi / 1024)` for `i` from 0 to 511 |
| `0xAA440:0xAA470` | the strings `"%s%sv %f %f %f\n"`, `"%s%sp %f %f %f\n"` and `"n %d %d %d %d\n"`, with zero padding |

The floats are decimal constants with six places: 508 of the 512 equal the
rounded single-precision sine. The zero word before the table, at `0xA9C3C`, is
`sin(0)`, so the table has 513 entries and starts at `0x150A9C3C`. Both address
loads, at `0x150A8464` and `0x150A905C`, build that address, and both are inside
`func_150A81D0`, which is recorded as original assembly. The last word of the
308-byte span of `func_150A9B0C` is therefore data as well.

The owner is the handwritten assembly object that holds `func_150A81D0`. No
code reference to the strings was found. A `.c` file cannot own this range:
IDO puts constants into `.data` or `.rodata`, never between functions in
`.text`. The bytes can only be credited through a maintained assembly source
for that object.

The maintainer ruled on 2026-12-23 that the range belongs to that object. It
is now the end of `src/game/game_D5650.s`, linked as part of `game_D5650.o`,
and the report counts it with that unit as original assembly; it is no longer
an `unassigned` unit. The ruling and the changes are recorded in the
[GAME boundary evidence](../game/mapping/game_reconciled_text_data_tail_aa470.md#owner-of-d_150a9c40-maintainer-ruling-2026-12-23).
(That record counts 500 of the 512 floats as equal to the double-precision
sine rounded to six decimal places, and 505 when the single-precision sine is
rounded; the count of 508 above was not reproduced there.)
