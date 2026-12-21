#include "types.h"
#include "game_functions.h"
#include "game_path.h"

/*
 * Reviewed source unit: src/game/game_43D00.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_loader_transfer_emission_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150169A0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

/* Raw 1502B7F0 consumes count-selected word varargs and returns its size word. */
s32 func_1502B7F0(s32 *, s32, ...);
extern u8 D_800BE590;
extern u16 D_800BE598[];
extern s32 D_800BE5A8[];
extern u8 *D_800D20FC;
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
        id = *(u8 *)((s32)D_800D20FC + i * 0x30 + 4);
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
typedef struct {
    u8 unk_00[2];
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
    u8 unk_05;
    s16 unk_06;
    s16 unk_08;
    s16 unk_0A;
    u8 unk_0C;
    u8 unk_0D;
    u8 unk_0E;
    u8 unk_0F;
    u8 unk_10;
    u8 unk_11[7];
    s32 unk_18;
    u8 unk_1C[4];
    f32 unk_20;
    f32 unk_24;
    u8 unk_28;
    u8 unk_29[7];
} Game43D00Record;

typedef struct {
    u8 unk_00[0x14];
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    u8 unk_20[0x56];
    u16 unk_76;
    u8 unk_78[0x2B4];
} Game43D00Actor;

void func_15004F30(void);
s32 func_1502B9B4(s32, s32);
s32 func_1502B8E0(void *, s32, s32, ...);
void *func_10003C40(s32, s32, s32, s32);
void func_10004514(s32, s32, s32, s32);
void func_100226F0(void *, s32);
void func_15017114(s32);
s32 func_150859AC(s32, s16);
s32 func_15083DA0(void);
void func_1508295C(s32, s32, s32);
void func_15172CA8(s32);
extern u8 D_1A33F0[], D_1A34E0[], D_1A37E0[];
extern u8 D_800D2101;
extern u8 *D_800D210C, *D_800D2110;
extern s32 D_800D1548, D_800BE9F0;
extern s8 D_8008FD8C, D_8008FD90;
extern u16 D_800D2340;
extern Game43D00Actor D_800CC2D0[];

