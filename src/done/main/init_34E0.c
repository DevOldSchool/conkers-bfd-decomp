#include "types.h"
#include "libultra_os.h"
#include <PR/os_pi.h>
#include <PRinternal/viint.h>
#include "main_vi.h"

/*
 * Reviewed source unit: src/main/init_34E0.c
 * Boundary evidence: docs/evidence/boundaries/main/main_system_wrapper_boundaries.md
 * Storage evidence: docs/evidence/data-layout/main_init_vi_layout.md
 */

/* hoist-externs: leave, with a changed globals.h in view IDO can move this unit's static thread stack,
 * queue and messages (0x80036DD0 and up) by 8 bytes. Its globals come
 * from main_vi.h. */

void __osTimerServicesInit(void);
void __osViInit(void);
s32 osGetThreadPri(OSThread *);
void osSetThreadPri(OSThread *, s32);
s32 func_80022DC0(void);
void func_80022DE0(s32);
void osStartThread(OSThread *);
void func_800037F0(OSThread *, s32, void (*)(void *), void *, void *, s32);
void D_10003658(void *);
OSDevMgr __osViDevMgr = { 0 };
static u64 viThreadStack[512];
static OSMesgQueue viEventQueue;
static void *viEventBuf[5];
static OSIoMesg viRetraceMsg;
static OSIoMesg viCounterMsg;

void osCreateViManager(s32 priority) {
    s32 savedMask;
    s32 oldPriority;
    s32 currentPriority;

    if (__osViDevMgr.active != 0) {
        return;
    }
    __osTimerServicesInit();
    osCreateMesgQueue(&viEventQueue, viEventBuf, 5);
    viRetraceMsg.hdr.type = 0xD;
    viRetraceMsg.hdr.pri = 0;
    viRetraceMsg.hdr.retQueue = 0;
    viCounterMsg.hdr.type = 0xE;
    viCounterMsg.hdr.pri = 0;
    viCounterMsg.hdr.retQueue = 0;
    func_800237C0(7, &viEventQueue, &viRetraceMsg);
    func_800237C0(3, &viEventQueue, &viCounterMsg);
    oldPriority = -1;
    currentPriority = osGetThreadPri(0);
    if (currentPriority < priority) {
        oldPriority = currentPriority;
        osSetThreadPri(0, priority);
    }
    savedMask = func_80022DC0();
    __osViDevMgr.active = 1;
    __osViDevMgr.thread = &viThread;
    __osViDevMgr.cmdQueue = &viEventQueue;
    __osViDevMgr.evtQueue = &viEventQueue;
    __osViDevMgr.acsQueue = 0;
    __osViDevMgr.dma = 0;
    __osViDevMgr.edma = 0;
    func_800037F0(&viThread, 0, D_10003658, &__osViDevMgr,
                  (u8 *)viThreadStack + sizeof(viThreadStack), priority);
    __osViInit();
    osStartThread(&viThread);
    func_80022DE0(savedMask);
    if (oldPriority != -1) {
        osSetThreadPri(0, oldPriority);
    }
}
void __osTimerInterrupt(void);
__OSViContext *__osViGetCurrentContext(void);
void __osViSwapContext(void);
u32 osGetCount(void);

void viMgrMain(void *argument) {
    __OSViContext *context;
    OSDevMgr *manager;
    OSIoMesgHdr *message;
    static u16 retrace;
    s32 first;
    u32 count;

    message = 0;
    first = 0;
    context = __osViGetCurrentContext();
    retrace = context->retraceCount;
    if (retrace == 0) {
        retrace = 1;
    }
    manager = argument;
    while (1) {
        osRecvMesg(manager->evtQueue, (void **) &message, 1);
        switch (message->type) {
        case 0xD:
            __osViSwapContext();
            retrace--;
            if (retrace == 0) {
                context = __osViGetCurrentContext();
                if (context->msgq != 0) {
                    osSendMesg(context->msgq, context->msg, 0);
                }
                retrace = context->retraceCount;
            }
            __osViIntrCount++;
            if (first) {
                count = osGetCount();
                __osCurrentTime = count;
                first = 0;
            }
            count = __osBaseCounter;
            __osBaseCounter = osGetCount();
            count = __osBaseCounter - count;
            __osCurrentTime = __osCurrentTime + count;
            break;
        case 0xE:
            __osTimerInterrupt();
            break;
        default:
            break;
        }
    }
}
