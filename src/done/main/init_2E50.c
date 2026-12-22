#include "types.h"
#include "libultra_os.h"
#include "globals.h"

/*
 * Reviewed source unit: src/main/init_2E50.c
 * Boundary evidence: docs/evidence/boundaries/main/main_system_wrapper_boundaries.md
 */

void func_80022E00(OSThread *);

void func_80002E50(void *argument) {
    OSIoMesg *message;
    void *event;
    void *dummy;
    s32 result;
    OSDevMgr *manager;

    message = 0;
    manager = argument;
    while (1) {
        func_80023440(manager->cmdQueue, (void **) &message, 1);
        switch (message->hdr.type) {
        case 0xB:
            if (D_8003A572 != 0) {
                D_8003A575 = 1;
                func_80022E00(&D_80035910);
                D_8003A575 = 0;
            }
            D_8003A573 = 1;
            func_80023440(manager->acsQueue, &dummy, 1);
            result = manager->dma(0, message->devAddr,
                                  message->dramAddr, message->size);
            break;
        case 0xC:
            func_80023440(manager->acsQueue, &dummy, 1);
            result = manager->dma(1, message->devAddr,
                                  message->dramAddr, message->size);
            break;
        case 0xF:
            func_80023440(manager->acsQueue, &dummy, 1);
            result = manager->edma(message->piHandle, 0,
                                          message->devAddr,
                                          message->dramAddr, message->size);
            break;
        case 0x10:
            func_80023440(manager->acsQueue, &dummy, 1);
            result = manager->edma(message->piHandle, 1,
                                          message->devAddr,
                                          message->dramAddr, message->size);
            break;
        case 0xA:
            func_80023580(message->hdr.retQueue, message, 0);
            result = -1;
            break;
        default:
            result = -1;
            break;
        }
        if (result == 0) {
            func_80023440(manager->evtQueue, &event, 1);
            func_80023580(message->hdr.retQueue, message, 0);
            func_80023580(manager->acsQueue, 0, 0);
            if (message->hdr.type == 0xB) {
                D_8003A573 = 0;
            }
        }
    }
}
