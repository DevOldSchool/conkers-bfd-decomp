#include "types.h"
#include <PR/os_cont.h>
#include <PR/os_pi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_20B0D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_reconciled_empty_stub_splits.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151DDC20
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game20B0D0Menu {
    u8 unk00[0x3F];
    u8 mode;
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
extern s8 D_80087270;
extern u8 D_8008FD74;
extern s32 D_8008FD78;
extern s8 D_8008FD98;
extern s8 D_8008FD9C;
extern s8 D_8008FDA8;
extern u8 D_8008FDB8;
extern u8 D_8008FDCD;
extern void *D_8008FDD4;
extern s8 D_8008FE2C;
extern s8 D_8008FEEC;
extern s8 D_8008FEF0;
extern s8 D_8008FEF4;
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
extern s8 D_800BEAC3;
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

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151DDC20 CURRENT (9486) */
void func_151DDC20(void) {
    s8 stickY;
    s8 stickX;
    u8 blocked;
    u8 single;
    s32 offset;
    s32 count;
    s32 sound;
    s32 i;
    s32 y;
    s32 choice;
    s32 seconds;
    s32 x;
    u32 buf[8];
    D_800E0B96 = 0;
    sound = 0;
    blocked = 0;
    single = D_8008FDB8;
    if (D_800BE9F0 == 0x22) {
        single = 1;
    }
    if (((D_800C35EA != 1) || (D_800BE9F0 != 0x18)) || (D_800C35E8 != 1)) {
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
    if ((((D_800BEAC0 == 0) && (D_800BEAC1 == 0)) && (!blocked)) && (D_8008FEEC == 0)) {
        for (i = 0; (i <= D_80082FA0) && (D_800BEAC1 == 0); i++) {
            if ((D_800BE930[i] & 0x1000) && (!(D_800D18A0 & (1 << i)))) {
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
    if (((D_800BE616 != 0) && (D_800BEAC1 == 0)) && (D_800E0BE3 >= 3)) {
        x = 0xC6;
        if (D_80082FA0 > 0) {
            x = 0x64;
        }
        if (D_8008FD78 > 0) {
            D_8008FD78 -= D_800BEA08;
        }
        else {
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
    }
    else
        if (D_800BEAC0 != 0) {
        if (D_800BE616 != 0) {
            offset = -0x24;
            count = 3;
        }
        else {
            offset = 5;
            count = 2;
        }
        D_800E0B9A = D_800BE930[D_800E0A98];
        if (D_8008FEEC != 0) {
            D_800E0B9A = 0;
        }
        stickX = D_800BE918[D_800E0A98].stick_x;
        stickY = D_800BE918[D_800E0A98].stick_y;
        if (D_8008FE2C < count) {
            if (((D_8008FEF4 < 31) && (stickX >= 31)) || ((D_8008FEF4 >= (-30)) && (stickX < (-30)))) {
                if (D_8008FE2C == 2) {
                    D_8008FE2C = 0;
                }
                else {
                    D_8008FE2C = 1 - D_8008FE2C;
                }
                sound = 0x62D;
            }
            if (((D_8008FE2C != 0) && (count == 3)) && (((D_800E0A85 >= (-30)) && (stickY < (-30))) || ((D_800E0A85 < 31) && (stickY >= 31)))) {
                sound = 0x62D;
                if (D_8008FE2C == 2) {
                    D_8008FE2C = 1;
                }
                else {
                    D_8008FE2C = 2;
                }
            }
        }
        else
            if (((D_8008FEF4 >= (-30)) && (stickX < (-30))) || ((D_8008FEF4 < 31) && (stickX >= 31))) {
            D_8008FD98 = 1 - D_8008FD98;
            sound = 0x62D;
        }
        D_8008FEF4 = stickX;
        D_800E0A85 = stickY;
        func_1504332C(0xFF, 0xFF, 0xFF, D_8008FDCD);
        if (single) {
            y = offset + 0x73;
            D_8008FE2C = 0;
            func_15042D94(0x94, y, 1, D_800AB7DC, 13);
        }
        else {
            y = offset + 0x73;
            func_15042D94(0x94, y, 1, D_800AB7E0, 26);
            if (D_8008FE2C < count) {
                func_15042D94(0xD5, y, 1, D_800AB7E4, (D_8008FE2C == 0) + 12);
            }
            func_150432FC(0x94, offset + 0x55);
            if (count == D_8008FE2C) {
                func_15042E3C(D_800AB7E8, 50);
            }
            else
                if (count < D_8008FE2C) {
                func_15042E3C(D_800AB7EC, 51);
            }
        }
        func_150432FC(0x53, y);
        if (D_8008FE2C < count) {
            if (!single) {
                choice = 1;
                if (count == 3) {
                    func_150432FC(0x53, offset + 0x63);
                    func_15042E3C(D_800AB7F0, (D_8008FE2C == 1) + 0x21);
                    choice = 2;
                    func_150432FC(0x53, offset + 0x82);
                }
                func_15042E3C(D_800AB7F4, (choice == D_8008FE2C) + 0xE);
            }
            if (D_800E0B9A & 0x1000) {
                D_8008FEF0 = 5;
                D_8008FEEC = 10;
            }
            else
                if ((D_8008FE2C == 0) || (D_800E0B9A & 0x4000)) {
                if (D_800E0B9A & 0xC000) {
                    D_8008FEF0 = 5;
                    D_8008FEEC = 10;
                }
            }
            else
                if (D_800E0B9A & 0x8000) {
                D_8008FD98 = 0;
                D_8008FE2C = (D_8008FE2C + count) - 1;
                if (count == 2) {
                    D_8008FE2C++;
                }
                sound = 0x500;
            }
        }
        else {
            func_15042D94(0x6C, y, 1, D_800AB7F8, D_8008FD98 + 0x1F);
            func_15042D94(0xBC, y, 1, D_800AB7FC, 0x1E - D_8008FD98);
            if (D_800E0B9A & 0x8000) {
                if (D_8008FD98 != 0) {
                    D_800E0B94 = 7;
                    D_800E0A88 = func_151DDBA0;
                    D_8008FD74 = 8;
                    if (D_800BE616 != 0) {
                        ((Game20B0D0Menu *) D_8008FDD4)->mode = 4;
                        if (count == D_8008FE2C) {
                            D_8008FD9C = 1;
                            D_800E0A88 = func_151E2834;
                        }
                    }
                    else
                        if (D_8008FDA8 >= 0) {
                        func_15007718(D_8008FDA8);
                    }
                    D_8008FE2C = 0;
                    D_80087270 = 0;
                }
                else {
                    u32 *p;
                    s32 addr;
                    p = buf;
                    while (((u32) p) & 0xF) {
                        p++;
                    }

                    addr = func_151DDB94(-0xF81);
                    func_10023D20(p, 0x10);
                    func_10024920(&D_800388E0, 0, 0, addr, p, 0x10, &D_80038908);
                    func_10023440(&D_80038908, 0, 1);
                    func_10022D10(p, 0x10);
                    p[0] -= 0x3E0EF0F0;
                    p[1] -= 0x3E0EF0F0;
                    if ((p[0] != 0x3050A14A) || (p[1] != 0xBCFCF506)) {
                        s32 rom;
                        rom = func_150ADA20();
                        func_10024920(&D_800388E0, 0, 0, rom & 0xFFFF, (void *) ((func_150ADA20() & 0xFFFFE) + 0x80300000), 0x100, &D_80038908);
                        func_10023440(&D_80038908, 0, 1);
                    }
                    D_8008FE2C -= 2;
                }
                sound = 0x500;
            }
            else
                if (D_800E0B9A & 0x4000) {
                D_8008FE2C -= 2;
            }
        }
        if (sound != 0) {
            func_10010F30(sound, 0x5DC0, 0x40, 0, 0);
        }
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151DDC20 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_20B0D0/func_151DDC20.s")
void func_151DE6CC(void) {

}
void func_1501C730(s32, s32, s32, s32, s32);
void func_151E530C(void);
extern s32 D_80000300;
extern u8 D_800CC2D0;
extern s32 D_800E0A90;
extern s16 D_800E0B9A;
extern s8 D_8008FE28;
extern u8 D_800E0B94;
extern u8 D_800D2E40;
extern u8 D_800E0B96;

void func_151DE6D4(void) {
    s32 var_v0;

    func_151E530C();
    *(s32 *)((u8 *)&D_800CC2D0 + 0x25C) |= 0x200;
    *(f32 *)((u8 *)&D_800CC2D0 + 0x18) = 1000.0f;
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
extern void *D_8008FDD4;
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
