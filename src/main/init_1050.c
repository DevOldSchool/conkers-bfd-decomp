#include "types.h"
#include "globals.h"
#include "rom_range.h"

/*
 * Reviewed source unit: src/main/init_1050.c
 * Boundary evidence: docs/evidence/boundaries/main/main_bootstrap_source_units.md
 */

#if PROFILE_US
#define queue_start bzero
#define configure_task paging_invalidate_tlb_range
#define reset_task osInitialize
#define set_interrupt_mask __osSetSR
#define get_interrupt_mask __osGetSR
#define enable_interrupts __osSetFpcCsr
#define queue_message func_800037F0
#define start_task osStartThread
#define bss_start gIdleThreadStack
#define task_stack gMainThreadStack
#define task_queue gIdleThread
#define queue_end gGamePageTable
#else
#define queue_start func_80022A10
#define configure_task func_800064E8
#define reset_task func_80022AB0
#define set_interrupt_mask func_80022D50
#define get_interrupt_mask func_80022D60
#define enable_interrupts func_80022D70
#define queue_message func_80003880
#define start_task func_80022D80
#define bss_start D_8002D810
#define task_stack D_8002DC10
#define task_queue D_80031C10
#define queue_end D_80043ED0
#endif

/* The ROM range GAME loads a bank from, by bank number: the first runs from
 * the GAME archive index to the debugger, the second is empty. GAME
 * placed_object_interpolate_morph_frames reads it. */
RomRange gGameArchiveRanges[2] = { { (s32)&gGameArchiveRomStart, (s32)&gDebuggerRomStart } };
/* Set by the pre-NMI thread and by GAME; read by the TLB code and the pre-NMI thread. */
u8 gPagingRejectMiss = 0;
u8 gControllersInitialized = 0;
/* The two framebuffers, allocated below. */
u16 *gFrameBuffers[2] = { 0, 0 };

/* The runtime aliases of the two thread entries take the pointer installed in a0. */
void idle_thread_runtime(void *);
void main_thread_runtime(void *);
void queue_message(OSThread *, s32, void (*)(void *), void *, void *, s32);
void configure_task(s32, s32);
void osCreateViManager(s32);
void memory_clear_expansion_flag(void);
void memory_set_limits(void);
void memory_init(void);
s32 memory_alloc(s32, s32, s32, s32);
s32 memory_alloc_block(s32, s32, s32, s32, s32);
void rom_init(void);
void rom_read(u32, void *, u32, s32);
void reset_init(void);
s32 func_80006240(const void *, void *, void *);
void inflate_build_fixed_tables(void);
void osInvalICache(void *, s32);
void osInvalDCache(void *, s32);
void osSetThreadPri(OSThread *, s32);
void paging_clear_table(void);
void memory_free(s32);
void paging_allocate_pool(s32);
void paging_mark_pool_free(void);
void func_85007830(void);
void queue_start(void *, s32);
void reset_task(void);
void set_interrupt_mask(s32);
s32 get_interrupt_mask(void);
void enable_interrupts(s32);
void start_task(OSThread *);
#if !PROFILE_US
/* globals.h declares these at their US addresses. */
extern u8 bss_start[0x400];
extern u8 task_stack[0x4000];
extern OSThread task_queue;
extern s32 queue_end[508][2];
#endif

void boot_start_idle_thread(void) {
    queue_start(bss_start, (u8 *)queue_end - bss_start);
    configure_task(1, 0x1F);
    reset_task();
    set_interrupt_mask(get_interrupt_mask() | 0x20000000 | 0x04000000);
    enable_interrupts(0x01000000);
    queue_message(&task_queue, 1, &idle_thread_runtime, 0, task_stack, 5);
    start_task(&task_queue);
}

void idle_thread(void *argument) {
    rom_init();
    queue_message(&gMainThread, 3, &main_thread_runtime, argument, &task_queue, 10);
    if ((gShuttingDown == 0) && (osCicId == 0x17D9)) {
        start_task(&gMainThread);
    }
    osSetThreadPri(&task_queue, 0);
    for (;;) {
    }
}

void main_thread(void *argument) {
    u32 sizeOrCount;
    u32 pageCount;
    s32 dataOffset;
    s32 packedData;
    s32 offset;
    s32 clearSize;
    s32 i;
    u32 framebufferSize;

    reset_init();
    clearSize = 0x80400000 - (s32)queue_end;
    if (osResetType == 0) {
        queue_start(queue_end, clearSize);
    } else {
        queue_start(&gHeapStart, 0x80400000 - (s32)&gHeapStart);
    }
    osInvalICache(queue_end, clearSize);
    osInvalDCache(queue_end, clearSize);
    memory_clear_expansion_flag();
    memory_set_limits();
    memory_init();
    inflate_build_fixed_tables();
    framebufferSize = 0x1ECC0;
    gFrameBuffers[0] = (u16 *)memory_alloc_block(framebufferSize, 0xFF, 3, 1, 0);
    gFrameBuffers[1] = (u16 *)memory_alloc_block(framebufferSize, 0xFF, 3, 1, 0);
    osCreateViManager(0xFE);
    offset = (s32)&gGameArchiveRomStart;
    rom_read(offset, gLevelAssetLists, 0x10U, 1);
    /* The game .data address holds the ROM offset table until func_80006240 unpacks the section there. */
    dataOffset = (s32)gLevelAssetLists[0] + offset;
    sizeOrCount = (u32)&gDebuggerRomStart - dataOffset;
    packedData = memory_alloc(sizeOrCount, 1, 2, 0);
    rom_read(dataOffset, (void *)packedData, sizeOrCount, 1);
    func_80006240((void *)packedData, gLevelAssetLists, (void *)D_8003809C);
    memory_free(packedData);
    gPagingPackedBuffer = ((s32)&gPagingPackedStorage + 0xF) & ~0xF;
    pageCount = ((u32)&gGameCodeEnd - (u32)&gGameCodeStart + 0xFFF) >> 12;
    gPagingRomOffsets = ((s32)&gPagingOffsetStorage + 0xF) & ~0xF;
    sizeOrCount = pageCount + 1;
    rom_read(offset + 4, (void *)gPagingRomOffsets,
                  ((((pageCount + 2) << 2) + 0xF) | 0xF) ^ 0xF, 1);
    for (i = 0; i < sizeOrCount; i++) {
        ((s32 *)gPagingRomOffsets)[i] =
            (((s32 *)gPagingRomOffsets)[i] ^ 0x8039CCCA) + offset;
    }
    gPagingPoolPhysicalAddress = 0;
    paging_allocate_pool(0xEB);
    paging_clear_table();
    paging_mark_pool_free();
    func_85007830();
}
