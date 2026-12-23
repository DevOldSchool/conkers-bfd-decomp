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
| main `0x50A0:0x5570` | 1,232 | one C object, six functions, own `.bss` | [below](#0x50a00x5570-scheduler-start-and-reset-thread) |
| main `0x290D0:0x292F0` | 544 | RSP code built by `librsp` | [below](#0x290d00x292f0-rsp-code) |
| main `0x226B0:0x226F0` | 64 | zero words, no routine | [below](#0x226b00x226f0-zero-words) |
| GAME `0xA9C40:0xAA470` | 2,096 | data of a handwritten assembly object | [below](#game-0xa9c400xaa470-sine-table-and-format-strings) |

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
