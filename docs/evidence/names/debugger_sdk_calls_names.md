# Debugger calls to the SDK

[Names and their evidence](README.md)

These US names await review.

The [debugger controller](../../../src/debugger/debugger_0000.c) and
[formatting code](../../../src/debugger/debugger_1AD0.c) call functions
in main. Each JAL takes its top four address bits from the address
of the delay slot. The debugger runs at 0x16000000. A jump there
to the count reader reaches 0x10024770, while the same function in
the main link has the name `osGetCount` at 0x80024770. As with the
[OS callback addresses](os_runtime_entries_names.md), the suffix
distinguishes the runtime address in the shared symbol list.

For all ten names, compare the low 28 bits of the jump target with
the linked SDK symbol in the [US profile](../../../config/profiles/us.yaml).
The targets belong to `writebackdcacheall`, `getcount`, `writebackdcache`,
`virtualtophysical`, `invaldcache`, `string`, `ldiv` and `ll`.
In particular the two divisions returning structs share the `ldiv`
object. Check the function offsets inside each object as well as
the object start.

In the library text, the entry for `strchr` is 0x54 bytes into
`string`. The entries for `lldiv` and `ldiv` are at 0 and 0x100
in `ldiv`. The unsigned remainder and division in `ll` are at 0x2C
and 0x68. Each of the 17 call sites carries a direct R_MIPS_26
relocation to its target.

## Controller transfers and page drawing

| Was | Name | Evidence |
| --- | --- | --- |
| `func_10024F10` | `osWritebackDCacheAll_runtime` | After the page draw, the call at 0x16000E0C writes back the entire data cache before polling input. |
| `func_10024770` | `osGetCount_runtime` | The two wait loops use the CP0 count to set and check the 0x30D40 and 0xC3500 tick deadlines. Six calls link to the count reader. |
| `func_10023D20` | `osWritebackDCache_runtime` | The SI write path passes the buffer and a length of 64 bytes at 0x160019F4, before starting the transfer. |
| `func_100233C0` | `osVirtualToPhysical_runtime` | The call at 0x160019FC converts the buffer address for the SI DRAM address register. |
| `func_10022D10` | `osInvalDCache_runtime` | The SI read path invalidates the same 64 bytes after starting the transfer. The call is at 0x16001A48. |

## Formatter helpers

| Was | Name | Evidence |
| --- | --- | --- |
| `func_10022F14` | `strchr_runtime` | Three calls search the flag and length modifier strings in the format parser. Two share one loop in the source. |
| `func_10023060` | `ldiv_runtime` | Decimal conversion divides the low word by ten at 0x16002B3C and takes both the quotient and remainder. |
| `func_1002682C` | `__ull_rem_runtime` | For the first digit the formatter takes the unsigned remainder at 0x160034C4 and indexes the digit table. |
| `func_10026868` | `__ull_div_runtime` | The quotient at 0x160034FC replaces the 64-bit value being printed. |
| `func_10022F60` | `lldiv_runtime` | Each remaining digit uses the two 64-bit results of signed division at 0x1600355C. The loop tests for a positive quotient. |
