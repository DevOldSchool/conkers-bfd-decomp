#include "types.h"
#include "libultra_os.h"
#include "globals.h"

/*
 * Reviewed source unit: src/main/init_5570.c
 * Boundary evidence: docs/evidence/boundaries/main/main_allocator_transfer_controller_boundaries.md
 */

typedef struct PakDevice {
    s32 status;
    OSMesgQueue *queue;
    s32 channel;
    u8 pad0C[0x59];
    u8 activeBank;
} PakDevice;

typedef struct PakReply {
    u8 dummy;
    u8 txSize;
    u8 rxSize;
    u8 command;
    u16 address;
    u8 data[32];
    u8 dataCrc;
} PakReply;

void __osSiGetAccess(void);
void __osSiRelAccess(void);
s32 __osSiRawStartDma(s32, void *);

s32 osMotorStop(PakDevice *device) {
    u8 *ptr;
    s32 result;
    s32 i;
    PakReply reply;

    __osSiGetAccess();
    __osContLastCmd = 3;
    __osSiRawStartDma(1, _MotorStopData[device->channel]);
    osRecvMesg(device->queue, 0, 1);
    __osSiRawStartDma(0, __osPfsPifRam);
    osRecvMesg(device->queue, 0, 1);
    ptr = __osPfsPifRam;
    if (device->channel != 0) {
        for (i = 0; i < device->channel; i++) {
            ptr++;
        }
    }
    reply = *(PakReply *)ptr;
    result = (reply.rxSize & 0xC0) >> 4;
    if (result == 0 && reply.dataCrc != 0) {
        result = 4;
    }
    __osSiRelAccess();
    return result;
}

s32 osMotorStart(PakDevice *device) {
    u8 *ptr;
    s32 result;
    s32 i;
    PakReply reply;

    __osSiGetAccess();
    __osContLastCmd = 3;
    __osSiRawStartDma(1, _MotorStartData[device->channel]);
    osRecvMesg(device->queue, 0, 1);
    __osSiRawStartDma(0, __osPfsPifRam);
    osRecvMesg(device->queue, 0, 1);
    ptr = __osPfsPifRam;
    if (device->channel != 0) {
        for (i = 0; i < device->channel; i++) {
            ptr++;
        }
    }
    reply = *(PakReply *)ptr;
    result = (reply.rxSize & 0xC0) >> 4;
    if (result == 0 && reply.dataCrc != 0xEB) {
        result = 4;
    }
    __osSiRelAccess();
    return result;
}
