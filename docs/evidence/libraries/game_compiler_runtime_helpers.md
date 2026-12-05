# Compiler 64-bit shift helpers called from game C

IDO emits a call to its `ll.o` runtime when C shifts a 64-bit value with the
operator (`(u64)1 << n`, `mask >> n`). The raw GAME reference names the callee by
address. The helpers live in the main executable beside the two that
`config/game/us-sdk.ld` already binds for the controller objects
(`__ull_div=0x10026868`, `__ll_mul=0x10026968`; see
[game_sdk_controller_objects.md](game_sdk_controller_objects.md)).

| Helper | Address | US ROM body (main code image) |
|---|---|---|
| `__ull_rshift` | `0x10026800` | `sw`×4, `ld`, `ld`, `dsrlv`, `dsll32`, `dsra32`, `jr`, `dsra32` |
| `__ull_div` | `0x10026868` | `sw`×4, `ld`, `ld`, `ddivu` … (already bound) |
| `__ll_lshift` | `0x100268A4` | `sw`×4, `ld`, `ld`, `dsllv`, `dsll32`, `dsra32`, `jr`, `dsra32` |
| `__ll_mul` | `0x10026968` | `sw`×4, `ld`, `ld`, `dmultu` … (already bound) |

The order and bodies are those of libultra `ll.c`
(`__ull_rshift`, `__ull_rem`, `__ull_div`, `__ll_lshift`, …).

`config/game/us-sdk.ld` binds `__ull_rshift` and `__ll_lshift` at these
addresses. `scripts/linked_aliases.py` (`COMPILER_RUNTIME`) lets the linked
proof treat `jal __ll_lshift` and the reference's `jal func_100268A4` as the
same call: only for a GAME candidate, only for a `jal`, only when the reference names exactly that
address, and only if the linked bytes equal the ROM. First user:
`func_15017B20` (`src/game/game_44C40.c`).
