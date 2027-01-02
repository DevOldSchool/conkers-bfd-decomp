# Main routines called from GAME

[Names and their evidence](README.md)

These US names await review.

Each of the 14 direct calls takes the top four bits of its destination
from the GAME program counter. The addresses below use the 0x10000000
mapping of [main](../../../config/profiles/us.yaml). The
[OS callback names](os_runtime_entries_names.md) use the same suffix.
The suffix matters for these calls.

- The out-of-line `sqrtf` in main executes `sqrt.s` in the return delay
  slot. The [SDK linker script](../../../config/game/us-sdk.ld) also
  binds `sqrtf` at 0x10026530. The intrinsic in the view code generates
  an inline instruction with no call relocation.
- A [second copy](../../../config/game/us.yaml) of `osPfsInit` is linked
  at 0x151EF450. The controller uses the main copy at 0x80027660.
  Its three argument types agree with `PR/os_pfs.h`.
- The exception stub executes `syscall` and returns. Its four calls
  are separate from the preceding GAME diagnostic calls.

## Out-of-line square root

| Was | Name | Evidence |
| --- | --- | --- |
| `func_10026530` | `sqrtf_runtime` | Nine calls link to the SDK square root. Three in [the view matrix](../../../src/game/collision/collision_queries_and_triggers.c) precede the intrinsic pragma in that same file. The [look-at transform](../../../src/game/math/matrix_transforms.c) makes three more. Quaternion conversion makes two and the arctangent makes one. |

## Controller Pak detection

| Was | Name | Evidence |
| --- | --- | --- |
| `func_10027660` | `osPfsInit_runtime` | The [controller initializer](../../../src/game/system/controller_init.c) passes the serial queue, an OSPfs and the channel at 0x150063E4. PFS_ERR_ID_FATAL and PFS_ERR_DEVICE (10 and 11) lead to a motor probe. |

## Display list diagnostics

| Was | Name | Evidence |
| --- | --- | --- |
| `func_10007DA0` | `exception_raise_syscall_runtime` | On four error paths [command validation](../../../src/game/rendering/display_list_checker.c) sets the last activity, calls a GAME routine, changes the frame buffer index and calls the [system call stub](../../../src/main/init_71D0.s) at 0x80007DA0. |
