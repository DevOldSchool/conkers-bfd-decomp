#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/main/init_3220.c
 * Boundary evidence: docs/evidence/boundaries/main/main_system_wrapper_boundaries.md
 */

void bcopy(const void *, void *, s32);
u32 osVirtualToPhysical(void *);

OSTask *_VirtualToPhysicalTask(OSTask *arg0) {
    /* D_80036B70 to D_80036B98 are linked aliases of the pointer members of tmp_task. */

    bcopy(arg0, &tmp_task, sizeof(OSTask));
    if (D_80036B70 != 0) {
        D_80036B70 = (u64 *)osVirtualToPhysical(D_80036B70);
    }
    if (D_80036B78 != 0) {
        D_80036B78 = (u64 *)osVirtualToPhysical(D_80036B78);
    }
    if (D_80036B80 != 0) {
        D_80036B80 = (u64 *)osVirtualToPhysical(D_80036B80);
    }
    if (D_80036B88 != 0) {
        D_80036B88 = (u64 *)osVirtualToPhysical(D_80036B88);
    }
    if (D_80036B8C != 0) {
        D_80036B8C = (u64 *)osVirtualToPhysical(D_80036B8C);
    }
    if (D_80036B90 != 0) {
        D_80036B90 = (u64 *)osVirtualToPhysical(D_80036B90);
    }
    if (D_80036B98 != 0) {
        D_80036B98 = (u64 *)osVirtualToPhysical(D_80036B98);
    }
    return &tmp_task;
}
OSTask *_VirtualToPhysicalTask(OSTask *);
void osWritebackDCache(void *, s32);
void __osSpSetStatus(u32);
s32 __osSpSetPc(u32);
s32 __osSpRawStartDma(s32, u32, void *, u32);
s32 __osSpDeviceBusy(void);

void osSpTaskLoad(OSTask *arg0) {
    OSTask *task;

    task = _VirtualToPhysicalTask(arg0);
    if (task->t.flags & 1) {
        task->t.ucode_data = task->t.yield_data_ptr;
        task->t.ucode_data_size = task->t.yield_data_size;
        arg0->t.flags &= ~1;
        if (task->t.flags & 4) {
            task->t.ucode = (u64 *)*(u32 *)(((u32)arg0->t.yield_data_ptr + 0xBFC) | 0xA0000000);
        }
    }
    osWritebackDCache(task, sizeof(OSTask));
    __osSpSetStatus(0x2B00);
    while (__osSpSetPc(0x04001000) == -1) {
    }
    while (__osSpRawStartDma(1, 0x04000FC0, task, sizeof(OSTask)) == -1) {
    }
    while (__osSpDeviceBusy() != 0) {
    }
    while (__osSpRawStartDma(1, 0x04001000, task->t.ucode_boot, task->t.ucode_boot_size) == -1) {
    }
}
void __osSpSetStatus(u32);
s32 __osSpDeviceBusy(void);

void osSpTaskStartGo(OSTask *arg0) {
    while (__osSpDeviceBusy() != 0) {
    }
    __osSpSetStatus(0x125);
}
