#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_120950.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_helper_pairs.md
 */

extern f32 D_800A1980;
extern f32 D_800A1984;

f32 func_150F34A0(s32 arg0, f32 arg1) {
    f32 var_fv1;

    if (arg1 < -5.0f) {
        var_fv1 = (arg1 * D_800A1980) + D_800A1984;
    } else {
        var_fv1 = 0.75f;
    }
    return var_fv1;
}
typedef struct Game120950Actor {
    s32 field_0;
    u8 field_4;
    u8 pad5[0x13];
    f32 field_18;
    u8 pad1C[0x4];
    f32 field_20;
    f32 field_24;
    f32 field_28;
    u8 pad2C[0x10];
    f32 field_3C;
    f32 field_40;
    f32 field_44;
    u8 pad48[0x2E];
    u16 field_76;
    u16 field_78;
    u16 field_7A;
    u8 pad7C[0x2];
    u8 field_7E;
    u8 pad7F[0x1];
    u8 field_80;
    u8 pad81[0x2];
    u8 field_83;
    u8 pad84[0x2];
    u8 field_86;
    u8 pad87[0x24];
    u8 field_AB;
    u8 padAC[0x1];
    u8 field_AD;
    u8 padAE[0xA];
    f32 field_B8;
    u8 padBC[0x4];
    f32 field_C0;
    f32 field_C4;
    u8 padC8[0x30];
    s32 field_F8;
    u8 padFC[0x6];
    u8 field_102;
    u8 field_103;
    u8 field_104;
    u8 pad105[0x13];
    f32 field_118;
    u8 pad11C[0x20];
    u8 field_13C;
    u8 field_13D;
    u8 pad13E[0x8C];
    u8 field_1CA;
    u8 pad1CB[0x1];
    f32 field_1CC;
    u8 pad1D0[0x48];
    s32 field_218;
    u8 pad21C[0x6];
    u8 field_222;
    u8 pad223[0xF];
    u8 field_232;
    u8 pad233[0x29];
    s32 field_25C;
    u8 pad260[0xCC];
} Game120950Actor;
typedef struct { u16 buttons; s8 stickX; s8 stickY; } Game120950Input;

void func_150585F0(u8 *, f32);
void func_15059140(u8 *);
/* Raw callee overwrites a2 at 15059628 before reading it. */
void func_1505959C(void *, s32);
u8 func_150599C8(u8 *, u8, u16);
void func_1505A3A8(f32, void *, f32, f32, u8);
f32 func_1505A5CC(void *);
s32 func_1505A630(f32, f32, s32);
void func_1506E5FC(void);
void func_1506E8D8(void);
f32 func_150F34A0(s32, f32);

void func_1505E650(void *, s32, f32, f32, f32, f32, s32);
/* Raw callee consumes global D_800D1580, not incoming arguments. */
void func_15073FA0(void);
f32 fabsf(f32);
#pragma intrinsic (fabsf)
extern s32 D_80082FA0;
extern f32 D_800A1988;
extern f32 D_800A198C;
extern f32 D_800A1990;
extern f32 D_800A1994;
extern f32 D_800A1998;
extern f32 D_800A199C;
extern f32 D_800A19A0;
extern f32 D_800A19A4;
extern f32 D_800A19A8;
extern f32 D_800A19AC;
extern f32 D_800A19B0;
extern f32 D_800A19B4;
extern f32 D_800A19B8;
extern f32 D_800A19BC;
extern f32 D_800A19C0;
extern f32 D_800A19C4;
extern f32 D_800A19C8;
extern f32 D_800A19CC;
extern f32 D_800A19D0;
extern f32 D_800A19D4;
extern u16 D_800BE710;
extern void **D_800BE728;
extern s32 D_800BE9F0;
extern u8 D_800C3E78;
extern s8 D_800CBDD3;
extern u8 D_800CC26D;
extern s32 D_800CC280;
extern Game120950Input *D_800CC284;
extern s32 D_800CC288;
extern Game120950Actor D_800CC2D0[];
extern Game120950Actor D_800CC5FC[];
extern void *D_800D154C;
extern f32 D_800D1550;
extern s32 D_800D1580;
extern f32 D_800DDDC8[];                             /* unknown layout; byte-addressed storage */
extern u8 D_800DDE3C[];                             /* unknown layout; byte-addressed storage */
extern u8 D_800E0B94;

