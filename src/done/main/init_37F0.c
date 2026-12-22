#include "types.h"
#include "PR/os_thread.h"
#include "globals.h"

/*
 * Reviewed source unit: src/main/init_37F0.c
 * Boundary evidence: docs/evidence/boundaries/main/main_system_wrapper_boundaries.md
 */

s32 func_80022DC0(void);
void func_80022DE0(s32);
extern OSThread *D_8002BDFC;

void func_800037F0(OSThread *thread, s32 id, void (*entry)(void *),
                   void *argument, void *stack, s32 priority) {
    s32 mask;

    thread->id = id;
    thread->priority = priority;
    thread->next = 0;
    thread->queue = 0;
    thread->context.pc = (u32)entry;
    thread->context.a0 = (s64)(s32)argument;
    thread->context.sp = (s64)(s32)stack - 16;
    thread->context.ra = (s64)(s32)&D_10007BF8;
    thread->context.sr = 0x0400FF03;
    thread->context.rcp = 0x3F;
    thread->context.fpcsr = 0x01000800;
    thread->fp = 0;
    thread->state = 1;
    thread->flags = 0;
    mask = func_80022DC0();
    thread->tlnext = D_8002BDFC;
    D_8002BDFC = thread;
    func_80022DE0(mask);
}
