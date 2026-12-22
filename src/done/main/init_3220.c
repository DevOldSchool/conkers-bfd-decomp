#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/main/init_3220.c
 * Boundary evidence: docs/evidence/boundaries/main/main_system_wrapper_boundaries.md
 */

void func_80023A10(const void *, void *, s32);
u32 func_800233C0(void *);

OSTask *func_80003220(OSTask *arg0) {
    /* D_80036B70 to D_80036B98 are linked aliases of the pointer members of D_80036B60. */

    func_80023A10(arg0, &D_80036B60, sizeof(OSTask));
    if (D_80036B70 != 0) {
        D_80036B70 = (u64 *)func_800233C0(D_80036B70);
    }
    if (D_80036B78 != 0) {
        D_80036B78 = (u64 *)func_800233C0(D_80036B78);
    }
    if (D_80036B80 != 0) {
        D_80036B80 = (u64 *)func_800233C0(D_80036B80);
    }
    if (D_80036B88 != 0) {
        D_80036B88 = (u64 *)func_800233C0(D_80036B88);
    }
    if (D_80036B8C != 0) {
        D_80036B8C = (u64 *)func_800233C0(D_80036B8C);
    }
    if (D_80036B90 != 0) {
        D_80036B90 = (u64 *)func_800233C0(D_80036B90);
    }
    if (D_80036B98 != 0) {
        D_80036B98 = (u64 *)func_800233C0(D_80036B98);
    }
    return &D_80036B60;
}
OSTask *func_80003220(OSTask *);
void func_80023D20(void *, s32);
void func_80023DA0(u32);
s32 func_80023DB0(u32);
s32 func_80023DF0(s32, u32, void *, u32);
s32 func_80023E80(void);

void func_80003330(OSTask *arg0) {
    OSTask *task;

    task = func_80003220(arg0);
    if (task->t.flags & 1) {
        task->t.ucode_data = task->t.yield_data_ptr;
        task->t.ucode_data_size = task->t.yield_data_size;
        arg0->t.flags &= ~1;
        if (task->t.flags & 4) {
            task->t.ucode = (u64 *)*(u32 *)(((u32)arg0->t.yield_data_ptr + 0xBFC) | 0xA0000000);
        }
    }
    func_80023D20(task, sizeof(OSTask));
    func_80023DA0(0x2B00);
    while (func_80023DB0(0x04001000) == -1) {
    }
    while (func_80023DF0(1, 0x04000FC0, task, sizeof(OSTask)) == -1) {
    }
    while (func_80023E80() != 0) {
    }
    while (func_80023DF0(1, 0x04001000, task->t.ucode_boot, task->t.ucode_boot_size) == -1) {
    }
}
void func_80023DA0(u32);
s32 func_80023E80(void);

void func_8000349C(OSTask *arg0) {
    while (func_80023E80() != 0) {
    }
    func_80023DA0(0x125);
}
