#include "types.h"
#include "libultra_os.h"
#include "globals.h"

/*
 * Reviewed source unit: src/main/init_2E50.c
 * Boundary evidence: docs/evidence/boundaries/main/main_system_wrapper_boundaries.md
 */

void osStopThread(OSThread *);

void __osDevMgrMain(void *args) {
    OSIoMesg *mb;
    void *em;
    void *dummy;
    s32 ret;
    OSDevMgr *dm;

    mb = 0;
    dm = args;
    while (1) {
        osRecvMesg(dm->cmdQueue, (void **) &mb, 1);
        switch (mb->hdr.type) {
        case 0xB:
            if (gRomDirectReadActive != 0) {
                gPiWaitingForDirectRead = 1;
                osStopThread(&piThread);
                gPiWaitingForDirectRead = 0;
            }
            gPiReadActive = 1;
            osRecvMesg(dm->acsQueue, &dummy, 1);
            ret = dm->dma(0, mb->devAddr,
                                  mb->dramAddr, mb->size);
            break;
        case 0xC:
            osRecvMesg(dm->acsQueue, &dummy, 1);
            ret = dm->dma(1, mb->devAddr,
                                  mb->dramAddr, mb->size);
            break;
        case 0xF:
            osRecvMesg(dm->acsQueue, &dummy, 1);
            ret = dm->edma(mb->piHandle, 0,
                                          mb->devAddr,
                                          mb->dramAddr, mb->size);
            break;
        case 0x10:
            osRecvMesg(dm->acsQueue, &dummy, 1);
            ret = dm->edma(mb->piHandle, 1,
                                          mb->devAddr,
                                          mb->dramAddr, mb->size);
            break;
        case 0xA:
            osSendMesg(mb->hdr.retQueue, mb, 0);
            ret = -1;
            break;
        default:
            ret = -1;
            break;
        }
        if (ret == 0) {
            osRecvMesg(dm->evtQueue, &em, 1);
            osSendMesg(mb->hdr.retQueue, mb, 0);
            osSendMesg(dm->acsQueue, 0, 0);
            if (mb->hdr.type == 0xB) {
                gPiReadActive = 0;
            }
        }
    }
}
