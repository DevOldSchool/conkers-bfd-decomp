#include "types.h"
#include "libultra_os.h"
#include "globals.h"

/*
 * Reviewed source unit: src/main/init_30A0.c
 * Boundary evidence: docs/evidence/boundaries/main/main_system_wrapper_boundaries.md
 */

s32 func_80022DC0(void);
void func_80022DE0(s32);
void func_800037F0(OSThread *, s32, void (*)(void *), void *, void *, s32);
void osStartThread(OSThread *);
void osSetThreadPri(OSThread *, s32);
void __osPiCreateAccessQueue(void);
s32 osGetThreadPri(OSThread *);
void D_10002E50(void *);
s32 D_10023850(s32, u32, void *, u32);
s32 D_10023930(OSPiHandle *, s32, u32, void *, u32);
OSDevMgr __osPiDevMgr = { 0 };
OSPiHandle *__osPiTable = 0;

void osCreatePiManager(s32 priority, OSMesgQueue *commandQueue,
                       void **commandBuffer, s32 commandCount) {
    s32 savedMask;
    s32 oldPriority;
    s32 currentPriority;

    if (__osPiDevMgr.active != 0) {
        return;
    }
    osCreateMesgQueue(commandQueue, commandBuffer, commandCount);
    osCreateMesgQueue(&piEventQueue, piEventBuf, 1);
    if (__osPiAccessQueueEnabled == 0) {
        __osPiCreateAccessQueue();
    }
    func_800237C0(8, &piEventQueue, (void *) 0x22222222);
    oldPriority = -1;
    currentPriority = osGetThreadPri(0);
    if (currentPriority < priority) {
        oldPriority = currentPriority;
        osSetThreadPri(0, priority);
    }
    savedMask = func_80022DC0();
    __osPiDevMgr.active = 1;
    __osPiDevMgr.thread = &piThread;
    __osPiDevMgr.cmdQueue = commandQueue;
    __osPiDevMgr.evtQueue = &piEventQueue;
    __osPiDevMgr.acsQueue = &__osPiAccessQueue;
    __osPiDevMgr.dma = D_10023850;
    __osPiDevMgr.edma = D_10023930;
    func_800037F0(&piThread, 0, D_10002E50, &__osPiDevMgr,
                  &piEventQueue, priority);
    osStartThread(&piThread);
    func_80022DE0(savedMask);
    if (oldPriority != -1) {
        osSetThreadPri(0, oldPriority);
    }
}
