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
OSDevMgr D_8002AB70 = { 0 };
static u64 viThreadStack[512];
static OSMesgQueue D_80037DD0;
static void *D_80037DE8[5];
static OSIoMesg D_80037E00;
static OSIoMesg D_80037E18;

void func_800034E0(s32 priority) {
    s32 savedMask;
    s32 oldPriority;
    s32 currentPriority;

    if (D_8002AB70.active != 0) {
        return;
    }
    __osTimerServicesInit();
    osCreateMesgQueue(&D_80037DD0, D_80037DE8, 5);
    D_80037E00.hdr.type = 0xD;
    D_80037E00.hdr.pri = 0;
    D_80037E00.hdr.retQueue = 0;
    D_80037E18.hdr.type = 0xE;
    D_80037E18.hdr.pri = 0;
    D_80037E18.hdr.retQueue = 0;
    func_800237C0(7, &D_80037DD0, &D_80037E00);
    func_800237C0(3, &D_80037DD0, &D_80037E18);
    oldPriority = -1;
    currentPriority = osGetThreadPri(0);
    if (currentPriority < priority) {
        oldPriority = currentPriority;
        osSetThreadPri(0, priority);
    }
    savedMask = func_80022DC0();
    D_8002AB70.active = 1;
    D_8002AB70.thread = &D_80036BA0;
    D_8002AB70.cmdQueue = &D_80037DD0;
    D_8002AB70.evtQueue = &D_80037DD0;
    D_8002AB70.acsQueue = 0;
    D_8002AB70.dma = 0;
    D_8002AB70.edma = 0;
    func_800037F0(&D_80036BA0, 0, D_10003658, &D_8002AB70,
                  (u8 *)viThreadStack + sizeof(viThreadStack), priority);
    __osViInit();
    osStartThread(&D_80036BA0);
    func_80022DE0(savedMask);
    if (oldPriority != -1) {
        osSetThreadPri(0, oldPriority);
    }
}
void __osTimerInterrupt(void);
__OSViContext *__osViGetCurrentContext(void);
void __osViSwapContext(void);
u32 osGetCount(void);

void func_80003658(void *argument) {
    __OSViContext *context;
    OSDevMgr *manager;
    OSIoMesgHdr *message;
    static u16 D_80037E30;
    s32 first;
    u32 count;

    message = 0;
    first = 0;
    context = __osViGetCurrentContext();
    D_80037E30 = context->retraceCount;
    if (D_80037E30 == 0) {
        D_80037E30 = 1;
    }
    manager = argument;
    while (1) {
        osRecvMesg(manager->evtQueue, (void **) &message, 1);
        switch (message->type) {
        case 0xD:
            __osViSwapContext();
            D_80037E30--;
            if (D_80037E30 == 0) {
                context = __osViGetCurrentContext();
                if (context->msgq != 0) {
                    osSendMesg(context->msgq, context->msg, 0);
                }
                D_80037E30 = context->retraceCount;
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
