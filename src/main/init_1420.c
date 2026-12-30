#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/main/init_1420.c
 * Boundary evidence: docs/evidence/boundaries/main/main_bootstrap_source_units.md
 */

#if PROFILE_US
#define clear_bootstrap_region paging_clear_table
#define bootstrap_region gGamePageTable
#else
#define clear_bootstrap_region func_800014B0
#define bootstrap_region D_80043ED0
#endif

#if !PROFILE_US
/* globals.h declares it at its US address. */
extern s32 bootstrap_region[508][2];
#endif
void paging_clear_table(void);
void memory_free(s32);
void paging_allocate_pool(s32);
void paging_mark_pool_free(void);
void paging_invalidate_tlb_range(s32, s32);
void osInvalICache(void *, s32);
u32 __osDisableInt(void);
void __osRestoreInt(u32);
void osStopThread(OSThread *);

void clear_bootstrap_region(void) {
    s32 a = 0;
    s32 b = 0;
    s32 tableBytes = 4064;
    s32 occ;
    s32 occ2;
    s32 *word = (s32 *)&bootstrap_region;
    if (1) {
        occ = 0;
        occ2 = 0;
        do {
            *word++ = 0;
        } while ((u32)word < ((u32)&bootstrap_region + tableBytes + a + b + occ + occ2));
    }
}

void paging_reset_for_level(void) {
    u32 savedMask;

    savedMask = __osDisableInt();
    paging_invalidate_tlb_range(2, 0x1F);
    paging_clear_table();
    paging_mark_pool_free();
    osInvalICache(&gMainRuntimeTextEnd, 0x80400000 - (s32)&gMainRuntimeTextEnd);
    __osRestoreInt(savedMask);
}

void boot_stop_main_thread(void) {
    osStopThread(&gMainThread);
}

void paging_resize_pool(s32 pageCount) {
    u32 savedMask;

    savedMask = __osDisableInt();
    paging_invalidate_tlb_range(2, 0x1F);
    if (gPagingPoolPhysicalAddress != 0) {
        memory_free(gPagingPoolPhysicalAddress | 0x80000000);
    }
    if (gPagingFreeBitmap != 0) {
        memory_free(gPagingFreeBitmap | 0x80000000);
    }
    paging_allocate_pool(pageCount);
    paging_clear_table();
    paging_mark_pool_free();
    __osRestoreInt(savedMask);
}
