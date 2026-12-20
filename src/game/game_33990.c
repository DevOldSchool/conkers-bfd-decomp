#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_33990.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1500707C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern void func_15017790(void);
extern s8 D_800BE3DF;
extern s32 D_800BE3E8;
extern u64 D_800C3A60[69];
extern s32 D_800C3A64;
extern s32 D_800C3A68[];
extern s32 D_800C3C88[];
extern s8 D_800D2E45;

void func_150064E0(void) {
    s32 index;
    u64 (*table)[69];

    func_15017790();
    table = (u64 (*)[69])&D_800C3A60;
    index = 0;
    do {
        (*table)[index++] = 0;
    } while (index < 69);
    D_800BE3DF = 0x18;
    D_800BE3E8 = 0;
    D_800D2E45 = 1;
}
void func_10024F10(void);
s32 func_151DD4E0(u8 *, u8, u8 *);
extern u8 D_8002AC5C;
typedef struct Game33990SaveBlock {
    u16 checksum;
    u8 data[0x7E];
} Game33990SaveBlock;

extern Game33990SaveBlock D_800BE358;
s8 D_800BE3D8[4];
extern u8 D_800BE900[];
typedef struct Game33990Record {
    u32 time;
    s32 score;
    s32 index;
    s8 status;
    u8 count;
    s8 character;
    u8 padF;
} Game33990Record;

extern Game33990Record D_800BE3F8[3];

/* One 8-byte EEPROM block. */
typedef struct Game33990EepromBlock {
    u8 bytes[8];
} Game33990EepromBlock;

s32 func_151DCEF0(u8 *, u8, u8 *, s32);
s32 func_1502B5C8(u32 *, s32, ...);
s32 func_150859AC(s16, s16);
extern u8 *D_800BE3F0;
extern s32 D_800BE3E4;
extern u8 D_800BE3E0;
extern u8 *D_800D2E4C;
extern u8 D_800D2E60[9];

void func_10022D10(void *, s32);
void func_10023D20(void *, s32);
void func_15085710(s16, s16, s32);
void func_151DD3A0(u8 *, s32, s16 *, s32);
extern s16 D_800BE3DC;
extern u8 D_800BE3DE;
extern u8 D_80082BC0;
extern u8 D_800D2E68;

void func_15006590(s32 arg0) {
    u64 bit;
    u8 byte;
    s32 i;
    s32 j;
    s32 time;
    u8 mask;
    u8 *src;
    u8 bits;
    Game33990SaveBlock *save;
    u16 sum;
    s32 count;
    u8 slotIndex;
    s32 value;
    u8 saved[27];

    for (i = 0; i < 27; i++) {
        saved[i] = D_800D2E4C[i];
    }
    if (D_800BE3F0 == NULL) {
        D_800BE3F0 = (u8 *)(func_1502B5C8(NULL, 1, 7) + 8);
    }
    save = &D_800BE358;
    func_10023D20(save, 0x80);
    func_10022D10(save, 0x80);
    func_151DD3A0(D_800BE900, (arg0 * 16 + 4) & 0xFF, (s16 *)save, 0x80);
    src = (u8 *)save;
    sum = 0xCC;
    i = 2;
    do {
        sum += src[i] << (i & 3);
        i++;
    } while (i < 0x80);
    src += 2;
    if (D_800BE358.checksum != sum) {
        func_150064E0();
        if (D_800BE3DC >= 0 && D_80082BC0 != 0) {
            for (i = 0; i < 27; i++) {
                D_800D2E4C[i] = saved[i];
            }
        }
        if (arg0 * 16 + 4 == 0x34) {
            D_80082BC0 = 0;
        }
        return;
    }
    slotIndex = *src++;
    value = *src++ << 24;
    value |= *src++ << 16;
    value |= *src++ << 8;
    value |= *src++;
    for (i = 0; i < 27; i++) {
        D_800D2E4C[i] = *src++;
    }
    for (i = 0; i < 9; i++) {
        D_800D2E60[i] = *src++;
    }
    D_800BE3DF = *src++;
    D_800BE3E0 = *src++;
    D_800BE3E4 = *src++ << 8;
    D_800BE3E4 |= *src++;
    func_15085710(0, 9, D_800BE3E4);
    time = *src++ << 24;
    time |= *src++ << 16;
    time |= *src++ << 8;
    time |= *src++;
    D_800BE3E8 = time;
    bits = *src++;
    mask = 0x80;
    for (i = 0; i < 69; i++) {
        D_800C3A60[i] = 0;
        bit = (u64)1 << (D_800BE3F0[i] - 1);
        for (j = 0; j < D_800BE3F0[i]; j++) {
            if (bits & mask) {
                D_800C3A60[i] |= bit;
            }
            if (mask == 1) {
                bits = *src++;
                mask = 0x80;
            } else {
                mask >>= 1;
            }
            bit >>= 1;
        }
    }
    if (D_80082BC0 != 0 && slotIndex < 3) {
        D_800BE3D8[arg0] = slotIndex;
        if (D_800BE3F8[slotIndex].index < value) {
            count = 0;
            for (i = 0; i < 27; i++) {
                byte = D_800D2E4C[i];
                for (j = 8; j != 0; j--) {
                    if (byte & 1) {
                        count++;
                    }
                    byte >>= 1;
                }
            }
            D_800BE3F8[slotIndex].time = D_800BE3E8;
            D_800BE3F8[slotIndex].count = count;
            D_800BE3F8[slotIndex].status = D_800BE3DF;
            D_800BE3F8[slotIndex].score = D_800BE3E4;
            D_800BE3F8[slotIndex].index = value;
            D_800BE3F8[slotIndex].character = arg0;
            if (D_800BE3F8[slotIndex].count >= D_800BE3DC) {
                D_800BE3DC = D_800BE3F8[slotIndex].count;
                if (D_800D2E68 & 0x20) {
                    D_800BE3DE = 1;
                }
            } else {
                for (i = 0; i < 27; i++) {
                    D_800D2E4C[i] = saved[i];
                }
            }
        } else {
            for (i = 0; i < 27; i++) {
                D_800D2E4C[i] = saved[i];
            }
        }
    }
    if (arg0 * 16 + 4 == 0x34) {
        D_80082BC0 = 0;
    }
}

