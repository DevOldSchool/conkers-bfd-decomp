# Debugger entry and TLB snapshot

[Names and their evidence](README.md)

These US names await review.

The [fault display](../../../src/main/init_71D0.s) maps the debugger at
`0x16000000` and enters at offset `0xB14`. Its JAL uses the high bits of
the running PC in the `0x10000000` mapping. The [debugger](../../../src/debugger/debugger_0000.c)
takes the snapshot before it checks the PC of the faulting thread.
It then replaces all four entries at index 15 with the saved mapping
at `0x8003C8E8`. The two existing aliases for the last two stores are
exactly 60 bytes past their array bases.

The [capture routine](../../../src/debugger/tlb.s) reads the TLB by index.
The [original span](../debugger/us_debugger_tlb.md) includes eight bytes
of alignment after the 152 instruction bytes. The assembly still uses
the address labels.

## Fault handling

| Was | Name | Evidence |
| --- | --- | --- |
| `func_16000B14` | `debugger_run_fault_ui` | This entry selects a thread, checks the saved cause and PC and dispatches the draw and input callbacks for the current page until the input flags request an exit. |
| `func_16003650` | `debugger_capture_tlb` | After writing each CP0 Index from zero to 31 the routine executes tlbr, reads four CP0 registers and advances four separate pointers. |

## TLB registers

| Was | Name | Evidence |
| --- | --- | --- |
| `D_160038AC` | `gDebuggerTlbEntryLo0` | CP0 register 2 supplies the first store. The PC check tests the valid bit here when page bit 12 is clear. |
| `D_1600392C` | `gDebuggerTlbEntryLo1` | Register 3 supplies the second store. The PC check uses this array for the odd page of each pair. |
| `D_160039AC` | `gDebuggerTlbEntryHi` | Register 10 supplies the third store. The PC comparison clears the low 13 bits of the candidate address before comparing with this value. |
| `D_16003A2C` | `gDebuggerTlbPageMask` | Register 5 supplies the fourth store. The existing index 15 alias at 0x16003A68 is overwritten by the saved page mask. |
