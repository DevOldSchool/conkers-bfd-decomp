#include "types.h"
#include "game_functions.h"
#include "game_path.h"

/*
 * Reviewed source unit: src/game/game_43D00.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_loader_transfer_emission_groups.md
 */

/* Raw 1502B7F0 consumes count-selected word varargs and returns its size word. */
s32 func_1502B7F0(s32 *, s32, ...);
extern u8 D_800BE590;
extern u16 D_800BE598[];
extern s32 D_800BE5A8[];
typedef struct Game43D00Slot {
    u8 pad0[2];
    u8 inactive;
    u8 unk_03;
    u8 kind;
    u8 pad5;
    s16 x, y, z;
    u8 heading;
    u8 unk_0D;
    u8 unk_0E;
    u8 padF;
    u8 unk_10;
    u8 pad11[7];
    s32 flags;
    u8 pad1C[4];
    f32 unk_20;
    f32 unk_24;
    u8 id;
    u8 pad29[7];
} Game43D00Slot;

extern Game43D00Slot *D_800D20FC;
extern u8 D_800D2100;

void func_15016850(void) {
    s32 i;
    s32 j;
    s32 found;
    s32 size;
    s32 id;

    D_800BE590 = 0;
    size = 0;
    for (i = 0; i < D_800D2100; i++) {
        id = D_800D20FC[i].kind;
        found = 0;
        for (j = 0; j < D_800BE590; j++) {
            if (id == D_800BE598[j]) {
                found = 1;
                break;
            }
        }
        if (found) {
            continue;
        }
        if (id < 0xBB) {
            func_1502B7F0(&size, 2, 0x12, id);
        }
        if (size != 0) {
            D_800BE5A8[D_800BE590] = size;
            D_800BE598[D_800BE590] = id;
            D_800BE590++;
        }
    }
}

void func_15004F30(void);
s32 func_1502B9B4(s32, ...);
s32 func_1502B8E0(s32, s32, s32, ...);
void *func_10003C40(s32, s32, s32, s32);
void func_10004514(s32, s32, s32, s32);
void func_100226F0(void *, s32);
void func_15017114(s32);
s32 func_150859AC(s16, s16);
s32 func_15083DA0(void);
void func_1508295C(s32, s32, s32);
void func_15172CA8(s32);
extern u8 D_1A33F0[], D_1A34E0[], D_1A37E0[];
extern u8 D_800D2101;
extern s8 D_8008FD8C;
extern s8 D_8008FD90;
extern s32 D_800D1548;
extern s32 D_800BE9F0;
extern u16 D_800D2340;
extern u8 *D_800D210C;
extern s16 *D_800D2110;
extern struct127 D_800CC2D0[];

