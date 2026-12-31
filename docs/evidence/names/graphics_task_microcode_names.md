# Graphics tasks and RSP microcode

[Names and their evidence](README.md)

These US names await review.

See [frame submission and loading](../../../src/game/cutscenes/cutscene_tracks.c),
[audio task setup](../../../src/main/init_8F90.c) and
[memory limits](../../../src/main/init_3930.c).

## Boot and output

The SDK names follow `PR/ucode.h`. The [US RSP boundaries](../libraries/libultra_us_vi_rsp_boundaries.md)
identify ROM 0x290D0 through 0x291A0 as the boot text, with an
exclusive end. The task pointers use the 0x10000000 mapping.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_100290D0` | `rspbootTextStart` | SDK boot text start. Both the graphics and audio tasks store this address as ucode_boot. |
| `D_100291A0` | `rspbootTextEnd` | Subtracting the start gives the 0xD0-byte boot length. The audio task also uses the following text for aspMain. |
| `D_80038090` | `gGraphicsOutputBuffer` | memory_set_limits selects 0x803F5000 or 0x807F5000. display_list_submit copies it to output_buff. |
| `D_80038094` | `gGraphicsOutputBufferEnd` | The corresponding upper address is 0x9000 bytes higher and goes into output_buff_size. |
| `D_8003A5E8` | `gGraphicsYieldBuffer` | Stored in yield_data_ptr with size 0xC00. |
| `D_800CBE10` | `gGraphicsDramStack` | Stored in dram_stack with size 0x400. |

## Frame submission

The [entrypoint](../../../src/game/entrypoint.c) initializes the
messages. `PR/sched.h` defines the completion code and
`OS_SC_SWAPBUFFER` (0x40). Submission sets that flag and swaps the
buffer index when the caller requests a swap. The scheduler in
[init_49E0.c](../../../src/main/init_49E0.c) checks the same bit.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800BEAD8` | `gGraphicsTaskSlots` | The frame buffer index selects a scheduler task. The address of the second slot follows the first by 0x60 bytes. |
| `D_800BEA68` | `gGraphicsDoneMessages` | game_main sets the first halfword of each row to OS_SC_DONE_MSG (2). The selected task sends that row back to gGameQueue. |

## Graphics microcode

In [game_main_loop.c](../../../src/game/system/game_main_loop.c), the data address
precedes the 0xDD command when switching to the primary pair.
[Level drawing](../../../src/game/rendering/level_draw.c) sets and clears the
selection flag. The [unit data record](../data-layout/game_unit_data.md)
fixes the extent of the table. An adjustment of zero loads both
buffers from the same record.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80084070` | `gGraphicsLoadedMicrocodeIndex` | The most recently loaded first index, initially -1. |
| `D_80084074` | `gGraphicsLoadedMicrocodeOffset` | The adjustment for selecting the second range record. A cache hit requires both this offset and the first index to match. |
| `D_80084078` | `gGraphicsMicrocodeRanges` | Eight records of text and data offsets relative to the ROM base at 0x2D4B0. |
| `D_800BEB98` | `gGraphicsMicrocodePairSelect` | If equal to one, advances the starting record by two before the cache check. |
| `D_800C1060` | `gGraphicsPrimaryText` | Destination of the first text transfer. Also the address in the display list's 0xDD microcode load command. |
| `D_800BEB9C` | `gGraphicsPrimaryData` | Set just past the first text transfer. Used as ucode_data with the primary text. |
| `D_800BEBB0` | `gGraphicsAlternateText` | Destination of the second text transfer, from the adjusted record. |
| `D_800BEAD0` | `gGraphicsAlternateData` | The end of the second text transfer and destination for the associated data. |
| `D_800BEBA0` | `gGraphicsStartWithPrimary` | If set, the task starts with the primary text and data. Otherwise it starts with the alternate pair. |
