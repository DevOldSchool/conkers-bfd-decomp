#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/main/init_1420.c
 * Boundary evidence: docs/evidence/boundaries/main/main_bootstrap_source_units.md
 */

#if PROFILE_US
#define clear_bootstrap_region paging_clear_table
#define bootstrap_region D_80043B40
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
void func_80005B04(s32);
void func_80005BE0(void);
void func_800061F8(s32, s32);
void osInvalICache(void *, s32);
s32 func_80022DC0(void);
void func_80022DE0(s32);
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
    s32 savedMask;

    savedMask = func_80022DC0();
    func_800061F8(2, 0x1F);
    paging_clear_table();
    func_80005BE0();
    osInvalICache(&gMainRuntimeTextEnd, 0x80400000 - (s32)&gMainRuntimeTextEnd);
    func_80022DE0(savedMask);
}

void boot_stop_main_thread(void) {
    osStopThread(&gMainThread);
}

void paging_resize_pool(s32 pageCount) {
    s32 savedMask;

    savedMask = func_80022DC0();
    func_800061F8(2, 0x1F);
    if (D_8003BE74 != 0) {
        memory_free(D_8003BE74 | 0x80000000);
    }
    if (D_8003BE70 != 0) {
        memory_free(D_8003BE70 | 0x80000000);
    }
    func_80005B04(pageCount);
    paging_clear_table();
    func_80005BE0();
    func_80022DE0(savedMask);
}
