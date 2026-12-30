# Debugger text and display helpers

[Names and their evidence](README.md)

These US names await review.

The [debugger display](../../../src/debugger/debugger_0000.c) uses a fixed glyph atlas followed by 109 strings. Their [reviewed boundaries](../debugger/us_debugger_data_objects.json) identify the start of each object. [Asset generation](../../../scripts/debugger_assets.py) resolves the C names at those addresses. These identifiers describe the US text and its use. The two copies of the float format, placeholder and empty prefixes have independent addresses.

The four tables below contain 32-bit pointers. Each entry lists the address of the pointer as well as the original string label. The [formatting unit](../../../src/debugger/debugger_1AD0.c) supplies the buffer writer and the varargs wrapper.

## Drawing and formatting

| Was | Name | Evidence |
| --- | --- | --- |
| `func_16000F8C` | `debugger_draw_float` | Checks the text position and IEEE exponent, then draws the placeholder or a formatted decimal float. |
| `func_16001390` | `debugger_fill_rect` | Fills an inclusive pixel rectangle in gDebuggerColor, advancing by gDebuggerFrameWidth at each row. |
| `func_16001A6C` | `debugger_float_is_subnormal_or_nonfinite` | Accepts the nonzero patterns with exponent 0 or 255. Both signs of zero return false. |
| `func_16001B34` | `debugger_sprintf` | Sends the varargs to the formatted output routine with the advancing buffer writer. It terminates the result for nonnegative lengths. |
| `D_16003CE0` | `gDebuggerGlyphAtlas` | The glyph renderer indexes eight bytes per character starting at code 0x20. The 768 bytes contain 96 glyphs. |

## Activity messages

