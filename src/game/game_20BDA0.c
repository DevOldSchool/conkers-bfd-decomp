#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_20BDA0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dispatch_controller_core.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151DE8F0
 * - func_151DF574
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game20BDA0Menu {
    u8 unk_0[8];
    f32 fade;
    u8 unk_C[0x14];
    u16 buttons;
    u16 playerButtons[4];
    u8 unk_2A[2];
    s8 page;
    u8 unk_2D;
    s8 stickX[4];
    s8 stickY[4];
    s8 holdX[4];
    s8 holdY[4];
    s8 mode;
    s8 unk_3F;
    u8 unk_40;
    s8 cursor;
    s8 selection;
} Game20BDA0Menu;
typedef struct Game20BDA0Pad {
    u16 button;
    s8 stickX;
    s8 stickY;
    u8 unk_4[2];
} Game20BDA0Pad;
typedef struct Game20BDA0Camera {
    u8 unk_0[0x2C];
    s32 flags;
} Game20BDA0Camera;
typedef struct Game20BDA0Strings {
    u8 unk_0[0x23C];
    u8 *prompt;
} Game20BDA0Strings;
void func_1500764C(void);
void func_15007684(void);
void func_150076BC(s32);
void func_15007778(void);
void func_1501D348(s32, s32, s32, s32, s32);
void func_1000E7A0(s32, s8);
void func_151DF1BC(void);
void func_151DF574(void);
void func_151DFF38(void);
void func_151E0424(void);
void func_151E09DC(void);
void func_151E0B70(void);
void func_151E1214(void);
void func_151E1744(void);
void func_151E2284(void);
void func_151E530C(void);
void func_151E7DC0(void);
void func_151E81EC(void);
void func_151EDF4C(void);
extern s8 D_8008FD70;
extern u8 D_8008FD80;
extern s8 D_8008FD84;
extern u8 D_8008FDA4;
extern s8 D_8008FDA8;
extern u8 *D_8008FDD4;
extern s8 D_8008FDDC;
extern s8 D_8008FDE4;
extern f32 D_8008FDE8;
extern s32 D_8008FE24;
extern s8 D_8008FE2C;
extern s8 D_8008FE30;
extern u8 D_8008FE34;
extern f32 D_8008FE38;
extern f32 D_8008FE3C;
extern s8 D_8008FE40;
extern s8 D_8008FE44[];
extern s8 D_8008FEF8;
extern s16 D_8008FEFC;
extern Game20BDA0Pad D_800BE918[];
extern u16 D_800BE930[];
extern s32 D_800BE9E4;
extern s32 D_800BE9F0;
extern u8 D_800C35EA;
extern Game20BDA0Camera *D_800DBFF0;
extern s32 D_800E0A90;
extern u8 D_800E0A94;
extern u8 D_800E0A95;
extern s8 D_800E0A96;
extern u8 D_800E0B96;
extern Game20BDA0Strings *D_800E0BD8;
extern s8 D_800E0C00[];
#define MENU ((Game20BDA0Menu *)D_8008FDD4)

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151DE8F0 CURRENT (6345) */
void func_151DE8F0(void) {
    s32 i;
    s32 alpha;
    s32 j;
    s32 value;
    Game20BDA0Pad *pad;
    u16 *held;
    if (D_8008FDA4 < 5) {
        if (D_8008FDA4 == 0) {
            func_151EDF4C();
            func_15007778();
            func_151E7DC0();
            func_151E81EC();
        }
        if (D_8008FDA4 < 4) {
            func_150076BC(D_8008FDA4);
        }
        else {
            func_15007684();
        }
        D_8008FDA4++;
    }
    else
        if (D_8008FE30 == 0) {
        func_1500764C();
    }
    if (D_8008FD80 != 0) {
        D_800DBFF0->flags = 0x80000;
        func_1501D348(D_800BE9F0, 1, 0, 0, 0);
        D_8008FD80 = 0;
        return;
    }
    if (D_8008FD70 != 0) {
        for (i = D_8008FD70; i < (0x10 - D_8008FD70); i++) {
            j = i + D_8008FD70;
            D_8008FE44[i] = D_8008FE44[j];
            D_800E0C00[i] = D_800E0C00[j];
        }

        D_8008FD70 = 0;
    }
    if (D_8008FDA4 >= 5) {
        func_151E530C();
    }
    for (i = 0; i != 4; i++) {
        ((Game20BDA0Menu *) D_8008FDD4)->playerButtons[i] = 0;
        if (D_800E0B96 == 0) {
            pad = &D_800BE918[i];
            held = &D_800BE930[i];
            if ((((Game20BDA0Menu *) D_8008FDD4)->stickY[i] >= (-0x31)) && (pad->stickY < (-0x31))) {
                ((Game20BDA0Menu *) D_8008FDD4)->playerButtons[i] |= 2;
            }
            if ((((Game20BDA0Menu *) D_8008FDD4)->stickY[i] < 0x32) && (pad->stickY >= 0x32)) {
                ((Game20BDA0Menu *) D_8008FDD4)->playerButtons[i] |= 1;
            }
            if ((((Game20BDA0Menu *) D_8008FDD4)->stickX[i] >= (-0x31)) && (pad->stickX < (-0x31))) {
                ((Game20BDA0Menu *) D_8008FDD4)->playerButtons[i] |= 4;
            }
            if ((((Game20BDA0Menu *) D_8008FDD4)->stickX[i] < 0x32) && (pad->stickX >= 0x32)) {
                ((Game20BDA0Menu *) D_8008FDD4)->playerButtons[i] |= 8;
            }
            if ((*held) & 0x1000) {
                ((Game20BDA0Menu *) D_8008FDD4)->playerButtons[i] |= 0x10;
            }
            if ((*held) & 0x8000) {
                ((Game20BDA0Menu *) D_8008FDD4)->playerButtons[i] |= 0x10;
            }
            if ((*held) & 0x4000) {
                ((Game20BDA0Menu *) D_8008FDD4)->playerButtons[i] |= 0x20;
            }
            if ((*held) & 2) {
                ((Game20BDA0Menu *) D_8008FDD4)->playerButtons[i] |= 0x40;
            }
            if ((*held) & 1) {
                ((Game20BDA0Menu *) D_8008FDD4)->playerButtons[i] |= 0x80;
            }
            ((Game20BDA0Menu *) D_8008FDD4)->stickY[i] = pad->stickY;
            ((Game20BDA0Menu *) D_8008FDD4)->stickX[i] = pad->stickX;
        }
        else {
            ((Game20BDA0Menu *) D_8008FDD4)->stickX[i] = 0;
            ((Game20BDA0Menu *) D_8008FDD4)->stickY[i] = 0;
        }
        if ((((Game20BDA0Menu *) D_8008FDD4)->stickX[i] >= (-0x31)) && (((Game20BDA0Menu *) D_8008FDD4)->stickX[i] < 0x32)) {
            ((Game20BDA0Menu *) D_8008FDD4)->holdX[i] = 0;
            D_8008FDDC = D_8008FDDC & (~(1 << i));
        }
        else
            if (!(D_8008FDDC & (1 << i))) {
            ((Game20BDA0Menu *) D_8008FDD4)->holdX[i] += D_800BE9E4;
            if (((Game20BDA0Menu *) D_8008FDD4)->holdX[i] >= 0x33) {
                ((Game20BDA0Menu *) D_8008FDD4)->holdX[i] = 0x28;
                ((Game20BDA0Menu *) D_8008FDD4)->stickX[i] = 0;
            }
        }
        if ((((Game20BDA0Menu *) D_8008FDD4)->stickY[i] >= (-0x31)) && (((Game20BDA0Menu *) D_8008FDD4)->stickY[i] < 0x32)) {
            ((Game20BDA0Menu *) D_8008FDD4)->holdY[i] = 0;
        }
        else {
            ((Game20BDA0Menu *) D_8008FDD4)->holdY[i] += D_800BE9E4;
            if (((Game20BDA0Menu *) D_8008FDD4)->holdY[i] >= 0x33) {
                ((Game20BDA0Menu *) D_8008FDD4)->holdY[i] = 0x28;
                ((Game20BDA0Menu *) D_8008FDD4)->stickY[i] = 0;
            }
        }
    }

    ((Game20BDA0Menu *) D_8008FDD4)->buttons = ((Game20BDA0Menu *) D_8008FDD4)->playerButtons[0];
    if (D_800C35EA == 1) {
        D_8008FE24 = 0;
        if ((D_800E0A90 < 0x546) && (D_800BE930[0] != 0)) {
            D_8008FD84 = 1;
        }
    }
    else {
        if (D_8008FEFC > 0) {
            D_8008FEFC -= D_800BE9E4;
            if (D_8008FEFC >= 0x3D) {
                if (D_8008FEFC >= 0xB5) {
                    alpha = 0xFF - ((D_8008FEFC - 0xB4) << 3);
                    if (alpha < 0) {
                        alpha = 0;
                    }
                }
                else {
                    alpha = (D_8008FEFC - 0x3C) << 3;
                    if (alpha >= 0x100) {
                        alpha = 0xFF;
                    }
                    if ((alpha == 0xFF) && (D_8008FEFC >= 0x79)) {
                        D_8008FEFC = 0x8C;
                    }
                    if (((Game20BDA0Menu *) D_8008FDD4)->buttons & 0x10) {
                        D_8008FEFC = 0x78;
                    }
                }
                func_1504332C(0xFF, 0x32, 0x32, alpha - (alpha >> 2));
                func_15042D94(0x94, 0xC0, 0x81, D_800E0BD8->prompt);
            }
        }
        D_800DBFF0->flags = 0x80000;
        func_1000E7A0(4, ((Game20BDA0Menu *) D_8008FDD4)->mode);
        if ((D_8008FDD4 != 0) && (D_8008FDA4 >= 5)) {
            ((Game20BDA0Menu *) D_8008FDD4)->unk_40 = ((Game20BDA0Menu *) D_8008FDD4)->unk_3F;
            value = (((Game20BDA0Menu *) D_8008FDD4)->fade - 0.5f) * 512.0f;
            if (value < 0) {
                value = 0;
            }
            else
                if (value >= 0x100) {
                value = 0xFF;
            }
            D_800E0A94 = value;
            if (((Game20BDA0Menu *) D_8008FDD4)->fade >= 0.50f) {
                if (((Game20BDA0Menu *) D_8008FDD4)->fade < 1.0f) {
                    ((Game20BDA0Menu *) D_8008FDD4)->buttons &= 0xFFEF;
                }
                switch (((Game20BDA0Menu *) D_8008FDD4)->mode) {
                    case 0:
                        if (((Game20BDA0Menu *) D_8008FDD4)->page != 1) {
                        D_8008FEF8 = 0;
                    }
                        switch (((Game20BDA0Menu *) D_8008FDD4)->page) {
                        case 1:
                            func_151DF1BC();
                            break;

                        case 2:
                            func_151DF574();
                            break;

                        case 3:

                        case 4:

                        case 5:
                            func_151DFF38();
                            break;

                        case 6:
                            break;

                    }

                        break;

                    case 1:
                        D_8008FDA8 = -1;
                        switch ((u8) ((Game20BDA0Menu *) D_8008FDD4)->unk_3F) {
                        case 0:
                            func_151E0424();
                            break;

                        case 2:
                            func_151E09DC();
                            break;

                        case 3:
                            func_151E2284();
                            break;

                        case 4:
                            func_151E0B70();
                            break;

                        case 1:
                            func_151E1744();
                            break;

                        case 5:
                            func_151E1214();
                            break;

                    }

                        break;

                }

            }
            else {
                D_800E0A96 = -1;
                D_800E0A95 = 0xFF;
                ((Game20BDA0Menu *) D_8008FDD4)->unk_3F = 0;
                ((Game20BDA0Menu *) D_8008FDD4)->cursor = 0;
                D_8008FE40 = 1;
                D_8008FE44[0] = 0;
                D_8008FE2C = 0;
                for (i = 1; i < 16; i++) {
                    D_8008FE44[i] = -1;
                }

                for (i = 0; i < 16; i++) {
                    D_800E0C00[i] = 0;
                }

                D_8008FE34 = 0;
                D_8008FE38 = 0.0f;
                D_8008FE3C = 0.0f;
                D_8008FDE8 = 0.0f;
                D_8008FDE4 = 0;
            }
        }
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151DE8F0 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_20BDA0/func_151DE8F0.s")
typedef struct GameDF1BCActor {
    u8 pad0[0x1FF];
    u8 active;
    u8 pad200;
    s8 duration;
    u8 pad202[0x16];
    s32 animation;
    s16 frame;
    u8 pad21E[0x14];
    u8 animationId;
} GameDF1BCActor;
void func_1000DE1C(s32, s32);
void func_1001263C(s32, s32, s32);
u16 func_1000EA94(s32);
void func_15007668(void);
s32 func_1507BB28(s32, s32);
void *func_15083E90(u8);
s32 func_151F2CDC(void);
void func_151E7E9C(void);
extern f32 D_8008FDE8;
extern u8 D_8008FE34;
extern s8 D_8008FEF8;
extern u8 D_800AB800[];
extern s8 D_800BE9EC, D_800C3E78;
extern u8 D_800CC2D0[];
extern void *D_800D154C;
extern u8 D_800E0A94, D_800E0A97;
extern s8 D_800E0BE9;
extern s32 D_800E9D00;
extern u8 *D_8008FDD4;
void func_151E3344(s32, s32, s32, s32, s32);
extern s32 D_800BE9E4;
extern u8 D_800E0A95;
extern s8 D_800E0A96;

void func_151DF1BC(void) {
    u32 buttons;
    s32 alpha;
    s32 animation;
    GameDF1BCActor *actor;

    actor = func_15083E90(9);
    if (D_800E0A96 != -1) {
        alpha = D_800E0A95 - (D_800BE9E4 << 5);
        if (alpha <= 0) {
            alpha = 0;
            D_8008FEF8 = D_8008FEF8 == 0;
            if (D_8008FEF8 == 0) {
                animation = 0xE;
                func_1001263C((func_150ADA20() & 1) + 0xC8, 0x7D00, 0x40);
            } else {
                animation = 0xF;
                func_1001263C(func_150ADA20() % 3U + 0xBE, 0x7D00, 0x40);
            }
            if (actor != NULL) {
                actor->animationId = animation;
                D_800D154C = actor;
                D_800C3E78 = ((u8 *)D_800D154C - D_800CC2D0) / 0x32C;
                actor->animation = func_1507BB28(0, actor->animationId);
                actor->frame = 0;
                actor->duration = 0x14;
            }
            D_800E0A96 = -1;
        }
        *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFCF;
    } else {
        alpha = D_800E0A95 + (D_800BE9E4 << 5);
        if (alpha >= 0x100) alpha = 0xFF;
    }
    D_800E0A95 = alpha;
    alpha = (D_800E0A94 * alpha) >> 8;
    if (alpha >= 0xFE) alpha = 0xFF;
    if (D_8008FEF8 == 0) {
        func_151E3344(0x200200, 0, 1, (u8)alpha, 1);
        if (D_8008FE34 == 9 && (*(u16 *)(D_8008FDD4 + 0x20) & 0xC)) {
            func_151E7E9C();
            func_1000DE1C(D_800E0A97, 0);
            D_800E0A97 = func_1000EA94(D_800E0BE9);
        }
        buttons = *(u16 *)(D_8008FDD4 + 0x20);
        if ((buttons & 0x10) && D_8008FE34 == 0x15 && D_8008FDE8 == 0.0f) {
            D_800E0A96 = 1;
            *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFCF;
        }
        if (*(u16 *)(D_8008FDD4 + 0x20) & 0x20) func_15007668();
    }
    if (actor != NULL) {
        if (func_151F2CDC() == 1) {
            if (actor->active == 0) actor->active = 1;
        } else actor->active = 0;
    }
    if (D_8008FEF8 != 0) {
        if (*(u16 *)(D_8008FDD4 + 0x20) & 0x20) D_800E0A96 = 1;
        *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFDF;
        if (D_8008FEF8 != 0) {
            func_1504332C(0xFF, 0, 0, alpha);
            func_15042D94(0x94, 0x14, 0x81, D_800AB800, 0x10);
        }
        D_800BE9EC = 0;
        if (D_800E9D00 & 0x400000) D_800BE9EC = 1;
        if (D_800E9D00 & 0x800000) D_800BE9EC = 2;
    }
}
typedef struct Game20BDA0Input {
    u8 pad0[0x20];
    u16 buttons;
} Game20BDA0Input;
void func_10010F30(s32, s32, s32, s32, s32);
s32 func_1509CF28(s32, s32 *);
void func_1509D054(void);
void func_151E30C4(void);
extern s8 D_8008FDB0;
extern s8 D_8008FF00;
extern s8 D_8008FF04;
extern u8 D_8008FF08[][3];
extern s8 D_8008FF24;
extern s8 D_8008FF28;
extern s8 D_8008FF2C;
extern u8 D_8008FF30;
extern s8 D_800AB804[];
extern u8 D_800AB810[];
extern u8 D_800BE3DE;
extern s8 D_800BE91B;
extern u8 **D_800E0B88;
extern u8 D_8008FD74;
extern void (*D_800E0A88)(void);
extern u8 D_800E0B94;
extern s32 D_800E9D00;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151DF574 CURRENT (18592) */
void func_151DF574(void) {
    s32 bit;
    s32 again;
    s32 i;
    s32 j;
    s32 page;
    s32 first;
    s32 mask;
    s32 count;
    s32 alpha;
    s32 level;
    s32 y;
    s32 height;
    s32 wrap;
    s32 found;
    s32 sound;
    s8 previous;
    s32 glow;
    s32 pulse;
    s32 bright;
    s32 fade;
    s8 list[24];
    s32 opacity;
    s32 rows;

    sound = 0;
    fade = D_800E0A94;
    do {
        previous = D_8008FF00;
        again = 0;
        if (D_800E0A96 == 1) {
            D_8008FF00--;
            if (D_8008FF00 < 0) {
                D_8008FF00 = 8;
            }
            D_8008FF2C = -1;
        } else if (D_800E0A96 == 2) {
            D_8008FF00++;
            if (D_8008FF00 >= 9) {
                D_8008FF00 = 0;
            }
            D_8008FF2C = 1;
        }
        do {
            page = D_8008FF00;
            first = 1;
            mask = 0;
            count = 0;
            for (i = 0; i < page; i++) {
                first += D_800AB804[i];
            }
            if (D_800E9D00 & 0x8000) {
                mask = -1;
            }
            if (page == 8 && (D_800E9D00 & 2)) {
                mask |= 1;
            }
            if (page == 7 && (D_800E9D00 & 4)) {
                mask |= 1;
            }
            if (page == 6 && (D_800E9D00 & 0x1000)) {
                mask |= 1;
            }
            if (page == 5 && (D_800E9D00 & 0x4000)) {
                mask |= 1;
            }
            if (page == 4 && (D_800E9D00 & 0x01000000)) {
                mask |= 1;
            }
            if (page == 3 && (D_800E9D00 & 0x02000000)) {
                mask |= 1;
            }
            if (page == 2 && (D_800E9D00 & 0x04000000)) {
                mask |= 1;
            }
            found = func_1509CF28(page, &i);
            if (D_8008FF00 == 0) {
                mask |= 1;
            }
            if (found != 0) {
                for (i = 0; i < D_800AB804[D_8008FF00] - 1; i++) {
                    if (func_1509D08C(D_8008FF00, i, &j, NULL) != 0) {
                        mask |= 1 << i;
                    }
                    if ((1 << i) & mask) {
                        count++;
                    }
                }
                func_1509D054();
                if (D_8008FF00 == 8 && D_800BE3DE != 0 && !(mask & 8)) {
                    mask |= 8;
                    count++;
                }
            } else {
                mask |= 1 << i;
                count = 1;
            }
            if (count == 0) {
                D_8008FF00 += D_8008FF2C;
                if (D_8008FF00 >= 9) {
                    D_8008FF00 = 0;
                }
                if (D_8008FF00 < 0) {
                    D_8008FF00 = 8;
                }
            }
        } while (count == 0);
        if (D_800E0A96 == 1 || D_800E0A96 == 2) {
            if (previous == D_8008FF00) {
                D_800E0A96 = -1;
            } else {
                D_800E0A96 += 2;
                D_8008FF00 = previous;
            }
            again = 1;
        }
    } while (again);
    if (D_800E0A96 > 0) {
        alpha = D_800E0A95 - (D_800BE9E4 << 5);
        if (alpha <= 0) {
            alpha = 0;
            if (D_800E0A96 == 3) {
                D_800E0A96 = -1;
                D_8008FF00--;
                if (D_8008FF00 < 0) {
                    D_8008FF00 = 8;
                }
                D_8008FF2C = -1;
            } else {
                D_800E0A96 = -1;
                D_8008FF00++;
                if (D_8008FF00 >= 9) {
                    D_8008FF00 = 0;
                }
                D_8008FF2C = 1;
            }
        }
    } else {
        alpha = D_800E0A95 + (D_800BE9E4 << 5);
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
    }
    D_800E0A95 = alpha;
    level = (alpha * fade) >> 8;
    if (level >= 0xFE) {
        level = 0xFF;
    }
    if (D_8008FF24 > 0) {
        D_8008FF24 -= 2;
    } else if (D_8008FF24 < 0) {
        D_8008FF24 += 2;
    }
    if (D_8008FF24 == 0 && D_800E0A95 == 0xFF) {
        if (D_800BE91B < -0x31) {
            D_8008FF28 = D_8008FDB0;
            D_8008FDB0++;
            D_8008FF24 = -0xA;
            sound = 0x4FF;
        } else if (D_800BE91B >= 0x32) {
            D_8008FF28 = D_8008FDB0;
            D_8008FDB0--;
            sound = 0x4FF;
            D_8008FF24 = 0xA;
        }
    }
    if (D_8008FDB0 < 0) {
        D_8008FDB0 = 0;
        D_8008FF24 = 0;
        sound = 0;
    }
    if (D_8008FDB0 >= count) {
        D_8008FDB0 = count - 1;
        D_8008FF24 = 0;
        sound = 0;
    }
    func_1504332C(0xFF, 0xFF, 0xFF, level);
    func_15042D94(0x94, 0x4D, 0x81, D_800AB810, D_8008FF00 + 0x42);
    for (i = 0, bit = 0; i < count; i++, bit++) {
        while (!((1 << bit) & mask)) {
            bit++;
        }
        list[i] = bit;
    }
    func_1504332C(0xFF, 0, 0, level);
    wrap = -1;
    if (count < 6) {
        y = 0x2F;
        height = count * 0xB;
    } else {
        y = 0x45 - D_8008FDB0 * 0xB - D_8008FF24;
        height = 0x37;
        if (y >= 0x30) {
            y = 0x2F;
        }
    }
    rows = count + 3;
    for (j = -3, i = count - 3; j < rows; j++) {
        pulse = D_8008FF24 * 0xC;
        if (pulse < 0) {
            pulse = -pulse;
        }
        if (i == D_8008FDB0) {
            bright = 0xFF - pulse;
            if (bright == 0xFF) {
                glow = (D_8008FF30 * 2) & 0x7F;
                if (glow >= 0x40) {
                    glow = 0x7F - glow;
                }
                bright = glow + 0xC0;
                D_8008FF30 += D_800BE9E4;
            } else {
                D_8008FF30 = 0x1F;
            }
        } else if (D_8008FF28 == i) {
            bright = pulse + 0x80;
        } else {
            bright = 0x80;
        }
        if (i == D_8008FDB0) {
            D_8008FF04 = list[i];
        }
        if (y < 0x50) {
            opacity = y * 0x19 - 0x6D6;
        } else if (height + 0x46 < y && y < height + 0x50) {
            opacity = (height - y + 0xA) * 0x19 + 0x6D6;
        } else {
            opacity = 0xFF;
        }
        if (opacity < 0) {
            opacity = 0;
        }
        if (opacity >= 0xFA) {
            opacity = 0xFF;
        }
        if (level < opacity) {
            opacity = level;
        }
        func_1504332C((D_8008FF08[D_8008FF00][0] * bright) >> 8, (D_8008FF08[D_8008FF00][1] * bright) >> 8,
                      (D_8008FF08[D_8008FF00][2] * bright) >> 8, opacity);
        if (y >= 0x46 && y < height + 0x50 && wrap == 0) {
            func_15042D94(0x94, y + 0xF, 0x81, D_800E0B88[list[i] + first]);
        }
        y += 0xB;
        i++;
        if (i >= count) {
            wrap++;
            i = 0;
        }
    }
    if (D_800E0A95 == 0xFF) {
        if (((Game20BDA0Input *)D_8008FDD4)->buttons & 4) {
            D_800E0A96 = 1;
            sound = 0x4FF;
        } else if (((Game20BDA0Input *)D_8008FDD4)->buttons & 8) {
            D_800E0A96 = 2;
            sound = 0x4FF;
        }
        if ((((Game20BDA0Input *)D_8008FDD4)->buttons & 0x10) && (u8)D_8008FF04 != 0xFF) {
            D_800E0B94 = 7;
            D_800E0A88 = func_151E30C4;
            D_8008FD74 = 3;
            sound = 0x500;
        }
    }
    if (sound != 0) {
        func_10010F30(sound, 0x4650, 0x40, 0, 0);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151DF574 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_20BDA0/func_151DF574.s")
typedef struct Game20BDA0Record {
    u32 time;
    s32 score;
    s32 index;
    s8 status;
    u8 padD;
    s8 character;
    u8 padF;
} Game20BDA0Record;

void func_10010F30(s32, s32, s32, s32, s32);
void func_150076BC(s32);
void func_15007750(s32);
void func_15017790(void);
void func_150432BC(f32);
void func_150432FC(s16, s16);
void func_151E327C(void);
extern u8 D_80082BC0;
extern u8 D_8008FD74;
extern u8 D_8008FDA4;
extern s8 D_8008FDA8;
extern s8 D_8008FE2C;
extern u8 D_800AB814[];
extern u8 D_800AB818[];
extern u8 D_800AB828[];
extern u8 D_800AB82C[];
extern u8 D_800AB830[];
extern u8 D_800AB834[];
extern u8 D_800AB838[];
extern u8 D_800AB83C[];
extern u8 D_800AB840[];
extern s16 D_800BE3DC;
extern s8 D_800BE3DF;
extern u8 D_800BE3E0;
extern s32 D_800BE3E4;
extern Game20BDA0Record D_800BE3F8[];
extern void (*D_800E0A88)(void);
extern u8 D_800E0B94;

void func_151DFF38(void) {
    s32 slot;
    u8 alpha;
    s32 sound;
    s32 score;

    alpha = D_800E0A94;
    sound = 0;
    slot = *(s8 *)(D_8008FDD4 + 0x2C) - 3;
    if (D_8008FE2C < 2) {
        if (*(u16 *)(D_8008FDD4 + 0x20) & 0xC) {
            D_8008FE2C = 1 - D_8008FE2C;
            sound = 0x62D;
        }
    } else if (*(u16 *)(D_8008FDD4 + 0x20) & 0xC) {
        D_8008FE2C = 5 - D_8008FE2C;
        sound = 0x62D;
    }
    func_150432FC(0x94, 0x46);
    if (D_800BE3F8[slot].index == -1) {
        D_8008FE2C = 0;
    }
    if (slot == 2) {
        func_1504332C(0xFF, 0x37, 0x37, alpha);
    } else if (slot == 1) {
        func_1504332C(0x78, 0xFF, 0x16, alpha);
    } else {
        func_1504332C(0x20, 0x55, 0xFF, alpha);
    }
    if (D_800BE3F8[slot].index != -1) {
        s32 y;

        score = D_800BE3F8[slot].score;
        y = 0;
        if (score == 0x7D00) {
            score = 1000000;
            func_150432BC(0.75f);
            y = 2;
        }
        func_15042D94(0x70, y + 0x33, 0, D_800AB814, score);
        func_150432BC(1.0f);
        {
            u32 seconds;
            u32 minutes;
            u32 time;

            time = D_800BE3F8[slot].time;
            seconds = time % 60;
            time /= 60;
            minutes = time % 60;
            func_15042D94(0xA4, 0x33, 0, D_800AB818, time / 60, minutes, seconds);
        }
    }
    func_1504332C(0xFF, 0xFF, 0xFF, alpha);
    if (D_800BE3F8[slot].index >= 0) {
        func_15042D94(0x94, 0xAF, 1, D_800AB828, 0x1A);
        func_150432FC(0x58, 0xAF);
        if (D_8008FE2C < 2) {
            func_15042E3C(D_800AB82C, (D_8008FE2C == 0) + 0x16);
        } else {
            func_15042D94(0x94, 0x91, 1, D_800AB830, 0x19);
        }
    } else {
        func_15042D94(0x94, 0x6E, 1, D_800AB834, 0x31);
    }
    func_150432FC(0xD0, 0xAF);
    if (D_8008FE2C < 2) {
        if (D_800BE3F8[slot].index >= 0) {
            func_15042E3C(D_800AB838, (D_8008FE2C != 0) + 0x18);
        }
        if (D_8008FE2C == 0) {
            if (*(u16 *)(D_8008FDD4 + 0x20) & 0x10) {
                s32 character;

                D_800E0B94 = 7;
                D_800E0A88 = func_151E327C;
                D_8008FD74 = 3;
                D_8008FDA8 = slot;
                D_800BE3DC = -1;
                D_80082BC0 = 0;
                character = D_800BE3F8[slot].character;
                func_150076BC(character);
                sound = 0x500;
            }
        } else if (*(u16 *)(D_8008FDD4 + 0x20) & 0x10) {
            D_8008FE2C = 2;
            sound = 0x500;
        }
    } else {
        func_15042D94(0x6C, 0xAF, 1, D_800AB83C, (D_8008FE2C == 3) + 0x1F);
        func_15042D94(0xBC, 0xAF, 1, D_800AB840, (D_8008FE2C == 2) + 0x1D);
        if (*(u16 *)(D_8008FDD4 + 0x20) & 0x10) {
            if (D_8008FE2C == 3) {
                D_8008FE2C = 0;
                func_15007750(slot);
                D_800BE3DF = 0x29;
                D_800BE3E0 = 0;
                D_800BE3E4 = 0;
                func_15017790();
                D_800BE3F8[slot].status = 0x18;
                D_800BE3F8[slot].score = 0;
                D_800BE3F8[slot].index = -1;
                D_8008FDA4 = 0;
            } else {
                D_8008FE2C = 1;
            }
            sound = 0x500;
        } else if (*(u16 *)(D_8008FDD4 + 0x20) & 0x20) {
            D_8008FE2C = 1;
        }
        *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFDF;
    }
    if (sound != 0) {
        func_10010F30(sound, 0x4650, 0x40, 0, 0);
    }
}

void func_151E22BC(void);
extern s8 D_8008FDA0;
extern s8 D_8008FDC4;
extern s8 D_8008FDDC;
extern s8 D_8008FDE0;
extern s8 D_8008FE40;
extern s8 D_8008FE9C[];
extern s8 D_8008FEC4[];
typedef struct Game20BDA0Entry {
    s16 unk0;
    s16 unk2;
    s8 unk4;
    s8 team;
    s8 unk6;
    s8 unk7;
    s8 unk8;
    s8 unk9;
} Game20BDA0Entry;

extern Game20BDA0Entry D_800AB68C[];
extern s8 D_800AB691[];
extern u8 D_800AB844[];
extern u8 D_800AB848[];
extern u8 D_800AB84C[];
extern u8 D_800E0B8C;
extern s8 D_800E0B90[];
extern s8 D_800E0BE0[];

void func_151E0424(void) {
    s32 fade;
    s32 count;
    s32 i;
    s32 sel;
    s32 sum;
    s32 x;
    s32 v;
    s32 alpha;
    f32 step;
    s32 team;

    alpha = D_800E0A94;
    if (((Game20BDA0Menu *)D_8008FDD4)->page != 0) {
        fade = alpha;
        if (D_800E0A96 != -1) {
            ((Game20BDA0Menu *)D_8008FDD4)->buttons &= 0xFFDF;
            i = D_800E0A95 - (D_800BE9E4 << 5);
            if (i <= 0) {
                D_800E0A95 = 0;
                ((Game20BDA0Menu *)D_8008FDD4)->unk_3F = D_800E0A96;
                if (D_800E0A96 == 2) {
                    D_8008FDE0 = 0;
                    D_8008FDDC = 1;
                    D_8008FE34 = 0;
                }
                func_151E22BC();
                D_800E0A96 = -1;
                return;
            }
            alpha = D_800E0A95 = i;
            if (D_800E0A96 != 2) {
                fade = alpha;
            }
        } else {
            i = D_800E0A95 + (D_800BE9E4 << 5);
            if (i >= 0x100) {
                i = 0xFF;
            }
            D_800E0A95 = i;
            alpha = (alpha * i) >> 8;
            if (alpha >= 0xFE) {
                alpha = 0xFF;
            }
        }
        count = D_8008FE9C[((Game20BDA0Menu *)D_8008FDD4)->page - 1];
        D_8008FDA0 = 0;
        D_8008FDC4 = 0;
        D_800E0B8C = 0;
        if (((Game20BDA0Menu *)D_8008FDD4)->buttons & 0xC) {
            D_8008FE2C = 1 - D_8008FE2C;
            func_10010F30(0x62D, 0x4650, 0x40, 0, 0);
        }
        func_1504332C(0xFF, 0xFF, 0xFF, fade);
        func_15042D94(0x94, 0x7E, 1, D_800AB844, 0x1A);
        func_1504332C(0xFF, 0xFF, 0xFF, alpha);
        func_15042D94(0xD5, 0x7E, 1, D_800AB848, (D_8008FE2C == 1) + 0x1B);
        if (alpha == 0xFF && D_8008FE2C == 0) {
            // RULE-EXCEPTION: redundant test, the reference tests count == 5 twice (0x151E066C and 0x151E0674 bne s3,s1); count != 5 || D_8008FDE8 == 0.0f scores 870
            if (count != 5 || (count == 5 && D_8008FDE8 == 0.0f)) {
                if (((Game20BDA0Menu *)D_8008FDD4)->buttons & 1) {
                    D_8008FDE8 = 1.0f;
                    ((Game20BDA0Menu *)D_8008FDD4)->cursor--;
                    func_10010F30(0x62D, 0x4650, 0x40, 0, 0);
                } else if (((Game20BDA0Menu *)D_8008FDD4)->buttons & 2) {
                    D_8008FDE8 = -1.0f;
                    ((Game20BDA0Menu *)D_8008FDD4)->cursor++;
                    func_10010F30(0x62D, 0x4650, 0x40, 0, 0);
                }
            }
        }
        if (((Game20BDA0Menu *)D_8008FDD4)->cursor < 0) {
            ((Game20BDA0Menu *)D_8008FDD4)->cursor += count;
        }
        if (((Game20BDA0Menu *)D_8008FDD4)->cursor >= count) {
            ((Game20BDA0Menu *)D_8008FDD4)->cursor -= count;
        }
        sel = ((Game20BDA0Menu *)D_8008FDD4)->cursor;
        sum = 0;
        for (i = 0; i < ((Game20BDA0Menu *)D_8008FDD4)->page - 1; i++) {
            sum += D_8008FE9C[i];
        }
        ((Game20BDA0Menu *)D_8008FDD4)->selection = ((Game20BDA0Menu *)D_8008FDD4)->cursor + sum;
        if (count != 5) {
            x = 0x8C - ((count * 28) >> 1);
            for (i = 0; i < count; i++) {
                func_150432FC(0x53, x);
                v = D_800AB68C[sum + i].unk0;
                if (i == sel && D_8008FE2C == 0) {
                    v++;
                }
                func_15042E3C(D_800AB84C, v);
                x += 0x1C;
            }
        } else {
            step = D_800BE9E4 * 0.05f;

            if (D_8008FDE8 < 0.0f) {
                D_8008FDE8 += step;
                if (D_8008FDE8 > 0.0f) {
                    D_8008FDE8 = 0.0f;
                }
            } else if (D_8008FDE8 > 0.0f) {
                D_8008FDE8 -= step;
                if (D_8008FDE8 < 0.0f) {
                    D_8008FDE8 = 0.0f;
                }
            }
            if (D_8008FE2C == 0 && D_8008FDE8 != 0.0f) {
                ((Game20BDA0Menu *)D_8008FDD4)->buttons &= 0xFFEF;
            }
        }
        if (alpha == 0xFF && (((Game20BDA0Menu *)D_8008FDD4)->buttons & 0x10)) {
            ((Game20BDA0Menu *)D_8008FDD4)->buttons &= 0xFFDF;
            if (D_8008FE2C == 0) {
                D_800E0A96 = 4;
                D_800E0BE0[0] = ((Game20BDA0Menu *)D_8008FDD4)->cursor;
                team = D_800AB691[((Game20BDA0Menu *)D_8008FDD4)->selection * 10];
                if (team < 0) {
                    // RULE-EXCEPTION: shift stride, (-team - 1) * 4 moves li t7,2 (reference 0x151E092C) and scores 960; (-1 - team) * 4 scores 1150
                    D_800E0B90[0] = D_8008FEC4[(-team - 1) << 2];
                } else {
                    D_800E0B90[0] = 0;
                }
                D_8008FE40 = 1;
            } else {
                D_800E0A96 = 2;
                // RULE-EXCEPTION: same-value store, the reference repeats the 0xFFDF store (0x151E09B0..0x151E09BC lw/lhu/andi/sh); without it scores 898
                ((Game20BDA0Menu *)D_8008FDD4)->buttons &= 0xFFDF;
            }
        }
    }
}
void func_15042D78(u8);
void func_151E2404(void);
extern s8 D_8008FDE0;
extern u8 *D_8008FDD4;
extern s8 D_800AB690[];
extern s32 D_800AB754[];
extern u8 D_800AB850[];

void func_151E09DC(void) {
    s32 sp24;
    s32 var_v1;

    func_1504332C(0xFF, 0xFF, 0xFF, 0xFF);
    func_15042D94(0x94, 0x7E, 1, D_800AB850, 0x1A);
    func_15042D78(0x81);
    sp24 = D_800AB754[D_800AB690[*(s8 *)(D_8008FDD4 + 0x42) * 10]];
    if (D_800E0A96 == 0) {
        *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFDF;
        var_v1 = D_800E0A95 - (D_800BE9E4 << 5);
        if (var_v1 <= 0) {
            D_8008FDD4[0x3F] = 0;
            if (D_8008FDE0 != 0) {
                func_151E2404();
            }
            D_8008FDE0 = 0;
            D_800E0A96 = -1;
            return;
        }
        D_800E0A95 = var_v1;
    } else {
        var_v1 = D_800E0A95 + (D_800BE9E4 << 5);
        if (var_v1 >= 0x100) {
            var_v1 = 0xFF;
        }
    }
    D_800E0A95 = var_v1;
    if (var_v1 != 0xFF) {
        *(u16 *)(D_8008FDD4 + 0x20) = 0;
    }
    func_151E3344(sp24, 1, 0, var_v1 & 0xFF, 0);
    if (*(u16 *)(D_8008FDD4 + 0x20) & 0x20) {
        D_800E0A96 = 0;
    }
    *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFDF;
}
void func_15060F28(u8 *, s32);
void func_151E7F60(s32, s32);
extern s8 D_8008FE44[];
extern s32 D_8008FEA4[];
extern u8 D_800AB854[];
extern u16 D_800BE930[];
extern u8 *D_800E0BA0[];
extern s8 D_800E0C00[];
extern u8 D_8008FD74;
#define MENU ((Game20BDA0Menu *)D_8008FDD4)
void func_151E0B70(void) {
    s32 fade;
    s32 alpha;
    s32 i;
    s32 index;
    s32 j;
    s32 flags;
    s32 mode;
    s8 *table;
    u32 mask;
    s8 limit;
    s8 refresh;
    s8 found;
    s8 step;

    table = NULL;
    mask = -1;
    refresh = 0;
    if (D_800E0A96 != -1) {
        MENU->buttons &= 0xFFDF;
        fade = D_800E0A95 - (D_800BE9E4 << 5);
        if (fade <= 0) {
            D_800E0A95 = 0;
            MENU->unk_3F = D_800E0A96;
            D_800E0A96 = -1;
            for (i = 0; i < 4; i++) {
                if (D_800E0BA0[i] != NULL) {
                    func_15060F28(D_800E0BA0[i], 1);
                    D_800E0BA0[i] = NULL;
                }
            }
            return;
        }
        D_800E0A95 = fade;
    } else {
        fade = D_800E0A95 + (D_800BE9E4 << 5);
        if (fade >= 0x100) {
            fade = 0xFF;
        }
        D_800E0A95 = fade;
    }
    alpha = fade;
    func_1504332C(0xFF, 0xFF, 0xFF, alpha);
    if (D_800AB68C[MENU->selection].team < 0) {
        mode = 5;
        i = -(D_800AB68C[MENU->selection].team + 1);
        // RULE-EXCEPTION: shift stride, the reference shifts the slot twice (0x151E0CDC, 0x151E0CE4); i * 4 shares one shift with the mask index and scores 2290
        table = &D_8008FEC4[i << 2];
        mask = D_8008FEA4[i];
        flags = D_800E9D00;
        if (flags & 0x20) {
            mask |= 0x8000;
        }
        if (flags & 0x10) {
            mask |= 0x10000;
        }
        if (flags & 0x40) {
            mask |= 0x30;
        }
        if (flags & 0x80) {
            mask |= 0x43C0;
        }
        if (flags & 0x100) {
            mask |= 0xE0800;
        }
        if (flags & 0x10000) {
            mask |= 0xA;
        }
        if (flags & 0x20000) {
            mask |= 0x300000;
        }
    } else {
        mode = 1;
    }
    if (MENU->page == 7) {
        limit = 2;
    } else {
        limit = 4;
    }
    D_800E0B8C = 0;
    if (mode == 5 && D_800AB68C[MENU->selection].unk8 != 8) {
        if (D_800E0BA0[0] == NULL) {
            func_151E7F60(0, D_800E0B90[0]);
        }
        func_15042D94(0x94, 0x9B, 1, D_800AB854, 0x1A);
        D_800E0B8C = 1;
    }
    for (i = 1; i < 4; i++) {
        if (i < limit && alpha == 0xFF && (D_800BE930[i] & 0x1000)) {
            found = 0;
            for (index = 0; index < D_8008FE40; index++) {
                if (i == D_8008FE44[index]) {
                    D_8008FE40--;
                    found = 1;
                    for (j = index; j < D_8008FE40; j++) {
                        D_8008FE44[j] = D_8008FE44[j + 1];
                        D_800E0B90[j] = D_800E0B90[j + 1];
                    }
                }
            }
            if (!found) {
                index = 0;
                while (index < D_8008FE40 && D_8008FE44[index] < i) {
                    index++;
                }
                for (j = D_8008FE40; j > index; j--) {
                    D_8008FE44[j] = D_8008FE44[j - 1];
                    D_800E0B90[j] = D_800E0B90[j - 1];
                }
                D_8008FE44[index] = i;
                if (table != NULL) {
                    D_800E0B90[index] = table[i];
                } else {
                    D_800E0B90[index] = i;
                }
                D_8008FE40++;
                if (D_800E0BA0[i] != NULL) {
                    refresh = 1;
                }
            }
        }
    }
    for (i = 0; i < D_8008FE40; i++) {
        D_800E0C00[i] = i;
        if (D_800E0B8C != 0) {
            index = D_8008FE44[i];
            j = D_800E0B90[i];
            step = 1;
            if (MENU->playerButtons[index] & 8) {
                D_800E0B90[i]++;
                if (D_800E0B90[i] >= 0x16) {
                    D_800E0B90[i] = 0;
                }
            }
            if (MENU->playerButtons[index] & 4) {
                D_800E0B90[i]--;
                step = -1;
                if (D_800E0B90[i] < 0) {
                    D_800E0B90[i] = 0x15;
                }
            }
            while (!((1 << D_800E0B90[i]) & mask)) {
                D_800E0B90[i] += step;
                if (D_800E0B90[i] < 0) {
                    D_800E0B90[i] = 0x15;
                }
                if (D_800E0B90[i] >= 0x16) {
                    D_800E0B90[i] = 0;
                }
            }
            if (j != D_800E0B90[i] || refresh != 0) {
                func_151E7F60(index, D_800E0B90[i]);
            }
        }
    }
    for (i = D_8008FE40; i < 0x10; i++) {
        D_8008FE44[i] = -1;
    }
    if (alpha == 0xFF) {
        if (MENU->buttons & 0x10) {
            D_8008FD74 = 8;
            func_10010F30(0x500, 0x7D00, 0x40, 0, 0);
            D_800E0A96 = mode;
        }
        if (MENU->buttons & 0x20) {
            D_800E0A96 = 0;
            D_8008FE2C = 0;
        }
    }
    MENU->buttons &= 0xFFDF;
}
void func_10010F30(s32, s32, s32, s32, s32);
void func_150432FC(s16, s16);
void func_151E2834(void);
void func_151E4314(void);
extern u8 D_8008FD74;
extern s8 D_8008FDA0;
extern s8 D_8008FE40;
extern s8 D_8008FE44[];
extern s8 D_8008FEE3[];
extern s8 D_800AB74C[][4];
extern u8 D_800AB858[];
extern u8 D_800AB85C[];
extern u8 D_800AB860[];
extern void (*D_800E0A88)(void);
extern u8 D_800E0B94;
extern s8 D_800E0C00[];

void func_151E1214(void) {
    s32 alpha;
    s8 *limits;
    s32 limit;
    s32 i;
    s32 x;

    if (D_800E0A96 != -1) {
        *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFDF;
        alpha = D_800E0A95 - (D_800BE9E4 << 5);
        if (alpha <= 0) {
            D_800E0A95 = 0;
            D_8008FDD4[0x3F] = D_800E0A96;
            D_800E0A96 = -1;
            return;
        }
        D_800E0A95 = alpha;
    } else {
        alpha = D_800E0A95 + (D_800BE9E4 << 5);
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
        D_800E0A95 = alpha;
    }
    func_1504332C(0xFF, 0xFF, 0xFF, alpha);
    limits = D_800AB74C[D_8008FEE3[-D_800AB690[*(s8 *)(D_8008FDD4 + 0x42) * 10 + 1]]];
    limit = *(limits - 1 + D_8008FE40);
    for (i = 0; i < D_8008FE40; i++) {
        if (D_8008FE44[i] >= 0) {
            if (((u16 *)(D_8008FDD4 + 0x22))[D_8008FE44[i]] & 9) {
                D_8008FDA0++;
                if (limit >= D_8008FE40 + D_8008FDA0) {
                    func_10010F30(0x4FF, 0x4650, 0x40, 0, 0);
                }
            }
            if (((u16 *)(D_8008FDD4 + 0x22))[D_8008FE44[i]] & 6) {
                D_8008FDA0--;
                if (D_8008FDA0 >= 0) {
                    func_10010F30(0x4FF, 0x4650, 0x40, 0, 0);
                }
            }
            if (D_8008FDA0 < 0) {
                D_8008FDA0 = 0;
            }
        }
    }
    if (limit < D_8008FE40 + D_8008FDA0) {
        D_8008FDA0 = limit - D_8008FE40;
    }
    limit = D_8008FE40 + D_8008FDA0;
    if (limit < 2) {
        limit = 2;
    }
    D_8008FDA0 = limit - D_8008FE40;
    for (i = D_8008FE40; i < limit; i++) {
        D_8008FE44[i] = -2;
        D_800E0C00[i] = 0;
    }
    for (i = limit; i < 16; i++) D_8008FE44[i] = -1;
    if (alpha == 0xFF && (*(u16 *)(D_8008FDD4 + 0x20) & 0x10)) {
        D_800E0B94 = 7;
        D_8008FD74 = 8;
        func_10010F30(0x500, 0x7D00, 0x40, 0, 0);
        if (D_800AB690[*(s8 *)(D_8008FDD4 + 0x42) * 10 + 2] == -1) {
            D_800E0A88 = func_151E2834;
        } else {
            D_800E0A88 = func_151E4314;
        }
    }
    func_15042D94(0x94, 0x55, 1, D_800AB858, 0x1A);
    x = 0xA1 - D_8008FE40 * 13 - D_8008FDA0 * 10;
    for (i = 0; i < limit; i++) {
        func_150432FC(x, 0x82);
        if (D_8008FE44[i] >= 0) {
            func_15042E3C(D_800AB85C, D_8008FE44[i] + 1);
            x += 0x1A;
        } else {
            func_15042E3C(D_800AB860, 5);
            x += 0x14;
        }
    }
    if (alpha == 0xFF && (*(u16 *)(D_8008FDD4 + 0x20) & 0x20)) {
        D_800E0A96 = 4;
    }
    *(u16 *)(D_8008FDD4 + 0x20) &= 0xFFDF;
}
typedef struct Game20BDA0Teams {
    s8 teams;
    s8 minPlayers;
    s8 maxPlayers;
    s8 teamSize;
    s8 minPlayersLarge;
    s8 maxPlayersLarge;
    s8 teamSizeLarge;
    s8 otherTeamSize;
    s8 colors[4];
} Game20BDA0Teams;

typedef struct Game20BDA0Offsets {
    s8 offsets[4];
} Game20BDA0Offsets;

s32 func_151E24F0(s32 *);
extern Game20BDA0Offsets D_8008FF34;
extern u8 D_800AB62C[];
extern Game20BDA0Teams D_800AB710[];
extern u8 D_800AB864[];
extern u8 D_800AB868[];
extern u8 D_800AB86C[];
extern u8 D_800AB870[];
extern u8 D_800AB874[];
extern u8 D_800AB878[];
extern u8 D_800AB87C[];
extern u8 D_800AB880[];
extern u8 D_800AB884[];
extern u8 D_800AB88C[];
extern u8 D_800AB890[];
extern u8 D_800AB894[];
extern u8 D_800AB898[];
extern s8 D_800E0BB0;
extern s8 D_800E0BB1;
extern s8 D_800E0BC8[];
void func_151E1744(void) {
    s32 alpha;
    s32 i;
    Game20BDA0Teams *entry;
    s8 minPlayers;
    s8 maxPlayers;
    s32 picks[4];
    s32 hasPicks;
    s8 counts[4];
    s32 team;
    s32 value;
    s16 y;
    s16 x;
    s16 xs[4];
    s16 ys[4];
    Game20BDA0Offsets offs;
    s8 maxs[4];
    s8 rows[4];
    s32 sound;
    s8 teamSize;
    s8 other;
    s8 limit;
    s8 range;
    s16 spacing;
    s16 slot;

    sound = 0;
    offs = D_8008FF34;
    if (D_800E0A96 != -1) {
        ((Game20BDA0Menu *)D_8008FDD4)->buttons &= 0xFFDF;
        alpha = D_800E0A95 - (D_800BE9E4 << 5);
        if (alpha <= 0) {
            D_800E0A95 = 0;
            ((Game20BDA0Menu *)D_8008FDD4)->unk_3F = D_800E0A96;
            D_800E0A96 = -1;
            return;
        }
        D_800E0A95 = alpha;
    } else {
        alpha = D_800E0A95 + (D_800BE9E4 << 5);
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
        D_800E0A95 = alpha;
    }
    func_1504332C(0xFF, 0xFF, 0xFF, alpha);
    entry = &D_800AB710[D_800AB690[((Game20BDA0Menu *)D_8008FDD4)->selection * 10 + 1]];
    other = entry->otherTeamSize;
    D_800E0BB0 = entry->teams;
    D_800E0BC8[0] = entry->colors[0];
    D_800E0BC8[1] = entry->colors[1];
    D_800E0BC8[2] = entry->colors[2];
    D_800E0BC8[3] = entry->colors[3];
    if (D_8008FE40 < 3) {
        minPlayers = entry->minPlayers;
        maxPlayers = entry->maxPlayers;
        teamSize = entry->teamSize;
    } else {
        minPlayers = entry->minPlayersLarge;
        maxPlayers = entry->maxPlayersLarge;
        teamSize = entry->teamSizeLarge;
    }
    for (i = 0; i < 4; i++) {
        maxs[i] = teamSize;
        if (other != 0 && i >= 1) {
            maxs[i] = other;
        }
    }
    // RULE-EXCEPTION: loop form, the reference steps the ys pointer before the counts pointer (0x151E192C addiu $v0,$v0,2 ... 0x151E1940 addiu $v1,$v1,1); a for loop with ys[i] scores 145
    i = 0;
    while (i < D_800E0BB0) {
        counts[i] = 0;
        ys[i++] = 0x6E;
    }
    for (i = 0; i < D_8008FE40; i++) {
        counts[D_800E0C00[i]]++;
    }
    for (i = D_8008FE40; i < 16; i++) {
        D_8008FE44[i] = -1;
    }
    for (i = 0; i < D_8008FE40; i++) {
        if (D_8008FE44[i] >= 0) {
            team = D_800E0C00[i];
            if (((Game20BDA0Menu *)D_8008FDD4)->playerButtons[D_8008FE44[i]] & 0xF) {
                sound = 0x4FF;
            }
            if (((Game20BDA0Menu *)D_8008FDD4)->playerButtons[D_8008FE44[i]] & 8) {
                D_800E0C00[i]++;
            }
            if (((Game20BDA0Menu *)D_8008FDD4)->playerButtons[D_8008FE44[i]] & 4) {
                D_800E0C00[i]--;
            }
            if (((Game20BDA0Menu *)D_8008FDD4)->playerButtons[D_8008FE44[i]] & 2) {
                D_8008FDA0++;
            }
            if (((Game20BDA0Menu *)D_8008FDD4)->playerButtons[D_8008FE44[i]] & 1) {
                D_8008FDA0--;
            }
            if (D_8008FDA0 < 0) {
                D_8008FDA0 = 0;
                sound = 0;
            }
            D_800E0C00[i] &= D_800E0BB0 - 1;
            if (counts[D_800E0C00[i]] >= maxs[D_800E0C00[i]]) {
                D_800E0C00[i] = team;
            }
            counts[D_800E0C00[i]]++;
            counts[team]--;
        }
    }
    D_800E0BB1 = 1;
    for (i = 0; i < D_800E0BB0; i++) {
        if (D_800E0BB1 < counts[i]) {
            D_800E0BB1 = counts[i];
        }
    }
    D_800E0BB1 += D_8008FDA0;
    while (D_800E0BB1 * D_800E0BB0 < minPlayers) {
        D_800E0BB1++;
        D_8008FDA0++;
    }
    while (maxPlayers < D_800E0BB1 * D_800E0BB0) {
        D_800E0BB1--;
        D_8008FDA0--;
        if (D_8008FDA0 < 0) {
            D_8008FDA0 = 0;
        }
    }
    if (other != 0 && D_800E0BB1 == 1) {
        other = 1;
    }
    for (i = 0; i < 4; i++) {
        value = D_800E0BB1;
        if (i == 1 && other != 0) {
            value = other;
        }
        rows[i] = value;
    }
    if (D_800E0BB0 == 2) {
        if (((Game20BDA0Menu *)D_8008FDD4)->buttons & 0x40) {
            D_8008FDC4++;
        } else if (((Game20BDA0Menu *)D_8008FDD4)->buttons & 0x80) {
            D_8008FDC4--;
        }
        if (D_8008FE40 >= 3) {
            D_8008FDC4 = 0;
        }
        range = D_800E0BB1;
        if (D_8008FDC4 < -range) {
            D_8008FDC4 = -range;
        } else if (D_8008FDC4 > range) {
            D_8008FDC4 = range;
        } else if (((Game20BDA0Menu *)D_8008FDD4)->buttons & 0xC0) {
            sound = 0x4FF;
        }
        rows[0] += D_8008FDC4;
        rows[1] -= D_8008FDC4;
        for (i = 0; i < 2; i++) {
            limit = (i == 1 && other != 0) ? other : 8;
            if (rows[i] <= 0) {
                rows[i] = 1;
            }
            if (rows[i] > limit) {
                rows[i] = limit;
            }
        }
    }
    spacing = 0x128 / D_800E0BB0;
    x = spacing >> 1;
    slot = D_8008FE40;
    for (i = 0; i < D_800E0BB0; i++) {
        xs[i] = x;
        x += spacing;
        // RULE-EXCEPTION: reuse, value holds the row count here as well (0x151E1DE0 lb $a0 loads rows[i] before counts[i], and its range decides $a0/$v0 at 0x151E1BB4); reading rows[i] in the test scores 390
        value = rows[i];
        while (counts[i] < value) {
            D_8008FE44[slot] = -2;
            D_800E0C00[slot] = i;
            counts[i]++;
            slot++;
        }
    }
    if (alpha == 0xFF) {
        if (((Game20BDA0Menu *)D_8008FDD4)->buttons & 0x10) {
            D_800E0B94 = 7;
            D_800E0A88 = func_151E4314;
            D_8008FD74 = 8;
            sound = 0x500;
        } else if (((Game20BDA0Menu *)D_8008FDD4)->buttons & 0x20) {
            D_800E0A96 = 4;
        }
    }
    ((Game20BDA0Menu *)D_8008FDD4)->buttons &= 0xFFDF;
    func_1504332C(0xFF, 0xFF, 0, alpha);
    func_150432FC(0x94, (D_800E0BB0 == 4) * 32 + 0x78);
    func_15042E3C(D_800AB864, 0x1A);
    for (i = 0; i < D_800E0BB0; i++) {
        x = xs[i];
        // RULE-EXCEPTION: reuse, team holds the colour offset (0x151E1F4C mflo $t0 keeps the product in a coloured register and the frame has no free word for another local); the inline product scores 645
        team = D_800E0BC8[i] * 3;
        func_1504332C((D_800AB62C + team)[0], (D_800AB62C + team)[1], (D_800AB62C + team)[2], alpha);
        func_150432FC(x, 0x50);
        if (D_800E0BC8[i] == 4) {
            func_15042E3C(D_800AB868, 9);
        } else if (D_800E0BC8[i] == 5) {
            func_15042E3C(D_800AB86C, 8);
        } else if (D_800E0BC8[i] == 7) {
            func_15042E3C(D_800AB870, 0xA);
        } else if (D_800E0BC8[i] == 8) {
            func_15042E3C(D_800AB874, 0xB);
        } else if (D_800E0BC8[i] == 9) {
            func_15042E3C(D_800AB878, 0x34);
        } else {
            // RULE-EXCEPTION: reuse, team holds the glyph base (0x151E2038 li $t0,89 uses the same register); the inline form scores 50
            team = D_800E0BC8[i] < 4 ? 0x59 : 0x4C;
            func_15042E3C(D_800AB87C, team + D_800E0BC8[i]);
        }
    }
    hasPicks = func_151E24F0(picks);
    func_1504332C(0xFF, 0xFF, 0xFF, alpha);
    for (i = 0; i < slot; i++) {
        team = D_800E0C00[i];
        if (slot == D_800E0BB0) {
            offs.offsets[team] = 0;
        }
        x = xs[team] + offs.offsets[team];
        y = ys[team];
        offs.offsets[team] = -offs.offsets[team];
        if (offs.offsets[team] < 0) {
            ys[team] += 0x18;
        }
        func_150432FC(x, y);
        if (D_8008FE44[i] >= 0) {
            func_15042E3C(D_800AB880, D_8008FE44[i] + 1);
            if (hasPicks != 0) {
                func_15042E3C(D_800AB884, picks[i] + 1);
            }
        } else {
            func_15042E3C(D_800AB88C, 5);
        }
    }
    if (sound != 0) {
        func_10010F30(sound, (u16)(sound == 0x4FF ? 0x4650 : 0x7D00), 0x40, 0, 0);
    }
    if (D_800E0BB0 == 2) {
        func_15042D94(0x94, 0xB4, 0x81, D_800AB890, 0x3A);
        func_15042D94(0x7B, 0xB4, 0x81, D_800AB894, 0x3B);
        func_15042D94(0xAD, 0xB4, 0x81, D_800AB898, 0x3C);
    }
}
void func_151E530C(void);
void func_151E43DC(void);
extern u8 D_8008FD80;

void func_151E2284(void) {
    D_8008FD80 = 3;
    func_151E530C();
    func_151E43DC();
    D_8008FD80 = 0;
}
extern s8 D_800E0BE0[];
extern u8 *D_8008FDD4;
extern s8 D_800AB690[];
extern s8 *D_80082BBC;
void func_151DD9E4();

typedef struct Game20BDA0Profile {
    u8 unk_0;
    s8 unk_1;
    s8 unk_2;
    u8 unk_3;
    u8 unk_4;
    u8 unk_5;
    u8 unk_6;
    u8 unk_7;
    u8 unk_8;
    u8 unk_9;
} Game20BDA0Profile;

void func_151E22BC(void) {
    Game20BDA0Profile *record;
    s32 index;

    index = D_800AB690[*(s8 *)(D_8008FDD4 + 0x42) * 10];
    record = (Game20BDA0Profile *)(D_80082BBC + index * 10);
    if (record->unk_3 >= 5) {
        record->unk_3 = 4;
    }
    // RULE-EXCEPTION: always-false test, unk_3 is unsigned but the reference tests its sign (0x151E2308 lbu $v1,0x3($v0); 0x151E2320 bgezl $v1; 0x151E2328 sb $zero,0x3($v0))
    if (record->unk_3 < 0) {
        record->unk_3 = 0;
    }
    if (record->unk_1 <= 0) {
        record->unk_1 = 1;
    }
    D_800E0BE0[2] = record->unk_1;
    D_800E0BE0[3] = record->unk_2;
    D_800E0BE0[0xB] = 0;
    D_800E0BE0[0x10] = record->unk_3;
    D_800E0BE0[0x11] = record->unk_4;
    switch (index) {
        case 0:
            D_800E0BE0[4] = record->unk_5;
            break;
        case 1:
        case 2:
            D_800E0BE0[0xD] = record->unk_5;
            D_800E0BE0[0xE] = record->unk_6;
            break;
        case 7:
            D_800E0BE0[0x12] = record->unk_5;
            break;
        case 5:
            D_800E0BE0[0x11] = 0;
            D_800E0BE0[0x12] = record->unk_5;
            break;
        case 8:
        case 9:
            D_800E0BE0[7] = record->unk_5;
            D_800E0BE0[0x13] = record->unk_6;
            D_800E0BE0[0x11] = 1;
            D_800E0BE0[3] = 2;
            break;
        default:
            break;
    }
    D_800E0BE0[0x16] = record->unk_8;
    D_800E0BE0[6] = record->unk_9;
    func_151DD9E4();
}
extern s8 D_800E0BE0[];
extern u8 *D_8008FDD4;
extern s8 D_800AB690[];
extern s8 *D_80082BBC;
/* Unprototyped: the raw call passes D_800E0BE0, which the callee ignores. */
void func_150076A0();

void func_151E2404(void) {
    s8 *record;
    s32 index;

    index = D_800AB690[*(s8 *)(D_8008FDD4 + 0x42) * 10];
    record = D_80082BBC + (index * 10);
    record[0] = 0;
    record[1] = D_800E0BE0[2];
    record[2] = D_800E0BE0[3];
    record[3] = D_800E0BE0[0x10];
    record[4] = D_800E0BE0[0x11];
    switch (index) {
        case 0:
            record[5] = D_800E0BE0[4];
            break;
        case 1:
        case 2:
            record[5] = D_800E0BE0[0xD];
            record[6] = D_800E0BE0[0xE];
            break;
        case 5:
        case 7:
            record[5] = D_800E0BE0[0x12];
            break;
        case 8:
        case 9:
            record[5] = D_800E0BE0[7];
            record[6] = D_800E0BE0[0x13];
            break;
    }
    record[8] = D_800E0BE0[0x16];
    record[9] = D_800E0BE0[6];
    func_150076A0(D_800E0BE0);
}
