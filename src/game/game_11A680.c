#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_11A680.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_resource_helpers.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150ED748
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

/* Call context: func_15144BC8: unique active project prototype */
f32 func_15144BC8(f32);

f32 func_150ED1D0(f32 arg0, f32 arg1) {
    f32 temp_fv0;
    f32 var_fv1;

    arg0 = func_15144BC8(arg0);
    temp_fv0 = func_15144BC8(func_15144BC8(arg1) - arg0);
    var_fv1 = temp_fv0;
    if (temp_fv0 > 180.0f) {
        var_fv1 = -360.0f + temp_fv0;
    }
    return var_fv1;
}
typedef struct {
    u8 pad_0[0x14];
    f32 field_14;
    u8 pad_18[4];
    f32 field_1C;
    u8 pad_20[0x20];
    f32 field_40;
} Game11A680Position;

s32 func_1505A630(f32, f32, s32);

f32 func_150ED234(Game11A680Position *arg0, Game11A680Position *arg1) {
    return func_150ED1D0((f32)(func_1505A630(arg1->field_14 - arg0->field_14,
                                     arg0->field_1C - arg1->field_1C, 0) + 0x4000) * 0.005493164f,
                  arg0->field_40);
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 func_15047C00(f32);
f32 func_15047D60(f32);
f32 func_15048408(f32);
f32 func_150484A0(f32, f32);
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_151EFEB8(void *, s32);

typedef struct {
    u8 pad_0[0x14];
    f32 field_14;
    f32 field_18;
    f32 field_1C;
    u8 pad_20[0x20];
    f32 field_40;
    u8 pad_44[0x190];
    s32 field_1D4;
} Game11A680PositionR42;
f32 func_150ED298(Game11A680PositionR42 *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    s32 transform;
    f32 dx;
    f32 discriminant;
    f32 x;
    f32 y;
    f32 z;
    f32 secondTime;
    f32 speedY;
    f32 speedX;
    f32 root;
    f32 height;
    f32 distance;
    f32 dz;
    f32 result;
    f32 time;
    f32 matrix[16];
    // RULE-EXCEPTION: constant local, one mtc1 at 0x150ED448 feeds the mul/div at 0x150ED468-0x150ED52C from $f18; literals score 860
    f32 gravity = -2.5f;

    if (arg0->field_1D4 != 0) {
        // RULE-EXCEPTION: reread, the reference keeps the field in $v1 with $v0 unused (0x150ED2AC lw $v1,0x1D4($a0)); copying before the test, or using the field directly, scores 15
        transform = arg0->field_1D4;
        func_151EFEB8(matrix, transform + 0xC0);
        func_150A7960(matrix, 0.0f, 0.0f, 1.0f, &x, &y, &z);
        x -= matrix[12];
        y -= matrix[13];
        z -= matrix[14];
        arg1 = func_150484A0(y, sqrtf(x * x + z * z)) * 57.295776f;
        if (arg1 > 180.0f) {
            arg1 -= 360.0f;
        }
        x = matrix[12];
        y = matrix[13];
        z = matrix[14];
    } else {
        x = arg0->field_14;
        y = arg0->field_18;
        z = arg0->field_1C;
    }
    dx = arg2 - x;
    height = arg3 - y;
    dz = arg4 - z;
    distance = sqrtf(dx * dx + dz * dz) - arg5;
    if (distance < 100.0f) {
        distance = 100.0f;
    }
    result = 5000.0f;
    speedX = func_15047C00(arg1 * 0.017453292f) * 148.25f;
    speedY = func_15047D60(arg1 * 0.017453292f) * 148.25f;
    // RULE-EXCEPTION: integer 2, the reference multiplies by 2.0 (mul.s at 0x150ED470); 2.0f scores 1055
    discriminant = speedY * speedY + 2 * (height * gravity);
    if (discriminant > 0.0f) {
        root = sqrtf(discriminant);
        time = (-speedY - root) / gravity;
        if (time > 0.0f) {
            secondTime = (-speedY + root) / gravity;
            if (secondTime > 0.0f && time < secondTime) {
                time = secondTime;
            }
        }
        if (time > 0.0f) {
            // RULE-EXCEPTION: in-place update, mul.s $f2,$f2,$f10 at 0x150ED504; a separate product scores 635
            time *= speedX;
            result = distance - time;
        }
    } else {
        result = (func_15048408(sqrtf(-2.0f * height * gravity) * 0.0067453627f) * 57.295776f - arg1) * 1000.0f;
    }
    return result;
}
extern u8 D_800BE616;
extern u32 *D_800BE728;
extern u8 D_800CC2D0[];

void func_150ED578(void *arg0) {
    u8 var_v0;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v1;

    temp_v0 = *(u8 **)((u8 *)arg0 + 0x31C);
    if ((temp_v0 != 0) && (*(u8 *)(temp_v0 + 0x84) == 0)) {
        if (D_800BE616 != 0) {
            var_v0 = *(u8 *)((u8 *)arg0 + 0x127);
        } else {
            var_v0 = *(u8 *)((u8 *)arg0 + 0x124);
        }
        if ((*(u16 *)D_800BE728[var_v0] & 0x10) != 0) {
            temp_v1 = D_800CC2D0 + (var_v0 * 0x32C);
            if (*(u8 *)(*(u8 **)(temp_v1 + 0x31C) + 0x197) != 0) {
                temp_v0_2 = *(u8 **)(temp_v1 + 0x318);
                if (temp_v0_2 != 0) {
                    *(u8 *)((u8 *)arg0 + 0x2FC) |= (1 << *(u8 *)(temp_v0_2 + 0x23D));
                }
            }
        }
    }
}
void func_15062FC0(void *, s32, s32, s32, s32, s32, s32, s32);

void func_150ED638(void *arg0, s32 arg1, s32 arg2) {
    s32 temp;
    s32 width;

    arg1 = (arg1 < -0x2D) ? -0x2D : (arg1 > 0x2D) ? 0x2D : arg1;
    arg2 = (arg2 < -0x2D) ? -0x2D : (arg2 > 0x2D) ? 0x2D : arg2;
    if (*(u8 *)((u8 *)arg0 + 4) == 0x28) {
        width = 0x7C;
    } else {
        temp = arg1;
        arg1 = arg2;
        width = 0x1C;
        arg2 = temp;
    }
    func_15062FC0(arg0, 0, 0, 0x800, 0x800, width, -arg2 * 7, 0);
    func_15062FC0(arg0, 1, width, 0x800, 0x800, width, -arg1 * 7, 0);
}
typedef struct Game11A680State {
    u8 pad0[0x75];
    s8 field_75;
    u8 pad76[2];
    u8 field_78;
    u8 pad79[0xB];
    u8 field_84;
    u8 pad85[0x9B];
    u8 field_120;
    u8 pad121[7];
    u8 field_128;
    s8 field_129;
    s8 field_12A;
    u8 pad12B;
    u16 field_12C;
    u8 pad12E[0x3E];
    f32 field_16C;
    f32 field_170;
    u8 pad174[0x23];
    u8 field_197;
    u8 pad198[0x20];
    f32 field_1B8;
    f32 field_1BC;
} Game11A680State;

typedef struct Game11A680Actor {
    s32 field_0;
    u8 field_4;
    u8 pad5[0xF];
    f32 field_14;
    f32 field_18;
    f32 field_1C;
    f32 field_20;
    u8 pad24[4];
    f32 field_28;
    u8 pad2C[0x10];
    f32 field_3C;
    f32 field_40;
    f32 field_44;
    u8 pad48[0x1C];
    u8 field_64;
    u8 field_65;
    u8 pad66[6];
    s8 field_6C;
    s8 field_6D;
    u8 pad6E[0xA];
    s16 field_78;
    u16 field_7A;
    u8 pad7C[0xD];
    u8 field_89;
    u8 pad8A[0x2E];
    f32 field_B8;
    u8 padBC[8];
    f32 field_C4;
    u8 padC8[8];
    s8 field_D0;
    u8 padD1[0x23];
    s32 field_F4;
    s32 field_F8;
    u8 padFC[8];
    u8 field_104;
    u8 pad105[0xF];
    f32 field_114;
    u8 pad118[0xC];
    u8 field_124;
    u8 field_125;
    u8 pad126;
    u8 field_127;
    u8 field_128;
    u8 pad129[0x13];
    u8 field_13C;
    u8 pad13D[0x6D];
    s16 field_1AA;
    u8 pad1AC[0x1E];
    u8 field_1CA;
    u8 pad1CB[0x4D];
    s32 field_218;
    s16 field_21C;
    u8 pad21E[0xD];
    s8 field_22B;
    u8 pad22C[6];
    u8 field_232;
    u8 pad233[0x11];
    s16 field_244;
    u8 pad246;
    s8 field_247;
    s8 field_248;
    u8 pad249[0x13];
    s32 field_25C;
    u8 pad260[0x84];
    s16 field_2E4;
    s16 field_2E6;
    u8 pad2E8[0x14];
    u8 field_2FC;
    u8 pad2FD[0x1F];
    Game11A680State *state;
    u8 pad320[0xC];
} Game11A680Actor;

typedef struct Game11A680View {
    u8 pad0[0x2BC];
    f32 target[3];
    u8 pad2C8[0x30];
    f32 origin[3];
    u8 pad304[0xD0];
    Game11A680State *state;
    u8 pad3D8[0x5C8];
} Game11A680View;

typedef struct Game11A680Pad {
    u8 flags;
    u8 pad1;
    s8 field_2;
    s8 field_3;
    u8 pad4[2];
} Game11A680Pad;

typedef struct Game11A680Slot {
    Game11A680State *state;
} Game11A680Slot;

f32 func_15047C00(f32);
f32 func_15047D60(f32);
f32 func_150484A0(f32, f32);
void func_1505327C(void *, f32, f32, s32, s32);
s32 func_1507BB28(s32, s32);
s32 func_1508DAEC(s32, s32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
f32 func_150ED298(Game11A680PositionR42 *, f32, f32, f32, f32, f32);
s32 func_1514D3B0(void *, s16, s32, s32);
void func_15052F9C(void *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_151452C4(f32 *, f32 *, f32 *, f32, f32 *, f32 *, f32 *, f32 *);
extern s8 D_8008FD8C;
extern f32 D_800A15AC;
extern f32 D_800A15B0;
extern f32 D_800A15B4;
extern f32 D_800A15B8;
extern f32 D_800A15BC;
extern f32 D_800A15C0;
extern f32 D_800A15C4;
extern f32 D_800A15C8;
extern f32 D_800A15CC;
extern f32 D_800A15D0;
extern f32 D_800A15D4;
extern f32 D_800A15D8;
extern f32 D_800A15DC;
extern f32 D_800A15E0;
extern f32 D_800A15E4;
extern f32 D_800A15E8;
extern f32 D_800A15EC;
extern u16 D_800BE710[];
extern u8 D_800BE748[];
extern f32 D_800BE9A4;
extern s32 D_800BE9E4;
extern u8 D_800C3E78;
extern s32 D_800CC268;
extern s32 D_800CC288;
extern Game11A680Slot D_800CC5EC[];
extern Game11A680View *D_800DBFF0;
extern s8 D_800E0BCE[];
f32 fabsf(f32);
#pragma intrinsic(fabsf)

#if 0 /* CONKER_DEFERRED_CANDIDATE func_150ED748 CURRENT (36504) */
void func_150ED748(Game11A680Actor *arg0) {
    s32 pilot;
    s32 delta;
    s32 active;
    u8 steering;
    u8 driver;
    u16 heading;
    s32 step;
    s32 left;
    s32 boost;
    s32 right;
    f32 speed;
    s8 lean;
    f32 turn;
    f32 followDx;
    f32 followDz;
    f32 followPitch;
    f32 aimTurn;
    f32 aimWeight;
    f32 aimDx;
    f32 aimDz;
    s32 flip;
    f32 aimDist;
    f32 aimLimit;
    Game11A680Actor *other;
    f32 weight;
    f32 angle;
    f32 offsetX;
    f32 offsetZ;
    f32 tilt;
    f32 bearing;
    f32 range;
    f32 hitX;
    f32 clampLimit;
    f32 aimPitch;
    f32 inverse;
    f32 targetY;
    f32 viewPitch;
    f32 best;
    s32 i;
    s32 target;
    s32 count;
    s32 found;
    f32 viewYaw;
    f32 cosine;
    s32 j;
    s32 hit;
    f32 point[3];
    f32 dir[3];
    f32 hitDist;
    f32 normal[3];
    f32 nearest[3];
    f32 contact;
    f32 hitPad;
    Game11A680View *view;
    Game11A680State *state;
    f32 sine;
    Game11A680Actor *actor;
    Game11A680Actor *player;
    Game11A680Pad *pad;
    s32 index;

    active = 1;
    if (D_800BE616 != 0) {
        pilot = arg0->field_127;
    } else {
        pilot = 0;
    }
    arg0->field_2FC = 0;
    arg0->field_124 = 0;
    steering = 0;
    driver = arg0->field_124;
    heading = arg0->field_7A;
    arg0->field_247 = 0x10;
    arg0->field_248 = 8;
    if (D_800BE616 == 0) {
        if (arg0->field_13C != 0) {
            steering = 1;
            if (fabsf(arg0->field_3C) > 5.0f) {
                arg0->field_D0 = 1;
                arg0->field_114 = 2.0f;
                if (arg0->field_3C < 0.0f) {
                    arg0->field_D0 = 2;
                }
            }
        }
    } else {
        driver = arg0->field_127;
        if (driver != 0xFF) {
            if (D_800CC5EC[driver * 0xCB].state->field_84 == 0) {
                steering = 1;
            }
            player = (Game11A680Actor *)(D_800CC2D0 + driver * 0x32C);
            if (player->field_1CA != 0) {
                if (player->state->field_128 & 0x80) {
                    if (player->state->field_12C != 0) {
                        arg0->field_125 = 0xFF;
                        if (D_800BE9E4 < player->state->field_12C) {
                            player->state->field_12C -= D_800BE9E4;
                        } else {
                            player->state->field_12C = 0;
                            func_1508DAEC(driver, 0);
                            arg0->field_125 = 0;
                        }
                    }
                } else if ((player->state->field_128 & 0x10) && player->state->field_12C == 0) {
                    func_1508DAEC(driver, 0);
                }
            }
        }
    }
    if (steering != 0) {
        player = (Game11A680Actor *)(D_800CC2D0 + driver * 0x32C);
        speed = 0.0f;
        boost = 0;
        active = player->field_1CA;
        if (active != 0) {
            pad = &((Game11A680Pad *)D_800BE748)[driver];
            lean = pad->field_2;
            arg0->field_247 = 0x32;
            arg0->field_248 = 0x32;
            speed = D_800A15AC;
            if (player->state->field_128 & 1) {
                if ((*(u16 *)D_800BE728[driver] & 0x8000) && player->state->field_12C != 0) {
                    arg0->field_247 = 0x1C;
                    arg0->field_248 = 0x1C;
                    pad->field_3 = 0x50;
                    speed = 2.0f * D_800A15AC;
                    if (D_800BE9E4 < player->state->field_12C) {
                        player->state->field_12C -= D_800BE9E4;
                    } else {
                        player->state->field_12C = 0;
                        func_1508DAEC(driver, 0);
                        boost = 0;
                    }
                }
            }
            step = (s16)(((f32)(s16)(18.0f - arg0->field_3C * (D_800A15B0 / speed)) * 0.5f + 9.0f) * D_800BE9A4);
            if (step < 0xA) {
                step = 0xA;
            }
            if ((*(u16 *)D_800BE728[driver] & 0x10) && ((player->state->field_128 & 2) || D_800BE616 == 0)) {
                speed = 0.0f;
                boost = 0x1F;
                lean = 0;
                arg0->field_22B = 0;
                arg0->field_3C = 0.0f;
            }
            arg0->field_22B += (lean - arg0->field_22B) / 4;
            if (D_800BE616 != 0) {
                arg0->field_22B = lean;
            }
            if (lean == 0 && arg0->field_22B >= -4 && arg0->field_22B < 5) {
                arg0->field_22B = 0;
            }
            arg0->field_F4 |= 0x40;
            arg0->field_78 = arg0->field_7A - arg0->field_22B * step;
            index = driver;
            if (D_800BE616 != 0 && driver < 2 && D_800E0BCE[driver] != 0) {
                index = D_800E0BCE[driver];
            }
            if (D_800BE710[index] & 0x2000) {
                arg0->field_21C = 0;
                arg0->field_218 = func_1507BB28(0, 2);
            }
        }
        if (arg0->field_89 != 0) {
            speed = 0.0f;
            arg0->field_89--;
        }
        arg0->field_44 = ((Game11A680Pad *)D_800BE748)[driver].field_3 * speed;
        player->state->field_75 = boost;
        player->state->field_78 = boost;
    } else if (D_800C3E78 < D_8008FD8C) {
        func_1504C854((struct Game77BE0State *)arg0);
        if (driver < 4 && (*(u16 *)D_800BE728[driver] & 0x2000)) {
            D_800CC288 = 0x2000;
        }
        if (D_800CC288 & 0x2000) {
            arg0->field_244 = 1;
        }
    }
    arg0->field_247 = 0x32;
    arg0->field_248 = 0x32;
    if (D_800BE616 == 0 || D_800C3E78 >= D_8008FD8C || arg0->state->field_120 == 0) {
        func_15052590((struct Game7FA40Owner *)arg0);
    }
    if (arg0->field_0 == 0) {
        return;
    }
    if (arg0->field_232 == 0xD) {
        func_15052F9C(arg0, 180.0f, 5, 0x44, 1, 0x10, 0xFF, 0, 0, 0);
    } else if (D_800BE616 == 0 && (D_800CC268 & 1)) {
        other = (Game11A680Actor *)(D_800CC2D0 + arg0->field_124 * 0x32C);
        if (other->field_65 == 0 && other->state->field_78 == 0 && (arg0->field_25C & 0x400)) {
            if (other->field_44 > 15.0f && other->field_20 > 10.0f) {
                func_1505327C(arg0, 68.0f, 4.0f, 0xD, 5);
            } else if (other->field_89 == 0 && other->field_28 > 70.0f && other->field_104 == 0 &&
                       func_1505A6F8(other, arg0) < 100.0f) {
                func_15052F9C(arg0, 180.0f, 5, 0x44, 1, 0x10, 0xFF, 0, 1, 0);
            }
        }
    }
    right = 0;
    left = 0;
    if (arg0->field_1CA != 0) {
        turn = arg0->field_3C;
        delta = (s16)(arg0->field_7A - heading) / 70;
        if (fabsf(arg0->field_44) > 4.0f) {
            turn = turn * D_800A15B8 + arg0->field_44 * (D_800A15B4 * 1.0f);
        }
        left = (s32)turn + (s16)delta;
        right = (s32)turn - (s16)delta;
    }
    func_150ED638(arg0, left, right);
    if (arg0->field_4 == 0x77 || arg0->field_4 == 0x28) {
        if (arg0->field_3C > 5.0f && arg0->field_44 <= 0.0f) {
            flip = 1;
        } else {
            flip = 0;
            if (arg0->field_3C < -5.0f && arg0->field_44 >= 0.0f) {
                flip = 1;
            }
        }
        if (flip != 0) {
            func_1514D3B0(arg0, 0x19, 0xD, 0);
        } else {
            func_1514D3B0(arg0, 0x19, 0xE, 0);
        }
        arg0->field_6C = (flip != 0 ? 0xC : 0xF) + 0xA;
        arg0->field_6D = 0x13;
    }
    if (((Game11A680Actor *)(D_800CC2D0 + pilot * 0x32C))->state->field_84 != 0) {
        if (arg0->state->field_129 >= 0) {
            other = (Game11A680Actor *)(D_800CC2D0 + arg0->state->field_129 * 0x32C);
            followDx = other->field_14 - arg0->field_14;
            followDz = other->field_1C - arg0->field_1C;
            range = other->field_3C * (sqrtf(followDx * followDx + followDz * followDz) / 200.0f);
            angle = other->field_40 * D_800A15BC;
            offsetX = func_15047D60(angle) * range;
            offsetZ = func_15047C00(angle) * range;
            other->field_14 += offsetX;
            other->field_1C += offsetZ;
            bearing = func_150ED234((Game11A680Position *)arg0, (Game11A680Position *)other) * D_800A15C0;
            sine = func_15047D60(bearing);
            hitX = func_15047C00(arg0->field_C4 * D_800A15C4) * sine;
            cosine = func_15047C00(bearing);
            tilt = arg0->state->field_12A;
            followPitch = func_150484A0(hitX * 1000.0f, func_15047C00(arg0->field_B8 * D_800A15C8) * cosine * 1000.0f) * D_800A15CC;
            weight = tilt * 400.0f;
            arg0->state->field_1BC -= func_150ED1D0(followPitch + tilt * 10.0f, arg0->state->field_1BC) * 0.125f;
            arg0->state->field_1B8 += func_150ED298(arg0, arg0->state->field_1B8 - arg0->field_B8, other->field_14,
                                                    other->field_18, other->field_1C, weight) * D_800A15D0;
            other->field_14 -= offsetX;
            other->field_1C -= offsetZ;
        } else {
            arg0->state->field_1BC *= D_800A15D4;
            arg0->state->field_1B8 *= D_800A15D4;
        }
    } else if (steering != 0 && active != 0) {
        best = 0.0f;
        aimLimit = 3.0f * D_800BE9A4;
        target = -1;
        found = 0;
        count = D_8008FD8C;
        if (D_800BE616 != 0 && pilot < 2 && D_800E0BCE[pilot] != 0) {
            found = D_800E0BCE[pilot] + 1;
        } else {
            pad = &((Game11A680Pad *)D_800BE748)[pilot];
            if (pad->flags & 1) {
                arg0->state->field_1BC += aimLimit;
            }
            if (pad->flags & 2) {
                arg0->state->field_1BC -= aimLimit;
            }
        }
        if (((Game11A680Actor *)(D_800CC2D0 + driver * 0x32C))->state->field_197 != 0) {
            found = pilot + 1;
        }
        if (D_800BE616 == 0) {
            count = 0x19;
        }
        if (found == 0) {
            for (i = 0; i < count; i++) {
                if (i != pilot) {
                    actor = (Game11A680Actor *)(D_800CC2D0 + i * 0x32C);
                    if (D_800BE616 != 0 || (actor->field_F8 & 0x40)) {
                        aimTurn = func_150ED1D0(func_150ED234((Game11A680Position *)arg0, (Game11A680Position *)actor),
                                                arg0->state->field_1BC);
                        if (aimTurn < 0.0f) {
                            aimTurn = -aimTurn;
                        }
                        aimWeight = 35.0f - aimTurn;
                        if (aimWeight < 0.0f) {
                            aimWeight = 0.0f;
                        }
                        if (aimWeight > 0.0f) {
                            aimDx = arg0->field_14 - actor->field_14;
                            aimDz = arg0->field_1C - actor->field_1C;
                            aimDist = sqrtf(aimDx * aimDx + aimDz * aimDz);
                            if (aimDist < D_800A15D8) {
                                if (aimDist < 1.0f) {
                                    aimDist = 1.0f;
                                }
                                if (best < aimWeight / aimDist) {
                                    best = aimWeight / aimDist;
                                    target = i;
                                }
                            }
                        }
                    }
                }
            }
            if (target != -1) {
                other = (Game11A680Actor *)(D_800CC2D0 + target * 0x32C);
                if (D_800BE616 != 0) {
                    targetY = other->field_18 + 40.0f;
                } else {
                    targetY = other->field_1AA;
                }
                aimPitch = func_150ED298(arg0, 0.0f, other->field_14, targetY, other->field_1C, 0.0f) * D_800A15DC;
                clampLimit = 4.0f * D_800BE9A4;
                if (clampLimit < aimPitch) {
                    aimPitch = clampLimit;
                }
                if (aimPitch < -clampLimit) {
                    aimPitch = -clampLimit;
                }
                arg0->state->field_1B8 += aimPitch;
            } else {
                arg0->state->field_1B8 *= D_800A15E0;
            }
        } else {
            view = &D_800DBFF0[found - 1];
            state = view->state;
            if (state->field_197 != 0) {
                viewPitch = -state->field_170 - arg0->field_B8;
                viewYaw = (arg0->field_40 - 90.0f) - state->field_16C;
                while (viewPitch > 180.0f) {
                    viewPitch -= 360.0f;
                }
                while (viewPitch < -180.0f) {
                    viewPitch += 360.0f;
                }
                while (viewYaw > 180.0f) {
                    viewYaw -= 360.0f;
                }
                while (viewYaw < -180.0f) {
                    viewYaw += 360.0f;
                }
                arg0->state->field_1B8 = viewPitch;
                arg0->state->field_1BC = viewYaw;
            } else {
                dir[0] = view->target[0] - view->origin[0];
                dir[1] = view->target[1] - view->origin[1];
                dir[2] = view->target[2] - view->origin[2];
                inverse = 1.0f / sqrtf(dir[2] * dir[2] + (dir[0] * dir[0] + dir[1] * dir[1]));
                dir[0] *= inverse;
                dir[1] *= inverse;
                dir[2] *= inverse;
                hitDist = D_800A15E4;
                hit = func_150AC9C0(view->origin[0], view->origin[1], view->origin[2], dir[0], dir[1], dir[2], NULL,
                                    NULL, &point[0], &point[1], &point[2], &hitDist, NULL, NULL, 0.0f);
                if (hit != 0) {
                    hit = 1;
                }
                actor = (Game11A680Actor *)D_800CC2D0;
                for (j = 0; j < D_8008FD8C; j++, actor++) {
                    if (arg0->field_128 != actor->field_128) {
                        point[0] = actor->field_14 - view->origin[0];
                        point[2] = actor->field_1C - view->origin[2];
                        if (sqrtf(point[0] * point[0] + point[2] * point[2]) + 200.0f < hitDist) {
                            if (func_151452C4(view->origin, dir, &actor->field_14, 150.0f, normal, nearest, &contact,
                                              &hitPad) != 0 &&
                                contact < hitDist) {
                                hitDist = contact;
                                hit = 2;
                            }
                        }
                    }
                }
                state->field_128 &= ~0x40;
                if (hit != 0) {
                    if (hit == 2) {
                        state->field_128 |= 0x40;
                    }
                    point[0] = dir[0] * hitDist + view->origin[0];
                    point[1] = dir[1] * hitDist + view->origin[1];
                    point[2] = dir[2] * hitDist + view->origin[2];
                    arg0->state->field_1B8 += func_150ED298(arg0, 0.0f, point[0], point[1], point[2], 0.0f) * D_800A15E8;
                } else {
                    arg0->state->field_1B8 *= D_800A15EC;
                }
            }
        }
    }
    if (arg0->state->field_1B8 < -20.0f) {
        arg0->state->field_1B8 = -20.0f;
    }
    if (arg0->state->field_1B8 > 80.0f) {
        arg0->state->field_1B8 = 80.0f;
    }
    if (arg0->state->field_1BC > 360.0f) {
        arg0->state->field_1BC -= 360.0f;
    }
    if (arg0->state->field_1BC < 0.0f) {
        arg0->state->field_1BC += 360.0f;
    }
    arg0->field_2E4 = arg0->state->field_1BC * 50.0f;
    arg0->field_2E6 = -(s32)(arg0->state->field_1B8 * 50.0f);
}
#endif /* CONKER_DEFERRED_CANDIDATE func_150ED748 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_11A680/func_150ED748.s")
void func_151254F4(void *, s32);
void func_1517F488(s32, s32, s32, s32, s32, s32);
extern u8 D_800BE748[];

void func_150EEC84(u8 *arg0) {
    u8 *temp_v1;
    u8 *temp_s0;
    s32 var_a1;
    arg0[5] = 3;
    *(s16 *)(arg0 + 0xE4) = 0;
    arg0[0x125] = 0xFF;
    arg0[0x328] = 0;
    if (*(u8 **)(arg0 + 0x318) != NULL) {
        temp_s0 = *(u8 **)(arg0 + 0x318);
        var_a1 = 0;
        if (temp_s0[0x23D] == 3) {
            var_a1 = 1;
        }
        func_151254F4(temp_s0, var_a1);
        (*(u8 **)(arg0 + 0x31C))[0x78] = 0x29;
        *(u16 *)(D_800BE748 + (var_a1 * 6)) &= 0xFFEF;
        temp_v1 = D_800CC2D0 + var_a1 * 0x32C;
        temp_v1[0x2FC] |= 1 << temp_s0[0x23D];
        if (temp_v1[0x10A] != 0) {
            func_1517F488(0xFF, 0, 0, 0xB4, 0x14, temp_s0[0x23D]);
            temp_v1[0x10A] = 0;
        }
    }
}
void func_151045E0(s32, s32, s32);

void func_150EEDA8(void *arg0) {
    if (*(u8 *)((u8 *)arg0 + 5) != 3) {
        func_151045E0((s32)arg0, 0xF, 0x437A0000);
        *(u8 *)((u8 *)arg0 + 5) = 3;
        *(s16 *)((u8 *)arg0 + 0xE4) = 0;
        *(u8 *)((u8 *)arg0 + 0x125) = 0xFF;
    }
    func_15052590(arg0);
}