gDebuggerActivityNames has 57 entries. The names describe the messages in table order and do not establish which runtime paths can display them.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_16003FE0` | `gDebuggerActivityNoneText` | Entry 0 at 0x16003708. |
| `D_16003FE4` | `gDebuggerActivityUpdateCharsText` | Entry 1 at 0x1600370C. |
| `D_16003FF4` | `gDebuggerActivityDrawCharsText` | Entry 2 at 0x16003710. |
| `D_16004000` | `gDebuggerActivityUpdateDbObjectsText` | Entry 3 at 0x16003714. |
| `D_16004010` | `gDebuggerActivityDrawDbObjectsText` | Entry 4 at 0x16003718. |
| `D_1600401C` | `gDebuggerActivityTaskText` | Entry 5 at 0x1600371C. |
| `D_16004024` | `gDebuggerActivityExecuteTaskText` | Entry 6 at 0x16003720. |
| `D_16004030` | `gDebuggerActivityEffectsText` | Entry 7 at 0x16003724. |
| `D_16004038` | `gDebuggerActivityUpdateFrontendText` | Entry 8 at 0x16003728. |
| `D_16004048` | `gDebuggerActivityDrawFrontendText` | Entry 9 at 0x1600372C. |
| `D_16004058` | `gDebuggerActivityUpdateMainViewText` | Entry 10 at 0x16003730. |
| `D_16004070` | `gDebuggerActivityGraphicsLockupText` | Entry 11 at 0x16003734. |
| `D_1600407C` | `gDebuggerActivityMainCodeLockupText` | Entry 12 at 0x16003738. |
| `D_1600408C` | `gDebuggerActivityDeliberateLockupText` | Entry 13 at 0x1600373C. |
| `D_160040A4` | `gDebuggerActivitySchedulerText` | Entry 14 at 0x16003740. |
| `D_160040B0` | `gDebuggerActivityAudioTimerText` | Entry 15 at 0x16003744. |
| `D_160040BC` | `gDebuggerActivitySchedulerCpuLockupText` | Entry 16 at 0x16003748. |
| `D_160040D4` | `gDebuggerActivityCutsceneBitsFullText` | Entry 17 at 0x1600374C. |
| `D_160040F0` | `gDebuggerActivityDownloadTooLargeText` | Entry 18 at 0x16003750. |
| `D_1600411C` | `gDebuggerActivityCompressedDownloadTooLargeText` | Entry 19 at 0x16003754. |
| `D_16004154` | `gDebuggerActivityDownloadSizeMismatchText` | Entry 20 at 0x16003758. |
| `D_16004170` | `gDebuggerActivityEmptyLevelInfoText` | Entry 21 at 0x1600375C. |
| `D_16004190` | `gDebuggerActivityDbObjectSpaceText` | Entry 22 at 0x16003760. |
| `D_160041B0` | `gDebuggerActivityVisibleTriangleSpaceText` | Entry 23 at 0x16003764. |
| `D_160041D4` | `gDebuggerActivityMoveThingOnObjectText` | Entry 24 at 0x16003768. |
| `D_160041EC` | `gDebuggerActivityCharacterHeapFullText` | Entry 25 at 0x1600376C. |
| `D_16004218` | `gDebuggerActivityAnimationTableMemoryText` | Entry 26 at 0x16003770. |
| `D_16004244` | `gDebuggerActivityCharacterInfoMemoryText` | Entry 27 at 0x16003774. |
| `D_16004274` | `gDebuggerActivityTooManyLightsText` | Entry 28 at 0x16003778. |
| `D_16004298` | `gDebuggerActivityWrongLightCountText` | Entry 29 at 0x1600377C. |
| `D_160042C4` | `gDebuggerActivityCharacterDecompressionLimitText` | Entry 30 at 0x16003780. |
| `D_160042E8` | `gDebuggerActivityDisplayListStillAllocatedText` | Entry 31 at 0x16003784. |
| `D_16004304` | `gDebuggerActivityHeapExhaustedText` | Entry 32 at 0x16003788. |
| `D_1600431C` | `gDebuggerActivityHeapBlockErrorText` | Entry 33 at 0x1600378C. |
| `D_16004330` | `gDebuggerActivityHeapSizeErrorText` | Entry 34 at 0x16003790. |
| `D_16004340` | `gDebuggerActivityHeapErrorText` | Entry 35 at 0x16003794. |
| `D_1600434C` | `gDebuggerActivityInvalidTextureText` | Entry 36 at 0x16003798. |
| `D_16004364` | `gDebuggerActivityDisplayListFullText` | Entry 37 at 0x1600379C. |
| `D_16004378` | `gDebuggerActivitySafetyListFullText` | Entry 38 at 0x160037A0. |
| `D_16004398` | `gDebuggerActivitySafetyListCommandLimitText` | Entry 39 at 0x160037A4. |
| `D_160043C8` | `gDebuggerActivityHitPolygonTriangleSpaceText` | Entry 40 at 0x160037A8. |
| `D_160043EC` | `gDebuggerActivityHitPolygonTreeSpaceText` | Entry 41 at 0x160037AC. |
| `D_16004410` | `gDebuggerActivityHitApdRangeText` | Entry 42 at 0x160037B0. |
| `D_16004428` | `gDebuggerActivityHeapLowPriorityLimitText` | Entry 43 at 0x160037B4. |
| `D_16004440` | `gDebuggerActivityScStackOverflowText` | Entry 44 at 0x160037B8. |
| `D_16004454` | `gDebuggerActivityWetCharacterMatrixRangeText` | Entry 45 at 0x160037BC. |
| `D_16004474` | `gDebuggerActivityCharacterNodeMatrixRangeText` | Entry 46 at 0x160037C0. |
| `D_16004494` | `gDebuggerActivityCharacterFireMatrixText` | Entry 47 at 0x160037C4. |
| `D_160044B4` | `gDebuggerActivityAudioCommandListErrorText` | Entry 48 at 0x160037C8. |
| `D_160044D0` | `gDebuggerActivityAudioCacheDmaPendingText` | Entry 49 at 0x160037CC. |
| `D_160044F0` | `gDebuggerActivityAudioCacheDmaStartFailedText` | Entry 50 at 0x160037D0. |
| `D_16004514` | `gDebuggerActivityEffectStackOverflowText` | Entry 51 at 0x160037D4. |
| `D_16004534` | `gDebuggerActivityEffectStackUnderflowText` | Entry 52 at 0x160037D8. |
| `D_16004554` | `gDebuggerActivityAudioStackOverflowText` | Entry 53 at 0x160037DC. |
| `D_16004570` | `gDebuggerActivityAllocationFreeMismatchText` | Entry 54 at 0x160037E0. |
| `D_16004588` | `gDebuggerActivityCharacterEffectCorruptionText` | Entry 55 at 0x160037E4. |
| `D_160045A0` | `gDebuggerActivityGraphicsListCheckText` | Entry 56 at 0x160037E8. |

## Exception messages

The register page selects gDebuggerExceptionNames by exception code. Slot 14 holds a dash placeholder.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_160045B8` | `gDebuggerExceptionInterruptText` | Entry 0 at 0x16003848. |
| `D_160045C4` | `gDebuggerExceptionTlbModificationText` | Entry 1 at 0x1600384C. |
| `D_160045D8` | `gDebuggerExceptionTlbLoadRefillText` | Entry 2 at 0x16003850. |
| `D_160045EC` | `gDebuggerExceptionTlbStoreRefillText` | Entry 3 at 0x16003854. |
| `D_160045FC` | `gDebuggerExceptionLoadAddressErrorText` | Entry 4 at 0x16003858. |
| `D_16004610` | `gDebuggerExceptionStoreAddressErrorText` | Entry 5 at 0x1600385C. |
| `D_16004620` | `gDebuggerExceptionInstructionBusErrorText` | Entry 6 at 0x16003860. |
| `D_16004630` | `gDebuggerExceptionDataBusErrorText` | Entry 7 at 0x16003864. |
| `D_16004644` | `gDebuggerExceptionSyscallText` | Entry 8 at 0x16003868. |
| `D_1600464C` | `gDebuggerExceptionBreakpointText` | Entry 9 at 0x1600386C. |
| `D_16004658` | `gDebuggerExceptionReservedInstructionText` | Entry 10 at 0x16003870. |
| `D_16004668` | `gDebuggerExceptionCoprocessorUnusableText` | Entry 11 at 0x16003874. |
| `D_1600467C` | `gDebuggerExceptionArithmeticOverflowText` | Entry 12 at 0x16003878. |
| `D_16004690` | `gDebuggerExceptionTrapText` | Entry 13 at 0x1600387C. |
| `D_16004698` | `gDebuggerExceptionReserved14Text` | Entry 14 at 0x16003880. |
| `D_1600469C` | `gDebuggerExceptionFloatingPointText` | Entry 15 at 0x16003884. |