void func_150169A0(s32 arg0) {
    s32 j;
    s32 end;
    s32 start;
    s32 kind;
    u32 size;
    s32 count;

    func_15004F30();
    switch (arg0) {
    case 0x1A:
    case 0x24:
    case 0x2B:
    case 0x2D:
    case 0x30:
    case 0x33:
    case 0x34:
    case 0x3F:
        start = (s32)D_1A34E0;
        end = (s32)D_1A37E0;
        break;
    default:
        start = (s32)D_1A33F0;
        end = (s32)D_1A34E0;
        break;
    }
    size = end - start;
    D_800D20FC = func_10003C40(func_1502B9B4(2, 0xE, arg0) + size, 1, 2, 0);
    func_10004514(start, (s32)D_800D20FC, size, 1);
    D_800D2100 = size / sizeof(Game43D00Slot);
    D_800D2101 = D_800D2100;
    D_800D2100 += func_1502B8E0((s32)&D_800D20FC[D_800D2100], 0, 2, 0xE, arg0) / sizeof(Game43D00Slot);
    func_15017114(arg0);
    count = D_800D2100;
    D_800D210C = func_10003C40(count, 1, 0, 0);
    size = count * 2;
    D_800D2110 = func_10003C40(size, 1, 0, 0);
    func_100226F0(D_800D210C, count);
    func_100226F0(D_800D2110, size);
    D_800D1548 = 0;
    // RULE-EXCEPTION: block scope, the D_800D1548 store (0x15016B48 sw $zero) stays ahead of the D_8008FD8C
    // loop-entry load only when the locals of this loop open a block here; at function scope they score 340
    {
        s32 i;
        struct127 *player;

        for (i = 0; i < D_8008FD8C; i++) {
            if ((1 << i) & D_800D2340) {
                kind = func_150859AC(i, 1);
                D_800D20FC[i].inactive = 0;
                switch (kind) {
                case 0:
                    if (D_800BE9F0 == 0x36 || D_800BE9F0 == 0x3A || D_800BE9F0 == 0x40) {
                        D_800D20FC[i].kind = 0x96;
                    } else {
                        D_800D20FC[i].kind = 0;
                    }
                    break;
                case 16:
                    D_800D20FC[i].kind = 0x96;
                    break;
                case 1:
                    D_800D20FC[i].kind = 0x3B;
                    break;
                case 2:
                    D_800D20FC[i].kind = 0x98;
                    break;
                case 3:
                    D_800D20FC[i].kind = 0x75;
                    break;
                case 4:
                    D_800D20FC[i].kind = 0x80;
                    break;
                case 37:
                    D_800D20FC[i].kind = 0xB0;
                    D_800D20FC[i].unk_24 = 0.6f;
                    D_800D20FC[i].unk_20 = D_800D20FC[i].unk_24;
                    break;
                case 38:
                    D_800D20FC[i].kind = 0xB1;
                    D_800D20FC[i].unk_24 = 0.6f;
                    D_800D20FC[i].unk_20 = D_800D20FC[i].unk_24;
                    break;
                case 39:
                    D_800D20FC[i].kind = 0xB2;
                    break;
                case 40:
                    D_800D20FC[i].kind = 0xB4;
                    break;
                case 33:
                    D_800D20FC[i].kind = 0x9F;
                    break;
                case 34:
                    D_800D20FC[i].kind = 0xA0;
                    break;
                case 11:
                    D_800D20FC[i].kind = 0x88;
                    break;
                case 35:
                    D_800D20FC[i].kind = 0x9B;
                    D_800D20FC[i].unk_03 = 0x15;
                    break;
                case 36:
                    D_800D20FC[i].kind = 0x9A;
                    D_800D20FC[i].unk_03 = 0x15;
                    break;
                case 17:
                case 18:
                case 19:
                case 20:
                case 21:
                case 22:
                case 23:
                case 24:
                case 25:
                case 26:
                case 27:
                case 28:
                    D_800D20FC[i].kind = 0x9C;
                    break;
                case 29:
                case 30:
                case 31:
                case 32:
                    D_800D20FC[i].kind = 0x9D;
                    break;
                case 12:
                case 13:
                case 14:
                case 15:
                    D_800D20FC[i].kind = 0x90;
                    if (i < D_8008FD90) {
                        D_800D20FC[i].unk_03 = 1;
                    } else {
                        D_800D20FC[i].unk_03 = 0xC;
                    }
                    D_800D20FC[i].flags |= 4;
                    D_800D20FC[i].unk_0D = 0xD;
                    break;
                case 8:
                    D_800D20FC[i].kind = 0x77;
                    D_800D20FC[i].unk_03 = 0x1E;
                    D_800D20FC[i].unk_10 = 0xAA;
                    if (i >= D_8008FD90) {
                        D_800D20FC[i].unk_0D = 3;
                    } else {
                        D_800D20FC[i].unk_0D = 1;
                    }
                    D_800D20FC[i].flags |= 0x180000;
                    D_800D20FC[i].unk_0E |= 0x80;
                    break;
                case 10:
                    D_800D20FC[i].kind = 0x77;
                    D_800D20FC[i].unk_03 = 0x25;
                    D_800D20FC[i].unk_10 = 0xA8;
                    D_800D20FC[i].unk_0D = 3;
                    D_800D20FC[i].flags |= 0x100000;
                    break;
                case 9:
                    D_800D20FC[i].kind = 0x53;
                    D_800D20FC[i].unk_03 = 0x1F;
                    D_800D20FC[i].unk_10 = 0xA8;
                    D_800D20FC[i].unk_0D = 2;
                    D_800D20FC[i].unk_20 = 0.7f;
                    D_800D20FC[i].unk_24 = 0.7f;
                    D_800D20FC[i].flags |= 1;
                    break;
                }
                if (D_800BE9F0 == 0x33 || D_800BE9F0 == 0x32) {
                    D_800D20FC[i].flags |= 0x4000000;
                }
                // RULE-EXCEPTION: value-neutral mask (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM has no AND, so
                // the mask and its spelling are a guess (i >> 0, i ^ 0 and i / 1 give the same bytes); the rule checker does
                // not flag it. The ROM computes i * 0x32C here (0x15016F80 sll $t8,$a2,2); without the mask the compiler
                // moves the product above the func_150859AC call, which scores 4965.
                player = &D_800CC2D0[i & 0xFFFFFFFF];
                D_800D20FC[i].x = player->x_position;
                D_800D20FC[i].y = player->y_position;
                D_800D20FC[i].z = player->z_position;
                D_800D20FC[i].heading = player->unk76 >> 8;
            } else {
                D_800D20FC[i].inactive = 1;
            }
        }
    }
    func_15016850();
    for (j = 0; j < D_800D2100; j++) {
        if (D_800D20FC[j].id == 0) {
            D_800D20FC[j].id = func_15083DA0();
        }
    }
    func_1508295C(arg0, 1, 1);
    func_15172CA8(0);
    func_1508295C(arg0, 1, 0);
}

extern u8 *D_800D2108;
typedef struct Game43D00Entry {
    s32 offset;
    s32 kind;
} Game43D00Entry;

void func_15017114(s32 arg0) {
    s32 index;
    s32 data;
    s32 count;

    data = 0;
    count = D_800D2100;
    D_800D2104 = func_10003C40(count * sizeof(*D_800D2104), 1, 0, 0);
    D_800D2108 = func_10003C40(count * sizeof(*D_800D2108), 1, 0, 0);
    func_100226F0(D_800D2104, count * sizeof(*D_800D2104));
    func_100226F0(D_800D2108, count * sizeof(*D_800D2108));
    for (index = 0; index < D_8008FD8C; index++) {
        D_800D2104[index] = func_10003C40(0x10, 1, 2, 0);
        func_100226F0(D_800D2104[index], 0x10);
        D_800D2108[index] = 2;
    }
    if (func_1502B7F0(&data, 2, 0x10, arg0) != 0) {
        for (index = D_800D2101; index < D_800D2100; index++) {
            if (((Game43D00Entry *)data)[index - D_800D2101].offset != 0) {
                D_800D2108[index] = ((Game43D00Entry *)data)[index - D_800D2101].kind;
                D_800D2104[index] = (void *)(((Game43D00Entry *)data)[index - D_800D2101].offset + data);
            }
        }
    }
}