void func_150F34F4(Game120950Actor *arg0) {
    u16 angle;
    f32 magnitude;
    Game120950Actor *rider;
    s32 index;
    f32 pitch;
    f32 speed;
    f32 accel;
    f32 limit;
    f32 dist;
    f32 floor;
    s32 buttons;
    s32 i;
    s32 count;
    f32 best;
    s32 anim;
    f32 animSpeed;

    floor = 0.0f;
    arg0->field_AB = 1;
    arg0->field_80 = 1;
    arg0->field_222 = 0;
    D_800CC288 = D_800BE710;
    D_800CC284 = *D_800BE728;
    if ((D_80082FA0 >= D_800C3E78) && (D_800DDE3C[D_800C3E78] != 0) && (D_800DDDC8[D_800C3E78] > 0.75f) && (D_800E0B94 != 2)) {
        D_800CC284->stickX = 0;
        D_800CC284->stickY = 0;
        D_800CC284->buttons = 0;
        D_800CC288 = 0;
    }
    arg0->field_F8 |= 0x40;
    arg0->field_1CC = arg0->field_18;
    if (arg0->field_103 != 0) {
        arg0->field_103--;
    }
    if (arg0->field_104 != 0) {
        func_150585F0((u8 *) arg0, 0.25f);
        func_15059140((u8 *) arg0);
        arg0->field_40 = ((s16) arg0->field_7A + 0x4000) * 0.005493164f;
        if (arg0->field_13C != 0) {
            s32 slot;

            slot = arg0->field_13C - 100;
            rider = &D_800CC2D0[slot];
            rider->field_13D = 0;
            rider->field_3C = arg0->field_3C;
            rider->field_232 = 0x21;
            rider->field_218 = 0;
            rider->field_104 = 0;
            rider->field_F8 &= ~0x400;
            arg0->field_13C = 0;
        }
    } else if (arg0->field_102 == 0) {
        arg0->field_AD = 0;
        angle = func_1505A630(D_800CC284->stickX, D_800CC284->stickY, 0);
        magnitude = func_1505A5CC(D_800CC284);
        if (D_800CC284->buttons & 0x10) {
            magnitude = 0.0f;
        }
        angle += D_800CC280;
        arg0->field_78 = arg0->field_7A;
        if (magnitude > 1.0f) {
            arg0->field_78 = angle;
        }
        arg0->field_44 = magnitude * D_800A1988;
        arg0->field_232 = 7;
        arg0->field_218 = 0;
        if ((D_800CC288 & 0xC000) || (arg0->field_28 > 100.0f)) {
            arg0->field_232 = 8;
            arg0->field_102 = 1;
        }
        func_15052590(arg0);
        if (D_800CC26D != 0) {
            if (arg0->field_28 > 30.0f) {
                D_800D1580 = 0xFF010074;
                func_1506E8D8();
                func_1505959C(&D_800CC2D0[D_800CC26D - 100], D_800C3E78);
                arg0->field_13C = D_800CC26D;
                arg0->field_102 = 1;
            }
            arg0->field_20 = 23.0f;
        }
        if (arg0->field_18 < arg0->field_118) {
            arg0->field_102 = 1;
            arg0->field_86 = 1;
            arg0->field_20 = -6.0f;
        }
    } else {
        speed = arg0->field_3C;
        if (speed > 60.0f) {
            speed = 60.0f;
        }
        pitch = D_800CC284->stickY * 1.25f;
        if (D_800CC284->buttons & 0x10) {
            pitch = 0.0f;
        }
        if (arg0->field_13C != 0) {
            if (!(D_800CC284->buttons & 0x10)) {
                arg0->field_18 -= 16.0f * D_800D1550;
            }
        } else {
            best = 1000.0f;
            for (i = 0; i < 25; i++) {
                if ((D_800CC2D0[i].field_0 != 0) && (D_800CC2D0[i].field_1CA != 0) && (D_800CC2D0[i].field_28 == 0.0f) && (D_800CC2D0[i].field_232 != 0x21) && ((D_800CC2D0[i].field_4 == 0x9C) || (D_800CC2D0[i].field_4 == 0x9D))) {
                    dist = func_1505A6F8(D_800D154C, &D_800CC2D0[i]);
                    if (dist < best) {
                        arg0->field_222 = i;
                        best = dist;
                    }
                }
            }
        }
        if (pitch < -90.0f) {
            pitch = -90.0f;
        }
        if (pitch > 90.0f) {
            pitch = 90.0f;
        }
        if (D_800A198C < arg0->field_18) {
            if (arg0->field_20 > -30.0f) {
                arg0->field_20 -= 1.5f;
            }
            pitch = 40.0f;
        }
        // RULE-EXCEPTION: reuse, limit holds the stick value before its fabsf clamp (reference 0x150F3AA8 cvt.s.w $f12 shares limit's $f12 at 0x150F3D14); a separate stick local scores 28
        limit = D_800CC284->stickX;
        arg0->field_C4 += (limit - arg0->field_C4) * (D_800A1990 * D_800D1550);
        arg0->field_76 -= (s16) (arg0->field_C4 * D_800D1550 * D_800A1994 * ((100.0f - speed) * D_800A1998) * 220.0f);
        arg0->field_7E = 0x19;
        func_150599C8((u8 *) arg0, 8, arg0->field_76);
        arg0->field_C0 = 0.0f;
        // RULE-EXCEPTION: reuse, speed carries the clamped forward speed and then the func_1505A3A8 move factor; a separate move local scores 2913 over the 10 alias baseline
        speed = 0.0f;
        accel = D_800A199C;
        if (arg0->field_18 < arg0->field_118) {
            if (arg0->field_86 == 0) {
                arg0->field_86 = 1;
                arg0->field_3C = 0.0f;
                arg0->field_20 = -6.0f;
            }
        } else if (arg0->field_86 != 0) {
            arg0->field_86 = 0;
            arg0->field_20 = 9.0f;
        }
        buttons = D_800CC284->buttons;
        if (!(buttons & 0x10)) {
            if (buttons & 0x8000) {
                arg0->field_C0 = -22.0f;
                speed = 1.0f;
                accel = D_800A19A0;
                buttons = D_800CC284->buttons;
            }
            if (buttons & 0x4000) {
                arg0->field_C0 = 30.0f;
                if (arg0->field_20 < 0.0f) {
                    arg0->field_C0 -= arg0->field_20 * D_800A19A4;
                }
                speed = 1.5f;
                accel = D_800A19A8;
            }
        }
        func_1505A3A8(arg0->field_C0, arg0, speed, accel, 1);
        arg0->field_40 = ((s16) arg0->field_7A + 0x4000) * 0.005493164f;
        arg0->field_24 = pitch * D_800A19AC * (200.0f - arg0->field_3C);
        if (arg0->field_13C == 0) {
            if (arg0->field_20 > 26.0f) {
                arg0->field_20 = 26.0f;
            }
            if (arg0->field_20 < -34.0f) {
                arg0->field_20 = -34.0f;
            }
        }
        limit = fabsf(pitch * 0.5f);
        if (arg0->field_86 != 0) {
            limit *= D_800A19B0;
            arg0->field_24 *= D_800A19B4;
        }
        if (arg0->field_24 == 0.0f) {
            if (fabsf(arg0->field_20) < 1.5f) {
                arg0->field_20 = 0.0f;
            } else if (arg0->field_20 > 0.0f) {
                arg0->field_24 = D_800A19B8;
            } else {
                arg0->field_24 = D_800A19BC;
            }
        } else if ((limit * D_800A19C0 < arg0->field_20) && (arg0->field_24 < 0.0f)) {
            arg0->field_24 = 0.0f;
        } else if ((arg0->field_20 < -limit * 1.5f) && (arg0->field_24 > 0.0f)) {
            arg0->field_24 = 0.0f;
        }
        arg0->field_AD = 0xA;
        if (D_800CC284->buttons & 0x10) {
            arg0->field_B8 += (D_800CC284->stickY - arg0->field_B8) * D_800A19C4;
            arg0->field_20 = 0.0f;
            arg0->field_24 = 0.0f;
        } else {
            arg0->field_B8 = (arg0->field_20 - floor) * -2.0f;
            if (arg0->field_B8 > 40.0f) {
                arg0->field_B8 = 40.0f;
            } else if (arg0->field_B8 < -55.0f) {
                arg0->field_B8 = -55.0f;
            }
        }
        // RULE-EXCEPTION: reuse, speed saves field_20 in its home (0x150F3EB4 swc1 $fv1,0x68($sp)); a separate local scores 106
        speed = arg0->field_20;
        D_800CBDD3 = 1;
        func_15059140((u8 *) arg0);
        D_800CBDD3 = 0;
        if ((arg0->field_13C != 0) && (arg0->field_28 < 50.0f)) {
            floor = 50.0f;
        }
        if (!(D_800CC284->buttons & 0x10)) {
            if ((D_800CC26D != 0) && (arg0->field_13C == 0)) {
                if (D_800CC2D0[D_800CC26D - 100].field_28 == 0.0f) {
                    arg0->field_18 = D_800CC2D0[D_800CC26D - 100].field_18 + 70.0f;
                    arg0->field_20 = 20.0f;
                    func_1505959C(&D_800CC2D0[D_800CC26D - 100], D_800C3E78);
                    arg0->field_13C = D_800CC26D;
                    D_800D1580 = 0xFF010074;
                    func_1506E8D8();
                }
            }
            if (arg0->field_13C != 0) {
                if (arg0->field_25C & 2) {
                    s32 slot;

                    arg0->field_25C &= ~2;
                    slot = arg0->field_13C - 100;
                    rider = &D_800CC2D0[slot];
                    rider->field_13D = 0;
                    rider->field_3C = arg0->field_3C;
                    rider->field_232 = 0x21;
                    rider->field_218 = 0;
                    rider->field_104 = 0;
                    rider->field_F8 &= ~0x400;
                    arg0->field_13C = 0;
                    arg0->field_20 = 0.0f;
                    D_800D1580 = 0x76;
                    func_1506E8D8();
                }
            } else if ((D_800CC288 & 0x2000) && (arg0->field_103 == 0)) {
                count = 0;
                if (D_800BE9F0 == 0x3C) {
                    for (index = 0; index < 24; index++) {
                        if ((D_800CC5FC[index].field_0 != 0) && (D_800CC5FC[index].field_4 == 0x25)) {
                            count++;
                        }
                    }
                    if (count < 5) {
                        D_800D1580 = 6;
                        arg0->field_103 = 4;
                        func_15073FA0();
                    }
                }
            }
        }
        if (arg0->field_28 <= floor) {
            arg0->field_3C *= D_800A19C8;
            if ((D_800CC284->buttons & 0x4000) || (arg0->field_86 != 0) || (arg0->field_13C != 0)) {
                if (arg0->field_13C != 0) {
                    if (arg0->field_20 < -10.0f) {
                        D_800D1580 = 0xFF0100A7;
                        func_1506E5FC();
                        D_800D1580 = 0xFF060372;
                        func_1506E8D8();
                    }
                } else if (arg0->field_18 < 0.0f) {
                    D_800D1580 = 0xFF010072;
                    func_1506E8D8();
                }
                if (arg0->field_13C == 0) {
                    arg0->field_20 = 20.0f;
                } else if (arg0->field_86 == 0) {
                    arg0->field_20 = 38.0f;
                }
                pitch = -80.0f;
            } else {
                // RULE-EXCEPTION: multiply by -1.0f, the reference loads -1.0 (0x150F414C lui $at,0xBF80) and multiplies (0x150F4228 mul.s); -speed scores 1030
                arg0->field_20 = speed * -1.0f;
                arg0->field_102 = 0;
                arg0->field_28 = D_800A19CC;
                arg0->field_B8 = 0.0f;
            }
        }
        if (!(D_800CC284->buttons & 0x10)) {
            arg0->field_B8 += 20.0f;
        } else {
            arg0->field_20 = arg0->field_B8 * D_800A19D0;
        }
        if (arg0->field_86 != 0) {
            arg0->field_83 = 0;
            if ((fabsf(pitch) > 8.0f) || (arg0->field_C0 > 7.0f)) {
                animSpeed = 1.0f;
            } else {
                animSpeed = 0.5f;
            }
        } else {
            animSpeed = func_150F34A0((s32) arg0, pitch);
        }
        anim = 0xF;
        if ((arg0->field_B8 > 40.0f) && (pitch > 20.0f)) {
            anim = 0x11;
        }
        if ((arg0->field_3C < 20.0f) && (arg0->field_C0 <= 0.0f) && (pitch == 0.0f)) {
            anim = 0x18;
        }
        // RULE-EXCEPTION: int zero, 0x150F4354 mtc1 $zero,$ft0 is scheduled ahead of the compare; 0.0f scores 240
        if (arg0->field_3C < 0) {
            anim = 0x1F;
        }
        if (arg0->field_13C != 0) {
            anim = 0x17;
            animSpeed += D_800A19D4;
        }
        // RULE-EXCEPTION: value-neutral mask, plain anim scores 240 (0x150F430C li $v0,15 keeps anim out of $a1); most units and the callee draft declare arg1 s32
        func_1505E650(arg0, anim & 0xFFFF, animSpeed, 9.0f, 0.0f, 0.0f, 0);
    }
}
