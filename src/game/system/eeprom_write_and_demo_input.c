#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/system/eeprom_write_and_demo_input.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_helper_groups.md
 */

void __osSiGetAccess(void);
void __osSiRelAccess(void);
/* __osSiRawStartDma: verified SDK address in config/game/us-sdk.ld. */
s32 __osSiRawStartDma(s32, void *);
s32 osRecvMesg(OSMesgQueue *, OSMesg *, s32);
s32 __osEepStatus(OSMesgQueue *, OSContStatus *);
void __osPackEepWriteData(u8, const u8 *);

s32 osEepromWrite(OSMesgQueue *mq, u8 address, u8 *buffer) {
    typedef struct { u8 bytes[12]; } Packet12;
    typedef struct { u16 type; u8 status; u8 err; } Status;
    s32 ret;
    u8 *ptr;
    u16 type;
    Packet12 eepromformat;
    Status sdata;

    ptr = __osEepPifRam;
    __osSiGetAccess();
    ret = __osEepStatus(mq, (OSContStatus *)&sdata);
    if (ret == 0) {
        type = sdata.type & 0xC000;
        switch (type) {
        case 0x8000:
            if (address >= 0x40) {
                ret = -1;
            }
            break;
        case 0xC000:
            if (address >= 0x100) {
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
        __osEepStatus(mq, (OSContStatus *)&sdata);
    }
    __osPackEepWriteData(address, buffer);
    __osSiRawStartDma(1, __osEepPifRam);
    osRecvMesg(mq, NULL, 1);
    __osSiRawStartDma(0, __osEepPifRam);
    __osContLastCmd = 5;
    osRecvMesg(mq, NULL, 1);
    ptr += 4;
    eepromformat = *(Packet12 *)ptr;
    ret = (eepromformat.bytes[1] & 0xC0) >> 4;
    __osSiRelAccess();
    return ret;
}

void __osPackEepWriteData(u8 address, const u8 *buffer) {
    typedef struct {
        u8 txsize;
        u8 rxsize;
        u8 cmd;
        u8 address;
        u8 data[8];
    } EepromPacket;
    u8 *ptr = __osEepPifRam;
    EepromPacket eepromformat;
    s32 i;

    *(s32 *)(__osEepPifRam + 0x3C) = 1;
    eepromformat.txsize = 0xA;
    eepromformat.rxsize = 1;
    eepromformat.cmd = 5;
    eepromformat.address = (u8)address;
    for (i = 0; i < 8; i++) {
        eepromformat.data[i] = *buffer++;
    }
    for (i = 0; i < 4; i++) {
        *ptr++ = 0;
    }
    *(EepromPacket *)ptr = eepromformat;
    ptr += sizeof(EepromPacket);
    *ptr = 0xFE;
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

s32 __osEepStatus(OSMesgQueue *mq, OSContStatus *data) {
    s32 ret;
    s32 i;
    u8 *ptr;
    Game20A990Request requestformat;

    for (i = 0; i < 16; i++) {
        ((u32 *)__osEepPifRam)[i] = 0;
    }
    *(u32 *)(__osEepPifRam + 0x3C) = 1;
    ptr = __osEepPifRam;
    for (i = 0; i < 4; i++) {
        *ptr++ = 0;
    }
    requestformat.dummy = 0xFF;
    requestformat.txsize = 1;
    requestformat.rxsize = 3;
    requestformat.cmd = 0;
    requestformat.typeh = 0xFF;
    requestformat.typel = 0xFF;
    requestformat.status = 0xFF;
    requestformat.dummy1 = 0xFF;
    *(Game20A990Request *)ptr = requestformat;
    ptr += sizeof(requestformat);
    *ptr = 0xFE;
    ret = __osSiRawStartDma(1, __osEepPifRam);
    osRecvMesg(mq, NULL, 1);
    __osContLastCmd = 0xFE;
    if (ret != 0) {
        return ret;
    }
    ret = __osSiRawStartDma(0, __osEepPifRam);
    osRecvMesg(mq, NULL, 1);
    if (ret != 0) {
        return ret;
    }
    ptr = __osEepPifRam;
    for (i = 0; i < 4; i++) {
        *ptr++ = 0;
    }
    requestformat = *(Game20A990Request *)ptr;
    data->errno = (requestformat.rxsize & 0xC0) >> 4;
    data->type = (requestformat.typel << 8) | requestformat.typeh;
    data->status = requestformat.status;
    return data->errno;
}

void demo_read_input(void) {
    typedef struct { s8 x; s8 y; u16 time; u16 buttons; } Game20A990PadRecord;
    OSContPad *input = gControllerPads;
    Game20A990PadRecord *e;
    s32 idx;
    s32 next;
    s32 time;
    u16 held;
    held = input->button & 0x1000;
    idx = gDemoFrame;
    e = (Game20A990PadRecord *)gDemoInput + idx;
    input->stick_x = e->x;
    input->stick_y = e->y;
    input->button = e->buttons | held;
    gDemoTicksLeft = 0;
    if (idx < 0x1F3) {
        next = e[1].time;
        if (gFrameTicks < next) {
            gDemoTicksLeft = next - gFrameTicks;
        }
    }
    time = e->time;
    gFrameTicks = time;
    gDemoFrame = idx + 1;
    if (gDemoFrame >= 0x1F3) {
        gDemoFrame = 0x1F3;
    }
}
