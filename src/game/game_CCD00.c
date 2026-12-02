#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_CCD00.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_callback_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1509FE0C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct GameCCD00Node {
    u16 flags;
    u16 value;
    u8 unk_4[2];
    u16 size;
    u8 unk_8[2];
    u16 data_offset;
} GameCCD00Node;

GameCCD00Node *func_1509B704(s16);
void func_1501C730(s32, s32, s32, s32, s32);
void func_151E4DC4(void);
void func_151E53E8(s32);
void func_151E8214(void);
void func_100226F0(void *, s32);
s32 func_10024770(void);
void *func_1509B5AC(s32, s32);
void func_150AE280(void);
extern s32 D_80082FA0;
extern u8 D_80087410[];
extern s32 D_800BE9F4;
extern u8 D_800CC2D0;
extern s32 D_800D2120;
extern s32 D_800D2124;
extern u8 D_800D2E43;
extern u8 D_800D2E44;
extern s32 D_800D2E48;
extern u8 D_800D2E60[];
extern u8 D_800D2E69;
extern s32 D_800D2F58;
extern s32 D_800D3000;
extern s32 D_800D3004;
extern u8 D_800DDE38;
extern u8 *D_800D2E4C;
extern s32 D_800D3840;
extern s32 D_800E9D00;
extern s8 D_800BE3DF;
extern u8 D_800BE3E0;

s32 func_1509F850(s32 arg0, s32 arg1, s32 *arg2) {
    GameCCD00Node *node3;
    GameCCD00Node *node5;
    GameCCD00Node *node4;
    GameCCD00Node *node11;
    u8 *bits;
    s32 value;
    s32 i;

    switch (arg1) {
    case 2: {
        GameCCD00Node *node2;

        node2 = func_1509B704((s16)arg0);
        bits = &D_800D2E4C[arg0 >> 3];
        *bits &= 7 & (1 << (arg0 & 7));
        D_800D2F58 = 1;
        D_800D2E43 = 1;
        if (node2 == NULL) {
            return 0;
        }
        node2->flags |= 0x8000;
        return 1;
    }
    case 1:
        if (D_80087410[1] != 0) {
            D_80087410[1] = 0;
            return 0;
        }
        bits = &D_800D2E4C[arg0 >> 3];
        *bits |= 1 << (arg0 & 7);
        D_800D2F58 = 1;
        D_800D2E43 = 1;
    case 3:
        node3 = func_1509B704((s16)arg0);
        if (node3 == NULL) {
            return 0;
        }
        node3->flags |= 0x8000;
        if (arg0 == D_800D2E48) {
            func_150AE280();
            return 0;
        }
        return 1;
    case 5:
        node5 = func_1509B704((s16)arg0);
        if (node5 == NULL) {
            return 0;
        }
        func_100226F0((u8 *)node5 + node5->data_offset, node5->size);
        return 0;
    case 4:
        node4 = func_1509B704((s16)arg0);
        if (node4 != NULL) {
            node4->flags |= 0x4000;
            return 1;
        }
        break;
    case 6:
        func_1509B5AC(arg0, 0);
        return 0;
    case 7:
        if (D_800D3840 == 4) {
            func_1501C730(2, arg2[2], arg2[3], 0, 0);
        }
        break;
    case 8:
        if (D_800D3840 == 4) {
            func_15172E7C((struct Game1A0100Actor *)&D_800CC2D0, arg2[2] & 0xFFF, arg2[3] & 0xFFF);
        }
        break;
    case 9:
        D_800D2E69 = 1;
        if (arg2[2] != 0) {
            D_800D2E60[arg2[3] >> 3] |= 1 << (arg2[3] & 7);
        } else {
            D_800D2E60[arg2[3] >> 3] &= 7 & (1 << (arg2[3] & 7));
        }
        D_800D2E43 = 1;
        break;
    case 10:
        func_151E53E8(arg2[2]);
        return 0;
    case 11:
        node11 = func_1509B704((s16)arg0);
        bits = &D_800D2E4C[arg0 >> 3];
        *bits |= 1 << (arg0 & 7);
        D_800D2F58 = 1;
        D_800D2E43 = 1;
        if (node11 == NULL) {
            return 0;
        }
        node11->flags |= 0x8000;
        func_151E53E8(0);
        func_150AE280();
        return 0;
    case 12:
        if (arg2[2] < 0) {
            value = func_10024770();
            D_800D3000 = value;
            D_800D3004 = value;
        } else {
            func_10024770();
            D_800D3000 = func_10024770();
            return 0;
        }
        break;
    case 13:
        D_800DDE38 = 1;
        break;
    case 14:
        D_800E9D00 |= arg2[2];
        break;
    case 15:
        if (arg2[3] == 0) {
            D_800D2120 &= ~(1 << arg2[2]);
        } else {
            D_800D2124 &= ~(1 << arg2[2]);
        }
        break;
    case 16:
        if (arg2[3] == 0) {
            D_800D2120 |= 1 << arg2[2];
        } else {
            D_800D2124 |= 1 << arg2[2];
        }
        break;
    case 17:
        func_1517EE40(0, 0, 0, 0, 1, 0);
        return 0;
    case 18:
        for (i = 0; i <= D_80082FA0; i++) {
            func_1517EE40(arg2[2], arg2[3], arg2[4], arg2[5], arg2[6], i);
        }
        break;
    case 19:
        D_800BE3DF = arg2[2];
        D_800BE3E0 = arg2[3] & 0xFF;
        D_800BE9F4 = D_800BE3DF;
        break;
    case 20:
        func_151E8214();
        return 0;
    case 21:
        func_151E4DC4();
        return 0;
    case 22:
        func_15042E3C((u8 *)"%d", arg2[2]);
        return 0;
    case 23:
        if (arg2[2] != 0) {
            D_800D2E44 = 1;
        } else {
            D_800D2E44 = 0;
        }
        break;
    }
    return 0;
}