## Menu entries

The menu draws gDebuggerMenuLabels before choosing the third line separately.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_160046BC` | `gDebuggerMenuRegistersText` | Entry 0 at 0x16003B20. |
| `D_160046C8` | `gDebuggerMenuStackText` | Entry 1 at 0x16003B24. |

## Floating-point causes

The floating-point page checks the cause bits and prints the corresponding gDebuggerFpCauseNames entries.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_16004754` | `gDebuggerFpCauseInexactText` | Entry 0 at 0x16003B30. |
| `D_16004760` | `gDebuggerFpCauseUnderflowText` | Entry 1 at 0x16003B34. |
| `D_1600476C` | `gDebuggerFpCauseOverflowText` | Entry 2 at 0x16003B38. |
| `D_16004778` | `gDebuggerFpCauseDivideByZeroText` | Entry 3 at 0x16003B3C. |
| `D_16004784` | `gDebuggerFpCauseInvalidOperationText` | Entry 4 at 0x16003B40. |
| `D_16004790` | `gDebuggerFpCauseUnimplementedText` | Entry 5 at 0x16003B44. |

## Directly addressed text

| Was | Name | Evidence |
| --- | --- | --- |
| `D_160046AC` | `gDebuggerButtonPrompt` | Intro at 0x116 waits for input. |
| `D_160046D0` | `gDebuggerMenuTitle` | Heading for the two menu entries. |
| `D_160046DC` | `gDebuggerContinueLabel` | Resume option on the menu. |
| `D_160046E8` | `gDebuggerHostDebugLabel` | Host debug option on the menu. |
| `D_160046F4` | `gDebuggerRetryLabel` | Retry option on the menu. |
| `D_16004700` | `gDebuggerVersionLabel` | Label preceding the version. |
| `D_16004708` | `gDebuggerBuildLabel` | Label preceding the build date and time. |
| `D_16004710` | `gDebuggerBuildDateText` | The date printed on the build line. |
| `D_1600471C` | `gDebuggerBuildTimeText` | The time printed next to the build date. |
| `D_16004728` | `gDebuggerPcLabel` | Labels the program counter. |
| `D_1600472C` | `gDebuggerCauseLabel` | Labels the exception cause. |
| `D_16004734` | `gDebuggerStatusLabel` | Labels the status register. |
| `D_16004738` | `gDebuggerBadAddressLabel` | Labels the bad virtual address. |
| `D_16004740` | `gDebuggerThreadLabel` | Labels the thread. |
| `D_16004748` | `gDebuggerLockupLabel` | Conditional lockup notice on the register page. |
| `D_160047A4` | `gDebuggerFpStatusLabel` | Heading for floating-point status. |
| `D_160047AC` | `gDebuggerFpRegisterPrefix` | Prefix before each floating-point register number. |
| `D_160047B0` | `gDebuggerStackTitle` | Heading for the stack view. |
| `D_160047BC` | `gDebuggerStackSeparator` | Separator following a stack address. |
| `D_160047C0` | `gDebuggerStackPadding` | Thirteen spaces written at the decimal position. |
| `D_160047D0` | `gDebuggerFloatPlaceholder` | Text for a nonzero float with exponent zero or 255. |
| `D_160047D4` | `gDebuggerFloatFormat` | Two string arguments followed by a floating-point conversion. |
| `D_160047DC` | `gDebuggerFloatPrefix1` | First empty string passed to the float format. |
| `D_160047E0` | `gDebuggerFloatPrefix2` | Second empty string passed to the float format. |
| `D_160047E4` | `gDebuggerWordFloatPlaceholder` | Mode 2 displays this text for exceptional bit patterns. |
| `D_160047E8` | `gDebuggerWordFloatFormat` | Mode 2 uses this format on the value reinterpreted as a float. |
| `D_160047F0` | `gDebuggerWordFloatPrefix1` | First empty string passed in mode 2. |
| `D_160047F4` | `gDebuggerWordFloatPrefix2` | Second empty string passed in mode 2. |

## TLB snapshot and controller read

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8003C8E8` | `gDebuggerSavedTlbSlot15` | The [debugger loop](../../../src/debugger/debugger_0000.c) takes four saved words from here after the snapshot. They replace slot 15 of the two EntryLo tables, EntryHi and PageMask, in that order. |
| `D_160039E8` | `gDebuggerEntryHi15` | Offset 0x3C in [the EntryHi array](../../../src/debugger/tlb.s) at 0x160039AC. The debugger writes the saved third word here before looking for the page containing the PC. |
| `D_16003A68` | `gDebuggerPageMask15` | Offset 0x3C in the PageMask array at 0x16003A2C. Receives the fourth word from the saved entry. |
| `D_80042A4C` | `gControllerPifStatus` | The SDK controller PIF RAM structure in `PRinternal/controller.h` ends with pifstatus at offset 0x3C. The debugger clears that word at __osContPifRam + 0x3C before the read transfer. |
