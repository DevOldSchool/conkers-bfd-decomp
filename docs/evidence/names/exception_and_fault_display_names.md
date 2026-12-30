# US exception dispatch and fault display

[Names and their evidence](README.md)

These US names await review.

The [exception source](../../../src/main/init_71D0.s) identifies the SDK
blocks and the changes in this build. Compare `lib/ultralib/src/os/exceptasm.s`,
`setintmask.s`, `seteventmesg.c`, `initialize.c` and `maptlbrdb.s` in that
directory. The [main link](../../../Makefile) supplies the addresses of the
SDK references. The assembly files keep their original labels and the eight
registered spans of the exception unit stay intact.

The SDK copies the four-instruction vector at its runtime address
`__osExceptionPreamble` (`0x100071D0`). The cached alias in the US split
needs a separate name. Its registered span starts with those four instructions
and includes the dispatch code. The absolute jump enters the runtime mapping
at `0x100071E0`.

The two cache limits keep their absolute spellings in the maintained
assembly. The last data cache line of page zero is at `0x80000FF0`. The
instruction cache loop uses `0x80004000` as its inclusive upper bound.
Neither constant refers to an object at that address.

## Interrupt entry and thread queues

| Was | Name | Evidence |
| --- | --- | --- |
| `func_800071D0` | `__osExceptionPreamble_cached` | The first four instructions form the vector copied at startup. They load the absolute address of the next block, jump to it and leave a delay slot. |
| `D_100071E0` | `__osException` | The vector jumps here. The handler saves the temporary registers, reads CP0 Cause and Status, and routes each exception. |
| `func_8000777C` | `exception_handle_fault` | The fault path records the faulted thread, marks it stopped and calls the display before posting the fault event. The same span contains send_mesg and the yield code. |
| `func_800079D8` | `__osEnqueueThread` | The loop inserts the thread after all equal or higher priorities. It updates both the next link and the thread's queue pointer. |
| `func_80007A24` | `__osPopThread` | This returns the old queue head and replaces it with the head's next link. |
| `func_80007A38` | `__osDispatchThread` | This selects the first runnable thread, restores its saved context and interrupt masks and leaves with eret. The US version restores all 32 floating-point registers. |
| `func_80008120` | `osMapTLBRdb` | The [fixed mapping](../../../src/main/init_8120.s) matches the SDK entry called by osInitialize. It writes TLB entry 1 for the virtual pair starting at 0xB8000000, then restores EntryHi. |
| `D_80037E40` | `__osThreadSave` | This scratch thread receives the initial register and Status saves before the dispatch path uses the running thread. The SDK handler names the same object. |
| `D_80042910` | `__osEventStateTab` | The event number times eight indexes a pair of queue and message words. The linked seteventmesg object defines the 15 pairs. |
| `D_8002AC70` | `__osHwIntTable` | The SDK link binds this name to the five handler slots at the start of the data in the exception unit. All five start at zero. |
| `D_8002C850` | `__osRcpImTable` | The thread and global RCP masks select a halfword before the write to MI_INTR_MASK_REG. The SDK object in setintmask.s defines all 64 halfwords. |

## Fault display

| Was | Name | Evidence |
| --- | --- | --- |
| `func_80007DA0` | `exception_raise_syscall` | This entry executes syscall, then returns. It has no arguments or setup. |
| `func_80007DAC` | `fault_display_and_start_debugger` | When enabled this draws the faulting thread's saved PC and registers, reads the debugger overlay from ROM, maps it and calls offset 0xB14. |
| `D_8003C8FC` | `gFaultSavedStackPointer` | This word saves the incoming stack pointer before the overlay load and restores it at the common exit. |
| `D_8003C8F8` | `gFaultReturnAddress` | The display routine saves its return address here. A nonzero debugger result replaces it with the runtime address that puts the interrupted thread first. |
| `D_10007760` | `exception_prepend_running_runtime` | When the debugger returns nonzero, the code at 0x80008084 loads this continuation and stores it as the fault handler return address. The [queue code](../../../src/main/init_71D0.s) at 0x80007760 links the interrupted thread before the current head and jumps to the dispatcher. |
| `D_16005958` | `gDebuggerStackTop` | The loader subtracts the debugger base from this address and adds the offset to the load destination to set the new stack pointer. |
| `D_8002AE34` | `gFaultDisplayPosition` | The low five bits select the column. The remaining bits of the low halfword determine the row. The display advances this word after a fault and clears it after the debugger exits. |
| `D_10007C04` | `fault_set_display_cursor_runtime` | The two drawing paths call this helper with jalr. It gets both frame buffers, computes the pixel address and returns the glyph table and buffer separation. |
| `func_80007C74` | `fault_draw_hex_word` | Eight low nibbles select digits and letters in right to left order. Each glyph is written into both frame buffers. |
| `D_8002AC84` | `gFaultGlyphRows` | The renderer indexes each glyph by eight bytes. Bit seven is the leftmost pixel of a row. The 45 glyphs cover the space, punctuation, digits and uppercase letters used on this display. |

## Messages

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8002ADEC` | `gFaultExitText` | The return path draws EXITED OK after the debugger returns. |
| `D_8002ADF6` | `gFaultCheckingText` | This zero-terminated string reads CHECKING. No caller of this string is known. |
| `D_8002ADFF` | `gFaultDmaStartText` | The display draws DMAING before the ROM transfer. |
| `D_8002AE06` | `gFaultDmaCompleteText` | The PI wait loop has finished when the display draws DMA-OK. |
| `D_8002AE0D` | `gFaultDmaFailedText` | On the failed transfer path the display draws DMA-FAILED and stops. |
| `D_8002AE18` | `gFaultTlbReadyText` | The display draws TLB-OK after mapping the debugger and before jumping into it. |
| `D_8002AE1F` | `gFaultSkipDebuggerText` | The display takes the ERROR SKIPING DEBUG path when the position has reached 0x240. |

## GAME and debugger ROM ranges

| Was | Name | Evidence |
| --- | --- | --- |
| `D_42450` | `gGameArchiveRomStart` | The first word of `gGameArchiveRanges` and the base for both the paging index and the packed data offset in `main_thread`. The US [compression layout](../../../config/rzip_layouts.json) starts GAME here. |
| `D_19EA88` | `gDebuggerRomStart` | The [fault loader](../../../src/main/init_71D0.s) passes this ROM address to the PI transfer. It is also the exclusive upper bound of GAME in `main_thread` and `gGameArchiveRanges`. |
| `D_1A33E8` | `gDebuggerRomEnd` | The fault loader subtracts the start from this address to request 0x4960 bytes. The [debugger image](../debugger/us_debugger_overlay.md) ends here after its read-only data. |
