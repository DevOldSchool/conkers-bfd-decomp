# Debugger input, pages and thread display

[Names and their evidence](README.md)

These US names await review.

[The debugger loop](../../../src/debugger/debugger_0000.c) starts
at 0x16000B14. It selects a framebuffer, retains the thread for the
display routines and dispatches one pair of callbacks per page.
The [initialized data reconstruction](../debugger/us_debugger_data_reconstruction.md)
fixes the extents. The [SDK thread context](../../../lib/ultralib/include/PR/os_thread.h)
identifies the saved PC, cause, stack pointer and floating-point state.
The address labels for the debugger routines remain unchanged.

## Input and dispatch

| Was | Name | Evidence |
| --- | --- | --- |
| `D_160036F0` | `gDebuggerPads` | Four OSContPad slots passed to the read routine at 0x16001830. The input loop uses the first slot. |
| `D_160036F3` | `gDebuggerStickY` | Signed byte 3 of pad 0. The stack page tests this alias against 40 and -40. |
| `D_16003890` | `gDebuggerPressed` | Buttons and stick directions present now and absent in the preceding sample. The page handlers consume this word. |
| `D_16003894` | `gDebuggerHeld` | Current buttons extended with four direction bits above bit 15. The stick tests use thresholds of plus and minus 51. |
| `D_16003898` | `gDebuggerPreviousHeld` | Saved before sampling. XOR with the new value followed by AND with the new value gives the pressed mask. |
| `D_16003AF4` | `gDebuggerPage` | Starts at zero. The first input callback moves to page 1. The register and stack choices select 2 and 3. |
| `D_16003AF8` | `gDebuggerDrawCallbacks` | Four functions selected before the input loop, in order for the opening screen, menu, register view and stack view. |
| `D_16003B08` | `gDebuggerInputCallbacks` | Four functions selected by the same page after updating the button mask. Their results control the loop. |
| `D_16003B1C` | `gDebuggerMenuSelection` | Up and down wrap through three items. A selects the register page, stack page or exit. |
| `D_16003B20` | `gDebuggerMenuLabels` | Two pointers used for the register and stack choices. The label for item 2 is chosen separately. |

## Fault and register views

Compare the first labels with [the activity constants](../../../include/activity_ids.h).
This identifies the table contents without assuming every label is
drawn. The menu's third item depends on the saved PC page and cause.
[The GAME trap](../../../src/game/system/game_raise_syscall.s) places its syscall
first so the PC distinguishes a stop there from an ordinary syscall.
The [TLB capture](../debugger/us_debugger_tlb.md) supplies the entries
used in the PC check.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_16003708` | `gDebuggerActivityNames` | Table of 57 labels. The opening rows correspond to the character, placed object, task and effect activities. |
| `D_160037F0` | `gDebuggerRegisterDescriptors` | Each triple holds two label characters and a word index. The register display prints thread word index + 1. |
| `D_16003848` | `gDebuggerExceptionNames` | Sixteen strings indexed by the low four exception code bits from the saved cause shifted right by two. |
| `D_1600389C` | `gDebuggerThread` | The thread selected for the display. Its context supplies the registers and the stack pointer. |
| `D_160038A4` | `gDebuggerGameSyscall` | Set when the saved cause is 0x20 and the PC is the syscall instruction at 0x150AD770. Changes the menu text and suppresses advancing the PC. |
| `D_16003AF0` | `gDebuggerPcPageValid` | Defaults to one outside the GAME segment. Within GAME it requires a matching TLB page with the valid bit on the selected even or odd half. |
| `D_16003B28` | `gDebuggerRegisterPage` | Page 0 shows the CPU registers. Pages 1 and 2 select the two halves of the floating-point register file. |
| `D_16003B30` | `gDebuggerFpCauseNames` | Six pointers selected by consecutive bits of the saved floating-point status from bit 12. |
| `D_16003B48` | `gDebuggerRegisterLabelTemplate` | The register renderer copies the four bytes and overwrites the first two with each register name. A space and terminator remain. |
| `D_16003B4C` | `gDebuggerStackWordOffset` | Added to the saved stack pointer as a word index. The input handler clamps it to 0 through 200. A decrement at zero alone gives no redraw, while an increment at 200 still does. |

## Text rendering

| Was | Name | Evidence |
| --- | --- | --- |
| `D_16003888` | `gDebuggerFrameBufferIndex` | Starts at zero. Set to one if the VI's current frame pointer equals the second framebuffer. |
| `D_1600388C` | `gDebuggerColor` | The RGB setter packs the three bytes into RGBA5551. The glyph and rectangle loops write this halfword. |
| `D_160038A0` | `gDebuggerFirstTextRow` | The character, integer and string routines compare positions with this value shifted left by five. |
| `D_160038A8` | `gDebuggerFrameWidth` | Starts at 292. The pixel loops use it as a row stride. The address helper doubles it for halfword pixels. |
| `D_16003B50` | `gDebuggerDecimalPowers` | Ten powers from 1 through 1000000000 used for division and remainder during decimal output. |
