# Paging setup and storage

[Names and their evidence](README.md)

These US names await review.

[Startup](../../../src/main/init_1050.c) sets the workspace addresses and invokes the same [table clear](../../../src/main/init_1420.c) as the two reset paths. Cross-check the two-word records and the physical addresses against the [page handler](../../../src/main/init_5AB0.s) and the [shared declaration](../../../include/game_main_loop.h). The assembly retains its address labels.

## Page table and pool

| Was | Name | Evidence |
| --- | --- | --- |
| `func_80001420` | `paging_clear_table` | The US expansion of clear_bootstrap_region. Zeros 4064 bytes starting at 0x80043B40, exactly 508 two-word records. |
| `func_80001444` | `paging_reset_for_level` | [game_run_level](../../../src/game/system/game_main_loop.c) calls 0x10001444 before preparing the frame. The routine invalidates TLB entries, clears the page records, marks pool pages free and invalidates the instruction cache. |
| `func_800014C4` | `paging_resize_pool` | [Level loading](../../../src/game/levels/level_start.c) calls 0x100014C4. It frees the existing pool and bitmap, passes the requested page count to 0x80005B04 and resets the records and free bits. |

## Archive and workspace

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8002AAD0` | `gGameArchiveRanges` | The [bank reader](../../../src/game/placed_objects/placed_object_target_motion.c) subtracts start from end to obtain the transfer length and reads from start. The second range is empty. |
| `D_1002AAD0` | `gMainRuntimeTextEnd` | The runtime counterpart to main_TEXT_END, used as the beginning of instruction cache invalidation in the level reset. |
| `D_151FA130` | `gGameCodeEnd` | The linked GAME code starts at 0x15000000. Rounding the length up to 4 KiB pages gives 507 pages, hence 508 boundary offsets. |
| `D_80032B30` | `gPagingOffsetStorage` | Start of the storage aligned to 16 bytes for the page offset table. |
| `D_80033330` | `gPagingPackedStorage` | Start of the storage aligned to 16 bytes for reading a packed page. |
