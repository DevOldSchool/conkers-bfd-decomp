#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_20F9A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_extended_code_selected_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151E3344
 * - func_151E565C
 * - func_151E6C1C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern void *D_8008FDD4;
extern s8 D_8008FE44[];
extern u8 D_8008FE48[];
extern s8 D_800AB694[];
extern u8 D_800BE740;
extern s8 D_800E0BCE[];
s8 D_800E0BE0[23];
extern s8 D_800E0C00[];
extern s8 D_80087270[];

s32 func_151E24F0(s32 *arg0) {
    s32 count;
    s32 i;
    s32 old;
    s32 slot;
    s8 used[4];
    s8 allowed[4];
    u8 mask;
    s16 available;

    if (arg0 == NULL) {
        D_800E0BCE[0] = 0;
        D_800E0BCE[1] = 0;
    }
    if (D_800AB694[*(s8 *)((u8 *)D_8008FDD4 + 0x42) * 10] == 8) {
        mask = 0;
        count = 0;
        if (D_800E0BE0[14] != 0) {
            for (i = 0; i < 4; i++) {
                used[i] = 0;
            }
            for (i = 0; i < 4; i++) {
                if (D_8008FE44[i] >= 0) {
                    count++;
                    used[D_8008FE44[i]] = 1;
                    mask |= 1 << D_8008FE44[i];
                }
            }
            available = D_800BE740;
            mask = available & ~mask;
            if (count < 3 && mask != 0) {
                for (i = 0; i < 4; i++) {
                    allowed[i] = 1;
                    if (count == 1 && !(available & (1 << i))) {
                        allowed[i] = 0;
                    }
                }
                slot = 0;
                if (arg0 == NULL) {
                    for (slot = 16; slot >= count * 2; slot--) {
                        D_8008FE44[slot] = D_8008FE44[slot - count];
                        D_800E0C00[slot] = D_800E0C00[slot - count];
                    }
                    slot = count;
                    for (i = 0; i < 4 && slot < count * 2; i++) {
                        if (used[i] == 0 && allowed[i] != 0) {
                            old = slot - count;
                            D_8008FE44[slot] = i;
                            D_800E0C00[slot] = D_800E0C00[old];
                            D_800E0BCE[old] = slot;
                            D_80087270[slot] = 10;
                            slot++;
                        }
                    }
                } else {
                    for (i = 0; i < 4 && slot < count; i++) {
                        if (used[i] == 0 && allowed[i] != 0) {
                            arg0[slot] = i;
                            slot++;
                        }
                    }
                }
                return count;
            }
        }
    }
    return 0;
}


typedef struct Game20F9A0SpawnConfig {
    f32 scale;
    s8 yOffset;
    u8 model, appearance, pad7;
} Game20F9A0SpawnConfig;

void func_15017790(void);
void func_151E7EF8(void);
void func_1501C730(s32, s32, s32, s32, s32);
void func_100226F0(void *, u32);
typedef struct Game20F9A0MenuState {
    u8 unk_00[0x20];
    u16 unk_20;
    u8 unk_22[0xA];
    s8 unk_2C;
    u8 unk_2D[0x12];
    s8 unk_3F;
    u8 unk_40[2];
    s8 unk_42;
    u8 unk_43[3];
    u8 unk_46[0x20];
    u8 unk_66[0x30];
} Game20F9A0MenuState;
typedef struct Game20F9A0ModeEntry {
    s8 unk_00;
    s8 unk_01;
    s16 unk_02;
    s8 unk_04;
    s8 unk_05;
    s8 unk_06;
    s8 unk_07;
    s8 unk_08;
    s8 unk_09;
} Game20F9A0ModeEntry;
extern Game20F9A0SpawnConfig D_800AB57C[];
extern s8 D_800AB68C[];
extern s8 D_8008FD9C;
extern s8 D_8008FD70;
extern s8 D_80087260;
extern s8 D_80087264;
extern s8 D_80087268;
extern s32 D_8008FD78;
extern s8 D_8008FD7C;
extern s8 D_8008FD88;
extern s8 D_8008FD8C;
extern s8 D_8008FD90;
extern s8 D_8008FD94;
extern s8 D_8008FDA8;
extern u16 D_8008FDBC;
extern u16 D_8008FDC0;
extern s8 D_8008FDC8;
extern s8 D_8008FF37[];
extern s32 D_800AB754[];
extern s16 D_800AB77C[];
extern s16 D_800AB790[];
extern s32 D_800BE3E4;
extern s8 D_800BE618;
extern s8 D_800BEAC0;
extern u8 D_800BEAC1;
extern s8 D_800D2130;
extern s16 D_800D2132;
extern s8 D_800D23A8;
extern u8 D_800D2E40;
extern s16 D_800E0AA0[];
extern u8 D_800E0AA8;
extern s8 D_800E0AA9;
extern s8 D_800E0AAA;
extern s8 D_800E0AB0[];
extern s8 D_800E0AC0[4];
extern u8 D_800E0AD0[];
extern u8 D_800E0B8C;
extern s8 D_800E0B90[];
extern u8 D_800E0B94;
extern u8 D_800E0B99;
extern u8 D_800E0BB8[];
extern s8 D_800E0BD0;
extern s16 D_800E0C10[];
extern s32 D_800E0C18[];
extern s8 D_800E0C20;
extern u8 D_80084060[4];

