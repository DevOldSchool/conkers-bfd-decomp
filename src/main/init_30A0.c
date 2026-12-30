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
void __osDevMgrMain_runtime(void *);
s32 osPiRawStartDma_runtime(s32, u32, void *, u32);
s32 osEPiRawStartDma_runtime(OSPiHandle *, s32, u32, void *, u32);
OSDevMgr __osPiDevMgr = { 0 };
OSPiHandle *__osPiTable = 0;

void osCreatePiManager(s32 pri, OSMesgQueue *cmdQ,
                       void **cmdBuf, s32 cmdMsgCnt) {
    s32 savedMask;
    s32 oldPri;
    s32 myPri;

    if (__osPiDevMgr.active != 0) {
        return;
    }
    osCreateMesgQueue(cmdQ, cmdBuf, cmdMsgCnt);
    osCreateMesgQueue(&piEventQueue, piEventBuf, 1);
    if (__osPiAccessQueueEnabled == 0) {
        __osPiCreateAccessQueue();
    }
    func_800237C0(8, &piEventQueue, (void *) 0x22222222);
    oldPri = -1;
    myPri = osGetThreadPri(0);
    if (myPri < pri) {
        oldPri = myPri;
        osSetThreadPri(0, pri);
    }
    savedMask = func_80022DC0();
    __osPiDevMgr.active = 1;
    __osPiDevMgr.thread = &piThread;
    __osPiDevMgr.cmdQueue = cmdQ;
    __osPiDevMgr.evtQueue = &piEventQueue;
    __osPiDevMgr.acsQueue = &__osPiAccessQueue;
    __osPiDevMgr.dma = osPiRawStartDma_runtime;
    __osPiDevMgr.edma = osEPiRawStartDma_runtime;
    func_800037F0(&piThread, 0, __osDevMgrMain_runtime, &__osPiDevMgr,
                  &piEventQueue, pri);
    osStartThread(&piThread);
    func_80022DE0(savedMask);
    if (oldPri != -1) {
        osSetThreadPri(0, oldPri);
    }
}