GameCCD00Node *func_1509B704(s16);
s32 func_151E5F64(s32);
f32 func_150ADA68(void);
extern u8 *D_800D2E4C;
extern s32 D_800BE9F0;
extern s32 D_800BE9F8;
extern s8 D_8008FD8C;
extern s8 D_80087270[];
extern u16 D_800D18A0;
extern s8 D_800BE3DF;
extern u8 D_800BE3E0;
extern s8 D_8008FD90;
extern s8 D_800E0BB1;
extern u16 D_8008FDBC;
extern u16 D_800BE930[];
extern u8 D_800BE918[];
extern u8 D_800E0B94;
extern s32 D_800E9D00;
extern s32 D_800D3840;
extern u8 D_800D2E40;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1509FE0C CURRENT (1193) */
s32 func_1509FE0C(s32 arg0, s32 arg1, s32 *arg2) {
    s32 index;
    s32 total;
    s32 playerIndex;
    s32 threshold;
    s32 weight;
    s8 *player;
    s32 *entry;
    s32 *sumEntry;
    GameCCD00Node *node;

    switch (arg1) {
    case 26:
        return D_800D2E4C[arg0 >> 3] & (1 << (arg0 & 7));
    case 27:
        return func_1509B704((s16)arg0)->value;
    case 28:
        return D_800BE9F0;
    case 29:
        total = 0;
        playerIndex = 0;
        if (D_8008FD8C > 0) {
            player = D_80087270;
            do {
                if (*player != 10) {
                    total |= 1U << (playerIndex & 31);
                }
                playerIndex++;
                player++;
            } while (playerIndex < D_8008FD8C);
        }
        return total & ~D_800D18A0;
    case 30:
        return func_151E5F64(arg2[2]);
    case 31:
        return D_800BE9F8;
    case 32:
        return D_800BE3DF;
    case 33:
        return D_800BE3E0;
    case 34:
        total = 0;
        index = 0;
        if (arg2[2] > 0) {
            sumEntry = arg2;
            do {
                total = (s32)((u32)total + (u32)sumEntry[3]);
                sumEntry++;
            } while (sumEntry < arg2 + arg2[2]);
        }
        threshold = (s32)(func_150ADA68() * (f32)total);
        total = 0;
        entry = arg2;
        if (arg2[2] > 0) {
            do {
                weight = entry[3];
                total = (s32)((u32)total + (u32)weight);
                if (total >= threshold && weight != 0) {
                    return index;
                }
                index++;
                entry++;
            } while (index < arg2[2]);
        }
        return arg2[2] - 1;
    case 35:
        return D_8008FD90;
    case 36:
        return D_800E0BB1;
    case 37:
        return D_8008FDBC & 0x10;
    case 38:
        return D_8008FD8C;
    case 39:
        return D_800BE930[arg2[2]];
    case 40:
        return *(u16 *)(D_800BE918 + arg2[2] * 6);
    case 41:
        return D_800E0B94 == 2;
    case 42:
        return arg2[2] & D_800E9D00;
    case 43:
        node = func_1509B704((s16)arg0);
        if (node != 0) {
            return (node->flags & 0x2000) == 0;
        } else {
            return 0;
        }
    case 44:
        total = 0;
        if (D_800D3840 == 3) {
            total = arg2[2];
        }
        return func_1517EFAC(total);
    case 45:
        return D_800D2E40;
    }
    return 0;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1509FE0C */
#pragma GLOBAL_ASM("asm/nonmatchings/game_CCD00/func_1509FE0C.s")