void func_151E2834(void) {
    s32 i;
    // RULE-EXCEPTION: frame, the reference keeps an untouched home at 0x48(sp); passing D_8008FF37[D_8008FD88] directly gives frame 0x48 not 0x50 (score 124)
    s32 tableValue;
    s32 flags;
    s32 value;
    s32 count;
    s32 mask;
    s32 slot;
    Game20F9A0ModeEntry *mode;
    s32 used;

    mode = (Game20F9A0ModeEntry *)&D_800AB68C[((Game20F9A0MenuState *)D_8008FDD4)->unk_42 * 10];
    if (D_800E0BE0[3] < 3) {
        D_800E0BE0[3] = 0;
    }
    if (D_8008FD9C) {
        if (D_8008FD70) {
            for (slot = D_8008FD70; slot < 0x10 - D_8008FD70; slot++) {
                i = slot + D_8008FD70;
                D_8008FE44[slot] = D_8008FE44[i];
                D_800E0C00[slot] = D_800E0C00[i];
            }
        }
    }
    D_8008FD9C = 0;
    D_8008FD70 = 0;
    func_15017790();
    D_800BE3E4 = 0;
    func_100226F0(((Game20F9A0MenuState *)D_8008FDD4)->unk_66, 0x30);
    func_100226F0(((Game20F9A0MenuState *)D_8008FDD4)->unk_46, 0x20);
    func_100226F0(D_800E0AD0, 0x20);
    D_800BEAC1 = 0;
    D_800BEAC0 = 0;
    D_800E0B94 = 0;
    D_8008FDA8 = -1;
    D_80084060[1] = 0xFF;
    D_80084060[2] = 0xFF;
    D_80084060[3] = 0xFF;
    value = mode->unk_02;
    D_8008FDC8 = mode->unk_05 < 0;
    flags = D_800AB754[mode->unk_04];
    D_8008FDC0 = D_800AB77C[mode->unk_04];
    D_8008FDBC = D_800AB790[mode->unk_04] | 1;
    if (flags & 0x80000) {
        D_800D23A8 = D_800E0BE0[0x13];
    } else {
        D_800D23A8 = 0;
    }
    if (flags & 8) {
        D_8008FD78 = D_800E0BE0[3] * 3600;
    } else {
        D_8008FD78 = 0;
    }
    if (flags & 0x10000) {
        D_800E0BD0 = D_800E0BE0[0x10];
    } else {
        D_800E0BD0 = 2;
    }
    if ((flags & 4) && D_8008FD78 == 0) {
        D_8008FDC0 |= 2;
        D_8008FDBC = (u16)D_8008FDBC & 0xFFFE;
    }
    if (D_8008FDC0 & 0x80) {
        D_8008FDC0 |= 0x1000;
    }
    if ((flags & 0x20000) && D_800E0BE0[0x11] != 0) {
        D_8008FDC0 |= 0x20;
    }
    if ((D_8008FDC0 & 0x100) && D_8008FD78 != 0) {
        D_8008FDC0 &= 0xFEFF;
        D_8008FDC0 |= 0x200;
    }
    D_80087260 = D_800E0BE0[2];
    D_800D2130 = 3;
    D_80087264 = 0;
    D_800D2132 = 0;
    D_80087268 = D_800E0BE0[4];
    if (D_800E0BE0[3] >= 3) {
        D_80087260 = 99;
    }
    if (mode->unk_08 == 8) {
        // RULE-EXCEPTION: loop form, the reference's unrolled fill stores -4..-1(v1) in order from 0x151E2B8C and keeps mask in ra; a for loop scores 1256
        i = 0;
        do {
            D_80087270[i] = 8;
            i++;
        } while (i < 16);
        D_8008FD70 = func_151E24F0(NULL);
    }
    mask = 1;
    D_8008FD88 = 1;
    if (D_8008FE44[1] != -1) {
        mask |= 2;
        D_80084060[1] = D_8008FE44[1];
        D_8008FD88++;
    }
    if (D_8008FE44[2] != -1) {
        mask |= 4;
        D_8008FD88++;
        D_80084060[2] = D_8008FE44[2];
    }
    if (D_8008FE44[3] != -1) {
        mask |= 8;
        D_80084060[3] = D_8008FE44[3];
        D_8008FD88++;
    }
    for (i = 4; i < 16; i++) {
        // RULE-EXCEPTION: loop form, with the test wrapped around the body the -1 constant takes s0 and the frame is 0x58 not 0x50 (score 2129)
        if (D_8008FE44[i] == -1) {
            continue;
        }
        mask |= 1 << i;
        D_8008FD88++;
    }
    if (mode->unk_08 != 8) {
        if (D_800E0B8C != 0) {
            for (i = 0; D_8008FE44[i] >= 0 && i != 4; i++) {
                D_80087270[i] = D_800AB57C[D_800E0B90[i]].appearance;
            }
            count = i;
        } else {
            count = 0;
        }
        for (i = count; i < 16; i++) {
            D_80087270[i] = mode->unk_08;
            // RULE-EXCEPTION: loop form, as one else-if chain the -1 constant takes s0 and the frame is 0x58 not 0x50 (score 2129); a continue on the first arm alone also scores 0
            if (((Game20F9A0MenuState *)D_8008FDD4)->unk_42 == 7) {
                if (D_8008FE44[i] < -1) {
                    D_80087270[i] = 0xB;
                }
                continue;
            }
            if (((Game20F9A0MenuState *)D_8008FDD4)->unk_42 == 2) {
                if (D_800E0C00[i] == 0) {
                    D_80087270[i] = 0xB;
                }
                continue;
            }
            if (((Game20F9A0MenuState *)D_8008FDD4)->unk_42 == 8) {
                if (D_800E0C00[i] != 0) {
                    D_80087270[i] = 3;
                } else {
                    D_80087270[i] = (func_150ADA20() & 0xF) + 0x11;
                }
                continue;
            }
            if (D_800E0C00[i] != 0 && mode->unk_08 == 4) {
                D_80087270[i] = 3;
            } else if (D_8008FE44[i] < -1 && mode->unk_08 == 0xB) {
                D_80087270[i] = (i & 3) + 0xC;
            }
        }
    }
    D_800E0B99 = 2;
    D_8008FD90 = 0;
    D_800E0AA8 = 0;
    D_8008FD8C = D_8008FD88;
    for (i = 0; i < D_8008FD88; i++) {
        if (D_8008FE44[i] >= 0) {
            D_8008FD90++;
            D_800E0AA8 |= 1 << D_800E0C00[i];
        }
    }
    D_8008FD94 = D_8008FD90;
    D_800BE618 = D_8008FD8C;
    func_100226F0(D_800E0BB8, 0x10);
    D_800E0AAA = -1;
    D_800E0AA9 = 4;
    for (i = 0; i < 16; i++) {
        D_800E0AB0[i] = -1;
        D_800E0AC0[i] = 0;
    }
    used = 0;
    if (D_8008FDC8 != 0) {
        slot = 0;
        D_800E0AA9 = D_8008FD8C;
        for (i = 0; i < D_8008FD88; i++) {
            if (D_8008FE44[i] >= 0) {
                D_800E0C00[i] = D_8008FE44[i];
                used |= 1 << D_800E0C00[i];
            } else {
                while ((1 << slot) & used) {
                    slot++;
                }
                D_800E0C00[i] = slot;
                used |= 1 << slot;
                slot++;
            }
        }
    }
    D_800E0C10[0] = -1;
    D_800E0C10[1] = -1;
    D_800E0C18[0] = -1;
    D_800E0C18[1] = -1;
    D_800E0AA0[0] = 0;
    D_800E0AA0[1] = 0;
    func_151E7EF8();
    D_800E0C20 = 0;
    D_800D2E40 = 0;
    D_8008FD7C = D_80087270[0];
    tableValue = D_8008FF37[D_8008FD88];
    func_1501C730(6, value, 0, tableValue, mask);
}
void func_15017790(void);
void func_1509CC94();
void func_1509CDDC(s32);
s32 func_1509CF28(s32, s32 *);
void func_1509D054(void);
u16 func_1509CA30(s32);
s32 func_1509CA50(s32);
void func_15085710(s16, s16, s32);
void func_151E7EF8(void);
void func_1501C730(s32, s32, s32, s32, s32);
extern s8 D_80087260;
extern s8 D_80087270[];
extern s8 D_8008FD70;
extern s8 D_8008FD8C;
extern s8 D_8008FD90;
extern s8 D_8008FD94;
extern s8 D_8008FDA8;
extern s16 D_8008FDAC;
extern u8 D_8008FDB4;
extern u16 D_8008FDBC;
extern s8 D_8008FF00;
extern u8 D_8008FF04;
extern s32 D_800BE3E4;
extern s32 D_800BE9F4;
extern s8 D_800BE618;
extern u8 D_800D18A8;
extern s8 D_800D23A8;
extern u8 D_800D2E40;
extern u8 D_800DD2C0;
extern u8 D_800E0B94;
extern u8 D_800E0B99;
extern s8 D_800E0BB1;
extern u8 D_800E0BD1;
extern s32 D_800E9D00;

void func_151E30C4(void) {
    s32 sp2C;
    s32 sp28;
    s32 sp24;

    sp24 = 0;
    if (D_8008FDB4 != 0) {
        sp28 = D_8008FDAC;
    } else {
        func_1509CF28(D_8008FF00, &sp2C);
        func_1509D08C(D_8008FF00, D_8008FF04, &sp28, &sp24);
        func_1509D054();
    }
    func_15017790();
    func_1509CC94(sp28);
    func_1509CDDC(sp28);
    D_800BE9F4 = func_1509CA30(sp28);
    func_15085710(0, 9, sp24);
    D_800BE3E4 = sp24;
    D_800DD2C0 = func_1509CA50(sp28);
    if (D_8008FDB4 == 2) {
        D_800DD2C0 = D_800E0BD1;
    }
    D_8008FD70 = 0;
    D_800D23A8 = 0;
    D_8008FDBC = 0;
    D_8008FDA8 = -1;
    D_800E0B94 = 0;
    *(u8 *)&D_800E0B99 = 1;
    D_8008FD8C = 1;
    D_8008FD90 = 1;
    D_8008FD94 = 1;
    D_800BE618 = 1;
    D_80087260 = 3;
    if (D_800E9D00 & 0x200) {
        D_80087260 = 0x33;
    }
    D_80087270[0] = 0;
    D_800D18A8 = 0;
    D_800E0BB1 = 1;
    func_151E7EF8();
    *(u8 *)&D_800D2E40 = 1;
    func_1501C730(6, D_800BE9F4, func_1509CA50(sp28), 0, 1);
}
/* Call context: func_1501C730: unique active declaration in the allowed source */
void func_1501C730(s32, s32, s32, s32, s32);
extern s8 D_80087260;
extern s8 D_80087270[];
extern s8 D_8008FD94;
extern u16 D_8008FDBC;
extern s8 D_800BE3DF;
extern u8 D_800BE3E0;
extern s8 D_800BE618;
extern s8 D_800D23A8;
extern u8 D_800E0B99;
extern s8 D_800E0BB1;
extern s32 D_800E9D00;
extern s8 D_8008FD8C;
extern s8 D_8008FD90;
extern u8 D_800D2E40;
extern u8 D_800E0B94;
extern s16 D_800E0B9A;
extern u8 D_8008FD80;
extern void func_151E2834(void);
extern s32 func_151F2CDC(void);
extern void func_151F2D6C(s32 arg0, s32 arg1);
extern void func_151E530C(void);
extern u8 D_800C35EA;
extern void (*D_800E0A88)(void);
extern u8 D_8008FD74;

