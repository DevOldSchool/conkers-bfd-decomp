#include "types.h"
#include <PR/os_cont.h>
#include <PR/os_pi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_20B0D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_reconciled_empty_stub_splits.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151E6C1C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game20B0D0Menu {
    u8 unk_00[0x3F];
    s8 unk_3F;
} Game20B0D0Menu;

void func_10022D10(void *, s32);
void func_10023D20(void *, s32);
s32 func_10023440(OSMesgQueue *, OSMesg *, s32);
s32 func_10024920(OSIoMesg *, s32, s32, u32, void *, u32, OSMesgQueue *);
void func_10010F30(s32, s32, s32, s32, s32);
void func_150432FC(s16, s16);
s32 func_1517EFDC(void);
s32 func_151DDB94(s32);
void func_151DDBA0(void);
void func_151E2834(void);
extern OSIoMesg D_800388E0;
extern OSMesgQueue D_80038908;
extern s32 D_80082FA0;
extern s8 D_80087270[];
extern u8 D_8008FD74;
extern s32 D_8008FD78;
extern s8 D_8008FD98;
extern s8 D_8008FD9C;
extern s8 D_8008FDA8;
extern u8 D_8008FDB8;
extern s16 D_8008FDCC;
extern u8 *D_8008FDD4;
extern s8 D_8008FE2C;
extern s8 D_8008FEEC;
extern u8 D_800AB7D4[];
extern u8 D_800AB7DC[];
extern u8 D_800AB7E0[];
extern u8 D_800AB7E4[];
extern u8 D_800AB7E8[];
extern u8 D_800AB7EC[];
extern u8 D_800AB7F0[];
extern u8 D_800AB7F4[];
extern u8 D_800AB7F8[];
extern u8 D_800AB7FC[];
extern s32 D_800BE3E8;
extern u8 D_800BE616;
extern OSContPad D_800BE918[];
extern u16 D_800BE930[];
extern s32 D_800BE9E4;
extern s32 D_800BE9F0;
extern s32 D_800BEA08;
extern u8 D_800BEAC0;
extern u8 D_800BEAC1;
extern u8 D_800BEAC3;
extern u8 D_800C35E8;
extern u8 D_800C35EA;
extern u8 D_800C3683;
extern u16 D_800D18A0;
extern s32 D_800D2E48;
extern s8 D_800E0A85;
extern void (*D_800E0A88)(void);
extern u8 D_800E0A98;
extern s8 D_800E0A99;
extern u8 D_800E0B94;
extern u8 D_800E0B96;
extern s16 D_800E0B9A;
extern s8 D_800E0BE3;

/* This unit's .data runs from 0x8008FEF0 to 0x8008FFC0. game_unit_data.md records
 * the evidence. Most of it is defined just before the functions that use it. */
s8 D_8008FEF0 = 0;

void func_151DDC20(void) {
    static s8 D_8008FEF4 = 0;
    s8 stickX;
    s8 stickY;
    u8 blocked;
    u8 single;
    s32 i;
    s32 offset;
    s32 count;
    s32 sound;
    s32 y;
    OSContPad *pad;
    s32 seconds;
    s32 x;
    u32 buf[8];
    s32 addr;
    u8 player;

    D_800E0B96 = 0;
    sound = 0;
    blocked = 0;
    single = D_8008FDB8;
    if (D_800BE9F0 == 0x22) {
        single = 1;
    }
    if ((D_800C35EA != 1) || (D_800BE9F0 != 0x18) || (D_800C35E8 != 1)) {
        if (func_1517EFDC() != 0) {
            blocked = 1;
        }
    }
    if ((D_800C35EA == 1) && (D_800C3683 != 0)) {
        blocked = 1;
    }
    if (D_8008FEEC > 0) {
        D_8008FEEC--;
    }
    if ((D_800BEAC0 == 0) && (D_800BEAC1 == 0) && (blocked == 0) && (D_8008FEEC == 0)) {
        for (i = 0; (D_80082FA0 >= i) && (D_800BEAC1 == 0); i++) {
            if ((D_800BE930[i] & 0x1000) && !(D_800D18A0 & (1 << i))) {
                D_800BEAC1 = 1;
                D_800BEAC3 = 1;
                D_800E0A98 = i;
                D_8008FE2C = 0;
                D_8008FEF4 = D_800BE918[i].stick_y;
                D_8008FEEC = 10;
            }
        }
    }
    if ((D_800BEAC0 == 0) && (D_800D2E48 != 0xC7)) {
        D_800E0A99 += D_800BE9E4;
        if (D_800E0A99 >= 60) {
            D_800E0A99 -= 60;
            D_800BE3E8++;
        }
    }
    if ((D_800BE616 != 0) && (D_800BEAC1 == 0) && (D_800E0BE3 >= 3)) {
        x = 0xC6;
        // One source line: the ROM schedules 0x151DDE84 before the branch at 0x151DDE90; split over lines it scores 120.
        if (D_80082FA0 > 0) { x = 0x64; }
        if (D_8008FD78 > 0) {
            D_8008FD78 -= D_800BEA08;
        } else {
            D_8008FD78 = 0;
        }
        seconds = D_8008FD78 / 60;
        func_1504332C(0xFF, 0xFF, 0xFF, 0xFF);
        func_15042D94(0x87, x, 0x80, D_800AB7D4, seconds / 60, seconds % 60);
    }
    if (D_8008FEF0 > 0) {
        D_8008FEF0--;
        if (D_8008FEF0 < 2) {
            D_800BEAC1 = 0;
        }
    } else if (D_800BEAC0 != 0) {
        if (D_800BE616 != 0) {
            offset = -0x24;
            count = 3;
        } else {
            offset = 5;
            count = 2;
        }
        player = D_800E0A98;
        D_800E0B9A = D_800BE930[player];
        if (D_8008FEEC != 0) {
            D_800E0B9A = 0;
        }
        // RULE-EXCEPTION: unneeded pointer local (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows
        // only its size, an untouched home at 0x7C-0x83(sp) between seconds (0x78) and sound (0x84) in the 0x98 frame.
        // An unused declaration also scores 0; without it the frame is 0x90 and the score 303.
        pad = &D_800BE918[player];
        stickX = pad->stick_x;
        stickY = pad->stick_y;
        if (D_8008FE2C < count) {
            if (((D_8008FEF4 < 0x1F) && (stickX >= 0x1F)) || ((D_8008FEF4 >= -0x1E) && (stickX < -0x1E))) {
                if (D_8008FE2C == 2) {
                    D_8008FE2C = 0;
                } else {
                    D_8008FE2C = 1 - D_8008FE2C;
                }
                sound = 0x62D;
            }
            if ((D_8008FE2C != 0) && (count == 3) &&
                (((D_800E0A85 >= -0x1E) && (stickY < -0x1E)) || ((D_800E0A85 < 0x1F) && (stickY >= 0x1F)))) {
                sound = 0x62D;
                if (D_8008FE2C == 2) {
                    D_8008FE2C = 1;
                } else {
                    D_8008FE2C = 2;
                }
            }
        } else if (((D_8008FEF4 >= -0x1E) && (stickX < -0x1E)) || ((D_8008FEF4 < 0x1F) && (stickX >= 0x1F))) {
            D_8008FD98 = 1 - D_8008FD98;
            sound = 0x62D;
        }
        D_8008FEF4 = stickX;
        D_800E0A85 = stickY;
        func_1504332C(0xFF, 0xFF, 0xFF, D_8008FDCC);
        y = offset + 0x73;
        // RULE-EXCEPTION: mask without effect on a u8 (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM has
        // no andi; the lbu at 0x151DE188 takes $t9 instead of $t7, so one more temporary was used before it.
        // The mask value is a guess (0x1FF and 0xFFFF also score 0); without it 760.
        if (single & 0xFF) {
            D_8008FE2C = 0;
            func_15042D94(0x94, y, 1, D_800AB7DC, 0xD);
        } else {
            func_15042D94(0x94, y, 1, D_800AB7E0, 0x1A);
            if (D_8008FE2C < count) {
                func_15042D94(0xD5, y, 1, D_800AB7E4, (D_8008FE2C == 0) + 0xC);
            }
            func_150432FC(0x94, offset + 0x55);
            if (count == D_8008FE2C) {
                func_15042E3C(D_800AB7E8, 0x32);
            } else if (count < D_8008FE2C) {
                func_15042E3C(D_800AB7EC, 0x33);
            }
        }
        func_150432FC(0x53, y);
        if (D_8008FE2C < count) {
            if (!single) {
                // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): i holds the
                // pad index, then the menu row; the ROM keeps the row in $v0 with the loop counter's home 0x90(sp)
                // (sw 0x151DE324, lw 0x151DE348). A separate local takes $s0 and scores 535.
                i = 1;
                if (count == 3) {
                    func_150432FC(0x53, offset + 0x63);
                    func_15042E3C(D_800AB7F0, (D_8008FE2C == 1) + 0x21);
                    i = 2;
                    func_150432FC(0x53, offset + 0x82);
                }
                func_15042E3C(D_800AB7F4, (i == D_8008FE2C) + 0xE);
            }
            if (D_800E0B9A & 0x1000) {
                D_8008FEF0 = 5;
                D_8008FEEC = 10;
            } else if ((D_8008FE2C == 0) || (D_800E0B9A & 0x4000)) {
                if (D_800E0B9A & 0xC000) {
                    D_8008FEF0 = 5;
                    D_8008FEEC = 10;
                }
            } else if (D_800E0B9A & 0x8000) {
                D_8008FD98 = 0;
                D_8008FE2C = D_8008FE2C + count - 1;
                if (count == 2) {
                    D_8008FE2C++;
                }
                sound = 0x500;
            }
        } else {
            func_15042D94(0x6C, y, 1, D_800AB7F8, D_8008FD98 + 0x1F);
            func_15042D94(0xBC, y, 1, D_800AB7FC, 0x1E - D_8008FD98);
            if (D_800E0B9A & 0x8000) {
                if (D_8008FD98 != 0) {
                    D_800E0B94 = 7;
                    D_800E0A88 = func_151DDBA0;
                    D_8008FD74 = 8;
                    if (D_800BE616 != 0) {
                        ((Game20B0D0Menu *)D_8008FDD4)->unk_3F = 4;
                        if (count == D_8008FE2C) {
                            D_8008FD9C = 1;
                            D_800E0A88 = func_151E2834;
                        }
                    } else if (D_8008FDA8 >= 0) {
                        func_15007718(D_8008FDA8);
                    }
                    D_8008FE2C = 0;
                    D_80087270[0] = 0;
                } else {
                    u32 *p = buf;

                    while ((u32)p & 0xF) {
                        p++;
                    }
                    addr = func_151DDB94(-0xF81);
                    func_10023D20(p, 0x10);
                    func_10024920(&D_800388E0, 0, 0, addr, p, 0x10, &D_80038908);
                    func_10023440(&D_80038908, NULL, 1);
                    func_10022D10(p, 0x10);
                    p[0] -= 0x3E0EF0F0;
                    p[1] -= 0x3E0EF0F0;
                    if ((p[0] != 0x3050A14A) || (p[1] != 0xBCFCF506)) {
                        func_10024920(&D_800388E0, 0, 0, func_150ADA20() & 0xFFFF,
                                      (void *)((func_150ADA20() & 0xFFFFE) + 0x80300000), 0x100, &D_80038908);
                        func_10023440(&D_80038908, NULL, 1);
                    }
                    D_8008FE2C -= 2;
                }
                sound = 0x500;
            } else if (D_800E0B9A & 0x4000) {
                D_8008FE2C -= 2;
            }
        }
        if (sound != 0) {
            func_10010F30(sound, 0x5DC0, 0x40, 0, 0);
        }
    }
}
void func_151DE6CC(void) {

}
void func_1501C730(s32, s32, s32, s32, s32);
void func_151E530C(void);
extern s32 D_80000300;
extern u8 D_800CC2D0[];
extern s32 D_800E0A90;
extern s16 D_800E0B9A;
extern s8 D_8008FE28;
extern u8 D_800E0B94;
extern u8 D_800D2E40;
extern u8 D_800E0B96;

