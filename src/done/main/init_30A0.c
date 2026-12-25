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
void func_80022A60(OSThread *);
void func_80022BB0(OSThread *, s32);
void func_800236D0(void);
s32 func_80023830(OSThread *);
void D_10002E50(void *);
s32 D_10023850(s32, u32, void *, u32);
s32 D_10023930(OSPiHandle *, s32, u32, void *, u32);
OSDevMgr D_8002AB50 = { 0 };
OSPiHandle *D_8002AB6C = 0;

void osCreatePiManager(s32 priority, OSMesgQueue *commandQueue,
                       void **commandBuffer, s32 commandCount) {
    s32 savedMask;
    s32 oldPriority;
    s32 currentPriority;

    if (D_8002AB50.active != 0) {
        return;
    }
    func_80023790(commandQueue, commandBuffer, commandCount);
    func_80023790(&D_80036B40, D_80036B58, 1);
    if (D_8002BD60 == 0) {
        func_800236D0();
    }
    func_800237C0(8, &D_80036B40, (void *) 0x22222222);
    oldPriority = -1;
    currentPriority = func_80023830(0);
    if (currentPriority < priority) {
        oldPriority = currentPriority;
        func_80022BB0(0, priority);
    }
    savedMask = func_80022DC0();
    D_8002AB50.active = 1;
    D_8002AB50.thread = &D_80035910;
    D_8002AB50.cmdQueue = commandQueue;
    D_8002AB50.evtQueue = &D_80036B40;
    D_8002AB50.acsQueue = &D_800428F8;
    D_8002AB50.dma = D_10023850;
    D_8002AB50.edma = D_10023930;
    func_800037F0(&D_80035910, 0, D_10002E50, &D_8002AB50,
                  &D_80036B40, priority);
    func_80022A60(&D_80035910);
    func_80022DE0(savedMask);
    if (oldPriority != -1) {
        func_80022BB0(0, oldPriority);
    }
}
