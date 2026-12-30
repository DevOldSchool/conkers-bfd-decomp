#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/main/init_3220.c
 * Boundary evidence: docs/evidence/boundaries/main/main_system_wrapper_boundaries.md
 */

void bcopy(const void *, void *, s32);
u32 osVirtualToPhysical(void *);

OSTask *_VirtualToPhysicalTask(OSTask *intp) {
    /* gTmpTaskUcode to gTmpTaskYieldData are linked aliases of the pointer members of tmp_task. */

    bcopy(intp, &tmp_task, sizeof(OSTask));
    if (gTmpTaskUcode != 0) {
        gTmpTaskUcode = (u64 *)osVirtualToPhysical(gTmpTaskUcode);
    }
    if (gTmpTaskUcodeData != 0) {
        gTmpTaskUcodeData = (u64 *)osVirtualToPhysical(gTmpTaskUcodeData);
    }
    if (gTmpTaskDramStack != 0) {
        gTmpTaskDramStack = (u64 *)osVirtualToPhysical(gTmpTaskDramStack);
    }
    if (gTmpTaskOutputBuffer != 0) {
        gTmpTaskOutputBuffer = (u64 *)osVirtualToPhysical(gTmpTaskOutputBuffer);
    }
    if (gTmpTaskOutputBufferSize != 0) {
        gTmpTaskOutputBufferSize = (u64 *)osVirtualToPhysical(gTmpTaskOutputBufferSize);
    }
    if (gTmpTaskData != 0) {
        gTmpTaskData = (u64 *)osVirtualToPhysical(gTmpTaskData);
    }
    if (gTmpTaskYieldData != 0) {
        gTmpTaskYieldData = (u64 *)osVirtualToPhysical(gTmpTaskYieldData);
    }
    return &tmp_task;
}
OSTask *_VirtualToPhysicalTask(OSTask *);
void osWritebackDCache(void *, s32);
void __osSpSetStatus(u32);
s32 __osSpSetPc(u32);
s32 __osSpRawStartDma(s32, u32, void *, u32);
s32 __osSpDeviceBusy(void);

void osSpTaskLoad(OSTask *intp) {
    OSTask *tp;

    tp = _VirtualToPhysicalTask(intp);
    if (tp->t.flags & 1) {
        tp->t.ucode_data = tp->t.yield_data_ptr;
        tp->t.ucode_data_size = tp->t.yield_data_size;
        intp->t.flags &= ~1;
        if (tp->t.flags & 4) {
            tp->t.ucode = (u64 *)*(u32 *)(((u32)intp->t.yield_data_ptr + 0xBFC) | 0xA0000000);
        }
    }
    osWritebackDCache(tp, sizeof(OSTask));
    __osSpSetStatus(0x2B00);
    while (__osSpSetPc(0x04001000) == -1) {
    }
    while (__osSpRawStartDma(1, 0x04000FC0, tp, sizeof(OSTask)) == -1) {
    }
    while (__osSpDeviceBusy() != 0) {
    }
    while (__osSpRawStartDma(1, 0x04001000, tp->t.ucode_boot, tp->t.ucode_boot_size) == -1) {
    }
}
void __osSpSetStatus(u32);
s32 __osSpDeviceBusy(void);

void osSpTaskStartGo(OSTask *tp) {
    while (__osSpDeviceBusy() != 0) {
    }
    __osSpSetStatus(0x125);
}