void func_151E327C(void) {
    D_80087260 = 3;
    if (D_800E9D00 & 0x200) {
        D_80087260 = 0x33;
    }
    D_80087270[0] = 0;
    D_8008FD8C = 1;
    D_8008FD90 = 1;
    D_8008FD94 = 1;
    D_8008FDBC = 0;
    D_800BE618 = 1;
    D_800D23A8 = 0;
    D_800E0B94 = 0;
    D_800D2E40 = 0;
    func_1501C730(6, (s32) D_800BE3DF, (s32) D_800BE3E0, 0, 1);
    *(u8 *)&D_800E0B99 = 1;
    D_800E0BB1 = 1;
    func_151E7EF8();
}
extern s32 D_800BE9E4;
f32 func_15047D60(f32);
extern u8 **D_800E0BD8;
extern u8 D_8008FE34;
extern f32 D_8008FE38;
extern f32 D_8008FE3C;
extern s8 D_8008FDE0;
extern s8 D_8008FDE4;
extern f32 D_8008FDE8;
extern s8 D_8008FE6C[];
extern s8 D_8008FE84[];
extern s16 D_800E0A82;
extern s8 D_800E0A84;
extern s8 D_800AB64C[];
extern u8 D_800AB89C[];
extern u8 D_800AB8A0[];
extern u8 D_800AB8A4[];
extern u8 D_800AB8A8[];
extern u8 D_800AB8AC[];
extern u8 D_800AB8B0[];
extern u8 D_800AB8B4[];
extern u8 D_800AB8B8[];
extern u8 D_800AB8BC[];
extern u8 D_800AB8C4[];
extern u8 D_800AB8C8[];
void func_10010F30(s32, s32, s32, s32, s32);
void func_150432FC(s16, s16);
f32 func_150497E0(f32 *, s32, f32);

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151E3344 CURRENT (11967) */
void func_151E3344(s32 flags, s32 carousel, s32 cursor, u8 alpha, s8 fading)
{
    s32 x;
    s32 y;
    s32 shown;
    s32 i;
    s32 count;
    s32 half;
    s32 step;
    s32 yPos;
    s32 index;
    s32 slot;
    s32 offset;
    s32 kind;
    s32 selected;
    s32 textAlpha;
    f32 xs[15];
    f32 ys[14];
    f32 phase;
    s8 previous;
    s32 value;
    s8 *entry;
    s32 row;
    s32 down;
    s32 changed;
    s32 old;
    s32 oldRow;
    s32 width;
    count = 0;
    for (i = 0; i < 23; i++)
    {
        if ((1 << i) & flags)
        {
            count++;
        }
    }

    half = count >> 1;
    index = half;
    if ((cursor != 0) && (D_8008FDE8 != 0.0f))
    {
        ((Game20F9A0MenuState *) D_8008FDD4)->unk_20 &= ~3;
    }
    yPos = 0x46;
    if (carousel != 0)
    {
        step = half;
        if ((count >= 4) && (count & 1))
        {
            step = half + 1;
        }
        step = 0x82 / (step + 1);
        if (count >= 4)
        {
            step -= 5;
        }
        for (i = 0; i < count; i++)
        {
            slot = i + 1;
            ys[slot] = yPos;
            if (i == 0)
            {
                yPos += step;
                xs[slot] = 148.0f;
            }
            else
                if (i < half)
            {
                xs[slot] = 222.0f;
                yPos += step;
                if ((slot != half) || (count & 1))
                {
                    yPos += 0x10;
                }
            }
            else
                if (i == half)
            {
                if (count & 1)
                {
                    xs[slot] = 222.0f;
                }
                else
                {
                    yPos -= step;
                    xs[slot] = 148.0f;
                }
            }
            else
            {
                yPos -= step;
                yPos -= 0x10;
                xs[slot] = 74.0f;
            }
        }

        yPos = 0x46;
        xs[0] = xs[count];
        ys[0] = ys[count];
        xs[count + 1] = xs[1];
        ys[count + 1] = ys[1];
        xs[count + 2] = xs[2];
        ys[count + 2] = ys[2];
        phase = (func_15047D60((D_8008FE38 * 3.141590118408203f) - 1.5707950592041016f) * 0.5f) + 0.5f;
        index = 0;
        for (i = 0; i < 23; i++)
        {
            if ((i < D_8008FE34) && ((1 << i) & flags))
            {
                index++;
            }
        }

        if (index >= count)
        {
            index = 0;
        }
    }
    if (fading != 0)
    {
        D_800E0A82 += 0x5C;
        if (D_800E0A82 >= 0x100)
        {
            D_800E0A82 = 0xFF;
        }
        textAlpha = (alpha * ((D_800E0A82 < 0) ? (-D_800E0A82) : (D_800E0A82))) >> 8;
        if (textAlpha >= 0xFE)
        {
            textAlpha = 0xFF;
        }
        if (D_800E0A82 < 0)
        {
            previous = D_800E0A84;
        }
        else
        {
            previous = D_800E0BE0[D_8008FE34];
        }
    }
    else
    {
        D_800E0A82 = 0xFF;
        textAlpha = alpha;
    }
    selected = 0;
    offset = 0;
    shown = 0;
    for (i = 0; i < 23; i++)
    {
        entry = &D_800AB64C[offset];
        kind = entry[1];
        if ((1 << i) & flags)
        {
            value = D_800E0BE0[i];
            if (i == D_8008FE34)
            {
                selected = shown;
            }
            if (carousel != 0)
            {
                x = func_150497E0(xs, index, phase);
                y = func_150497E0(ys, index, phase);
                index--;
                if (index < 0)
                {
                    index += count;
                }
            }
            else
            {
                y = yPos;
                x = 0x94;
                yPos += 0x22;
            }
            func_1504332C(0xFF, 0xFF, 0xFF, textAlpha);
            func_150432FC(x, y);
            if (entry[0] >= 0)
            {
                func_15042E3C(D_800E0BD8[entry[0]]);
            }
            else
                if (entry[0] < (-1))
            {
                func_150432FC(x, y + 9);
                func_15042E3C(D_800AB89C, -entry[0]);
                func_150432FC(x, y + 0x16);
            }
            if ((i == D_8008FE34) && (D_8008FE38 <= 0.0f))
            {
                func_1504332C(0xFF, 0xFF, 0xFF, textAlpha);
                if (fading != 0)
                {
                    value = previous;
                }
            }
            else
                if (fading != 0)
            {
                func_1504332C(0xFF, 0xFF, 0xFF, alpha);
            }
            else
            {
                func_1504332C(0xFF, 0xFF, 0xFF, alpha >> 2);
            }
            if (kind < 0)
            {
                if (kind < (-1))
                {
                    func_15042E3C(D_800AB8A0, value - kind);
                }
            }
            else
            {
                switch (kind)
                {
                    case 0x7F:
                        func_15042E3C(D_800E0BD8[value != 0]);
                        break;

                    case 0x7E:
                        func_15042E3C(D_800AB8A4, value);
                        break;

                    case 0x7A:
                        if (value == 0)
                    {
                        func_15042E3C(D_800AB8A8, D_800E0BD8[0x73]);
                    }
                    else
                    {
                        func_15042E3C(D_800AB8AC, value);
                    }
                        break;

                    case 0x7B:
                        if (D_800E0BE0[3] >= 3)
                    {
                        func_15042E3C(D_800AB8B0, D_800E0BD8[0x2D]);
                    }
                    else
                    {
                        func_15042E3C(D_800AB8B4, value);
                    }
                        break;

                    case 0x7C:
                        func_15042E3C(D_800AB8B8, value * 1000);
                        break;

                    case 0x7D:
                        if (value >= 3)
                    {
                        func_15042E3C(D_800AB8BC, value, D_800E0BD8[0x72]);
                    }
                    else
                    {
                        func_15042E3C(D_800E0BD8[0x73]);
                    }
                        break;

                    default:
                        func_15042E3C(D_800E0BD8[entry[value + 1]]);
                        break;

                }

            }
            shown++;
        }
        switch (kind)
        {
            case 0x7A:

            case 0x7B:

            case 0x7C:

            case 0x7D:

            case 0x7E:

            case 0x7F:
                offset += 2;
                break;

            default:
                if (kind >= 0)
            {
                offset += D_8008FE84[i] + 2;
            }
            else
            {
                offset += 2;
            }
                break;

        }

        if (D_800E0BE0[i] < D_8008FE6C[i])
        {
            D_800E0BE0[i] = D_8008FE6C[i];
            D_8008FDE0 = 1;
        }
        if (D_8008FE84[i] < D_800E0BE0[i])
        {
            D_800E0BE0[i] = D_8008FE84[i];
            D_8008FDE0 = 1;
        }
    }

    row = D_8008FE34;
    down = 1;
    if (D_800E0A82 != 0xFF)
    {
        ((Game20F9A0MenuState *) D_8008FDD4)->unk_20 = 0;
    }
    old = D_800E0BE0[row];
    oldRow = row;
    if (D_8008FE38 <= 0.0f)
    {
        changed = 0;
        if (carousel != 0)
        {
            if (((Game20F9A0MenuState *) D_8008FDD4)->unk_20 & 1)
            {
                D_800E0BE0[row]++;
                D_8008FDE0 = 1;
                changed = 1;
            }
            else
                if (((Game20F9A0MenuState *) D_8008FDD4)->unk_20 & 2)
            {
                D_800E0BE0[row]--;
                D_8008FDE0 = 1;
                changed = 1;
            }
            else
                if (((Game20F9A0MenuState *) D_8008FDD4)->unk_20 & 8)
            {
                D_8008FE3C = 0.07500000298023224f;
            }
            else
                if (((Game20F9A0MenuState *) D_8008FDD4)->unk_20 & 4)
            {
                row--;
                if (row < 0)
                {
                    row += 23;
                }
                down = 0;
                D_8008FE3C = -0.07500000298023224f;
                D_8008FE38 = 1.0f;
            }
        }
        else
            if (((Game20F9A0MenuState *) D_8008FDD4)->unk_20 & 4)
        {
            D_800E0BE0[row]--;
            D_8008FDE0 = 1;
            changed = 1;
        }
        else
            if (((Game20F9A0MenuState *) D_8008FDD4)->unk_20 & 8)
        {
            D_800E0BE0[row]++;
            D_8008FDE0 = 1;
            changed = 1;
        }
        else
            if (((Game20F9A0MenuState *) D_8008FDD4)->unk_20 & 2)
        {
            D_8008FE3C = 1.0f;
        }
        else
            if (((Game20F9A0MenuState *) D_8008FDD4)->unk_20 & 1)
        {
            row--;
            if (row < 0)
            {
                row += 23;
            }
            down = 0;
            D_8008FE38 = 0.0f;
        }
        if ((changed != 0) && (row == 2))
        {
            D_800E0BE0[3] = 2;
        }
        if (((Game20F9A0MenuState *) D_8008FDD4)->unk_20 & 0xF)
        {
            func_10010F30(0x4FF, 0x4650, 0x40, 0, 0);
        }
        if (D_800E0BE0[row] < D_8008FE6C[row])
        {
            D_800E0BE0[row] = D_8008FE84[row];
            D_8008FDE0 = 1;
        }
        if (D_8008FE84[row] < D_800E0BE0[row])
        {
            D_800E0BE0[row] = D_8008FE6C[row];
            D_8008FDE0 = 1;
        }
    }
    D_8008FE38 += D_8008FE3C * D_800BE9E4;
    if (D_8008FE38 >= 1.0f)
    {
        row++;
        if (row >= 23)
        {
            row -= 23;
        }
        D_8008FE3C = 0.0f;
        D_8008FE38 = 0.0f;
    }
    else
        if (D_8008FE38 <= 0.0f)
    {
        D_8008FE3C = 0.0f;
        D_8008FE38 = 0.0f;
    }
    while (down && (!((1 << row) & flags)))
    {
        row++;
        if (row >= 23)
        {
            row -= 23;
        }
    }

    while ((!down) && (!((1 << row) & flags)))
    {
        row--;
        if (row < 0)
        {
            row += 23;
        }
    }

    if ((row == oldRow) && (old != D_800E0BE0[row]))
    {
        D_800E0A82 = -0xFF;
        D_800E0A84 = old;
    }
    D_8008FE34 = row;
    if (cursor != 0)
    {
        width = (100.0f + (D_8008FDE8 * 0.0f)) * 0.5f;
        y = ((D_8008FDE4 * 0x22) + 0x46) + (D_8008FDE8 * ((selected - D_8008FDE4) * 0x22));
        width = width + (20.0f * func_15047D60(D_8008FDE8 * 3.1414999961853027f));
        func_1504332C(0xFF, 0xFF, 0xFF, alpha);
        func_15042D94(width + 0x94, y, 1, D_800AB8C4, 0x1A);
        func_15042D94(0x94 - width, y, 1, D_800AB8C8, 0x1A);
        if (selected != D_8008FDE4)
        {
            D_8008FDE8 += 0.10000000149011612f * D_800BE9E4;
            if (D_8008FDE8 >= 1.0f)
            {
                D_8008FDE4 = selected;
                D_8008FDE8 = 0.0f;
            }
        }
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151E3344 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_20F9A0/func_151E3344.s")
void func_151E4264(void) {
    if (D_8008FD80 != 0) {
        D_8008FD80 = 0;
        return;
    }
    func_151E530C();
    if ((D_800E0B9A != 0) || (D_800C35EA != 1)) {
        if ((D_800C35EA == 1) && (func_151F2CDC() == 1)) {
            func_151F2D6C(0, 0x2DE0);
        }
        D_800E0B94 = 7;
        D_800E0A88 = func_151E2834;
        D_8008FD74 = 8;
    }
}
typedef struct {
    s16 value;
    s8 alternate;
    s8 selected;
} Game20F9A0Selection;

void func_1501D348(s32, s32, s32, s32, s32);
extern void *D_8008FDD4;
extern s8 D_800AB692[];
extern Game20F9A0Selection D_800AB7A4[];
extern s8 D_800E0C00[];

void func_151E4314(void) {
    Game20F9A0Selection *entry;
    s8 index;
    s8 choice;

    index = D_800AB692[*(s8 *)((u8 *)D_8008FDD4 + 0x42) * 10];
    if (index >= 0) {
        entry = &D_800AB7A4[index];
        if (D_800E0C00[0] != 0) {
            choice = entry->selected;
        } else {
            choice = entry->alternate;
        }
        func_1501D348(entry->value, choice, 0, 0, 0);
        D_8008FD80 = 1;
        D_800E0B94 = 5;
        D_8008FD8C = 1;
        D_8008FD90 = 1;
    } else {
        func_151E2834();
    }
}
void func_151E557C(void);
extern Game20F9A0Selection D_800AB7BC[];
extern u8 D_800BEAC1;
extern s8 D_800E0AC0[4];
extern u16 D_8008FDC0;
extern s8 D_8008FE2C;
extern u8 D_8008FDA4;
extern s8 D_800AB68C[];
extern s8 D_800E0A86;
extern s32 D_800E0A90;



typedef struct Game20F9A0Player {
    u8 unk_00[0x2C];
    s32 unk_2C;
} Game20F9A0Player;

void func_10010F30(s32, s32, s32, s32, s32);
void func_150432FC(s16, s16);
void func_150916B4(s32, s32, s32, s32);
void func_151E4E00(void);
extern s8 D_8008FD88;

extern s8 D_800BE91A;
extern s8 D_800AB691[];
extern s8 D_800AB693[];
extern u8 D_800AB8CC[];
extern u8 D_800AB8D0[];
extern u8 D_800AB8D4[];
extern u8 D_800AB8E0[];
extern u8 D_800AB8E4[];
extern u8 D_800AB8E8[];
extern u8 D_800AB8EC[];
extern u8 D_800AB8F0[];
extern u8 D_800AB8F4[];
extern u8 D_800AB8F8[];
extern u8 D_800AB8FC[];
extern u8 D_800AB900[];
extern u8 D_800AB904[];
extern u8 D_800C3C8C;
extern Game20F9A0Player *D_800DBFF0;
extern s8 D_800E0BC8[];
extern u8 **D_800E0BD8;
extern u8 D_800E0BDC;
extern s16 D_800E0C10[];
extern s32 D_800E0C18[];
extern s16 D_8008FDCC;
extern s32 D_800BE9E4;


/* This unit's .data from 0x8008FF30 to 0x8008FFC0 (maintainer ruling 2026-12-12,
 * one end fixed). game_20BDA0's func_151DF574 reads and writes D_8008FF30 as a byte
 * (0x151DFC64 lbu, 0x151DFC9C sb) and reads D_8008FF34 as a word; func_151E2834 reads
 * its last byte (D_8008FF37). 0x8008FF38 is not referenced by native code; its
 * definition only reproduces the bytes. */
u8 D_8008FF30 = 0;
s32 D_8008FF34 = 0xF4F4F4F4;
u8 D_8008FF38[4] = { 0, 2, 3, 4 };

void func_151E43DC(void) {
    s8 choice;
    s32 i;
    s32 y;
    s32 count;
    s8 ready;
    s8 joined;
    s8 cur;
    Game20F9A0Selection *entry;
    s8 index;
    s32 j;
    static s8 D_8008FF3C = 0;

    if (D_8008FD80 == 1) {
        index = D_800AB693[((Game20F9A0MenuState *)D_8008FDD4)->unk_42 * 10];
        entry = &D_800AB7BC[index];
        choice = entry->alternate;
        if (((Game20F9A0MenuState *)D_8008FDD4)->unk_42 == 0) {
            // RULE-EXCEPTION: reuse, count first holds the no-player-joined flag; a separate flag local adds a named home below count and scores 61 (frame still 0x60, 0x151E43DC addiu sp,sp,-96)
            count = 1;
            for (i = 0; i < D_8008FD88; i++) {
                if (D_8008FE44[i] >= 0 && D_800E0AC0[D_800E0C00[i]] == 1) {
                    count = 0;
                }
            }
            if (count != 0) {
                choice = entry->selected;
            }
        } else if (D_800E0AC0[0] != 1) {
            choice = entry->selected;
        }
        func_1501D348(entry->value, choice, 0, 0, 0);
        D_8008FD80 = 0;
        return;
    }
    if (((Game20F9A0MenuState *)D_8008FDD4)->unk_42 != 11 && ((Game20F9A0MenuState *)D_8008FDD4)->unk_42 != 12) {
        func_151E530C();
    }
    if (D_8008FD80 == 2 || D_8008FD80 == 3 || D_8008FD80 == 4) {
        D_8008FDCC += D_800BE9E4 * 4;
        if (D_8008FDCC >= 0x100) {
            D_8008FDCC = 0xFF;
        }
        D_800E0BDC = 0xFF - D_8008FDCC;
        func_1504332C(0xFF, 0xFF, 0, D_8008FDCC);
        func_15042D94(0x94, 0x14, 0x81, D_800AB8CC, 0x4B);
        func_15042E3C(D_800AB8D0);
        func_1504332C(0xFF, 0xFF, 0xFF, D_8008FDCC);
        func_150432FC(0x94, 0x32);
        if (D_8008FD80 == 4) {
            D_800DBFF0->unk_2C = 0x80000;
        }
        if (D_800AB691[((Game20F9A0MenuState *)D_8008FDD4)->unk_42 * 10] < 0) {
            if (((Game20F9A0MenuState *)D_8008FDD4)->unk_42 == 11 || ((Game20F9A0MenuState *)D_8008FDD4)->unk_42 == 12) {
                y = 0x48;
                for (i = 0; i < D_8008FD88; i++) {
                    if (D_8008FE44[i] >= 0) {
                        // RULE-EXCEPTION: reuse, count holds the player's character here; a separate local scores 876, indexing D_800E0AC0[i] inline 1593
                        count = D_800E0AC0[i];
                        func_15042D94(0x58, y, 0x81, D_800AB8D4, D_800E0BD8[count + 0x5D]);
                        func_150916B4(0x8A, y, D_800E0C18[i], 0x80);
                        func_150916B4(0xBC, y, D_800E0C10[i], 0x80);
                        func_15042D94(0xA8, y, 0x80, D_800AB8E0);
                        func_15042D94(0xD6, y, 0x80, D_800AB8E4);
                        y += 0x12;
                    }
                }
            }
        } else {
            count = 0;
            for (i = 0; i < D_8008FD88; i++) {
                if (D_8008FE44[i] >= 0) {
                    count++;
                }
            }
            joined = 0;
            for (i = 0; i < 4; i++) {
                if (D_800E0AC0[i] == 1) {
                    joined++;
                }
            }
            // RULE-EXCEPTION: once-used copy, the reference makes the comparison an s8 value before testing it (0x151E47C0 slti $t2,$a0,2; xori $t2,$t2,1; sll $t9,$t2,24; sra $t3,$t9,24); testing joined >= 2 directly scores 1425
            ready = joined >= 2;
            if (ready) {
                func_15042D94(0x94, 0x32, 0x81, D_800AB8E8, 0x58);
            } else if (count == 1) {
                func_15042D94(0x76, 0x32, 0x81, D_800AB8EC, 0x52);
                // RULE-EXCEPTION: reuse, count holds the text id here; a separate local scores 41
                if (D_800E0AC0[D_800E0C00[0]] == 1) {
                    count = 0x56;
                } else {
                    count = 0x57;
                }
                func_15042D94(0xB2, 0x32, 0x81, D_800AB8F0, count);
            } else {
                for (i = 0; i < 4; i++) {
                    if (D_800E0AC0[i] == 1) {
                        func_15042D94(0x71 - (D_800E0BC8[i] == 4 ? -12 : 0), 0x32, 0x81, D_800AB8F4, D_800E0BC8[i] + 0x4C);
                        func_15042D94((D_800E0BC8[i] == 4 ? 0x15 : 0) + 0xB7, 0x32, 0x81, D_800AB8F8, 0x56);
                        i = 4;
                    }
                }
            }
        }
        cur = D_800BE91A;
        if ((D_8008FF3C >= -30 && cur < -30) || (D_8008FF3C < 31 && cur >= 31)) {
            D_8008FE2C = 1 - D_8008FE2C;
            func_10010F30(0x62D, 0x4650, 0x40, 0, 0);
        }
        D_8008FF3C = cur;
        func_15042D94(0x53, 0xB4, 1, D_800AB8FC, (D_8008FE2C == 0) + 0x21);
        func_15042D94(0xD5, 0xB4, 1, D_800AB900, (D_8008FE2C == 1) + 0xE);
        func_15042D94(0x94, 0xB4, 1, D_800AB904, 0x1A);
        if ((D_800E0B9A & 0x8000) || D_800E0A90 >= 0x961) {
            if (D_800C35EA == 1 && func_151F2CDC() == 1) {
                func_151F2D6C(0, 0x2DE0);
            }
            if (D_800E0A90 >= 0x961) {
                D_8008FE2C = 1;
            }
            D_800E0B94 = 7;
            if (D_8008FE2C == 0) {
                if (D_8008FD70 != 0) {
                    for (j = D_8008FD70; j < 16 - D_8008FD70; j++) {
                        i = j + D_8008FD70;
                        D_8008FE44[j] = D_8008FE44[i];
                        D_800E0C00[j] = D_800E0C00[i];
                    }
                    D_8008FD70 = 0;
                }
                D_800E0A88 = func_151E2834;
            } else {
                ((Game20F9A0MenuState *)D_8008FDD4)->unk_3F = 4;
                if (D_8008FD80 == 3) {
                    D_800E0B94 = 3;
                } else {
                    D_800E0A88 = func_151E4E00;
                }
            }
            D_8008FD74 = 8;
            D_8008FD80 = 0;
            func_151E557C();
            D_8008FD8C = 1;
            D_8008FD90 = 1;
        }
    } else if (D_800E0B9A != 0 || D_800C3C8C == 2) {
        D_8008FDCC = 0;
        D_8008FD80 = 2;
    }
    ((Game20F9A0MenuState *)D_8008FDD4)->unk_20 &= 0xFFDF;
}

void func_151E4BD8(void) {
    s16 selection;
    s8 alternate;
    s8 count;
    s32 i;

    D_8008FE2C = 0;
    D_800BEAC1 = 0;
    D_8008FDA4 = 0;
    D_800E0A90 = 0;
    count = 0;
    alternate = D_800AB68C[*(s8 *)((u8 *)D_8008FDD4 + 0x42) * 10 + 7];
    D_8008FDC0 &= 0xF369;
    if (D_800AB68C[*(s8 *)((u8 *)D_8008FDD4 + 0x42) * 10 + 5] >= 0) {
        for (i = 0; i < 4; i++) {
            if (D_800E0AC0[i] == 1) count++;
        }
        count = count >= 2;
    }
    if (alternate < 0 || count != 0) {
        if (alternate == -2 && D_800E0A86 == 0) {
            D_800E0B94 = 6;
            D_8008FD80 = 2;
            D_8008FDC0 = 0;
            return;
        }
        selection = 0x1D;
        if (count == 0) {
            D_800E0B94 = 3;
        } else {
            D_800E0B94 = 6;
            D_8008FD80 = 4;
        }
    } else {
        selection = D_800AB7BC[alternate].value;
        D_800E0B94 = 6;
        D_8008FD80 = 1;
    }
    D_800D2E40 = 0;
    func_1501C730(6, selection, 0, 0, 1);
    func_151E557C();
    D_8008FD8C = 1;
    D_8008FD90 = 1;
}

extern u8 D_800E0B94;

void func_151E4DC4(void) {
    D_800E0B94 = 0xA;
}
extern s16 D_800E0B9A;

void func_151E4DD8(void) {
    if (D_800E0B9A & 0x8020) {
        D_800E0B94 = 4;
    }
}
void func_151E557C(void);
void func_1501C730(s32, s32, s32, s32, s32);
extern s16 D_8008FDCC;
extern u8 D_8008FDA4;
extern u8 D_800D2E40;

void func_151E4E00(void) {
    D_8008FDCC = 0;
    func_151E557C();
    D_800E0B94 = 3;
    D_8008FDA4 = 0;
    D_8008FD80 = 0;
    D_800D2E40 = 0;
    func_1501C730(6, 0x1D, 0, 0, 1);
}
void func_151E55A8(void);
extern s32 D_800E0A90;
extern void (*D_800E0A88)(void);
extern u8 D_8008FD74;

void func_151E4E64(void) {
    func_151E530C();
    func_151E55A8();
    if (D_800E0A90 >= 0x4B1) {
        D_800E0B9A |= 0x8000;
    }
    if (D_800E0B9A != 0) {
        D_800E0B94 = 7;
        D_800E0A88 = func_151E4E00;
        D_8008FD74 = 8;
    }
}
extern f32 D_8008FDD0;
extern f32 D_800ABA2C;
extern f32 D_800ABA30;
extern f32 D_800ABA34;
extern f32 D_800DDDC8;
extern f32 D_800DDDD8;
extern u8 D_800E0B96;
extern s32 D_800BE9E4;

void func_151E4EE8(void) {
    s32 alpha;

    D_8008FDD0 = 1.0f - (f32)(u32)D_800E0B96 / 255.0f;
    if (D_8008FD74 == 0xFF) {
        if (D_800ABA2C < D_800DDDC8) {
            D_800E0B96 += D_800BE9E4;
            if (D_800E0B96 < 0x55) {
                D_800DDDD8 = D_800ABA30;
            } else {
                D_800DDDD8 = D_800ABA34;
            }
        }
        if (D_800DDDC8 < 1.0f) {
            return;
        }
        if (D_800E0B96 < 0x6E) {
            return;
        }
    } else if (D_800E0B96 != 0xFF) {
        alpha = D_800E0B96 + D_800BE9E4 * D_8008FD74;
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
        D_800E0B96 = alpha;
        return;
    }
    D_800E0B96 = 0xFF;
    D_8008FD74 = 8;
    D_8008FDD0 = 1.0f;
    D_800E0A88();
}
extern void *D_8008FDD4;

void func_151E5034(void) {
    *(f32 *)((u8 *)D_8008FDD4 + 0) = 0.0f;
    *(f32 *)((u8 *)D_8008FDD4 + 4) = 0.0f;
    *(s8 *)((u8 *)D_8008FDD4 + 0x2B) = 0;
    *(s16 *)((u8 *)D_8008FDD4 + 0x20) = 0;
    *(s8 *)((u8 *)D_8008FDD4 + 0x3E) = 0;
    *(s8 *)((u8 *)D_8008FDD4 + 0x3F) = 0;
    *(s8 *)((u8 *)D_8008FDD4 + 0x41) = 0;
    *(s8 *)((u8 *)D_8008FDD4 + 0x43) = 0;
    *(s8 *)((u8 *)D_8008FDD4 + 0x44) = 0;
    *(f32 *)((u8 *)D_8008FDD4 + 0x10) = 0.0f;
    *(s8 *)((u8 *)D_8008FDD4 + 0x2A) = 0;
    *(f32 *)((u8 *)D_8008FDD4 + 0x14) = 0.0f;
    *(f32 *)((u8 *)D_8008FDD4 + 0x18) = 0.0f;
    *(f32 *)((u8 *)D_8008FDD4 + 0x1C) = 0.0f;
    *(f32 *)((u8 *)D_8008FDD4 + 0xC) = 0.0f;
    *(f32 *)((u8 *)D_8008FDD4 + 8) = 0.0f;
}
void func_15017790(void);
void func_151E6BFC(void);

typedef struct Game20F9A0PlayerStats {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
    s16 unk_08;
    s16 unk_0A;
} Game20F9A0PlayerStats;

typedef struct Game20F9A0Stats {
    u8 unk_00[0x2C];
    s8 unk_2C;
    u8 unk_2D[0x11];
    s8 unk_3E;
    u8 unk_3F[7];
    s16 unk_46[4];
    u8 unk_4E[0x18];
    Game20F9A0PlayerStats unk_66[4];
} Game20F9A0Stats;

extern s8 D_8008FE54[23];
extern u8 D_800AB570[];
extern u8 D_800E0AF0[];
extern s32 D_800E0A90;
extern u8 D_800E0B95;

void func_151E50C8(void) {
    s32 i;

    i = 0;
    while (i < 23) {
        D_800E0BE0[i] = D_8008FE54[i];
        i++;
    }
    D_800E0A90 = 0;
    func_151E6BFC();
    if (D_8008FDD4 == 0) {
        D_8008FDD4 = D_800E0AF0;
        func_151E5034();
        if (((Game20F9A0Stats *)D_8008FDD4)->unk_3E == 1) {
            ((Game20F9A0Stats *)D_8008FDD4)->unk_2C = D_800AB570[((Game20F9A0Stats *)D_8008FDD4)->unk_2C];
        }
    }
    func_15017790();
    D_800E0B94 = 0xB;
    D_800D2E40 = 0;
    func_1501C730(6, 0x25, 0, 0, 1);
    D_800E0B95 = D_800E0B94;
}
void func_15042D78(u8);
void func_151E6964(s32);
extern s32 D_8003C8E0;
extern void (*D_8008FDEC[])(void);
extern s8 D_8008FE28;
extern u16 D_800BE930;
extern s32 D_800BE9E4;
extern u8 D_800E0B95;
extern u8 D_800E0BDC;

void func_151E51EC(void) {
    u8 sp1F;

    sp1F = D_800E0B94;
    D_8003C8E0 = 0x08000000;
    D_800E0BDC = 0xFF;
    func_15042D78(0x81);
    D_800E0B9A = D_800BE930;
    if (D_8008FE28 != 0) {
        D_8008FE28 -= 1;
        D_800E0B9A = 0;
    }
    if ((u8)D_800E0B94 == 0) {
        func_151E6964(2);
    } else if ((u8)D_800E0B94 == 8) {
        func_151E6964(4);
    } else {
        func_151E6964(1);
    }
    D_8008FDEC[(u8)D_800E0B94]();
    if ((u8)D_800E0B94 != 7) {
        D_800E0A90 += D_800BE9E4;
        if (D_800E0B94 != sp1F) {
            D_800E0B95 = sp1F;
            D_800E0A90 = 0;
        }
    }
    D_8003C8E0 = 0;
}
extern u8 D_8008FD74;
extern u8 D_800E0B96;
extern s32 D_800BE9E4;

void func_151E530C(void) {
    f32 temp_fv0;
    s32 var_v1;

    if ((u8) D_800E0B94 != 2) {
        if (D_800E0B96 != 0) {
            var_v1 = D_800E0B96 - (D_800BE9E4 * D_8008FD74);
            if (var_v1 < 0) {
                var_v1 = 0;
            }
            D_800E0B96 = (u8) var_v1;
        }
        if ((D_8008FDD4 != 0) && (*(s8 *)((u8 *)D_8008FDD4 + 0x2B) == 0) && (*(f32 *)((u8 *)D_8008FDD4 + 0xC) > 0.0f)) {
            temp_fv0 = *(f32 *)((u8 *)D_8008FDD4 + 8);
            if (temp_fv0 > 0.5f) {
                var_v1 = (s32) ((temp_fv0 - 0.5f) * 524.0f);
                if (var_v1 >= 0x100) {
                    var_v1 = 0xFF;
                }
                D_800E0B96 = (u8) var_v1;
            }
        }
    }
}
void func_151DDBA0(void);
void func_151E4BD8(void);
extern u16 D_8008FDC0;
extern s8 D_8008FE2C;
extern s8 D_800AB68C[];
extern u8 D_800CC2D0[];
extern s8 D_800E0A86;
extern u8 D_800BE616;

void func_151E53E8(s32 arg0) {
    s32 i;

    D_800E0A90 = 0;
    D_8008FE2C = 0;
    D_80087270[0] = 0;
    if (D_800BE616 != 0) {
        D_800E0B94 = 7;
        D_8008FD74 = 8;
        if (D_800AB68C[(*(s8 *)((u8 *)D_8008FDD4 + 0x42) * 10) + 7] != -1) {
            *(s8 *)((u8 *)D_8008FDD4 + 0x3F) = 4;
            D_800E0A88 = func_151E4BD8;
        } else {
            *(s8 *)((u8 *)D_8008FDD4 + 0x3F) = 3;
            D_800E0A88 = func_151DDBA0;
        }
        for (i = 0; i < D_8008FD90; i++) {
            *(s16 *)((u8 *)D_8008FDD4 + i * 0xC + 0x6C) = *(s16 *)(*(u8 **)(D_800CC2D0 + i * 0x32C + 0x31C) + 0x1AA);
        }
        D_8008FDC0 &= 0xE35F;
        D_800E0A86 = arg0;
        if (D_800AB68C[(*(s8 *)((u8 *)D_8008FDD4 + 0x42) * 10) + 7] == -2) {
            if (arg0 == 0) {
                func_151E4BD8();
                return;
            }
            D_800E0A88 = func_151DDBA0;
            *(s8 *)((u8 *)D_8008FDD4 + 0x3F) = 3;
        }
    } else {
        D_800E0B94 = 4;
    }
}
extern u8 D_80084060[4];

void func_151E557C(void) {
    D_80084060[0] = 0;
    D_80084060[1] = 1;
    D_80084060[2] = 2;
    D_80084060[3] = 3;
}
extern s32 D_800BE9E4;
extern u8 D_800E0B97;
extern u8 D_800E0B98;

void func_151E55A8(void) {
    s32 value;
    s32 step;

    if (D_800E0B98 == 0) {
        step = D_800BE9E4 * 8;
    } else {
        step = -D_800BE9E4 * 8;
    }
    value = D_800E0B97;
    value += step;
    if (value >= 0x100) {
        value = 0x1FE - value;
        D_800E0B98 ^= 1;
    } else if (value < 0) {
        value = -value;
        D_800E0B98 ^= 1;
    }
    D_800E0B97 = (u8)value;
}
extern u8 D_800E0A8C;

void func_151E562C(void) {
    if (D_800E0A8C != 0) {
        D_800E0A8C = 0;
    }
}
extern s8 D_8008FDC8;

s8 func_151E564C(void) {
    return D_8008FDC8;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_20F9A0/func_151E565C.s")
extern u8 D_800BE616;
extern s8 D_800E0C00[];

s32 func_151E5F64(s32 arg0) {
    s8 var_v1;

    if ((D_800BE616 != 0) || (D_800E0B94 != 0)) {
        var_v1 = D_800E0C00[(s32)arg0];
        if (var_v1 < 0) {
            var_v1 = 0;
        }
        return var_v1;
    }
    return arg0;
}
extern s8 D_8008FD8C;
extern s8 D_8008FD90;

s8 func_151E5FAC(void) {
    if (D_800E0BE0[11] != 0) {
        if (D_8008FD8C >= 5) {
            return D_8008FD90;
        }
        return D_8008FD8C;
    }
    return D_8008FD90;
}
typedef struct Game20F9A0Actor {
    s32 unk_00;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06[0x62];
    u8 unk_68;
    u8 unk_69[0xBB];
    u8 unk_124;
    u8 unk_125[0x27];
    f32 unk_14C;
    f32 unk_150;
    u8 unk_154[0x76];
    u8 unk_1CA;
    u8 unk_1CB[0xAD];
    u16 unk_278;
    u8 unk_27A[0x7E];
    u16 unk_2F8;
    u8 unk_2FA[0x22];
    void *unk_31C;
    u8 unk_320[0xC];
} Game20F9A0Actor;

typedef struct Game20F9A0ActorState {
    u8 unk_00[0x78];
    u8 unk_78;
    u8 unk_79[0x36];
    s8 unk_AF;
    u8 unk_B0[0xFC];
    u8 unk_1AC;
} Game20F9A0ActorState;

s32 func_1000F568(s32, s32);
void func_10010558(u16, void *, s32, s32, s32, s32);
void func_10010630(u16, void *, s32, s32, s32);
extern u8 D_800E0BB8[];

void func_151E5FF4(Game20F9A0Actor *arg0, Game20F9A0Actor *arg1, s32 arg2) {
    Game20F9A0Actor *source;
    s32 count;
    s32 index;
    s32 victim;
    s32 sound;
    s32 delay;
    s32 variant;
    s32 kind;
    s32 pick;
    s32 health;

    count = D_8008FD8C;
    source = arg0;
    index = arg0 - (Game20F9A0Actor *)D_800CC2D0;
    if (index >= count) {
        index = arg0->unk_124 - 1;
        if (index >= 0) {
            source = &((Game20F9A0Actor *)D_800CC2D0)[index];
        }
    }
    // RULE-EXCEPTION: redundant test, the reference compares index < count twice (0x151E60A4/0x151E60AC slt $at,$a3,$v1; 0x151E60A8/0x151E60B0 beqz); a single test scores 410
    if (index >= 0 && index < count && index < count) {
        victim = arg1 - (Game20F9A0Actor *)D_800CC2D0;
        D_800E0BB8[victim] = index | 0x80;
        if (index < D_8008FD90) {
            if (D_800E0C00[index] != D_800E0C00[victim]) {
                ((Game20F9A0Stats *)D_8008FDD4)->unk_66[index].unk_00++;
                if (arg2 == 0x2E) {
                    ((Game20F9A0Stats *)D_8008FDD4)->unk_66[index].unk_04++;
                }
            }
            if (arg1->unk_1CA <= 0 && D_800E0C00[index] == D_800E0C00[victim] && arg2 != 0x2D) {
                ((Game20F9A0Stats *)D_8008FDD4)->unk_66[index].unk_0A++;
            }
        }
        if (arg1->unk_1CA <= 0) {
            if (((Game20F9A0Stats *)D_8008FDD4)->unk_46[index] < 9999 && D_800E0C00[index] != D_800E0C00[victim]) {
                ((Game20F9A0Stats *)D_8008FDD4)->unk_46[index]++;
                if (D_8008FDBC & 0x200) {
                    func_15085710(D_800E0C00[index] != 0, 10, 1);
                }
            }
        }
        if (victim < D_8008FD90) {
            ((Game20F9A0Stats *)D_8008FDD4)->unk_66[victim].unk_08++;
        }
        if (source != arg1 && arg1->unk_31C != NULL && source->unk_1CA != 0) {
            sound = 0;
            delay = 0;
            ((Game20F9A0ActorState *)source->unk_31C)->unk_AF = 0;
            variant = 0;
            if (arg2 == 0x33) {
                kind = ((Game20F9A0ActorState *)arg1->unk_31C)->unk_78;
                if (kind == 0x21 || kind == 0x22) {
                    func_10010630(0x510, arg1, 25000, 300, 400);
                }
            } else {
                if (source->unk_04 == 0x75 && arg1->unk_1CA <= 0) {
                    if (source->unk_04 == arg1->unk_04) {
                        if (victim < D_8008FD90 && ((Game20F9A0Stats *)D_8008FDD4)->unk_66[victim].unk_0A >= 4) {
                            sound = 0x665;
                            variant = 4;
                        }
                    } else if (arg2 == 0x34) {
                        if ((func_150ADA20() & 3) == 3) {
                            sound = 0x52A;
                        }
                    } else {
                        sound = 0x4D1;
                        variant = 3;
                    }
                    if (sound != 0) {
                        if (variant != 0) {
                            sound = func_1000F568(sound, variant);
                        }
                        func_10010558(sound, source, 0x6D60, 0x320, 0xBB8, 0);
                    }
                } else if (source->unk_04 == 0x80) {
                    s32 mode = -1;

                    if (arg0 != source && arg0->unk_00 == 4) {
                        mode = arg0->unk_278;
                    }
                    if (source->unk_04 == arg1->unk_04) {
                        if (victim < D_8008FD90 && ((Game20F9A0Stats *)D_8008FDD4)->unk_66[victim].unk_0A >= 4) {
                            variant = 8;
                            sound = 0x65A;
                        }
                    } else if (mode == 2) {
                        if (arg1->unk_1CA <= 0 || (func_150ADA20() & 7) == 0) {
                            variant = 3;
                            sound = 0x571;
                        }
                    } else if (((Game20F9A0ActorState *)arg1->unk_31C)->unk_1AC != 0) {
                        if (arg2 != 0x21 && (arg1->unk_1CA <= 0 || (func_150ADA20() & 3) == 3)) {
                            variant = 4;
                            sound = 0x582;
                            delay = 30;
                        }
                    } else if (arg2 == 0x2E) {
                        delay = 30;
                        if (((Game20F9A0ActorState *)source->unk_31C)->unk_78 == 0x23 && (func_150ADA20() & 3) == 0) {
                            sound = 0x587;
                        } else {
                            sound = 0x579;
                            variant = 3;
                        }
                    } else if (arg2 == 0x2F) {
                        if (func_150ADA20() & 1) {
                            sound = 0x588;
                            delay = 30;
                        }
                    } else if (arg2 == 0x2C) {
                        sound = 0x56D;
                        variant = 7;
                        delay = 60;
                    } else if ((arg2 == 0x21 || arg2 == 0x20 || arg2 == 0x31) &&
                               (arg1->unk_1CA <= 0 || (func_150ADA20() & 7) == 3)) {
                        sound = 0x571;
                        variant = 3;
                        delay = 30;
                    }
                    if (sound != 0) {
                        if (variant != 0) {
                            sound = func_1000F568(sound, variant);
                        }
                        func_10010558(sound, source, 0x7D00, 0x258, 0x7D0, delay);
                    }
                } else if (source->unk_04 == 0x3B) {
                    s32 mode = -1;

                    if (arg0 != source && arg0->unk_00 == 4) {
                        mode = arg0->unk_278;
                    }
                    if (mode == 2) {
                        if (arg1->unk_1CA <= 0 || (func_150ADA20() & 7) == 7) {
                            sound = 0x538;
                            variant = 3;
                        }
                    } else if (arg2 == 0x2E) {
                        sound = 0x52F;
                        variant = 3;
                        delay = 30;
                    } else if (arg2 == 0x2C || arg2 == 0x2F) {
                        sound = 0x540;
                        variant = 2;
                        delay = 60;
                    } else if (arg2 == 0x25 || arg2 == 0x26) {
                        health = arg1->unk_1CA;
                        if (index & 1) {
                            if (health >= 2) {
                                sound = 0x55F - health;
                                delay = 30;
                            }
                        } else {
                            sound = 0x565 - health;
                            delay = 30;
                        }
                    } else if (arg2 == 0x21) {
                        if ((func_150ADA20() & 3) == 3) {
                            sound = 0x52C;
                            delay = 30;
                        }
                    } else if (arg2 == 0x20) {
                        pick = func_150ADA20() & 0xF;
                        if (pick != 0) {
                            pick++;
                        }
                        if (pick < 4) {
                            sound = pick + 0x52B;
                            delay = 30;
                        }
                    }
                    if (sound != 0) {
                        if (variant != 0) {
                            sound = func_1000F568(sound, variant);
                        }
                        func_10010558(sound, source, 0x7D00, 0x258, 0x7D0, delay);
                    }
                } else if (source->unk_04 == 0x88 && arg1->unk_1CA <= 0) {
                    if (arg2 == 0x34) {
                        if ((func_150ADA20() & 3) == 3) {
                            sound = 0x52A;
                        }
                    } else if (arg2 == 0x21) {
                        sound = 0x41A;
                    } else {
                        sound = 0x415;
                        delay = 30;
                        variant = 5;
                    }
                    if (sound != 0) {
                        if (variant != 0) {
                            sound = func_1000F568(sound, variant);
                        }
                        func_10010558(sound, source, 0x6D60, 0x320, 0xBB8, delay);
                    }
                }
            }
        }
    }
}
void *func_10003C40(s32, s32, s32, s32);
void func_10004074(s32);
s32 func_1502B5C8(u32 *, s32, ...);
extern u8 D_800BEAAB;
extern s8 D_800E0BD3;
extern u8 *D_800E0BD4;
extern u8 *D_8008FDD8;
extern u8 **D_800E0B88;
extern u8 **D_800E0BD8;

void func_151E6964(s32 kind) {
    u8 *cursor;
    u8 *end;
    s32 i;
    u32 length;

    if (D_800E0BE0[10] != D_800BEAAB) {
        D_800BEAAB = D_800E0BE0[10];
        D_800E0BD3 = 0;
    }
    if (kind == D_800E0BD3) {
        return;
    }
    if (D_800E0BD4 != NULL) {
        func_10004074((s32)D_800E0BD4);
        D_800E0BD4 = NULL;
        if (D_8008FDD8 != NULL) {
            func_10004074((s32)D_8008FDD8);
            func_10004074((s32)D_800E0B88);
            func_10004074((s32)D_800E0BD8);
            D_8008FDD8 = NULL;
        }
    }
    D_800E0BD3 = kind;
    if (D_800E0BD3 != 0) {
        D_800E0BD4 = (u8 *)func_1502B5C8(&length, 3, 0x1C, D_800BEAAB, kind - 1);
        cursor = D_800E0BD4;
        end = cursor + length;
        i = 0;
        do {
            while (*cursor != 0) {
                cursor++;
            }
            while (*cursor == 0) {
                cursor++;
            }
            i++;
        } while (cursor < end);
        D_800E0BD8 = func_10003C40((i + 1) << 2, 1, 0, 0);
        cursor = D_800E0BD4;
        end = cursor + length;
        i = 0;
        do {
            D_800E0BD8[i] = cursor;
            i++;
            while (*cursor != 0) {
                cursor++;
            }
            while (*cursor == 0) {
                cursor++;
            }
        } while (cursor < end);
        if (kind == 1) {
            D_8008FDD8 = (u8 *)func_1502B5C8(&length, 3, 0x1C, D_800BEAAB, 2);
            D_800E0B88 = func_10003C40(0x140, 1, 0, 0);
            cursor = D_8008FDD8;
            for (i = 0; i < 0x50; i++) {
                D_800E0B88[i] = cursor;
                while (*cursor != 0) {
                    cursor++;
                }
                while (*cursor == 0) {
                    cursor++;
                }
            }
        }
    }
}
extern u8 *D_8008FDD8;
extern s8 D_800E0BD3;
extern u8 *D_800E0BD4;

void func_151E6BFC(void) {
    D_800E0BD3 = 0;
    D_800E0BD4 = 0;
    D_8008FDD8 = 0;
}
u8 D_8008FF40[6] = { 1, 2, 3, 4, 5, 6 };
f32 D_8008FF48[6] = { 0.0085f, 0.05f, 0.03f, 0.03f, 0.03f, 0.03f };
f32 D_8008FF60[6] = { 0.0f, 0.0f, 0.47000003f, 0.5f, 0.5f, 0.5f };
s8 D_8008FF78[6] = { 30, 0, 45, 40, 45, 45 };
s8 D_8008FF80[6] = { 30, 100, 80, 60, 60, 60 };
u8 D_8008FF88[8] = { 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18 };
f32 D_8008FF90[8] = { 0.012f, 0.05f, 0.05f, 0.05f, 0.05f, 0.05f, 0.05f, 0.05f };
u8 D_8008FFB0[12] = { 0x01, 0xFF, 0x04, 0x06, 0x08, 0x03, 0xFF, 0xFF, 0xFF, 0xFF, 0x09, 0x05 };
/* Not an object: func_151E6C1C (still raw) spells its loop bound D_8008FFB0 + 12 as this
 * symbol (0x151E72B0); the four bytes are the unit's trailing alignment padding. */
u8 D_8008FFBC[4] = { 0 };

#pragma GLOBAL_ASM("asm/nonmatchings/game_20F9A0/func_151E6C1C.s")
extern f32 D_800ABA8C;

void func_151E7DC0(void) {
    s32 index;
    u8 id;
    void *resource;

    if ((*(f32 *)((u8 *)D_8008FDD4 + 8) < D_800ABA8C) && (*(s8 *)((u8 *)D_8008FDD4 + 0x3E) == 0)) {
        return;
    }
    for (index = 0; index < 2; index++) {
        if (*(s8 *)((u8 *)D_8008FDD4 + 0x3E) == 0) {
            id = ((u8 (*)[6])D_8008FFB0)[index][*(s8 *)((u8 *)D_8008FDD4 + 0x2C)];
        } else {
            id = D_8008FFB0[index * 6];
        }
        resource = func_151149AC(id);
        if (resource != 0) {
            *(s32 *)((u8 *)resource + 0x80) = 2;
        }
    }
}
void func_10017870(s32);

void func_151E7E9C(void) {
    if (D_800E0BE0[9] == 2) {
        func_10017870(1);
        return;
    }
    if (D_800E0BE0[9] == 0) {
        func_10017870(2);
        return;
    }
    func_10017870(4);
}
extern s32 D_10003330[];
extern s32 func_151DDC20[];
void func_151DE7D4(void);

void func_151E7EF8(void) {
    u32 cursor;
    u32 checksum;
    u32 end;

    func_151E7E9C();
    cursor = (u32)func_151DDC20;
    end = (u32)func_151DE7D4;
    checksum = 0;
    if (cursor < end) {
        do {
            checksum += *(u32 *)cursor;
            cursor += 4;
        } while (cursor < end);
    }
    if (checksum != 0xBFC924E3U) {
        *(s32 *)(u32)D_10003330 = 0;
    }
}
typedef struct Game20F9A0SpawnPosition {
    s16 x, y, z;
    u8 angle, pad7;
} Game20F9A0SpawnPosition;

typedef struct Game20F9A0Descriptor {
    u8 unk_00[4];
    u8 unk_04;
    u8 unk_05;
    s16 unk_06;
    s16 unk_08;
    s16 unk_0A;
    u8 unk_0C;
    u8 unk_0D;
    u8 unk_0E[0x22];
} Game20F9A0Descriptor;

typedef struct Game20F9A0Menu {
    u8 unk_00[0x2C];
    s8 unk_2C;
} Game20F9A0Menu;

void func_15060F28(u8 *, s32);
s32 func_15083E0C(u8);
void *func_10003C40(s32, s32, s32, s32);
void func_100226F0(void *, u32);
s32 func_15082A44(void *, s32, s32, s32, s32);
void func_15083384(void *, s32);
void func_1505E650(void *, u16, f32, f32, f32, f32, s32);
extern Game20F9A0SpawnConfig D_800AB57C[];
extern Game20F9A0SpawnPosition D_800AB940[];
extern Game20F9A0Descriptor *D_800D20FC;
Game20F9A0Actor *D_800E0BA0[4];

void func_151E7F60(s32 arg0, s32 arg1) {
    s32 objectId;
    s32 descriptorId;
    Game20F9A0Descriptor *descriptor;
    Game20F9A0SpawnPosition *position;
    s32 model;
    s32 positionId;
    Game20F9A0Actor *actor;

    if (D_800E0BA0[arg0] != NULL) {
        func_15060F28((u8 *)D_800E0BA0[arg0], 1);
    }
    descriptorId = func_15083E0C(arg0 + 0x10);
    descriptor = &D_800D20FC[descriptorId];
    model = D_800AB57C[arg1].model;
    positionId = arg0;
    if (((Game20F9A0Menu *)D_8008FDD4)->unk_2C == 7) {
        positionId = arg0 + 1;
    }
    descriptor->unk_04 = model;
    position = &D_800AB940[positionId];
    descriptor->unk_06 = position->x;
    descriptor->unk_08 = position->y;
    descriptor->unk_08 += D_800AB57C[arg1].yOffset;
    descriptor->unk_0A = position->z;
    descriptor->unk_0C = position->angle;
    if (model == 0x53) {
        descriptor->unk_0D = 0x24;
    } else {
        descriptor->unk_0D = 0xE;
    }
    objectId = func_15082A44(descriptor, descriptorId, 0, 0, 0);
    if (objectId != 0) {
        actor = &((Game20F9A0Actor *)D_800CC2D0)[objectId - 1];
        D_800E0BA0[arg0] = actor;
        actor->unk_05 = 7;
        actor->unk_2F8 |= 3;
        actor->unk_150 = D_800AB57C[arg1].scale;
        actor->unk_14C = D_800AB57C[arg1].scale;
        if (actor->unk_04 == 0 || actor->unk_04 == 0x80) {
            actor->unk_31C = func_10003C40(0x1C0, 1, 0, 0);
            func_100226F0(actor->unk_31C, 0x1C0);
        }
        if (model == 0x3B) {
            actor->unk_68 = arg0 + 1;
        }
        func_15083384(actor, D_800AB57C[arg1].appearance);
        func_1505E650(actor, 0xF, 1.0f, 0.0f, 0.0f, 0.0f, 0);
    }
}
extern s8 D_8008FD84;

void func_151E81EC(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800E0BA0[i] = NULL;
    }
    D_8008FD84 = 0;
}
s32 func_1517EFDC();                                /* extern */
extern u8 D_8008FDA4;
extern s16 D_8008FDCC;
extern s8 D_800D2E43;
extern s16 D_800E0A80;
extern s32 D_800E0A90;

void func_151E8214(void) {
    if ((u8) D_800E0B94 != 8) {
        if (func_1517EFDC() == 0) {
            D_800E0A90 = 0;
        }
        if (D_800E0A90 >= 0xA1) {
            D_8008FDCC = 0;
            D_800E0B94 = 8;
            D_8008FD8C = 1;
            D_8008FD90 = 1;
            D_8008FDA4 = 0;
            D_800E0A80 = -2;
            D_800E0A90 = 0;
            *(u8 *)&D_800D2E43 = 1;
        }
    }
}
void func_1501C730(s32, s32, s32, s32, s32);
extern u8 **D_800E0BD8;

void func_151E82B8(void) {
    func_151E530C();
    if ((D_800E0A80 == -1) && (D_800E0A90 >= 0x79)) {
        D_800E0B94 = 9;
        D_800E0A90 = 0;
        D_8008FDCC = 0xFF;
        D_800E0A80 = 0;
        func_1501C730(6, 0x1D, 0, 0, 1);
        return;
    }
    if (D_800E0A80 == -2) {
        D_800E0A80 = 0;
    }
    if ((D_800E0A90 >= 0x1BE) && (D_800E0A80 >= 0)) {
        if (D_800E0BD8[D_800E0A80][0] != 0x2A) {
            do {
                D_800E0A80 += 1;
            } while (D_800E0BD8[D_800E0A80][0] != 0x2A);
        }
        D_800E0A80 += 1;
        if (D_800E0BD8[D_800E0A80][0] == 0x3D) {
            D_800E0A80 = -1;
        }
        D_800E0A90 = 0;
    }
}
/* Call context: func_1501C730: unique active declaration in the allowed source */
/* Call context: func_1501D348: unique active project prototype */
/* Call context: func_151E5034: unique active declaration in the allowed source */
/* Call context: func_151E530C: unique active declaration in the allowed source */
void func_1501D348(s32, s32, s32, s32, s32);

void func_151E83E8(void) {
    if (D_800E0A80 == 0) {
        D_800E0A80 = -1;
        func_1501D348(0x1D, 6, 0, 0U, 0);
    }
    func_151E530C();
    if (func_1517EFDC() == 0) {
        D_800E0A90 = 0;
    }
    if (D_800E0A90 >= 0x65) {
        func_151E5034();
        D_8008FDA4 = 0;
        D_800E0B94 = 1;
        D_800E0A90 = 0;
        D_800D2E40 = 0;
        func_1501C730(6, 0x21, 0, 0, 1);
    }
}
