#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_20A990.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_helper_groups.md
 */

void __osSiGetAccess(void);
void __osSiRelAccess(void);
/* __osSiRawStartDma: verified SDK address in config/game/us-sdk.ld. */
s32 __osSiRawStartDma(s32, void *);
s32 func_10023440(OSMesgQueue *, OSMesg *, s32);
s32 __osEepStatus(OSMesgQueue *, OSContStatus *);
void __osPackEepWriteData(u8, const u8 *);

s32 func_151DD4E0(OSMesgQueue *arg0, u8 arg1, u8 *arg2) {
    typedef struct { u8 bytes[12]; } Packet12;
    typedef struct { u16 type; u8 status; u8 err; } Status;
    s32 ret;
    u8 *ptr;
    u16 type;
    Packet12 packet;
    Status sdata;

    ptr = __osEepPifRam;
    __osSiGetAccess();
    ret = __osEepStatus(arg0, (OSContStatus *)&sdata);
    if (ret == 0) {
        type = sdata.type & 0xC000;
        switch (type) {
        case 0x8000:
            if (arg1 >= 0x40) {
                ret = -1;
            }
            break;
        case 0xC000:
            if (arg1 >= 0x100) {
                ret = -1;
            }
            break;
        default:
            ret = 8;
        }
    }
    if (ret != 0) {
        __osSiRelAccess();
        return ret;
    }
    while (sdata.status & 0x80) {
        __osEepStatus(arg0, (OSContStatus *)&sdata);
    }
    __osPackEepWriteData(arg1, arg2);
    __osSiRawStartDma(1, __osEepPifRam);
    func_10023440(arg0, NULL, 1);
    __osSiRawStartDma(0, __osEepPifRam);
    __osContLastCmd = 5;
    func_10023440(arg0, NULL, 1);
    ptr += 4;
    packet = *(Packet12 *)ptr;
    ret = (packet.bytes[1] & 0xC0) >> 4;
    __osSiRelAccess();
    return ret;
}

void __osPackEepWriteData(u8 arg0, const u8 *arg1) {
    typedef struct {
        u8 txsize;
        u8 rxsize;
        u8 command;
        u8 address;
        u8 data[8];
    } EepromPacket;
    u8 *dst = __osEepPifRam;
    EepromPacket packet;
    s32 i;

    *(s32 *)(__osEepPifRam + 0x3C) = 1;
    packet.txsize = 0xA;
    packet.rxsize = 1;
    packet.command = 5;
    packet.address = (u8)arg0;
    for (i = 0; i < 8; i++) {
        packet.data[i] = *arg1++;
    }
    for (i = 0; i < 4; i++) {
        *dst++ = 0;
    }
    *(EepromPacket *)dst = packet;
    dst += sizeof(EepromPacket);
    *dst = 0xFE;
}
/* Byte layout of the SDK __OSContRequesFormat. */
typedef struct Game20A990Request {
    u8 dummy;
    u8 txsize;
    u8 rxsize;
    u8 cmd;
    u8 typeh;
    u8 typel;
    u8 status;
    u8 dummy1;
} Game20A990Request;

s32 __osEepStatus(OSMesgQueue *arg0, OSContStatus *arg1) {
    s32 result;
    s32 i;
    u8 *ptr;
    Game20A990Request request;

    for (i = 0; i < 16; i++) {
        ((u32 *)__osEepPifRam)[i] = 0;
    }
    *(u32 *)(__osEepPifRam + 0x3C) = 1;
    ptr = __osEepPifRam;
    for (i = 0; i < 4; i++) {
        *ptr++ = 0;
    }
    request.dummy = 0xFF;
    request.txsize = 1;
    request.rxsize = 3;
    request.cmd = 0;
    request.typeh = 0xFF;
    request.typel = 0xFF;
    request.status = 0xFF;
    request.dummy1 = 0xFF;
    *(Game20A990Request *)ptr = request;
    ptr += sizeof(request);
    *ptr = 0xFE;
    result = __osSiRawStartDma(1, __osEepPifRam);
    func_10023440(arg0, NULL, 1);
    __osContLastCmd = 0xFE;
    if (result != 0) {
        return result;
    }
    result = __osSiRawStartDma(0, __osEepPifRam);
    func_10023440(arg0, NULL, 1);
    if (result != 0) {
        return result;
    }
    ptr = __osEepPifRam;
    for (i = 0; i < 4; i++) {
        *ptr++ = 0;
    }
    request = *(Game20A990Request *)ptr;
    arg1->errno = (request.rxsize & 0xC0) >> 4;
    arg1->type = (request.typel << 8) | request.typeh;
    arg1->status = request.status;
    return arg1->errno;
}

void func_151DD8C0(void) {
    typedef struct { s8 x; s8 y; u16 time; u16 buttons; } Game20A990PadRecord;
    OSContPad *input = D_800BE748;
    Game20A990PadRecord *e;
    s32 idx;
    s32 next;
    s32 time;
    u16 held;
    held = input->button & 0x1000;
    idx = D_800E0A74;
    e = (Game20A990PadRecord *)D_800E0A70 + idx;
    input->stick_x = e->x;
    input->stick_y = e->y;
    input->button = e->buttons | held;
    D_800E0BD2 = 0;
    if (idx < 0x1F3) {
        next = e[1].time;
        if (D_800BE9E4 < next) {
            D_800E0BD2 = next - D_800BE9E4;
        }
    }
    time = e->time;
    D_800BE9E4 = time;
    D_800E0A74 = idx + 1;
    if (D_800E0A74 >= 0x1F3) {
        D_800E0A74 = 0x1F3;
    }
}