void func_151DE6D4(void) {
    s32 var_v0;

    func_151E530C();
    *(s32 *)(D_800CC2D0 + 0x25C) |= 0x200;
    *(f32 *)(D_800CC2D0 + 0x18) = 1000.0f;
    if (D_80000300 == 0) {
        D_800E0A90 = 0;
    }
    var_v0 = D_800E0A90;
    if ((var_v0 >= 0x14B) && (D_800E0B9A & 0x8000)) {
        if (var_v0 < 0x1E0) {
            D_800E0A90 = 0x1E0;
            var_v0 = D_800E0A90;
        }
        if ((var_v0 >= 0x259) && (var_v0 < 0x2D0)) {
            D_800E0A90 = 0x2D0;
            var_v0 = D_800E0A90;
        }
    }
    if (var_v0 >= 0x349) {
        D_8008FE28 = 2;
        D_800E0B94 = 1;
        D_800D2E40 = 0;
        func_1501C730(6, 0x21, 0, 0, 1);
        D_800E0B96 = 0xFF;
    }
}
extern s32 D_800E0A90;
extern u8 D_800E0B97;
extern u8 D_800E0B98;
extern u8 D_800E0A8C;
extern s8 D_8008FE28;
void func_151DE85C(void);

void func_151DE7D4(void) {
    D_800E0A90 = 0;
    D_800E0B97 = 0;
    D_800E0B98 = 0;
    D_800E0A8C = 0;
    D_8008FE28 = 2;
    func_151DE85C();
}
void func_1500764C(void);
extern u8 D_8008FD74;
extern s8 D_8008FE30;
extern u8 D_800E0B96;

void func_151DE81C(void) {
    D_8008FD74 = 4;
    D_800E0B96 = 0;
    if (D_8008FE30 == 0) {
        func_1500764C();
    }
}
/* Call context: func_1501C730: unique active project prototype */
void func_1501C730(s32, s32, s32, s32, s32);
extern u8 D_8008FD80;
extern u8 D_8008FDA4;
extern u8 *D_8008FDD4;
extern u8 D_800D2E40;
extern u8 D_800E0B94;

void func_151DE85C(void) {
    D_800D2E40 = 0;
    func_1501C730(6, 0x1D, 0, 0, 1);
    D_800E0B94 = 3;
    D_8008FD80 = 1;
    D_8008FE28 = 2;
    D_8008FDA4 = 0;
    *(s8 *)((u8 *)D_8008FDD4 + 0x3E) = 0;
    *(s8 *)((u8 *)D_8008FDD4 + 0x2B) = 5;
    *(s8 *)((u8 *)D_8008FDD4 + 0x2C) = (s8) *(s8 *)((u8 *)D_8008FDD4 + 0x2B);
}
void func_151DE8E8(void) {

}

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
typedef struct Game20F9A0Body {
    u8 unk_00[0x18];
    f32 unk_18;
    u8 unk_1C[0x240];
    s32 unk_25C;
} Game20F9A0Body;

typedef struct Game20F9A0Player {
    u8 unk_00[0x2C];
    s32 unk_2C;
    u8 unk_30[0x16C];
    f32 unk_19C;
    f32 unk_1A0;
    f32 unk_1A4;
    f32 unk_1A8;
    u8 unk_1AC[0xF8];
    f32 target[3];
    u8 unk_2B0[0xC];
    f32 lastTarget[3];
    u8 unk_2C8[0x30];
    f32 eye[3];
    u8 unk_304[0x8C];
    f32 unk_390;
    u8 unk_394[0x3C];
    Game20F9A0Body *body;
    u8 unk_3D4[0x5CC];
} Game20F9A0Player;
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
extern OSContPad D_800BE918[];
extern u16 D_800BE930[];
extern s32 D_800BE9E4;
extern s32 D_800BE9F0;
extern u8 D_800C35EA;
extern Game20F9A0Player *D_800DBFF0;
extern s32 D_800E0A90;
extern u8 D_800E0A94;
extern u8 D_800E0A95;
extern s8 D_800E0A96;
extern u8 D_800E0B96;
extern u8 **D_800E0BD8;
extern s8 D_800E0C00[];

s8 D_8008FEF8 = 0;

#define MENU ((Game20BDA0Menu *)D_8008FDD4)