#if 0 /* CONKER_DEFERRED_CANDIDATE func_150169A0 CURRENT (2170) */
void func_150169A0(s32 arg0)
{
    s32 i;
    Game43D00Actor *actor;
    u8 *start;
    s32 size;
    s32 id;
    s32 count;
    s32 index;
    u8 *end;
    func_15004F30();
    switch (arg0)
    {
        case 0x1A:

        case 0x24:

        case 0x2B:

        case 0x2D:

        case 0x30:

        case 0x33:

        case 0x34:

        case 0x3F:
            start = D_1A34E0;
            end = D_1A37E0;
            break;

        default:
            start = D_1A33F0;
            end = D_1A34E0;
            break;

    }

    size = end - start;
    D_800D20FC = func_10003C40(func_1502B9B4(2, 0xE) + size, 1, 2, 0);
    func_10004514((s32) start, (s32) D_800D20FC, size, 1);
    D_800D2100 = (D_800D2101 = ((u32) size) / (sizeof(Game43D00Record)));
    D_800D2100 += ((u32) func_1502B8E0(&((Game43D00Record *) D_800D20FC)[D_800D2101], 0, 2, 0xE, arg0)) / (sizeof(Game43D00Record));
    func_15017114(arg0);
    count = D_800D2100;
    D_800D210C = func_10003C40(count, 1, 0, 0);
    D_800D2110 = func_10003C40(count * 2, 1, 0, 0);
    func_100226F0(D_800D210C, count);
    func_100226F0(D_800D2110, count * 2);
    D_800D1548 = 0;
    for (index = 0; index < D_8008FD8C; index++)
    {
        if ((1 << index) & D_800D2340)
        {
            id = func_150859AC(index, 1);
            ((Game43D00Record *) D_800D20FC)[index].unk_02 = 0;
            switch (id)
            {
                case 0:
                    if (((D_800BE9F0 == 0x36) || (D_800BE9F0 == 0x3A)) || (D_800BE9F0 == 0x40))
                {
                    ((Game43D00Record *) D_800D20FC)[index].unk_04 = 0x96;
                }
                else
                {
                    ((Game43D00Record *) D_800D20FC)[index].unk_04 = 0;
                }
                    break;

                case 16:
                    ((Game43D00Record *) D_800D20FC)[index].unk_04 = 0x96;
                    break;

                case 1:
                    ((Game43D00Record *) D_800D20FC)[index].unk_04 = 0x3B;
                    break;

                case 2:
                    ((Game43D00Record *) D_800D20FC)[index].unk_04 = 0x98;
                    break;

                case 3:
                    ((Game43D00Record *) D_800D20FC)[index].unk_04 = 0x75;
                    break;

                case 4:
                    ((Game43D00Record *) D_800D20FC)[index].unk_04 = 0x80;
                    break;

                case 37:
                    ((Game43D00Record *) D_800D20FC)[index].unk_04 = 0xB0;
                    ((Game43D00Record *) D_800D20FC)[index].unk_24 = 0.6f;
                    ((Game43D00Record *) D_800D20FC)[index].unk_20 = ((Game43D00Record *) D_800D20FC)[index].unk_24;
                    break;

                case 38:
                    ((Game43D00Record *) D_800D20FC)[index].unk_04 = 0xB1;
                    ((Game43D00Record *) D_800D20FC)[index].unk_24 = 0.6f;
                    ((Game43D00Record *) D_800D20FC)[index].unk_20 = ((Game43D00Record *) D_800D20FC)[index].unk_24;
                    break;

                case 39:
                    ((Game43D00Record *) D_800D20FC)[index].unk_04 = 0xB2;
                    break;

                case 40:
                    ((Game43D00Record *) D_800D20FC)[index].unk_04 = 0xB4;
                    break;

                case 33:
                    ((Game43D00Record *) D_800D20FC)[index].unk_04 = 0x9F;
                    break;

                case 34:
                    ((Game43D00Record *) D_800D20FC)[index].unk_04 = 0xA0;
                    break;

                case 11:
                    ((Game43D00Record *) D_800D20FC)[index].unk_04 = 0x88;
                    break;

                case 35:
                    ((Game43D00Record *) D_800D20FC)[index].unk_04 = 0x9B;
                    ((Game43D00Record *) D_800D20FC)[index].unk_03 = 0x15;
                    break;

                case 36:
                    ((Game43D00Record *) D_800D20FC)[index].unk_04 = 0x9A;
                    ((Game43D00Record *) D_800D20FC)[index].unk_03 = 0x15;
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
                    ((Game43D00Record *) D_800D20FC)[index].unk_04 = 0x9C;
                    break;

                case 29:

                case 30:

                case 31:

                case 32:
                    ((Game43D00Record *) D_800D20FC)[index].unk_04 = 0x9D;
                    break;

                case 12:

                case 13:

                case 14:

                case 15:
                    ((Game43D00Record *) D_800D20FC)[index].unk_04 = 0x90;
                    if (index < D_8008FD90)
                {
                    ((Game43D00Record *) D_800D20FC)[index].unk_03 = 1;
                }
                else
                {
                    ((Game43D00Record *) D_800D20FC)[index].unk_03 = 0xC;
                }
                    ((Game43D00Record *) D_800D20FC)[index].unk_18 |= 4;
                    ((Game43D00Record *) D_800D20FC)[index].unk_0D = 0xD;
                    break;

                case 8:
                    ((Game43D00Record *) D_800D20FC)[index].unk_04 = 0x77;
                    ((Game43D00Record *) D_800D20FC)[index].unk_03 = 0x1E;
                    ((Game43D00Record *) D_800D20FC)[index].unk_10 = 0xAA;
                    if (index >= D_8008FD90)
                {
                    ((Game43D00Record *) D_800D20FC)[index].unk_0D = 3;
                }
                else
                {
                    ((Game43D00Record *) D_800D20FC)[index].unk_0D = 1;
                }
                    ((Game43D00Record *) D_800D20FC)[index].unk_18 |= 0x180000;
                    ((Game43D00Record *) D_800D20FC)[index].unk_0E |= 0x80;
                    break;

                case 10:
                    ((Game43D00Record *) D_800D20FC)[index].unk_04 = 0x77;
                    ((Game43D00Record *) D_800D20FC)[index].unk_03 = 0x25;
                    ((Game43D00Record *) D_800D20FC)[index].unk_10 = 0xA8;
                    ((Game43D00Record *) D_800D20FC)[index].unk_0D = 3;
                    ((Game43D00Record *) D_800D20FC)[index].unk_18 |= 0x100000;
                    break;
                case 9:
                    ((Game43D00Record *) D_800D20FC)[index].unk_04 = 0x53;
                    ((Game43D00Record *) D_800D20FC)[index].unk_03 = 0x1F;
                    ((Game43D00Record *) D_800D20FC)[index].unk_10 = 0xA8;
                    ((Game43D00Record *) D_800D20FC)[index].unk_0D = 2;
                    ((Game43D00Record *) D_800D20FC)[index].unk_20 = 0.7f;
                    ((Game43D00Record *) D_800D20FC)[index].unk_24 = 0.7f;
                    ((Game43D00Record *) D_800D20FC)[index].unk_18 |= 1;
                    break;

            }

            if ((D_800BE9F0 == 0x33) || (D_800BE9F0 == 0x32))
            {
                ((Game43D00Record *) D_800D20FC)[index].unk_18 |= 0x4000000;
                break;
            }
            actor = &D_800CC2D0[index];
            ((Game43D00Record *) D_800D20FC)[index].unk_06 = actor->unk_14;
            ((Game43D00Record *) D_800D20FC)[index].unk_08 = actor->unk_18;
            ((Game43D00Record *) D_800D20FC)[index].unk_0A = actor->unk_1C;
            ((Game43D00Record *) D_800D20FC)[index].unk_0C = actor->unk_76 >> 8;
        }
        else
        {
            ((Game43D00Record *) D_800D20FC)[index].unk_02 = 1;
        }
    }

    func_15016850();
    for (i = 0; i < D_800D2100; i++)
    {
        if (((Game43D00Record *) D_800D20FC)[i].unk_28 == 0)
        {
            ((Game43D00Record *) D_800D20FC)[i].unk_28 = func_15083DA0();
        }
    }

    func_1508295C(arg0, 1, 1);
    func_15172CA8(0);
    func_1508295C(arg0, 1, 0);
}
#endif /* CONKER_DEFERRED_CANDIDATE func_150169A0 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_43D00/func_150169A0.s")
void *func_10003C40(s32, s32, s32, s32);
void func_100226F0(void *, s32);
extern s8 D_8008FD8C;
extern u8 D_800D2101;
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