void func_15006BEC(s32 slot) {
    u64 mask;
    u16 checksum;
    s32 i;
    volatile s32 result; // volatile: the ROM stores this unused call result to its stack home at 0x4C(sp)
    s32 bits;
    s32 character;
    s32 index;
    u8 bit;
    u8 byte;
    u8 *out;
    u8 *clear;
    Game33990Record *record;

    record = &D_800BE3F8[slot];
    index = (record->index + 1) & 0x7FFFFFFF;
    bits = -1;
    for (i = 0; i < 3; i++) {
        if (D_800BE3F8[i].index >= 0) {
            bits &= ~(1 << D_800BE3F8[i].character);
        }
    }
    character = 0;
    for (i = 0; i < 4; i++) {
        if ((1 << i) & bits) {
            character = i;
        }
    }
    record->character = character;
    record->index = index;
    if (D_8002AC5C == 0) {
        // RULE-EXCEPTION: layout, the fill loop and its body must share a line (+20 when split).
        for (i = 0; i < 8; i++) ((Game33990EepromBlock *)&D_800BE358)->bytes[i] = 0xFE;
        func_10024F10();
        func_151DD4E0(D_800BE900, character * 16 + 0x13, (u8 *)&D_800BE358);
    }
    if (D_800BE3F0 == NULL) {
        D_800BE3F0 = (u8 *)(func_1502B5C8(NULL, 1, 7, character) + 8);
    }
    /* The ROM builds the cursor from the buffer address as an integer, like func_1500707C. */
    out = (u8 *)(u32)D_800BE358.data;
    out[0] = slot;
    out[1] = (index >> 24) & 0xFF;
    out[2] = (index >> 16) & 0xFF;
    out[3] = (index >> 8) & 0xFF;
    out[4] = index & 0xFF;
    out += 5;
    for (i = 0; i < 0x1B; i++) {
        *out++ = D_800D2E4C[i];
    }
    for (i = 0; i < 9; i++) {
        *out++ = D_800D2E60[i];
    }
    *out++ = D_800BE3DF;
    *out++ = D_800BE3E0;
    D_800BE3E4 = func_150859AC(0, 6);
    out[0] = ((u32)D_800BE3E4 >> 8) & 0xFF;
    out[1] = D_800BE3E4 & 0xFF;
    out[2] = ((u32)D_800BE3E8 >> 24) & 0xFF;
    out[3] = ((u32)D_800BE3E8 >> 16) & 0xFF;
    out[4] = ((u32)D_800BE3E8 >> 8) & 0xFF;
    out[5] = D_800BE3E8 & 0xFF;
    out += 6;
    clear = out;
    for (i = 0; i < 0x45; i++) {
        *clear++ = 0;
    }
    byte = 0;
    bit = 0x80;
    for (i = 0; i < 0x45; i++) {
        mask = (u64)1 << (D_800BE3F0[i] - 1);
        for (bits = 0; bits < D_800BE3F0[i]; bits++) {
            if (D_800C3A60[i] & mask) {
                byte |= bit;
            }
            if (bit == 1) {
                *out++ = byte;
                byte = 0;
                bit = 0x80;
            } else {
                bit >>= 1;
            }
            mask >>= 1;
        }
    }
    checksum = 0xCC;
    // RULE-EXCEPTION: layout, the checksum loop and its body must share a line (+330 when split).
    for (i = 2; i < 0x80; i++) checksum += D_800BE358.data[i - 2] << (i & 3);
    D_800BE358.checksum = checksum;
    func_10024F10();
    if (D_8002AC5C == 0) {
        result = func_151DCEF0(D_800BE900, character * 16 + 4, (u8 *)&D_800BE358, 0x80);
    }
}

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1500707C CURRENT (993) */
void func_1500707C(s32 arg0) {
    s32 i;
    s32 index;
    s32 next_index;
    s32 unused;
    u8 *flags;
    u8 *entry;
    u32 buffer;

    buffer = (u32)&D_800BE358;
    index = 0;
clear_loop:
    entry = (u8 *)(buffer + index);
    index++;
    *entry = 0xFF;
    if (index < 8) {
        goto clear_loop;
    }
    func_10024F10();
    flags = (u8 *)D_800BE3D8;
    index = 0;
    if (D_8002AC5C == 0) {
        do {
            i = (index * 0x10) + 4;
            if (arg0 == *(s8 *)flags) {
                next_index = i + 1;
                unused = func_151DD4E0(D_800BE900, i & 0xFF, (u8 *)buffer);
                func_151DD4E0(D_800BE900, next_index & 0xFF, (u8 *)buffer);
            }
            index++;
            flags++;
        } while (index != 4);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1500707C */
#pragma GLOBAL_ASM("asm/nonmatchings/game_33990/func_1500707C.s")
typedef struct Game33990Slot {
    s8 f0;
    s8 f1;
    s8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    s8 f6;
    s8 f7;
    s8 f8;
    s8 f9;
} Game33990Slot;
extern u8 D_800BE2F0[];
extern Game33990Slot *D_80082BBC;
void func_15007168(void) {
    s32 i;

    for (i = 0; i < 0x68; i++) {
        D_800BE2F0[i] = 0;
    }
    for (i = 0; i < 10; i++) {
        D_80082BBC[i].f1 = 3;
        D_80082BBC[i].f3 = 2;
        D_80082BBC[i].f4 = 1;
        D_80082BBC[i].f2 = 10;
        switch (i) {
        case 0:
            D_80082BBC[i].f5 = 3;
            break;
        case 1:
        case 2:
            D_80082BBC[i].f5 = 5;
            break;
        case 7:
            D_80082BBC[i].f5 = 0x14;
            break;
        case 5:
            D_80082BBC[i].f5 = 0x14;
            D_80082BBC[i].f2 = 0;
            break;
        case 8:
        case 9:
            D_80082BBC[i].f5 = 3;
            break;
        }
        D_80082BBC[i].f9 = 0;
    }
}
void func_15007168(void);
void func_151DD3A0(u8 *, s32, s16 *, s32);
extern u8 D_800BE900[];

void func_1500727C(void) {
    s32 i;
    u16 sum;

    func_151DD3A0(D_800BE900, 0x44, (s16 *)D_800BE2F0, 0x70);
    sum = 0xCC;
    i = 2;
    do {
        sum += D_800BE2F0[i] << (i & 3);
        i++;
    } while (i < 0x68);
    if (*(u16 *)D_800BE2F0 != sum) {
        func_15007168();
    }
}
s32 func_151DCEF0(u8 *, u8, u8 *, s32);
extern u8 D_8002AC5C;
extern u8 D_800BE2F0[];
extern u8 D_800BE900[];

void func_15007360(void) {
    s32 i;
    volatile s32 result; // volatile: the ROM stores this unused call result to its stack home at 0x18(sp)
    u16 sum;

    sum = 0xCC;
    i = 2;
    do {
        sum += D_800BE2F0[i] << (i & 3);
        i++;
    } while (i < 0x68);
    *(u16 *)D_800BE2F0 = sum;
    if (D_8002AC5C == 0) {
        result = func_151DCEF0(D_800BE900, 0x44, D_800BE2F0, 0x70);
    }
}
extern s8 D_800E0BE0[];
extern s8 D_8008FE30;
void func_151DD9E4(void);
void func_151E7EF8(void);

void func_15007440(void) {
    s32 i;
    u16 sum;
    s8 saved;

    func_151DD3A0(D_800BE900, 0, (s16 *)&D_800BE358, 0x20);
    sum = 0xCC;
    // RULE-EXCEPTION: layout, the checksum loop and its body must share a line (90 when split).
    for (i = 2; i < 0x1E; i++) sum += D_800BE358.data[i - 2] << (i & 3);
    saved = D_800E0BE0[0x10];
    if (D_800BE358.checksum != sum) {
        i = 0;
        do {
            D_800E0BE0[i] = -1;
            i++;
        } while (i < 0x1C);
    } else {
        i = 0;
        do {
            D_800E0BE0[i] = D_800BE358.data[i];
            i++;
        } while (i < 0x1C);
    }
    D_800E0BE0[0x10] = saved;
    func_151DD9E4();
    func_151E7EF8();
    D_8008FE30 = 1;
}


void func_15007558(void) {
    s32 i;
    volatile s32 result; // volatile: the ROM stores this unused call result to its stack home at 0x18(sp)
    u16 sum;

    for (i = 0; i < 0x1C; i++) {
        D_800BE358.data[i] = D_800E0BE0[i];
    }
    sum = 0xCC;
    // RULE-EXCEPTION: layout, the checksum loop and its body must share a line (+6 when split).
    for (i = 2; i < 0x1E; i++) sum += D_800BE358.data[i - 2] << (i & 3);
    D_800BE358.checksum = sum;
    if (D_8002AC5C == 0) {
        result = func_151DCEF0(D_800BE900, 0, (u8 *)&D_800BE358, 0x20);
    }
}
void func_15007644(void) {

}
extern s8 D_80082BB4;
extern s8 D_800BE3EC;

void func_1500764C(void) {
    D_80082BB4 = 6;
    D_800BE3EC = 0;
}
void func_15007668(void) {
    D_80082BB4 = 7;
    D_800BE3EC = 0;
}
void func_15007684(void) {
    D_80082BB4 = 4;
    D_800BE3EC = 0;
}
void func_150076A0(void) {
    D_80082BB4 = 5;
    D_800BE3EC = 0;
}
void func_150064E0(void);
extern u8 D_800BE616;

void func_150076BC(s32 arg0) {
    if (arg0 < 0) {
        func_150064E0();
    }
    if ((arg0 >= 0) && (arg0 < 4) && (D_800BE616 == 0)) {
        D_80082BB4 = 1;
        D_800BE3EC = arg0;
    }
}
void func_15007718(s32 arg0) {
    if ((arg0 >= 0) && (arg0 < 3) && (D_800BE616 == 0)) {
        D_80082BB4 = 2;
        D_800BE3EC = arg0;
    }
}
void func_15007750(s32 arg0) {
    if ((arg0 >= 0) && (arg0 < 3)) {
        D_80082BB4 = 3;
        D_800BE3EC = arg0;
    }
}
extern s16 D_800BE3DC;
extern u8 D_800BE3DE;
extern u8 D_80082BC0;
extern u8 D_800D2E60[9];
extern u8 *D_800D2E4C;

void func_15007778(void) {
    s32 i;

    D_800BE3F8[0].index = -1;
    D_800BE3F8[1].index = -1;
    D_800BE3F8[2].index = -1;
    D_800BE3F8[0].character = -1;
    D_800BE3F8[1].character = -1;
    D_800BE3F8[2].character = -1;
    D_800BE3DC = -1;
    D_800BE3DE = 0;
    D_80082BC0 = 1;
    for (i = 0; i < 27; i++) {
        D_800D2E4C[i] = 0;
    }
    for (i = 0; i < 9; i++) {
        D_800D2E60[i] = 0;
    }
    i = 0;
    do {
        D_800BE3D8[i] = -1;
    } while (++i < 4);
}

/*
 * This unit's .data section, 0x80082BB0-0x80082BC1 plus end-of-object padding to 0x80082BD0.
 * D_80082BB4 is also read by game_48FD0, and D_80082BBC and D_80082BC0 by game_20BDA0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
extern Game33990Slot D_800BE2F2[];
/* Unreferenced by native code: the byte 0xFF and three zero bytes. */
u8 D_80082BB0[4] = { 0xFF, 0, 0, 0 };
s8 D_80082BB4 = 0;
/* Unreferenced by native code: one zero word. */
u8 D_80082BB8[4] = { 0 };
Game33990Slot *D_80082BBC = D_800BE2F2;
u8 D_80082BC0 = 0;
