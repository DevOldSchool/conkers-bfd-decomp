# ROM base and task loader address

[Names and their evidence](README.md)

These US names await review.

The word at 0x80000308 is shared by main and GAME. The task
loader has a separate address in each view. Its GAME reference
is to the entry address. It is not a call or a separate array.

## ROM and task entry addresses

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80000308` | `osRomBase` | The [SDK system header](../../../lib/ultralib/include/PR/os_system.h) names the game image base and declares it as a pointer. [Direct reads](../../../src/main/init_4470.c) and [page refill](../../../src/main/init_5AB0.s) combine it with a ROM offset. [The GAME collision loader](../../../src/game/levels/level_geometry.c) uses the same word. |
| `D_10003330` | `osSpTaskLoad` | The [task loader](../../../src/main/init_3220.c) in main starts at 0x80003330. [The menu check](../../../src/game/ui/menu_and_match_flow.c) takes the address of its runtime entry, with the same offset from 0x10000000. The [SDK declaration](../../../lib/ultralib/include/PR/sptask.h) takes an `OSTask *`. |
