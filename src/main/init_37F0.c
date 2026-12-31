#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/main/init_37F0.c
 * Boundary evidence: docs/evidence/boundaries/main/main_system_wrapper_boundaries.md
 */

u32 __osDisableInt(void);
void __osRestoreInt(u32);

void osCreateThread(OSThread *t, s32 id, void (*entry)(void *),
                    void *arg, void *sp, s32 p) {
    u32 saveMask;

    t->id = id;
    t->priority = p;
    t->next = 0;
    t->queue = 0;
    t->context.pc = (u32)entry;
    t->context.a0 = (s64)(s32)arg;
    t->context.sp = (s64)(s32)sp - 16;
    t->context.ra = (s64)(s32)&__osCleanupThread_runtime;
    t->context.sr = 0x0400FF03;
    t->context.rcp = 0x3F;
    t->context.fpcsr = 0x01000800;
    t->fp = 0;
    t->state = 1;
    t->flags = 0;
    saveMask = __osDisableInt();
    t->tlnext = __osActiveQueue;
    __osActiveQueue = t;
    __osRestoreInt(saveMask);
}