void func_151DE8F0(void) {
    static s16 D_8008FEFC = 0xF0;
    s32 i;
    s32 j;

    if (D_8008FDA4 < 5) {
        s32 state = D_8008FDA4;

        if (state == 0) {
            func_151EDF4C();
            func_15007778();
            func_151E7DC0();
            func_151E81EC();
        }
        if (D_8008FDA4 < 4) {
            func_150076BC(D_8008FDA4);
        } else {
            func_15007684();
        }
        D_8008FDA4++;
        // RULE-EXCEPTION: goto (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM jumps from here past the
        // D_8008FE30 test (b at 0x151DE974) and leaves the delay slot of the branch at 0x151DE904 empty.
        // Without it (else if) that slot is filled and the score is 1575.
        goto loaded;
    }
    if (D_8008FE30 == 0) {
        func_1500764C();
    }
loaded:
    if (D_8008FD80 != 0) {
        D_800DBFF0->unk_2C = 0x80000;
        func_1501D348(D_800BE9F0, 1, 0, 0, 0);
        D_8008FD80 = 0;
        return;
    }
    if (D_8008FD70 != 0) {
        for (j = D_8008FD70; j < 16 - D_8008FD70; j++) {
            i = j + D_8008FD70;
            D_8008FE44[j] = D_8008FE44[i];
            D_800E0C00[j] = D_800E0C00[i];
        }
        D_8008FD70 = 0;
    }
    if (D_8008FDA4 >= 5) {
        func_151E530C();
    }
    // The ROM ends this loop on equality (li $at, 4 at 0x151DED9C, then bne); i < 4 gives slti and scores 430.
    for (i = 0; i != 4; i++) {
        s32 mask = 1 << i;

        MENU->playerButtons[i] = 0;
        if (D_800E0B96 == 0) {
            if (MENU->stickY[i] >= -0x31 && D_800BE918[i].stick_y < -0x31) {
                MENU->playerButtons[i] |= 2;
            }
            if (MENU->stickY[i] < 0x32 && D_800BE918[i].stick_y >= 0x32) {
                MENU->playerButtons[i] |= 1;
            }
            if (MENU->stickX[i] >= -0x31 && D_800BE918[i].stick_x < -0x31) {
                MENU->playerButtons[i] |= 4;
            }
            if (MENU->stickX[i] < 0x32 && D_800BE918[i].stick_x >= 0x32) {
                MENU->playerButtons[i] |= 8;
            }
            if (D_800BE930[i] & 0x1000) {
                MENU->playerButtons[i] |= 0x10;
            }
            if (D_800BE930[i] & 0x8000) {
                MENU->playerButtons[i] |= 0x10;
            }
            if (D_800BE930[i] & 0x4000) {
                MENU->playerButtons[i] |= 0x20;
            }
            if (D_800BE930[i] & 2) {
                MENU->playerButtons[i] |= 0x40;
            }
            if (D_800BE930[i] & 1) {
                MENU->playerButtons[i] |= 0x80;
            }
            MENU->stickY[i] = D_800BE918[i].stick_y;
            MENU->stickX[i] = D_800BE918[i].stick_x;
        } else {
            MENU->stickX[i] = 0;
            MENU->stickY[i] = 0;
        }
        if (MENU->stickX[i] >= -0x31 && MENU->stickX[i] < 0x32) {
            MENU->holdX[i] = 0;
            D_8008FDDC &= ~mask;
        } else if (!(D_8008FDDC & mask)) {
            MENU->holdX[i] += D_800BE9E4;
            if (MENU->holdX[i] >= 0x33) {
                MENU->holdX[i] = 0x28;
                MENU->stickX[i] = 0;
            }
        }
        if (MENU->stickY[i] >= -0x31 && MENU->stickY[i] < 0x32) {
            MENU->holdY[i] = 0;
        } else {
            MENU->holdY[i] += D_800BE9E4;
            if (MENU->holdY[i] >= 0x33) {
                MENU->holdY[i] = 0x28;
                MENU->stickY[i] = 0;
            }
        }
    }
    MENU->buttons = MENU->playerButtons[0];
    if (D_800C35EA == 1) {
        D_8008FE24 = 0;
        if (D_800E0A90 < 0x546 && D_800BE930[0] != 0) {
            D_8008FD84 = 1;
        }
    } else {
        if (D_8008FEFC > 0) {
            D_8008FEFC -= D_800BE9E4;
            if (D_8008FEFC >= 0x3D) {
                s32 alpha;

                if (D_8008FEFC >= 0xB5) {
                    alpha = 0xFF - ((D_8008FEFC - 0xB4) << 3);
                    if (alpha < 0) {
                        alpha = 0;
                    }
                } else {
                    alpha = (D_8008FEFC - 0x3C) << 3;
                    if (alpha >= 0x100) {
                        alpha = 0xFF;
                    }
                    if (alpha == 0xFF && D_8008FEFC >= 0x79) {
                        D_8008FEFC = 0x8C;
                    }
                    if (MENU->buttons & 0x10) {
                        D_8008FEFC = 0x78;
                    }
                }
                func_1504332C(0xFF, 0x32, 0x32, alpha - (alpha >> 2));
                func_15042D94(0x94, 0xC0, 0x81, D_800E0BD8[0x8F]);
            }
        }
        D_800DBFF0->unk_2C = 0x80000;
        func_1000E7A0(4, MENU->mode);
        if (D_8008FDD4 != NULL && D_8008FDA4 >= 5) {
            MENU->unk_40 = MENU->unk_3F;
            {
                s32 value;

                value = (MENU->fade - 0.5f) * 512.0f;
                if (value < 0) {
                    value = 0;
                } else if (value >= 0x100) {
                    value = 0xFF;
                }
                D_800E0A94 = value;
            }
            // RULE-EXCEPTION: second spelling of 0.5f (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM loads the
            // constant again (lui 0x3F00 at 0x151DEFAC) after its use at 0x151DEF58; the source spelling is a guess.
            // Without it (0.5f in both places) one register holds it and the score is 880.
            if (MENU->fade >= .5f) {
                if (MENU->fade < 1.0f) {
                    MENU->buttons &= 0xFFEF;
                }
                switch (MENU->mode) {
                    case 0:
                        if (MENU->page != 1) {
                            D_8008FEF8 = 0;
                        }
                        switch (MENU->page) {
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
                        switch (MENU->unk_3F) {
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
            } else {
                D_800E0A96 = -1;
                D_800E0A95 = 0xFF;
                MENU->unk_3F = 0;
                MENU->cursor = 0;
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
void func_151E3344(s32, s32, s32, u8, s8);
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
void func_10010F30(s32, s32, s32, s32, s32);
u8 func_1509CF28(s32, s32 *);
void func_1509D054(void);
void func_151E30C4(void);
extern s8 D_8008FDB0;
extern s8 D_800AB804[];
extern u8 D_800AB810[];
extern u8 D_800BE3DE;
extern s8 D_800BE91B;
extern u8 **D_800E0B88;
extern u8 D_8008FD74;
extern void (*D_800E0A88)(void);
extern u8 D_800E0B94;
extern s32 D_800E9D00;

/* Page and selected entry; func_151E30C4 reads both. */
s8 D_8008FF00 = 0;
u8 D_8008FF04 = 0;

void func_151DF574(void) {
    s32 pulse;
    s32 retry;
    s32 i;
    s32 j;
    s32 mask;
    s32 count;
    s32 firstName;
    s32 alpha;
    s32 y;
    s32 height;
    s32 glow;
    s32 opacity;
    s32 colorIndex;
    s32 red;
    s32 sound;
    s8 previous;
    s8 row;
    u8 loaded;
    s32 green;
    s32 blue;
    s32 fade;
    s8 list[24];
    static u8 D_8008FF08[27] = {
        0xD0, 0x3A, 0xFF, 0x70, 0xB0, 0x31, 0xFF, 0x29, 0x16, 0xFF, 0xD9, 0x00, 0xD1, 0x64,
        0x00, 0xFF, 0x80, 0x00, 0x98, 0x83, 0x95, 0x29, 0xA6, 0x60, 0xFF, 0xD9, 0x00,
    };
    static s8 D_8008FF24 = 0;
    static s8 D_8008FF28 = -1;
    static s8 D_8008FF2C = 1;
    static u8 D_8008FF30 = 0;

    sound = 0;
    fade = D_800E0A94;
    do {
        previous = D_8008FF00;
        retry = 0;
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
            firstName = 1;
            for (i = 0, mask = 0, count = 0; i < D_8008FF00; i++) {
                firstName += D_800AB804[i];
            }
            if (D_800E9D00 & 0x8000) {
                mask = -1;
            }
            if (D_8008FF00 == 8 && (D_800E9D00 & 2)) {
                mask |= 1;
            }
            if (D_8008FF00 == 7 && (D_800E9D00 & 4)) {
                mask |= 1;
            }
            if (D_8008FF00 == 6 && (D_800E9D00 & 0x1000)) {
                mask |= 1;
            }
            if (D_8008FF00 == 5 && (D_800E9D00 & 0x4000)) {
                mask |= 1;
            }
            if (D_8008FF00 == 4 && (D_800E9D00 & 0x1000000)) {
                mask |= 1;
            }
            if (D_8008FF00 == 3 && (D_800E9D00 & 0x2000000)) {
                mask |= 1;
            }
            if (D_8008FF00 == 2 && (D_800E9D00 & 0x4000000)) {
                mask |= 1;
            }
            loaded = func_1509CF28(D_8008FF00, &i);
            if (D_8008FF00 == 0) {
                mask |= 1;
            }
            if (loaded != 0) {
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
            retry = 1;
        }
    } while (retry != 0);
    if (D_800E0A96 > 0) {
        alpha = D_800E0A95 - (D_800BE9E4 << 5);
        if (alpha <= 0) {
            alpha = 0;
            if (D_800E0A96 == 3) {
                D_8008FF00--;
                if (D_8008FF00 < 0) {
                    D_8008FF00 = 8;
                }
                D_8008FF2C = -1;
            } else {
                D_8008FF00++;
                if (D_8008FF00 >= 9) {
                    D_8008FF00 = 0;
                }
                D_8008FF2C = 1;
            }
            D_800E0A96 = -1;
        }
    } else {
        alpha = D_800E0A95 + (D_800BE9E4 << 5);
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
    }
    D_800E0A95 = alpha;
    alpha = (alpha * fade) >> 8;
    if (alpha >= 0xFE) {
        alpha = 0xFF;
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
            D_8008FF24 = -10;
            sound = 0x4FF;
        } else if (D_800BE91B >= 0x32) {
            D_8008FF28 = D_8008FDB0;
            D_8008FDB0--;
            D_8008FF24 = 10;
            sound = 0x4FF;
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
    func_1504332C(0xFF, 0xFF, 0xFF, alpha);
    func_15042D94(0x94, 0x4D, 0x81, D_800AB810, D_8008FF00 + 0x42);
    j = 0;
    for (i = 0; i < count; i++) {
        while (!((1 << j) & mask)) {
            j++;
        }
        list[i] = j++;
    }
    /* The ROM adds the page twice (addu at 0x151DFB60 and 0x151DFB70); `* 3` compiles to a shift. */
    colorIndex = D_8008FF00 + D_8008FF00 + D_8008FF00;
    func_1504332C(0xFF, 0, 0, alpha);
    if (count < 6) {
        y = 0x2F;
        height = count * 11;
    } else {
        y = 0x45 - D_8008FDB0 * 11 - D_8008FF24;
        height = 0x37;
        if (y >= 0x30) {
            y = 0x2F;
        }
    }
    row = -1;
    i = count - 3;
    for (j = -3; j < count + 3; j++) {
        glow = D_8008FF24 * 12;
        if (glow < 0) {
            glow = -glow;
        }
        if (i == D_8008FDB0) {
            glow = 0xFF - glow;
            if (glow == 0xFF) {
                pulse = (D_8008FF30 * 2) & 0x7F;
                if (pulse >= 0x40) {
                    pulse = 0x7F - pulse;
                }
                glow = pulse + 0xC0;
                D_8008FF30 += D_800BE9E4;
            } else {
                D_8008FF30 = 0x1F;
            }
        } else if (D_8008FF28 == i) {
            glow += 0x80;
        } else {
            glow = 0x80;
        }
        if (i == D_8008FDB0) {
            D_8008FF04 = list[i];
        }
        if (y < 0x50) {
            opacity = (y - 70) * 25;
        } else if (height + 0x46 < y && y < height + 0x50) {
            opacity = (10 - (y - height - 70)) * 25;
        } else {
            opacity = 0xFF;
        }
        if (opacity < 0) {
            opacity = 0;
        }
        if (opacity >= 0xFA) {
            opacity = 0xFF;
        }
        if (opacity > alpha) {
            opacity = alpha;
        }
        red = (D_8008FF08[colorIndex] * glow) >> 8;
        green = (D_8008FF08[colorIndex + 1] * glow) >> 8;
        blue = (D_8008FF08[colorIndex + 2] * glow) >> 8;
        func_1504332C(red, green, blue, opacity);
        if (y >= 0x46 && y < height + 0x50 && row == 0) {
            func_15042D94(0x94, y + 0xF, 0x81, D_800E0B88[firstName + list[i]]);
        }
        y += 11;
        i++;
        if (i >= count) {
            row++;
            i = 0;
        }
    }
    if (D_800E0A95 == 0xFF) {
        if (((Game20BDA0Menu *)D_8008FDD4)->buttons & 4) {
            D_800E0A96 = 1;
            sound = 0x4FF;
        } else if (((Game20BDA0Menu *)D_8008FDD4)->buttons & 8) {
            D_800E0A96 = 2;
            sound = 0x4FF;
        }
        if ((((Game20BDA0Menu *)D_8008FDD4)->buttons & 0x10) && D_8008FF04 != 0xFF) {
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
s8 D_800E0BE0[23];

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
    func_151E3344(sp24, 1, 0, var_v1, 0);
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
typedef struct Game20F9A0Actor {
    s32 unk_00;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06[0x62];
    u8 unk_68;
    u8 unk_69[0xBB];
    u8 unk_124;
    u8 unk_125[3];
    u8 unk_128;
    u8 unk_129[0x23];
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

Game20F9A0Actor *D_800E0BA0[4];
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
                    func_15060F28((u8 *)D_800E0BA0[i], 1);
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
Game20BDA0Offsets D_8008FF34 = { { -12, -12, -12, -12 } };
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

extern u8 *D_8008FDD4;
extern s8 D_8008FE44[];
extern u8 D_8008FE48[];
extern s8 D_800AB694[];
extern u8 D_800BE740;
extern s8 D_800E0BCE[];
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
    f32 turn;
    f32 turnSpeed;
    f32 travel;
    f32 travelSpeed;
    f32 sway;
    f32 swayDir[3];
    u16 unk_20;
    u8 unk_22[8];
    s8 route;
    s8 stop;
    s8 unk_2C;
    s8 unk_2D;
    u8 unk_2E[0x10];
    s8 unk_3E;
    s8 unk_3F;
    u8 unk_40[2];
    s8 unk_42;
    s8 unk_43;
    s8 unk_44;
    u8 unk_45;
    s16 unk_46[0x10];
    u8 unk_66[0x30];
} Game20F9A0MenuState;
extern Game20F9A0SpawnConfig D_800AB57C[];
extern Game20BDA0Entry D_800AB68C[];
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
extern u8 D_800BEAC0;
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
extern s16 D_800E0AD0[4];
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
    Game20BDA0Entry *mode;
    s32 used;

    mode = &D_800AB68C[((Game20F9A0MenuState *)D_8008FDD4)->unk_42];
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
    value = mode->unk2;
    D_8008FDC8 = mode->team < 0;
    flags = D_800AB754[mode->unk4];
    D_8008FDC0 = D_800AB77C[mode->unk4];
    D_8008FDBC = D_800AB790[mode->unk4] | 1;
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
    if (mode->unk8 == 8) {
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
    if (mode->unk8 != 8) {
        if (D_800E0B8C != 0) {
            for (i = 0; D_8008FE44[i] >= 0 && i != 4; i++) {
                D_80087270[i] = D_800AB57C[D_800E0B90[i]].appearance;
            }
            count = i;
        } else {
            count = 0;
        }
        for (i = count; i < 16; i++) {
            D_80087270[i] = mode->unk8;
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
            if (D_800E0C00[i] != 0 && mode->unk8 == 4) {
                D_80087270[i] = 3;
            } else if (D_8008FE44[i] < -1 && mode->unk8 == 0xB) {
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
u8 func_1509CF28(s32, s32 *);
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
f32 func_15047D60(f32);
f32 func_150497E0(f32 *, s32, f32);
extern s8 D_8008FE6C[23];
extern s8 D_8008FE84[23];
extern s8 D_800AB64C[];
extern s16 D_800E0A82;
extern s8 D_800E0A84;

/* Draws the option menu as a carousel (curved) or a list, then applies the pad input to the selected option. */
void func_151E3344(s32 mask, s32 curved, s32 arg2, u8 alpha, s8 fade) {
    s32 i;
    s32 count;
    s32 x;
    s32 y;
    s32 row;
    s32 half;
    s32 rows;
    s32 spacing;
    s32 pos;
    s32 cursor; // offset into the option table, then the selected option
    s32 index;
    s32 forward;
    s32 value;
    s32 next;
    s32 type;
    s32 selected;
    s32 shade;
    f32 xs[15];
    f32 ys[14];
    f32 t;
    s8 shown;
    s32 width;
    s32 top;
    s32 old;
    s32 start;

    count = 0;
    for (i = 0; i < 23; i++) {
        if (mask & (1 << i)) {
            count++;
        }
    }
    half = count >> 1;
    index = half;
    if (arg2 != 0 && D_8008FDE8 != 0.0f) {
        ((Game20F9A0MenuState *)D_8008FDD4)->unk_20 &= ~3;
    }
    pos = 0x46;
    if (curved != 0) {
        rows = half;
        if (count >= 4 && (count & 1)) {
            rows = half + 1;
        }
        spacing = 0x82 / (rows + 1);
        if (count >= 4) {
            spacing -= 5;
        }
        for (i = 0; i < count; i++) {
            // RULE-EXCEPTION: one value under two names (maintainer ruling 2026-12-22, MATCH-PENDING): next indexes the
            // arrays and i + 1 stands in the half test. The ROM computes i + 1 again for that test (0x151E351C) and
            // steps i + 2 in its own register ($t0, 0x151E34BC and 0x151E35F8); without it (i + 1 everywhere) scores
            // 10813, next everywhere 4905.
            next = i + 1;
            ys[next] = pos;
            if (i == 0) {
                xs[next] = 148.0f;
                pos += spacing;
            } else if (i < half) {
                xs[next] = 222.0f;
                pos += spacing;
                if (i + 1 != half || (count & 1)) {
                    pos += 0x10;
                }
            } else if (i == half) {
                if (count & 1) {
                    xs[next] = 222.0f;
                } else {
                    xs[next] = 148.0f;
                    pos -= spacing;
                }
            } else {
                pos -= spacing + 0x10;
                xs[next] = 74.0f;
            }
        }
        pos = 0x46;
        xs[0] = xs[count];
        ys[0] = ys[count];
        xs[count + 1] = xs[1];
        ys[count + 1] = ys[1];
        xs[count + 2] = xs[2];
        ys[count + 2] = ys[2];
        t = func_15047D60(D_8008FE38 * 3.14159f - 1.570795f) * 0.5f + 0.5f;
        index = 0;
        for (i = 0; i < 23; i++) {
            if (i < D_8008FE34 && (mask & (1 << i))) {
                index++;
            }
        }
        if (index >= count) {
            index = 0;
        }
    }
    if (fade) {
        D_800E0A82 += 0x5C;
        if (D_800E0A82 >= 0x100) {
            D_800E0A82 = 0xFF;
        }
        shade = D_800E0A82;
        if (shade < 0) {
            shade = -shade;
        }
        shade = (alpha * shade) >> 8;
        if (shade >= 0xFE) {
            shade = 0xFF;
        }
        if (D_800E0A82 < 0) {
            shown = D_800E0A84;
        } else {
            shown = D_800E0BE0[D_8008FE34];
        }
    } else {
        D_800E0A82 = 0xFF;
        shade = alpha;
    }
    selected = 0;
    cursor = 0;
    row = 0;
    for (i = 0; i < 23; i++) {
        type = D_800AB64C[cursor + 1];
        if (mask & (1 << i)) {
            value = D_800E0BE0[i];
            if (i == D_8008FE34) {
                selected = row;
            }
            if (curved != 0) {
                x = func_150497E0(xs, index, t);
                y = func_150497E0(ys, index, t);
                index--;
                if (index < 0) {
                    index += count;
                }
            } else {
                y = pos;
                x = 0x94;
                pos += 0x22;
            }
            func_1504332C(0xFF, 0xFF, 0xFF, shade);
            func_150432FC(x, y);
            if (D_800AB64C[cursor] >= 0) {
                func_15042E3C(D_800E0BD8[D_800AB64C[cursor]]);
            } else if (D_800AB64C[cursor] < -1) {
                func_150432FC(x, y + 9);
                func_15042E3C("#", -D_800AB64C[cursor]);
                func_150432FC(x, y + 0x16);
            }
            if (i == D_8008FE34 && D_8008FE38 <= 0.0f) {
                func_1504332C(0xFF, 0xFF, 0xFF, shade);
                if (fade) {
                    value = shown;
                }
            } else if (fade) {
                func_1504332C(0xFF, 0xFF, 0xFF, alpha);
            } else {
                func_1504332C(0xFF, 0xFF, 0xFF, alpha >> 2);
            }
            if (type < 0) {
                if (type < -1) {
                    func_15042E3C("#", value - type);
                }
            } else {
                switch (type) {
                case 0x7F:
                    func_15042E3C(D_800E0BD8[value != 0]);
                    break;
                case 0x7E:
                    func_15042E3C("%d", value);
                    break;
                case 0x7A:
                    if (value == 0) {
                        func_15042E3C("%s", D_800E0BD8[0x73]);
                    } else {
                        func_15042E3C("%d", value);
                    }
                    break;
                case 0x7B:
                    if (D_800E0BE0[3] >= 3) {
                        func_15042E3C("%s", D_800E0BD8[0x2D]);
                    } else {
                        func_15042E3C("%d", value);
                    }
                    break;
                case 0x7C:
                    func_15042E3C("%d", value * 1000);
                    break;
                case 0x7D:
                    if (value >= 3) {
                        func_15042E3C("%d %s", value, D_800E0BD8[0x72]);
                    } else {
                        func_15042E3C(D_800E0BD8[0x73]);
                    }
                    break;
                default:
                    func_15042E3C(D_800E0BD8[D_800AB64C[cursor + 1 + value]]);
                    break;
                }
            }
            row++;
        }
        switch (type) {
        case 0x7A:
        case 0x7B:
        case 0x7C:
        case 0x7D:
        case 0x7E:
        case 0x7F:
            cursor += 2;
            break;
        default:
            if (type >= 0) {
                cursor += D_8008FE84[i] + 2;
            } else {
                cursor += 2;
            }
            break;
        }
        if (D_800E0BE0[i] < D_8008FE6C[i]) {
            D_800E0BE0[i] = D_8008FE6C[i];
            D_8008FDE0 = 1;
        }
        if (D_8008FE84[i] < D_800E0BE0[i]) {
            D_800E0BE0[i] = D_8008FE84[i];
            D_8008FDE0 = 1;
        }
    }
    // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): cursor holds the offset into the
    // option table, then the selected option; the ROM keeps both in $s3 (cleared at 0x151E3880, set from $a1 at
    // 0x151E3CE8). Without it a separate local for the option scores 681, one for the offset 820.
    cursor = D_8008FE34;
    forward = 1;
    if (D_800E0A82 != 0xFF) {
        ((Game20F9A0MenuState *)D_8008FDD4)->unk_20 = 0;
    }
    old = D_800E0BE0[cursor];
    start = cursor;
    if (D_8008FE38 <= 0.0f) {
        // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): i holds the loop index, then
        // the value-changed flag; the ROM clears the loop register $s0 for the flag at 0x151E3D30, although the flag
        // does not live across a call. Without it a separate flag (function or block scope, s32 or s8) scores 1581.
        i = 0;
        if (curved != 0) {
            if (((Game20F9A0MenuState *)D_8008FDD4)->unk_20 & 1) {
                D_800E0BE0[cursor]++;
                D_8008FDE0 = 1;
                i = 1;
            } else if (((Game20F9A0MenuState *)D_8008FDD4)->unk_20 & 2) {
                D_800E0BE0[cursor]--;
                D_8008FDE0 = 1;
                i = 1;
            } else if (((Game20F9A0MenuState *)D_8008FDD4)->unk_20 & 8) {
                D_8008FE3C = 0.075f;
            } else if (((Game20F9A0MenuState *)D_8008FDD4)->unk_20 & 4) {
                cursor--;
                if (cursor < 0) {
                    cursor += 23;
                }
                forward = 0;
                D_8008FE3C = -0.075f;
                D_8008FE38 = 1.0f;
            }
            if (i && cursor == 2) {
                D_800E0BE0[3] = 2;
            }
        } else {
            if (((Game20F9A0MenuState *)D_8008FDD4)->unk_20 & 4) {
                D_800E0BE0[cursor]--;
                D_8008FDE0 = 1;
                i = 1;
            } else if (((Game20F9A0MenuState *)D_8008FDD4)->unk_20 & 8) {
                D_800E0BE0[cursor]++;
                D_8008FDE0 = 1;
                i = 1;
            } else if (((Game20F9A0MenuState *)D_8008FDD4)->unk_20 & 2) {
                D_8008FE3C = 1.0f;
            } else if (((Game20F9A0MenuState *)D_8008FDD4)->unk_20 & 1) {
                cursor--;
                if (cursor < 0) {
                    cursor += 23;
                }
                forward = 0;
                D_8008FE38 = 0.0f;
            }
            if (i && cursor == 2) {
                D_800E0BE0[3] = 2;
            }
        }
        if (((Game20F9A0MenuState *)D_8008FDD4)->unk_20 & 0xF) {
            func_10010F30(0x4FF, 0x4650, 0x40, 0, 0);
        }
        if (D_800E0BE0[cursor] < D_8008FE6C[cursor]) {
            D_800E0BE0[cursor] = D_8008FE84[cursor];
            D_8008FDE0 = 1;
        }
        if (D_8008FE84[cursor] < D_800E0BE0[cursor]) {
            D_800E0BE0[cursor] = D_8008FE6C[cursor];
            D_8008FDE0 = 1;
        }
    }
    D_8008FE38 += D_8008FE3C * D_800BE9E4;
    if (D_8008FE38 >= 1.0f) {
        cursor++;
        if (cursor >= 23) {
            cursor -= 23;
        }
        D_8008FE3C = 0.0f;
        D_8008FE38 = 0.0f;
    } else if (D_8008FE38 <= 0.0f) {
        D_8008FE3C = 0.0f;
        D_8008FE38 = 0.0f;
    }
    while (forward && !(mask & (1 << cursor))) {
        cursor++;
        if (cursor >= 23) {
            cursor -= 23;
        }
    }
    while (!forward && !(mask & (1 << cursor))) {
        cursor--;
        if (cursor < 0) {
            cursor += 23;
        }
    }
    if (cursor == start && old != D_800E0BE0[cursor]) {
        D_800E0A82 = -0xFF;
        D_800E0A84 = old;
    }
    D_8008FE34 = cursor;
    if (arg2 != 0) {
        // RULE-EXCEPTION: constant-only start value (maintainer ruling 2026-12-22, MATCH-PENDING): width slides from
        // 100 to 100. The ROM converts an integer zero (0x151E40D0 mtc1 $zero, 0x151E40DC cvt.s.w); without it the
        // literal difference 100 - 100 scores 2465.
        width = 100;
        width = (width + D_8008FDE8 * (100 - width)) * 0.5f;
        top = (D_8008FDE4 * 0x22 + 0x46) + D_8008FDE8 * ((selected - D_8008FDE4) * 0x22);
        width += 20.0f * func_15047D60(D_8008FDE8 * 3.1415f);
        func_1504332C(0xFF, 0xFF, 0xFF, alpha);
        func_15042D94(width + 0x94, top, 1, "#", 0x1A);
        func_15042D94(0x94 - width, top, 1, "#", 0x1A);
        if (selected != D_8008FDE4) {
            D_8008FDE8 += 0.1f * D_800BE9E4;
            if (D_8008FDE8 >= 1.0f) {
                D_8008FDE4 = selected;
                D_8008FDE8 = 0.0f;
            }
        }
    }
}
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
extern u8 *D_8008FDD4;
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
extern Game20BDA0Entry D_800AB68C[];
extern s8 D_800E0A86;
extern s32 D_800E0A90;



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


/* func_151E2834 reads these bytes as D_8008FF37[D_8008FD88], counting from 1. */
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
    alternate = D_800AB68C[*(s8 *)((u8 *)D_8008FDD4 + 0x42)].unk7;
    D_8008FDC0 &= 0xF369;
    if (D_800AB68C[*(s8 *)((u8 *)D_8008FDD4 + 0x42)].team >= 0) {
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
extern u8 *D_8008FDD4;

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
extern u16 D_800BE930[];
extern s32 D_800BE9E4;
extern u8 D_800E0B95;
extern u8 D_800E0BDC;

void func_151E51EC(void) {
    u8 sp1F;

    sp1F = D_800E0B94;
    D_8003C8E0 = 0x08000000;
    D_800E0BDC = 0xFF;
    func_15042D78(0x81);
    D_800E0B9A = D_800BE930[0];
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
extern Game20BDA0Entry D_800AB68C[];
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
        if (D_800AB68C[*(s8 *)((u8 *)D_8008FDD4 + 0x42)].unk7 != -1) {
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
        if (D_800AB68C[*(s8 *)((u8 *)D_8008FDD4 + 0x42)].unk7 == -2) {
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

typedef struct Game20F9A0ActorState {
    u8 unk_00[0x78];
    u8 unk_78;
    u8 unk_79[0x36];
    s8 unk_AF;
    u8 unk_B0[0xFA];
    s16 unk_1AA;
    u8 unk_1AC;
} Game20F9A0ActorState;

typedef struct Game20F9A0Seat {
    u8 pad0[0x29];
    s8 team;
    s8 slot;
    u8 pad2B[0x59];
} Game20F9A0Seat; /* 0x84 */
s32 func_150859AC(s16, s16);
extern s32 D_80082FA0;
extern Game20F9A0Seat *D_800872A0;
extern s32 D_8008FD78;
extern s8 D_8008FD70;
extern s8 D_8008FD94;
extern s8 D_800BE618;
extern u16 D_800D18A0;
extern u8 D_800E0AA8;
extern s8 D_800E0AA9;
extern s8 D_800E0AAA;
extern s8 D_800E0BB0;
extern s8 D_800E0C20;

#define ACTORS ((Game20F9A0Actor *)D_800CC2D0)

s32 func_151E565C(void) {
    s32 i;
    s32 j;
    s16 best;
    s16 score;
    s16 other;
    s8 mask;
    s32 team;
    s32 category;
    s32 threshold;
    s32 ready;
    s32 result;
    s32 totals[16];
    s32 tiebreak;
    s32 k;

    result = 0;
    if (D_800E0C20 != 0) {
        return 1;
    }
    if (D_800E0BE0[3] >= 3 && D_8008FD78 <= 0) {
        D_800E0AAA = -1;
        result = 1;
    }
    if (D_8008FDC8 != 0) {
        best = -1;
        for (i = 0; i < D_8008FD8C; i++) {
            if (D_800E0BE0[6] != 0 && ((Game20F9A0MenuState *)D_8008FDD4)->unk_46[i] >= D_800E0BE0[6]) {
                result = 1;
                best = D_800E0BE0[6];
            }
            if ((D_800D18A0 & (1 << i)) && D_800E0AB0[i] == -1) {
                D_800E0AB0[i] = D_800E0AA9--;
            }
        }
        if (D_800BE618 - D_8008FD70 < 2 || D_8008FD94 - D_8008FD70 <= 0) {
            result = 1;
        }
        D_800E0AAA = -1;
        if (D_8008FDC0 & 0x80) {
            for (i = 0; i < D_8008FD90; i++) {
                if (D_800E0AB0[i] != -1) {
                    D_800E0AC0[i] = D_800E0AB0[i];
                } else if (D_800872A0[i].slot == 0x7F) {
                    D_800E0AC0[i] = D_800872A0[i].team;
                } else {
                    D_800E0AC0[i] = D_800872A0[i].slot;
                }
            }
        } else {
            for (i = 0; i < D_8008FD90; i++) {
                if (D_80087270[i] != 10) {
                    if (D_800E0AB0[i] != -1) {
                        D_800E0AC0[i] = D_800E0AB0[i];
                    } else {
                        D_800E0AC0[i] = 1;
                        score = ((Game20F9A0MenuState *)D_8008FDD4)->unk_46[i];
                        if (score >= best) {
                            score += 1000;
                        }
                        score -= D_800E0AD0[i];
                        for (j = 0; j < D_8008FD8C; j++) {
                            if (j != i && D_800E0AB0[j] == -1 && D_80087270[j] != 10) {
                                other = ((Game20F9A0MenuState *)D_8008FDD4)->unk_46[j];
                                if (other >= best) {
                                    other += 1000;
                                }
                                other -= D_800E0AD0[j];
                                if (score < other) {
                                    D_800E0AC0[i]++;
                                } else if (score == other) {
                                    if (((Game20F9A0ActorState *)ACTORS[j].unk_31C)->unk_1AA < ((Game20F9A0ActorState *)ACTORS[i].unk_31C)->unk_1AA) {
                                        D_800E0AC0[i]++;
                                    } else if (((Game20F9A0ActorState *)ACTORS[i].unk_31C)->unk_1AA == ((Game20F9A0ActorState *)ACTORS[j].unk_31C)->unk_1AA && j < i && D_80082FA0 < j) {
                                        D_800E0AC0[i]++;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        D_800E0C20 = result;
        return result;
    }
    for (i = 0; i < 16; i++) {
        totals[i] = 0;
    }
    for (i = 0; i < D_8008FD8C; i++) {
        team = ACTORS[i].unk_128;
        totals[team] += ((Game20F9A0MenuState *)D_8008FDD4)->unk_46[i];
        totals[team + 4] += func_150859AC(i, 3) * 6 + func_150859AC(i, 4);
        totals[team + 8] = func_150859AC(team, 6);
        totals[team + 12] += ((Game20F9A0ActorState *)ACTORS[i].unk_31C)->unk_1AA;
    }
    category = 8;
    // RULE-EXCEPTION: constant-only local (maintainer ruling 2026-12-22, MATCH-PENDING): the tie-break row is always 0. The ROM
    // shares &totals[i] and &totals[j] between the first two compares ($v1/$a1 at 0x151E5C84 and 0x151E5C94) and computes them
    // again for the third (0x151E5CF8); without it, reading totals[i] and totals[j] directly scores 4730.
    tiebreak = 0;
    threshold = -1;
    switch (((Game20F9A0MenuState *)D_8008FDD4)->unk_42) {
        case 0:
            threshold = D_800E0BE0[4];
            break;
        case 2:
        case 8:
        case 10:
            threshold = D_800E0BE0[0x12];
            break;
        case 9:
            if (D_800E0BE0[3] < 3) {
                category = 4;
            } else {
                category = 0;
            }
            break;
        default:
            break;
    }
    if (threshold > 0) {
        for (i = 0; i < D_800E0BB0; i++) {
            // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): j holds the loop index then the team
            // total; the ROM loads the total into $t0 (0x151E5BF4 lw $t0,0($v0)), the register of j. $t0 is caller-saved, so the
            // ROM does not show which local was shared; a separate local scores 2148, or 2035 at the same 0xC0 frame without k.
            j = totals[i + category];
            if (j >= threshold) {
                result = 1;
                D_800E0AAA = i;
            }
        }
    }
    func_150432FC(0x14, 0x14);
    for (i = 0; i < D_800E0BB0; i++) {
        if (D_800E0AB0[i] != -1) {
            D_800E0AC0[i] = D_800E0AB0[i];
        } else {
            D_800E0AC0[i] = 1;
            for (j = 0; j < D_800E0BB0; j++) {
                if (j != i && D_800E0AB0[j] == -1) {
                    if (totals[i + category] < totals[j + category]) {
                        D_800E0AC0[i]++;
                    } else if (totals[i + category] == totals[j + category]) {
                        if (totals[i + tiebreak] < totals[j + tiebreak]) {
                            D_800E0AC0[i]++;
                        } else if (totals[i + tiebreak] == totals[j + tiebreak] && totals[j + 12] < totals[i + 12]) {
                            D_800E0AC0[i]++;
                        }
                    }
                }
            }
        }
    }
    mask = 0;
    // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): j holds the loop index then the count of teams
    // still playing; the ROM clears and increments it in $t0 (0x151E5D54, 0x151E5E44), the register of j. $t0 is caller-saved, so
    // the ROM does not show which local was shared; a separate local scores 2773, or 2660 at the same 0xC0 frame without k.
    j = 0;
    for (i = 0; i < D_8008FD8C; i++) {
        if (D_80087270[i] != 10) {
            team = ACTORS[i].unk_128;
            if (!(D_800D18A0 & (1 << i))) {
                mask |= 1 << team;
            }
        }
    }
    ready = 0;
    for (k = 0; k < 4; k++) {
        if (mask & (1 << k)) {
            j++;
            if (D_800E0AA8 & (1 << k)) {
                ready++;
            }
        } else if (D_800E0AB0[k] == -1) {
            D_800E0AB0[k] = D_800E0AA9--;
        }
    }
    if (ready == 0 || j < 2) {
        result = 1;
        D_800E0AAA = -1;
    }
    D_800E0C20 = result;
    return result;
}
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

typedef struct Game20F9A0Sound {
    u16 start;
    u16 stop;
} Game20F9A0Sound;

typedef struct Game20F9A0Node {
    u8 unk_00[9];
    u8 links[5];
    u8 unk_0E[2];
} Game20F9A0Node;

typedef struct Game20F9A0Lamp {
    u8 unk_00[0x6E];
    s8 visible;
    u8 unk_6F[0x11];
    s32 lit;
} Game20F9A0Lamp;

void func_1000D96C(s32, s32, s32);
f32 func_15047D60(f32);
f32 func_150497E0(f32 *, s32, f32);
s32 func_15086CBC(s32, f32 *, f32 *, f32 *);
s32 func_15086D48(s32);
extern Game20F9A0Sound D_800AB908[];
extern Game20F9A0Sound D_800AB920[];
extern Game20F9A0Node D_800D2350[];
extern u8 D_800E0A97;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151E6C1C CURRENT (16172) */
void func_151E6C1C(s32 arg0) {
    Game20F9A0Player *camera;
    Game20F9A0MenuState *state;
    s32 k;
    s32 n;
    s32 home;
    s32 count;
    f32 *speeds;
    f32 phase;
    f32 spline;
    s32 index;
    s32 change;
    f32 travel;
    f32 xs[16];
    f32 ys[16];
    f32 zs[16];
    u8 path[16];
    u8 *stops;
    Game20F9A0Sound *sounds;
    s32 i;
    Game20F9A0Node *node;
    Game20F9A0Node *cur;
    Game20F9A0Lamp *lamp;
    s32 seg;
    Game20F9A0Lamp *left;
    Game20F9A0Lamp *right;
    u8 *row;
    f32 next[3];
    f32 to[3];
    f32 from[3];
    f32 *px;
    f32 *py;
    f32 *pz;
    u8 *pp;

    camera = &D_800DBFF0[arg0];
    if (((Game20F9A0MenuState *)D_8008FDD4)->unk_3E == 0) {
        home = 0;
        count = 6;
        stops = D_8008FF40;
        speeds = D_8008FF48;
        sounds = D_800AB908;
    } else {
        home = 0x10;
        count = 8;
        stops = D_8008FF88;
        speeds = D_8008FF90;
        sounds = D_800AB920;
    }
    func_15086CBC(func_15086D48(home), &camera->eye[0], &camera->eye[1], &camera->eye[2]);
    if (((Game20F9A0MenuState *)D_8008FDD4)->turnSpeed != 0.0f) {
        ((Game20F9A0MenuState *)D_8008FDD4)->turn += ((Game20F9A0MenuState *)D_8008FDD4)->turnSpeed * D_800BE9E4;
        if (((Game20F9A0MenuState *)D_8008FDD4)->turn <= 0.0f) {
            ((Game20F9A0MenuState *)D_8008FDD4)->turn = 0.0f;
            ((Game20F9A0MenuState *)D_8008FDD4)->turnSpeed = 0.0f;
        }
        if (((Game20F9A0MenuState *)D_8008FDD4)->turn >= 1.0f) {
            ((Game20F9A0MenuState *)D_8008FDD4)->turn = 0.0f;
            ((Game20F9A0MenuState *)D_8008FDD4)->turnSpeed = 0.0f;
            ((Game20F9A0MenuState *)D_8008FDD4)->stop++;
            if (((Game20F9A0MenuState *)D_8008FDD4)->stop >= count) {
                ((Game20F9A0MenuState *)D_8008FDD4)->stop -= count;
            }
        }
    } else if (((Game20F9A0MenuState *)D_8008FDD4)->travelSpeed != 0.0f || ((Game20F9A0MenuState *)D_8008FDD4)->travel != 0.0f) {
        if ((((Game20F9A0MenuState *)D_8008FDD4)->unk_20 & 0x20) && (((Game20F9A0MenuState *)D_8008FDD4)->unk_3E == 0 || ((Game20F9A0MenuState *)D_8008FDD4)->stop != 0)) {
            ((Game20F9A0MenuState *)D_8008FDD4)->travelSpeed = -speeds[((Game20F9A0MenuState *)D_8008FDD4)->stop];
            func_1000D96C(sounds[((Game20F9A0MenuState *)D_8008FDD4)->stop].stop, D_800E0A97, 0);
            D_800E0A97 = sounds[((Game20F9A0MenuState *)D_8008FDD4)->stop].stop;
        }
        if (((Game20F9A0MenuState *)D_8008FDD4)->route != 0 && ((Game20F9A0MenuState *)D_8008FDD4)->unk_3E == 1 && ((Game20F9A0MenuState *)D_8008FDD4)->stop == 0) {
            if (((Game20F9A0MenuState *)D_8008FDD4)->unk_20 & 0x20) {
                ((Game20F9A0MenuState *)D_8008FDD4)->travelSpeed = speeds[((Game20F9A0MenuState *)D_8008FDD4)->stop];
            }
        } else if (((Game20F9A0MenuState *)D_8008FDD4)->unk_20 & 0x10) {
            ((Game20F9A0MenuState *)D_8008FDD4)->travelSpeed = speeds[((Game20F9A0MenuState *)D_8008FDD4)->stop];
        }
        ((Game20F9A0MenuState *)D_8008FDD4)->travel += ((Game20F9A0MenuState *)D_8008FDD4)->travelSpeed * D_800BE9E4;
        if (((Game20F9A0MenuState *)D_8008FDD4)->travel >= 1.0f) {
            ((Game20F9A0MenuState *)D_8008FDD4)->travel = 1.0f;
            ((Game20F9A0MenuState *)D_8008FDD4)->travelSpeed = 0.0f;
        } else if (((Game20F9A0MenuState *)D_8008FDD4)->travel < 0.0f) {
            ((Game20F9A0MenuState *)D_8008FDD4)->travel = 0.0f;
            ((Game20F9A0MenuState *)D_8008FDD4)->travelSpeed = 0.0f;
            if (((Game20F9A0MenuState *)D_8008FDD4)->unk_2C == 0 && ((Game20F9A0MenuState *)D_8008FDD4)->unk_3E == 1 &&
                ((Game20F9A0MenuState *)D_8008FDD4)->unk_44 != 0) {
                ((Game20F9A0MenuState *)D_8008FDD4)->unk_43 = 1;
                ((Game20F9A0MenuState *)D_8008FDD4)->unk_44 = 0;
            }
        }
    } else if (((Game20F9A0MenuState *)D_8008FDD4)->unk_20 & 0x10) {
        ((Game20F9A0MenuState *)D_8008FDD4)->travelSpeed = speeds[((Game20F9A0MenuState *)D_8008FDD4)->stop];
        func_1000D96C(sounds[((Game20F9A0MenuState *)D_8008FDD4)->stop].start, D_800E0A97, 0);
        D_800E0A97 = sounds[((Game20F9A0MenuState *)D_8008FDD4)->stop].start;
    } else {
        if (((Game20F9A0MenuState *)D_8008FDD4)->unk_20 & 4) {
            ((Game20F9A0MenuState *)D_8008FDD4)->stop--;
            ((Game20F9A0MenuState *)D_8008FDD4)->turn = 1.0f;
            ((Game20F9A0MenuState *)D_8008FDD4)->turnSpeed = -0.05f;
            if (((Game20F9A0MenuState *)D_8008FDD4)->stop < 0) {
                ((Game20F9A0MenuState *)D_8008FDD4)->stop += count;
            }
        }
        if ((((Game20F9A0MenuState *)D_8008FDD4)->unk_20 & 8) || ((Game20F9A0MenuState *)D_8008FDD4)->unk_43 != 0) {
            ((Game20F9A0MenuState *)D_8008FDD4)->turnSpeed = 0.05f;
        }
        ((Game20F9A0MenuState *)D_8008FDD4)->unk_43 = 0;
        if (((Game20F9A0MenuState *)D_8008FDD4)->stop < 0) {
            ((Game20F9A0MenuState *)D_8008FDD4)->stop += count;
        }
        if (((Game20F9A0MenuState *)D_8008FDD4)->stop >= count) {
            ((Game20F9A0MenuState *)D_8008FDD4)->stop -= count;
        }
    }
    travel = ((Game20F9A0MenuState *)D_8008FDD4)->travel;
    index = ((Game20F9A0MenuState *)D_8008FDD4)->unk_2C;
    if (((Game20F9A0MenuState *)D_8008FDD4)->unk_3E == 0) {
        travel *= 1.0f - D_8008FF60[index] * D_8008FDD0;
    } else if (index != 0) {
        travel *= 0.6f;
    }
    phase = func_15047D60(((Game20F9A0MenuState *)D_8008FDD4)->turn * 3.14159f - 1.570795f) * 0.5f + 0.5f;
    spline = func_15047D60(travel * 3.14159f - 1.570795f) * 0.5f + 0.5f;
    if (((Game20F9A0MenuState *)D_8008FDD4)->unk_3E == 0) {
        for (row = D_8008FFB0; row != D_8008FFB0 + 12; row += 6) {
            if (row[((Game20F9A0MenuState *)D_8008FDD4)->unk_2C] != 0xFF) {
                lamp = func_151149AC(row[((Game20F9A0MenuState *)D_8008FDD4)->unk_2C]);
                if (lamp != NULL) {
                    if (((Game20F9A0MenuState *)D_8008FDD4)->travelSpeed > 0 || D_8008FDD0 < 1.0f) {
                        if (D_8008FF78[((Game20F9A0MenuState *)D_8008FDD4)->unk_2C] < (s32)(travel * 100.0f)) {
                            lamp->lit = 1;
                        }
                    } else if (((Game20F9A0MenuState *)D_8008FDD4)->travelSpeed < 0.0f &&
                               D_8008FF80[((Game20F9A0MenuState *)D_8008FDD4)->unk_2C] >= (s32)(travel * 100.0f)) {
                        lamp->lit = 0;
                    }
                }
            }
        }
    }
    camera->body->unk_25C |= 0x200;
    camera->body->unk_18 = 1000.0f;
    if (travel > 0.0f) {
        path[0] = func_15086D48(home);
        path[1] = func_15086D48(stops[((Game20F9A0MenuState *)D_8008FDD4)->stop]);
        node = &D_800D2350[path[1]];
        n = 1;
        while (node != NULL) {
            cur = node;
            node = NULL;
            for (k = 0; k < 5; k++) {
                if (cur->links[k] != 0xFF && cur->links[k] != path[n - 1]) {
                    path[n + 1] = cur->links[k];
                    n++;
                    k = 5;
                    node = &D_800D2350[cur->links[k - 5]];
                }
            }
        }
        n++;
        if (n >= 4) {
            spline *= n - 2.0f;
            seg = spline;
            phase = spline - seg;
            if (seg >= n - 2) {
                seg--;
                phase = 1.0f;
            }
            pp = path;
            px = &xs[1];
            py = &ys[1];
            pz = &zs[1];
            while (pz != &zs[n + 1]) {
                func_15086CBC(*pp, px, py, pz);
                pz++;
                px++;
                py++;
                pp++;
            }
            xs[0] = xs[1] - (xs[2] - xs[1]);
            ys[0] = ys[1] - (ys[2] - ys[1]);
            zs[0] = zs[1] - (zs[2] - zs[1]);
            xs[n + 1] = (xs[n - 1] - xs[n]) + xs[n];
            ys[n + 1] = (ys[n - 1] - ys[n]) + ys[n];
            zs[n + 1] = (zs[n - 1] - zs[n]) + zs[n];
            camera->eye[0] = func_150497E0(xs, seg, phase);
            camera->eye[1] = func_150497E0(ys, seg, phase);
            camera->eye[2] = func_150497E0(zs, seg, phase);
            camera->target[0] = func_150497E0(xs, seg + 1, phase);
            camera->target[1] = func_150497E0(ys, seg + 1, phase);
            camera->target[2] = func_150497E0(zs, seg + 1, phase);
        } else {
            func_15086CBC(path[0], &xs[0], &ys[0], &zs[0]);
            func_15086CBC(path[1], &xs[1], &ys[1], &zs[1]);
            if (n == 3) {
                func_15086CBC(path[2], &xs[2], &ys[2], &zs[2]);
            } else {
                xs[2] = (xs[1] - xs[0]) + xs[1];
                ys[2] = (ys[1] - ys[0]) + ys[1];
                zs[2] = (zs[1] - zs[0]) + zs[1];
            }
            camera->eye[0] = (xs[1] - xs[0]) * spline + xs[0];
            camera->eye[1] = (ys[1] - ys[0]) * spline + ys[0];
            camera->eye[2] = (zs[1] - zs[0]) * spline + zs[0];
            camera->target[0] = (xs[2] - xs[1]) * spline + xs[1];
            camera->target[1] = (ys[2] - ys[1]) * spline + ys[1];
            camera->target[2] = (zs[2] - zs[1]) * spline + zs[1];
        }
    } else {
        k = ((Game20F9A0MenuState *)D_8008FDD4)->stop - 1;
        if (k < 0) {
            k += count;
        }
        px = xs;
        py = ys;
        pz = zs;
        while (pz != &zs[4]) {
            func_15086CBC(func_15086D48(stops[k]), px, py, pz);
            px++;
            k++;
            pz++;
            if (k >= count) {
                k -= count;
            }
            py++;
        }
        camera->target[0] = func_150497E0(xs, 0, phase);
        camera->target[1] = func_150497E0(ys, 0, phase);
        camera->target[2] = func_150497E0(zs, 0, phase);
    }
    if (((Game20F9A0MenuState *)D_8008FDD4)->route != 0) {
        camera->target[0] = camera->eye[0] + (camera->eye[0] - camera->target[0]);
        camera->target[1] = camera->eye[1] + (camera->eye[1] - camera->target[1]);
        camera->target[2] = camera->eye[2] + (camera->eye[2] - camera->target[2]);
    }
    camera->target[0] += ((Game20F9A0MenuState *)D_8008FDD4)->sway * ((Game20F9A0MenuState *)D_8008FDD4)->swayDir[0];
    camera->target[1] += ((Game20F9A0MenuState *)D_8008FDD4)->sway * ((Game20F9A0MenuState *)D_8008FDD4)->swayDir[1];
    camera->target[2] += ((Game20F9A0MenuState *)D_8008FDD4)->sway * ((Game20F9A0MenuState *)D_8008FDD4)->swayDir[2];
    if (((Game20F9A0MenuState *)D_8008FDD4)->route != 3) {
        ((Game20F9A0MenuState *)D_8008FDD4)->sway *= 0.85f;
    } else {
        ((Game20F9A0MenuState *)D_8008FDD4)->sway = -((0.25f - ((Game20F9A0MenuState *)D_8008FDD4)->travel) * 4.0f);
    }
    state = (Game20F9A0MenuState *)D_8008FDD4;
    change = 0;
    if (state->unk_3E == 1) {
        f32 value;

        func_15086CBC(func_15086D48(home), &from[0], &from[1], &from[2]);
        index = ((Game20F9A0MenuState *)D_8008FDD4)->stop;
        if (index >= count) {
            index = 0;
        }
        func_15086CBC(func_15086D48(stops[index]), &to[0], &to[1], &to[2]);
        to[0] -= from[0];
        to[1] -= from[1];
        to[2] -= from[2];
        if (((Game20F9A0MenuState *)D_8008FDD4)->route != 0) {
            to[0] = -to[0];
            to[1] = -to[1];
            to[2] = -to[2];
        }
        value = ((Game20F9A0MenuState *)D_8008FDD4)->travel;
        if (value == 0.0f && (((Game20F9A0MenuState *)D_8008FDD4)->unk_20 & 0x20) && ((Game20F9A0MenuState *)D_8008FDD4)->sway < 0.01f && ((Game20F9A0MenuState *)D_8008FDD4)->turnSpeed == 0.0f) {
            ((Game20F9A0MenuState *)D_8008FDD4)->stop = 0;
            if (((Game20F9A0MenuState *)D_8008FDD4)->unk_2D >= 2 && ((Game20F9A0MenuState *)D_8008FDD4)->unk_2D < 7) {
                ((Game20F9A0MenuState *)D_8008FDD4)->route = 2;
            }
            change = 1;
            ((Game20F9A0MenuState *)D_8008FDD4)->travelSpeed = speeds[((Game20F9A0MenuState *)D_8008FDD4)->stop];
            func_1000D96C(sounds[((Game20F9A0MenuState *)D_8008FDD4)->stop].start, D_800E0A97, 0);
            D_800E0A97 = sounds[((Game20F9A0MenuState *)D_8008FDD4)->stop].start;
            value = ((Game20F9A0MenuState *)D_8008FDD4)->travel;
        }
        if (value < 0.25f && ((Game20F9A0MenuState *)D_8008FDD4)->route == 1) {
            ((Game20F9A0MenuState *)D_8008FDD4)->stop = 4;
            change = 2;
            ((Game20F9A0MenuState *)D_8008FDD4)->route = 0;
            value = ((Game20F9A0MenuState *)D_8008FDD4)->travel;
        }
        if (value == 0.0f && ((Game20F9A0MenuState *)D_8008FDD4)->route == 3) {
            ((Game20F9A0MenuState *)D_8008FDD4)->stop = 4;
            ((Game20F9A0MenuState *)D_8008FDD4)->route = 0;
            ((Game20F9A0MenuState *)D_8008FDD4)->sway = 0.0f;
        }
        if (change != 0) {
            func_15086CBC(func_15086D48(stops[((Game20F9A0MenuState *)D_8008FDD4)->stop]), &next[0], &next[1], &next[2]);
            next[0] -= from[0];
            next[1] -= from[1];
            next[2] -= from[2];
            if (((Game20F9A0MenuState *)D_8008FDD4)->route != 0) {
                next[0] = -next[0];
                next[1] = -next[1];
                next[2] = -next[2];
            }
            ((Game20F9A0MenuState *)D_8008FDD4)->sway = 1.0f;
            ((Game20F9A0MenuState *)D_8008FDD4)->swayDir[0] = to[0] - next[0];
            ((Game20F9A0MenuState *)D_8008FDD4)->swayDir[1] = to[1] - next[1];
            ((Game20F9A0MenuState *)D_8008FDD4)->swayDir[2] = to[2] - next[2];
        }
        if (change == 2) {
            ((Game20F9A0MenuState *)D_8008FDD4)->sway = 0.0f;
            ((Game20F9A0MenuState *)D_8008FDD4)->stop = 0;
            ((Game20F9A0MenuState *)D_8008FDD4)->route = 3;
        }
    }
    if (state->travel >= 1.0f && state->stop == 0) {
        state->unk_3E = 1 - state->unk_3E;
        ((Game20F9A0MenuState *)D_8008FDD4)->travel = 0.99f;
        if (((Game20F9A0MenuState *)D_8008FDD4)->unk_3E != 0) {
            ((Game20F9A0MenuState *)D_8008FDD4)->travelSpeed = -D_8008FF90[0];
        } else {
            ((Game20F9A0MenuState *)D_8008FDD4)->travelSpeed = -D_8008FF48[0];
        }
        if (((Game20F9A0MenuState *)D_8008FDD4)->unk_3E != 0) {
            ((Game20F9A0MenuState *)D_8008FDD4)->route = 1;
        } else {
            ((Game20F9A0MenuState *)D_8008FDD4)->route = 0;
        }
    }
    state->unk_2C = state->stop;
    if (((Game20F9A0MenuState *)D_8008FDD4)->turn > 0.5f) {
        ((Game20F9A0MenuState *)D_8008FDD4)->unk_2C++;
    }
    if (((Game20F9A0MenuState *)D_8008FDD4)->unk_2C < 0) {
        ((Game20F9A0MenuState *)D_8008FDD4)->unk_2C += count;
    }
    if (((Game20F9A0MenuState *)D_8008FDD4)->unk_2C >= count) {
        ((Game20F9A0MenuState *)D_8008FDD4)->unk_2C -= count;
    }
    ((Game20F9A0MenuState *)D_8008FDD4)->unk_2D = ((Game20F9A0MenuState *)D_8008FDD4)->unk_2C;
    if (((Game20F9A0MenuState *)D_8008FDD4)->unk_3E == 1) {
        ((Game20F9A0MenuState *)D_8008FDD4)->unk_2C = D_800AB570[((Game20F9A0MenuState *)D_8008FDD4)->unk_2C];
    }
    camera->lastTarget[0] = camera->target[0];
    camera->lastTarget[1] = camera->target[1];
    camera->lastTarget[2] = camera->target[2];
    camera->target[0] = camera->lastTarget[0];
    camera->unk_390 = 0.0f;
    camera->unk_1A4 = 20.0f;
    camera->unk_19C = 20.0f;
    camera->unk_1A8 = 15.0f;
    camera->unk_1A0 = 15.0f;
    camera->target[2] = camera->lastTarget[2];
    camera->target[1] = camera->lastTarget[1];
    lamp = func_151149AC(0xF8);
    if (lamp != NULL) {
        lamp->visible = 1;
    }
    left = func_151149AC(0xF6);
    right = func_151149AC(0xF7);
    if (left != NULL && right != NULL) {
        if (((Game20F9A0MenuState *)D_8008FDD4)->unk_3E == 0) {
            left->visible = 0;
            right->visible = 1;
            return;
        }
        left->visible = 1;
        right->visible = 0;
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151E6C1C */
#pragma GLOBAL_ASM("asm/nonmatchings/game_20B0D0/func_151E6C1C.s")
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
void func_151DDC20(void);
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
s32 func_1517EFDC(void);                                /* extern */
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
