# Fixed mappings and the page pool

[Names and their evidence](README.md)

These US names await review.

[Main startup](../../../src/main/init_1050.c) and
[the level reset paths](../../../src/main/init_1420.c) share these
[TLB operations](../../../src/main/init_5AB0.s). The two fixed TLB entries
are separate from the replaceable entries. The pool holds physical pages.
The 508 records of the page table track virtual pages, each with two words.

The names describe the US split and C references. The maintained assembly
keeps its address labels. The two names of the startup entry use the
same offset in the two fixed mappings.

The [ECTS build](../../beta-evidence.md) sets the virtual page count to
512 and the mask to 0x3FF just after writing Wired, at 0x800044C8.
When no physical page is free, the jump at 0x80004638 enters a scan of
the page table. The scan masks Count, subtracts 512 if needed and uses
the result as an eight-byte record index. It takes the first resident
page, wrapping at the table end. US still sets the mask but scans for
the greatest age instead. No US read of the mask is known.

## Fixed and replaceable entries

| Was | Name | Evidence |
| --- | --- | --- |
| `func_80005AB0` | `paging_map_main_and_start` | The boot path installs entry 0, mapping eight megabytes from 0x10000000 to physical zero. It then jumps to main's runtime entry. |
| `D_10001050` | `boot_start_idle_thread_runtime` | The jump lands 0x1050 bytes into that mapping. The linked name at 0x80001050 is boot_start_idle_thread. |
| `func_800061F8` | `paging_invalidate_tlb_range` | The first and last indices are inclusive. Both reset paths preserve the fixed entries by passing 2 and 31. |
| `func_80005C2C` | `paging_handle_tlb_miss` | The exception path looks up the page containing the fault address, loads and decompresses a missing page when necessary and maps its page pair. |
| `D_8002AAE0` | `gPagingRejectMiss` | [The reset thread](../../../src/main/init_50A0.c) sets this byte. The miss handler branches to the fault path when it is set. |
| `D_80043B40` | `gGamePageTable` | The first word holds the resident address or zero. The second is the age used for eviction. The [game update](../../../src/game/system/game_main_loop.c) increments the age. The first clear of main BSS ends at this table. |
| `D_8003BE80` | `gPagingVirtualPageCount` | The halfword store at 0x80005B24 saves 508, the 0x1FC000-byte GAME region divided by 4096. The last table offset is 0xFD8, or 507 times the eight-byte stride. This count is distinct from the physical pool size. No US reader of this halfword is known. |
| `D_8003BE82` | `gPagingEvictionStartMask` | The US store at 0x80005B30 writes 0x3FF immediately after the virtual page count. In ECTS the corresponding halfword at 0x800163B0 masks the CP0 Count register to select the first page to test for eviction. |

## The physical pool

| Was | Name | Evidence |
| --- | --- | --- |
| `func_80005B04` | `paging_allocate_pool` | The allocation size is the page count shifted left by twelve. On failure the routine retries with the previous count. A second allocation supplies the free bitmap. |
| `func_80005BE0` | `paging_mark_pool_free` | The routine fills the bitmap through its last byte and clears unused high bits when the page count is not a multiple of eight. |
| `D_8003BE70` | `gPagingFreeBitmap` | The allocator saves the first bitmap byte's address. The refill scan starts there and paging_resize_pool frees the allocation. |
| `D_8003BE74` | `gPagingPoolPhysicalAddress` | The allocator stores the physical base of the page pool. The resize path sets the cached segment bit before freeing it. |
| `D_8003BE78` | `gPagingPoolPageCount` | Allocation saves the page count as a halfword. Its low three bits give the number of valid bits in a partial final bitmap byte. |
| `D_8003BE7C` | `gPagingFreeBitmapLastByte` | The free scan and reset loop use this address as the inclusive upper bound of the free bitmap. |

## Page reads

| Was | Name | Evidence |
| --- | --- | --- |
| `D_15000000` | `gGameCodeStart` | Main subtracts this address from [gGameCodeEnd](paging_storage_names.md) to count 4 KiB pages. It equals PAGED_BASE in [the miss handler](../../../src/main/init_5AB0.s) and the [GAME code segment](../../../config/game/us.yaml) starts here. The GAME function at this address keeps the name music_init. |
| `D_800354F8` | `gPagingPackedBuffer` | Main aligns the address of gPagingPackedStorage. The miss path uses the resulting buffer for DMA and then supplies it to the unpacker. |
| `D_800354FC` | `gPagingRomOffsets` | Main fills this aligned array with page positions. The miss handler subtracts consecutive entries to obtain a packed length. |
| `D_80032B18` | `gPagingSavedStackPointer` | The handler saves the interrupted stack pointer here, uses the memory below this address while unpacking, then reloads the saved pointer. |
| `D_800340E8` | `gPagingInflateWorkspace` | The miss path passes this address as argument three to the internal [inflate entry](../../../src/main/init_6240.s), which uses it to build code tables. |
