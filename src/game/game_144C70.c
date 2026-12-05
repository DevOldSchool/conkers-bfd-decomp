#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_144C70.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151177C0
 * - func_151193F4
 * - func_151196D4
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_15104A80(void *);
extern s32 D_800BE9F0;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151177C0 CURRENT (2220) */
void func_151177C0(void *arg0) {
    void (*var_t0)(void *);
    s16 temp_v0_2;
    s16 temp_v0_3;
    s32 var_a1;
    s32 var_a2;
    s32 var_a3;
    s32 var_t1;
    s32 var_v0;
    u16 temp_v1;
    u8 temp_t9;
    u8 temp_v0;

    temp_v0 = *(u8 *)((u8 *)arg0 + 0x73);
    temp_v1 = *(u16 *)((u8 *)arg0 + 0x54);
    var_a1 = 0x28;
    var_t1 = 3;
    var_a2 = 0;
    var_t0 = 0;
    var_a3 = temp_v0 & 3;
    if ((temp_v1 == 0x800B) && (D_800BE9F0 == 0xC)) {
        var_a1 = 0x22;
    } else if (D_800BE9F0 == 0x31) {
        var_a1 = 0x14;
        var_a2 = 1;
    } else if (D_800BE9F0 == 0xA) {
        var_a1 = 0x14;
        var_a2 = 1;
    } else if (D_800BE9F0 == 0x34) {
        var_a1 = 0xA;
        var_a2 = 1;
        var_t1 = 6;
        var_t0 = func_15104A80;
    } else if (temp_v1 == 4) {
        var_a1 = 0xF;
    }
    var_v0 = *(s32 *)((u8 *)arg0 + 0x7C);
    if (var_v0 == 0) {
        var_v0 = *(s16 *)((u8 *)arg0 + 0x12) | 0x80000000;
        *(s32 *)((u8 *)arg0 + 0x7C) = var_v0;
    }
    if (var_a3 == 3) {
        temp_v0_2 = (s16) var_v0 - var_a1;
        if (temp_v0_2 != *(s16 *)((u8 *)arg0 + 0x12)) {
            *(s16 *)((u8 *)arg0 + 0x12) = temp_v0_2;
        }
        if ((var_a2 != 0) && !(*(u8 *)((u8 *)arg0 + 0x4F) & 4) && !(temp_v0 & 4)) {
            var_a3 = 1;
        }
    } else if (var_a3 == 0) {
        if ((s16) ((s16) var_v0 - var_a1) != *(s16 *)((u8 *)arg0 + 0x12)) {
            *(s16 *)((u8 *)arg0 + 0x12) = (s16) var_v0;
        }
    } else if (var_a3 == 2) {
        temp_v0_3 = (s16) var_v0 - var_a1;
        *(s16 *)((u8 *)arg0 + 0x12) = (s16) (*(s16 *)((u8 *)arg0 + 0x12) - var_t1);
        if (temp_v0_3 >= *(s16 *)((u8 *)arg0 + 0x12)) {
            *(s16 *)((u8 *)arg0 + 0x12) = temp_v0_3;
            var_a3 = 3;
            if (var_t0 != 0) {
                var_t0(arg0);
            }
        }
    } else if (var_a3 == 1) {
        *(s16 *)((u8 *)arg0 + 0x12) = (s16) (*(s16 *)((u8 *)arg0 + 0x12) + 3);
        if (*(s16 *)((u8 *)arg0 + 0x12) >= (s16) var_v0) {
            *(s16 *)((u8 *)arg0 + 0x12) = (s16) var_v0;
            var_a3 = 0;
        }
    }
    temp_t9 = *(u8 *)((u8 *)arg0 + 0x73) & 0xFFFC;
    *(u8 *)((u8 *)arg0 + 0x73) = temp_t9;
    *(u8 *)((u8 *)arg0 + 0x73) = (u8) (temp_t9 | var_a3);
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151177C0 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_144C70/func_151177C0.s")
f32 func_15047C00(f32);                             /* extern */
f32 func_15047D60(f32);                             /* extern */
s32 func_150AD9A0(s32, s32, s32);              /* extern */
extern f32 D_800A2FDC;
extern f32 D_800A2FE0;
extern f32 D_800A2FE4;
extern f32 D_800A2FE8;
extern f32 D_800A2FEC;
extern f32 D_800A2FF0;
extern s32 D_800BE9E4;

void func_151179BC(void *arg0) {
    s16 x;
    s16 y;
    s16 z;
    s16 speed;
    s32 cur;
    s32 dist;
    f32 fdist;
    f32 m;
    s32 state;
    s32 delay;
    f32 cx;
    f32 sx;
    f32 cy;
    f32 sy;
    f32 cz;
    f32 sz;

    state = *(u8 *)((u8 *)arg0 + 0x73) & 3;
    speed = (*(s32 *)((u8 *)arg0 + 0x3C) >> 16) & 0xFFFF;
    delay = *(s32 *)((u8 *)arg0 + 0x3C) & 0xFFFF;
    if (*(s32 *)((u8 *)arg0 + 0x80) == 0) {
        *(s32 *)((u8 *)arg0 + 0x7C) = (*(s16 *)((u8 *)arg0 + 0x12) << 16) | (*(s16 *)((u8 *)arg0 + 0x10) & 0xFFFF);
        *(s32 *)((u8 *)arg0 + 0x80) = *(s16 *)((u8 *)arg0 + 0x14) | 0x80000000;
    }
    x = *(s32 *)((u8 *)arg0 + 0x7C) & 0xFFFF;
    y = *(s32 *)((u8 *)arg0 + 0x7C) >> 16;
    z = *(s32 *)((u8 *)arg0 + 0x80) & 0xFFFF;
    if (state == 0) {
        *(s16 *)((u8 *)arg0 + 0x10) = x;
        *(s16 *)((u8 *)arg0 + 0x12) = y;
        *(s16 *)((u8 *)arg0 + 0x14) = z;
        return;
    }
    cur = func_150AD9A0(x - *(s16 *)((u8 *)arg0 + 0x10), y - *(s16 *)((u8 *)arg0 + 0x12), z - *(s16 *)((u8 *)arg0 + 0x14));
    if (state == 3) {
        if (speed < 0) {
            dist = -speed;
        } else {
            dist = speed;
        }
        if ((delay != 0) && !(*(u8 *)((u8 *)arg0 + 0x4F) & 4) && !(*(u8 *)((u8 *)arg0 + 0x73) & 4)) {
            if (D_800BE9E4 < *(s32 *)((u8 *)arg0 + 0x84)) {
                *(s32 *)((u8 *)arg0 + 0x84) -= D_800BE9E4;
            } else {
                state = 1;
            }
        } else {
            *(s32 *)((u8 *)arg0 + 0x84) = delay;
        }
    } else if (state == 2) {
        dist = cur + 6;
        if (dist >= ((speed < 0) ? -speed : speed)) {
            state = 3;
            if (speed < 0) {
                dist = -speed;
            } else {
                dist = speed;
            }
            *(s32 *)((u8 *)arg0 + 0x84) = delay;
        }
    } else if (state == 1) {
        if (cur < 3) {
            dist = 0;
            state = 0;
        } else {
            dist = cur - 3;
        }
    }
    if (cur != dist) {
        cx = func_15047C00(*(f32 *)((u8 *)arg0 + 0) * D_800A2FDC);
        sx = func_15047D60(*(f32 *)((u8 *)arg0 + 0) * D_800A2FE0);
        cy = func_15047C00(*(f32 *)((u8 *)arg0 + 4) * D_800A2FE4);
        sy = func_15047D60(*(f32 *)((u8 *)arg0 + 4) * D_800A2FE8);
        cz = func_15047C00(*(f32 *)((u8 *)arg0 + 8) * D_800A2FEC);
        sz = func_15047D60(*(f32 *)((u8 *)arg0 + 8) * D_800A2FF0);
        if (speed < 0) {
            dist = -dist;
        }
        fdist = dist;
        m = cx * sy;
        *(s16 *)((u8 *)arg0 + 0x10) = x + fdist * ((m * cz) + (sx * sz));
        *(s16 *)((u8 *)arg0 + 0x12) = y + fdist * ((m * sz) - (sx * cz));
        *(s16 *)((u8 *)arg0 + 0x14) = z + fdist * cx * cy;
    }
    *(u8 *)((u8 *)arg0 + 0x73) &= ~3;
    *(u8 *)((u8 *)arg0 + 0x73) |= state;
}
typedef struct Game144C70NestedState {
    u8 pad0[0x17];
    u8 unk17;
    u8 pad18[0xF];
    u8 unk27;
    u8 pad28[0x2F];
    u8 enabled;
    u8 pad58[0x13];
    u8 unk6B;
    s16 unk6C;
    s16 unk6E;
    s16 unk70;
} Game144C70NestedState;

typedef struct Game144C70EventState {
    s32 kind;
    u8 pad4[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x45];
    u8 unk65;
    u8 pad66[0x80];
    s16 unkE6;
    u8 padE8[0x1C];
    u8 unk104;
    u8 pad105[0x217];
    Game144C70NestedState *nested;
    u8 pad320[0xC];
} Game144C70EventState;

typedef struct Game144C70MotionState {
    f32 angle;
    u8 pad4[0x28];
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    u8 pad38[4];
    s32 packed;
    u8 pad40[0xF];
    u8 flags;
    u8 pad50[0x23];
    u8 motion;
    u16 unk74;
    u8 pad76[6];
    s32 unk7C;
    f32 unk80;
    f32 unk84;
} Game144C70MotionState;

void func_15117D3C(Game144C70MotionState *arg0, Game144C70EventState *arg1) {
    s32 lo;
    s32 motion;

    lo = arg0->packed & 0xFFFF;
    if ((arg1->kind == 1) && (arg0->flags & 4)) {
        motion = arg0->motion;
        if (!(motion & 3) && !(motion & 4) && (lo == 0 || arg1->nested->enabled == 1)) {
            arg0->motion = motion & 0xFFFC;
            arg0->motion |= 2;
        }
    }
}
f32 func_15047C00(f32);
f32 func_15047D60(f32);
extern f32 D_800A2FF4;
extern f32 D_800A2FF8;
extern f32 D_800A2FFC;
extern s32 D_800BE9F0;

void func_15117DA4(u8 *arg0, f32 arg1, f32 arg2, f32 arg3,
                   f32 *arg4) {
    f32 angle;
    f32 sine;
    f32 cosine;
    f32 x;

    if (*(u16 *)(arg0 + 0x54) == 0x8006 && D_800BE9F0 == 0x35) {
        arg0 = func_151149AC(0xFD);
        func_1511F31C(arg0);
        arg2 = D_800A2FF4;
        arg1 = 0.0f;
        arg3 = 0.0f;
    }
    angle = *(f32 *)arg0 * D_800A2FF8;
    sine = func_15047D60(angle);
    cosine = func_15047C00(angle);
    arg4[0] = arg1;
    arg4[1] = (arg2 * cosine) - (arg3 * sine);
    arg4[2] = (arg2 * sine) + (arg3 * cosine);
    angle = *(f32 *)(arg0 + 4) * D_800A2FFC;
    sine = func_15047D60(angle);
    cosine = func_15047C00(angle);
    x = arg4[0];
    arg4[0] = (arg4[2] * sine) + (x * cosine);
    arg4[2] = (arg4[2] * cosine) + (-x * sine);
    arg4[0] += (f32)*(s16 *)(arg0 + 0x10);
    arg4[1] += (f32)*(s16 *)(arg0 + 0x12);
    arg4[2] += (f32)*(s16 *)(arg0 + 0x14);
}
void func_15060A30(s32, void *);
void func_15114D24(void *, s32, s32, s16, s32, s32);
extern s8 D_8008FD8C;
extern Game144C70EventState D_800CC2D0[];
extern f32 D_800A3000;
extern f32 D_800A3108;
extern f32 D_800A310C;
extern f32 D_800A3110;
extern f32 D_800A3114;
extern f32 D_800A3118;
extern f32 D_800A311C;
extern f32 D_800A3120;
extern f32 D_800A3124;
extern f32 D_800A3128;
extern f32 D_800A312C;
extern f32 D_800A3130;
extern f32 D_800A3134;

void func_15117F3C(Game144C70MotionState *arg0) {
    f32 open;
    s32 i;
    f32 speed;
    f32 accel;
    Game144C70EventState *actor;
    Game144C70NestedState *nested;
    f32 dy;
    f32 dz;
    f32 dist;
    s32 flag8;
    s32 sound;
    f32 radius;
    f32 scale;
    Game144C70EventState *found;
    f32 top;
    f32 x;
    f32 y;
    f32 z;
    f32 pos[3];
    Game144C70EventState *other;
    s32 state;
    s32 started;
    s32 flag4;
    s32 timer;
    s32 delta;
    s32 delta2;

    open = 40;
    radius = D_800A3000;
    sound = 0x4B8;
    state = arg0->motion & 3;
    flag4 = arg0->motion & 4;
    flag8 = arg0->motion & 8;
    switch (D_800BE9F0) {
        case 1:
        case 41:
            x = -13.0f;
            y = 76.0f;
            z = 354.0f;
            radius = D_800A3108;
            break;
        case 11:
            x = 70.0f;
            y = 120.0f;
            z = D_800A310C;
            sound = 0x4BA;
            flag8 = 8;
            break;
        case 23:
            x = 0.0f;
            y = 125.0f;
            z = 322.0f;
            break;
        case 40:
            open = 55;
            x = 0.0f;
            y = 99.0f;
            z = 168.0f;
            flag8 = 8;
            break;
        case 53:
            open = 20;
            x = 0.0f;
            y = -328.0f;
            z = D_800A3110;
            break;
        case 47:
            open = 90;
            radius = D_800A3114;
            x = 0.0f;
            y = 61.0f;
            z = 104.0f;
            flag8 = 8;
            break;
        case 60:
            open = 30;
            radius = D_800A3118;
            x = 22.0f;
            y = 13.0f;
            z = D_800A311C;
            flag8 = 8;
            break;
        case 65:
            open = 45;
            if (flag4 == 4) {
                radius = -1.0f;
            }
            x = 0.0f;
            y = 25.0f;
            z = 336.0f;
            flag8 = 8;
            break;
        case 64:
            open = 45;
            x = 0.0f;
            y = 47.0f;
            z = 72.0f;
            flag8 = 8;
            radius = D_800A3120;
            break;
        default:
            return;
    }
    x *= arg0->scaleX;
    y *= arg0->scaleY;
    scale = arg0->scaleZ;
    z *= scale;
    radius *= scale * scale;
    if (arg0->unk7C == 0) {
        arg0->unk7C = 2;
        if (state == 3) {
            arg0->angle = open;
        }
    }
    timer = (arg0->unk7C >> 8) & 0xFF;
    started = arg0->unk7C & 1;
    accel = arg0->unk80;
    speed = arg0->unk84;
    func_15117DA4((u8 *)arg0, x, y, z, pos);
    found = NULL;
    if (state != 3 && state != 1) {
        for (i = 0; i < D_8008FD8C; i++) {
            actor = &D_800CC2D0[i];
            if (actor->unk65 != 0) {
                continue;
            }
            if (actor->unk104 != 0) {
                continue;
            }
            if (actor->nested->unk17 != 0) {
                continue;
            }
            if (actor->nested->unk27 != 0) {
                continue;
            }
            if (actor->nested->unk6B >= 4) {
                continue;
            }
            top = actor->y;
            if (top + 40.0f < pos[1]) {
                dy = top + actor->unkE6 - pos[1];
                dz = actor->z - pos[2];
                dist = dz * dz;
                dist += (actor->x - pos[0]) * (actor->x - pos[0]) + dy * dy;
                if (dist < radius) {
                    found = actor;
                    break;
                }
            }
        }
    }
    if (found == NULL && state == 2) {
        for (i = 0; i < D_8008FD8C; i++) {
            other = &D_800CC2D0[i];
            if (other->nested->unk6B != 0) {
                found = other;
                break;
            }
        }
    }
    if (found != NULL || state == 2) {
        if (found != NULL && !started) {
            func_15060A30(0x16B, found);
        }
        if (!flag4) {
            state = 2;
            if (!started) {
                timer = 50;
                started++;
                accel = 0.0f;
            }
            if (found != NULL) {
                if (timer != 0) {
                    found->nested->unk6B = 1;
                } else {
                    found->nested->unk6B = 2;
                }
            }
            if (timer != 0) {
                delta = D_800BE9E4;
                if (delta < timer) {
                    timer -= delta;
                } else {
                    timer = 0;
                }
            } else {
                speed += accel;
                if (speed > 30.0f) {
                    speed = 30.0f;
                }
                accel += D_800A3124;
                if (accel > D_800A3128 && arg0->unk74 == 0) {
                    func_15114D24(arg0, sound, 0x7D00, 0x5DC, 0xDAC, 0);
                }
                arg0->angle += speed;
                if (arg0->angle >= open) {
                    arg0->angle = open;
                    state = 3;
                    started = 0;
                    speed = 0.0f;
                    accel = 0.0f;
                    func_15114D24(arg0, 0x14, 0x7D00, 0x5DC, 0xDAC, 4);
                    if (found != NULL) {
                        found->nested->unk6B = 0;
                    }
                }
            }
            if (found != NULL) {
                func_15117DA4((u8 *)arg0, x, y, z, pos);
                found->nested->unk6C = pos[0];
                found->nested->unk6E = pos[1];
                found->nested->unk70 = pos[2];
            }
        } else if (found != NULL) {
            nested = found->nested;
            if (nested != NULL) {
                if (!started && nested->unk6B == 0) {
                    timer = 50;
                    started++;
                }
                if (timer != 0) {
                    nested->unk6B = 3;
                } else if (nested->unk6B == 3) {
                    nested->unk6B = 4;
                    started = 0;
                }
                if (timer != 0) {
                    delta2 = D_800BE9E4;
                    if (delta2 < timer) {
                        timer -= delta2;
                    } else {
                        timer = 0;
                    }
                }
            }
        }
        if (found != NULL && found->nested != NULL) {
            func_15117DA4((u8 *)arg0, x, y, z, pos);
            found->nested->unk6C = pos[0];
            found->nested->unk6E = pos[1];
            found->nested->unk70 = pos[2];
        }
    } else if (!flag8 || state == 1) {
        if (arg0->angle > 0.0f) {
            if (!started) {
                started++;
                accel = D_800A312C;
            }
            state = 1;
            speed += D_800A3130;
            if (speed > 30.0f) {
                speed = 30.0f;
            }
            accel += D_800A3134;
            arg0->angle -= speed;
            if (arg0->angle <= 0.0f) {
                arg0->angle = 0.0f;
                started = 0;
                state = 0;
                accel = 0.0f;
                speed = 0.0f;
            }
        }
        if (found != NULL) {
            found->nested->unk6B = 0;
        }
    }
    arg0->motion &= ~3;
    arg0->motion |= state;
    arg0->unk7C &= 0xFE;
    arg0->unk7C |= timer << 8;
    arg0->unk7C |= started;
    arg0->unk80 = accel;
    arg0->unk84 = speed;
    arg0->flags &= ~0x60;
    // RULE-EXCEPTION: self-assigning ternary; the reference reloads and stores flags on the false path (+0xa14 lbu t6,79(s0) / +0xa18 sb t6,79(s0)); likewise f32 open keeps its int literals (open = 40 etc.), float literals change the bytes
    arg0->flags = (state == 2 || (state == 0 && timer != 0)) ? arg0->flags | 0x20 : arg0->flags;
}
void func_151189AC(void *arg0, s32 arg1);

void func_1511896C(void *arg0) {
    func_151189AC(arg0, 0);
}
void func_1511898C(void *arg0) {
    func_151189AC(arg0, 3);
}
typedef struct Game189ACSoundRow {
    s16 open;
    s16 close;
    s16 opened;
    s16 closed;
    u8 pad8[4];
} Game189ACSoundRow;
f32 func_15048A70(f32, f32);
void func_15173C60(s32, s32);
void func_15173C90(s32, s32, s32);
void func_1518804C(s32, f32);
void func_1511F990(void *, s32);
s32 func_15022B08(s32, s32);
void func_1000E75C(s32);
void func_15114D24(void *, s32, s32, s16, s32, s32);
extern Game189ACSoundRow D_80089260[];
extern Game189ACSoundRow D_80089262[];
extern f32 D_800A3138;
extern f32 D_800A313C;
extern f32 D_800A3140;
extern f32 D_800A3144;
extern u8 D_800BE9B4;
extern u8 D_800C35EA;
extern s32 D_800DBEF4;
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void func_151189AC(void *arg0, s32 arg1) {
    f32 speed;
    f32 target;
    f32 angle;
    f32 remaining;
    f32 damping;
    f32 accel;
    s32 mode;
    s32 index;
    s32 openAngle;
    s32 row;
    s32 sound;
    s32 slow;
    f32 scale;

    sound = 0;
    slow = 0;
    func_1511F990(arg0, arg1);
    row = (*(s32 *)(((u8 *)arg0) + 0x3C) & 0xFC00) >> 10;
    openAngle = (*(s32 *)(((u8 *)arg0) + 0x3C) << 22) >> 22;
    mode = ((u8 *)arg0)[0x73] & 3;
    target = openAngle;
    angle = *(f32 *)(((u8 *)arg0) + 4);
    speed = *(f32 *)(((u8 *)arg0) + 0x84);
    if (mode == 0 || mode == 1) {
        target = 0.0f;
        if (mode == 1 && (((u8 *)arg0)[0x73] & 4)) {
            slow = 1;
        }
    }
    if (mode == 0 || mode == 3) {
        speed = 0.0f;
        angle = target;
    }
    if (angle != target || speed != 0.0f) {
        if (*(f32 *)(((u8 *)arg0) + 0x7C) == 0.0f) {
            if (slow) {
                *(f32 *)(((u8 *)arg0) + 0x7C) = D_800A3138;
            } else {
                *(f32 *)(((u8 *)arg0) + 0x7C) = D_800A313C;
            }
        }
        damping = *(f32 *)(((u8 *)arg0) + 0x7C);
        if (*(f32 *)(((u8 *)arg0) + 0x80) == 0.0f) {
            if (slow) {
                *(f32 *)(((u8 *)arg0) + 0x80) = D_800A3140;
            } else {
                *(f32 *)(((u8 *)arg0) + 0x80) = D_800A3144;
            }
        }
        accel = *(f32 *)(((u8 *)arg0) + 0x80);
        if (speed == 0.0f) {
            if (target == 0.0f) {
                sound = D_80089262[row].open;
            } else {
                sound = D_80089260[row].open;
            }
        }
        angle += speed;
        remaining = func_15048A70(angle, target);
        if (fabsf(remaining) < fabsf(speed)) {
            speed = -speed * damping;
            if (fabsf(speed) < 1.0f) {
                speed = 0.0f;
                angle = target;
                if (target == 0.0f) {
                    mode = 0;
                    sound = D_80089260[row].closed;
                } else {
                    mode = 3;
                    sound = D_80089260[row].opened;
                }
            } else {
                accel *= 0.5f;
                *(f32 *)(((u8 *)arg0) + 0x80) = accel;
            }
        } else if (remaining > 0.0f) {
            speed += accel;
            if (speed > 5.0f) {
                speed = 5.0f;
            }
        } else {
            speed -= accel;
            if (speed < -5.0f) {
                speed = -5.0f;
            }
        }
        if ((remaining < 0 ? -remaining : remaining) > 30.0f && remaining * speed < 0.0f) {
            speed = 0.0f;
        }
        if (angle < -180.0f) {
            angle += 360.0f;
        } else if (angle >= 180.0f) {
            angle -= 360.0f;
        }
        ((u8 *)arg0)[0x73] &= ~3;
        ((u8 *)arg0)[0x73] |= mode;
        if (sound != 0) {
            func_15114D24(arg0, sound, 0x5DC0, 0x9C4, 0x1194, 0);
        }
    }
    *(f32 *)(((u8 *)arg0) + 0x84) = speed;
    if (D_800BE9B4 != 0 || angle != *(f32 *)(((u8 *)arg0) + 4)) {
        if (D_800C35EA == 1 && func_15022B08(((s32)arg0 - D_800DBEF4) / 160, 0) != 0) {
            angle = *(f32 *)(((u8 *)arg0) + 4);
        } else {
            *(f32 *)(((u8 *)arg0) + 4) = angle;
        }
        index = (*(s32 *)(((u8 *)arg0) + 0x3C) >> 24) & 0xFF;
        if (D_800BE9F0 == 2) {
            func_1000E75C(255.0f - fabsf(((angle - (f32)openAngle) * 255.0f) / (f32)openAngle));
            return;
        }
        if (index != 0) {
            scale = 1.0f - fabsf((fabsf(angle) - (openAngle < 0 ? -openAngle : openAngle)) / (f32)openAngle);
            func_1518804C(index - 1, scale);
            func_15173C60(scale * 255.0f, index - 1);
            if (D_800BE9F0 == 1 && index - 1 == 0) {
                func_15173C90(scale * 255.0f, 0, 0xF8);
            }
        }
    }
}
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
f32 func_15048A70(f32, f32);
void func_15173C60(s32, s32);
void func_1518804C(s32, f32);
void func_1511F990(void *, s32);
extern f32 D_800A3148;
extern f32 D_800A314C;
extern f32 D_800A3150;
extern f32 D_800A3154;
extern f32 D_800A3158;
extern u8 D_800BE9B4;
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void func_15118F24(u8 *arg0) {
    f32 speed;
    f32 target;
    f32 angle;
    f32 remaining;
    f32 damping;
    f32 accel;
    s32 mode;
    s32 index;
    s32 openAngle;
    f32 scale;

    func_1511F990(arg0, 1);
    mode = arg0[0x73] & 3;
    openAngle = *(s16 *)(arg0 + 0x3E);
    target = openAngle;
    angle = *(f32 *)(arg0 + 8);
    speed = *(f32 *)(arg0 + 0x84);
    if (mode == 0 || mode == 1) {
        target = 0.0f;
    }
    if (mode == 0 || mode == 3) {
        speed = 0.0f;
        angle = target;
    }
    if (angle != target || speed != 0.0f) {
        if (*(f32 *)(arg0 + 0x7C) == 0.0f) {
            *(f32 *)(arg0 + 0x7C) = D_800A3148;
        }
        damping = *(f32 *)(arg0 + 0x7C);
        if (*(f32 *)(arg0 + 0x80) == 0.0f) {
            *(f32 *)(arg0 + 0x80) = D_800A314C;
        }
        if (angle > 90.0f) {
            accel = *(f32 *)(arg0 + 0x80) * (180.0f - angle);
        } else {
            accel = *(f32 *)(arg0 + 0x80) * angle;
        }
        if (speed == 0.0f) {
            if (target == 0.0f) {
                accel += D_800A3150;
            } else {
                func_10010F88(0x4BA, 0x5DC0, 0, 0, 0, *(s16 *)(arg0 + 0x10), *(s16 *)(arg0 + 0x12),
                              *(s16 *)(arg0 + 0x14), 0xC8, 0x9C4);
                accel += D_800A3154;
            }
        }
        angle += speed;
        remaining = func_15048A70(angle, target);
        if (fabsf(remaining) < fabsf(speed)) {
            speed = -speed * damping;
            if (fabsf(speed) < *(f32 *)(arg0 + 0x80) * D_800A3158) {
                speed = 0.0f;
                angle = target;
                if (target == 0.0f) {
                    mode = 0;
                } else {
                    mode = 3;
                    func_10010F88(0x4BB, 0x5DC0, 0, 0, 0, *(s16 *)(arg0 + 0x10),
                                  *(s16 *)(arg0 + 0x12), *(s16 *)(arg0 + 0x14), 0xC8, 0x9C4);
                }
            } else {
                *(f32 *)(arg0 + 0x80) *= 0.5f;
            }
            func_151669A0(*(s16 *)(arg0 + 0x10), *(s16 *)(arg0 + 0x12), *(s16 *)(arg0 + 0x14), 0.15f,
                          0xFF, 0);
        } else if (remaining > 0.0f) {
            speed += accel;
            if (speed > 10.0f) {
                speed = 10.0f;
            }
        } else {
            speed -= accel;
            if (speed < -10.0f) {
                speed = -10.0f;
            }
        }
        if (angle < 0.0f) {
            angle += 360.0f;
        } else if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        arg0[0x73] &= ~3;
        arg0[0x73] |= mode;
    }
    *(f32 *)(arg0 + 0x84) = speed;
    if (D_800BE9B4 != 0 || angle != *(f32 *)(arg0 + 8)) {
        *(f32 *)(arg0 + 8) = angle;
        index = (*(s32 *)(arg0 + 0x3C) >> 24) & 0xFF;
        if (index != 0 && openAngle != 0) {
            scale = 1.0f - fabsf((angle - (f32)openAngle) / (f32)openAngle);
            func_1518804C(index - 1, scale);
            func_15173C60(scale * 255.0f, index - 1);
        }
    }
}
void func_151193AC(void *arg0, void *arg1) {
    s32 temp_v0;

    if ((*(s32 *)((u8 *)arg1 + 0) == 1) && (*(u8 *)((u8 *)arg1 + 0x65) == 0)) {
        temp_v0 = *(u8 *)((u8 *)arg0 + 0x73);
        if (!(temp_v0 & 3)) {
            if (!(temp_v0 & 4)) {
                *(u8 *)((u8 *)arg0 + 0x73) = temp_v0 & 0xFFFC;
                *(u8 *)((u8 *)arg0 + 0x73) |= 2;
            }
        }
    }
}
#if 0 /* CONKER_DEFERRED_CANDIDATE func_151193F4 CURRENT (1610) */
void func_151193F4(void *arg0) {
    s32 temp_t0;
    s16 temp_v0;
    s32 temp_v1;

    if (*(s32 *)((u8 *)arg0 + 0x84) == 0) {
        *(s32 *)((u8 *)arg0 + 0x84) = (s32) (*(s16 *)((u8 *)arg0 + 0x12) | 0x80000000);
    }
    temp_v1 = *(s32 *)((u8 *)arg0 + 0x7C);
    if (temp_v1 != 0) {
        temp_v0 = *(s16 *)((u8 *)arg0 + 0x12);
        *(u8 *)((u8 *)arg0 + 0x73) = (u8) (*(u8 *)((u8 *)arg0 + 0x73) & 0xFFFC);
        temp_t0 = ((s32) ((((s32) *(s32 *)((u8 *)arg0 + 0x3C) >> 0x10) & 0xFFFF) * *(s32 *)((u8 *)arg0 + 0x80)) / 256) + (s16) *(volatile s32 *)((u8 *)arg0 + 0x84);
        {
            s32 temp_a1 = temp_v0 - temp_t0;
        if (temp_t0 != temp_v0) {
            if (temp_a1 < 0) {
                if (-temp_a1 < temp_v1) {
                    *(s16 *)((u8 *)arg0 + 0x12) = temp_t0;
                } else {
                    *(s16 *)((u8 *)arg0 + 0x12) = (s16) (temp_v0 + temp_v1);
                }
            } else if (temp_a1 < temp_v1) {
                *(s16 *)((u8 *)arg0 + 0x12) = temp_t0;
            } else {
                *(s16 *)((u8 *)arg0 + 0x12) = (s16) (temp_v0 - temp_v1);
            }
            *(u8 *)((u8 *)arg0 + 0x73) = (u8) *(u8 *)((u8 *)arg0 + 0x73);
            return;
        }
        *(u8 *)((u8 *)arg0 + 0x73) = (u8) (*(u8 *)((u8 *)arg0 + 0x73) | 3);
    }
        }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151193F4 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_144C70/func_151193F4.s")
void func_151194D4(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    s8 *cmd;
    u32 word;
    u32 base;
    s32 found;
    u32 i;
    u32 bits;
    s16 *v;
    s32 z, x;

    cmd = *(s8 **)((u8 *)arg0 + 0x1C);
    while (cmd[0] != -0x21) {
        switch (cmd[0]) {
        case 1:
            base = (*(u32 *)(cmd + 4) & 0xFFFFFF) >> 4;
            break;
        case 5:
            word = *(u32 *)(cmd + 4);
            found = 0;
            for (bits = word, i = 0; i < 3; i++) {
                v = (s16 *)(*(u8 **)((u8 *)arg0 + 0x28) + ((bits & 0xFF) / 10 + base) * 0x10);
                if (v[0] == ((s16 *)arg1)[0] && v[1] == ((s16 *)arg1)[1] && v[2] == ((s16 *)arg1)[2]) {
                    found = 1;
                    ((u16 *)v)[3] = arg3;
                } else {
                    bits >>= 8;
                }
            }
            if (found) {
                for (bits = word, i = 0; i != 3; i++) {
                    v = (s16 *)(*(u8 **)((u8 *)arg0 + 0x28) + ((bits & 0xFF) / 10 + base) * 0x10);
                    if (((u16 *)v)[3] == 0) {
                        x = v[0];
                        z = v[2];
                        if (arg2 < z * z + x * x) {
                            ((u16 *)v)[3] = arg3;
                            func_151194D4(arg0, v, arg2, arg3);
                        }
                    }
                    bits >>= 8;
                }
            }
            break;
        }
        cmd += 8;
    }
}
typedef struct {
    s16 x, y, z;
    u16 group;
    u8 pad8[8];
} Game144C70Vertex;

typedef struct {
    u8 pad0[4];
    f32 unk4;
    u8 pad8[8];
    s16 x, y, z;
    u16 count;
    u8 pad18[8];
    Game144C70Vertex *outputs[2];
    Game144C70Vertex *vertices;
    f32 scaleX, scaleY, scaleZ;
    u8 pad38[0x1C];
    u16 kind;
    u8 pad56[0x26];
    s32 timer;
    f32 phase;
    s32 active;
} Game144C70VertexState;

void func_151194D4(void *, void *, s32, s32);
f32 func_150484A0(f32, f32);
extern f32 D_800A315C;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151196D4 CURRENT (970) */
void func_151196D4(Game144C70VertexState *arg0) {
    Game144C70Vertex *vertex;
    Game144C70Vertex *base;
    s32 threshold;
    s32 group;
    s32 index;
    s32 count;
    s32 more;
    s32 sumX, sumZ;
    s32 angle;
    u8 inverse;
    s32 z;
    f32 scale, cosine, sine;
    f32 originalX, originalZ;

    sumX = arg0->kind;
    vertex = arg0->vertices;
    threshold = 100;
    if (sumX == 0x21 || sumX == 0x22) {
        threshold = 400;
    }
    count = arg0->count;
    arg0->active = 1;
    group = 0;
    index = 0;
    if (count > 0) {
        do {
            if (vertex->group == 0) {
                z = vertex->z;
                sumX = vertex->x;
                sumX = (s32)((u32)(z * z) + (u32)(sumX * sumX));
                if (threshold < sumX) {
                    group++;
                    vertex->group = group;
                    func_151194D4(arg0, vertex, threshold, group);
                    count = arg0->count;
                }
            }
            index++;
            vertex++;
        } while (index < count);
    }
    if (group != 0) {
        scale = D_800A315C;
        do {
            count = arg0->count;
            base = arg0->vertices;
            sumX = 0;
            sumZ = 0;
            index = 0;
            vertex = base;
            if (count > 0) {
sum_vertices:
                index++;
                more = index < count;
                if (group == vertex->group) {
                    sumX += vertex->x;
                    sumZ += vertex->z;
                }
                vertex++;
                if (more) {
                    goto sum_vertices;
                }
            }
            if (sumX != 0 || sumZ != 0) {
                vertex = base;
                angle = (s32)(func_150484A0((f32)sumX, (f32)sumZ) * scale) & 0xFF;
                index = 0;
                if (group < angle) {
                    inverse = -angle;
                    cosine = func_15048A40(inverse & 0xFF);
                    sine = func_150489B0(inverse & 0xFF);
                    count = arg0->count;
                    if (count > 0) {
                        do {
                            index++;
                            if (group == vertex->group) {
                                originalZ = (f32)vertex->z;
                                sumX = vertex->x;
                                originalX = (f32)sumX;
                                vertex->group = (((group - 1) & 3) << 8) | angle;
                                vertex->x = (s32)(originalZ * cosine + originalX * sine);
                                vertex->z = (s32)(originalZ * sine - originalX * cosine);
                                count = arg0->count;
                            }
                            vertex++;
                        } while (index < count);
                    }
                }
            }
            group--;
        } while (group != 0);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151196D4 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_144C70/func_151196D4.s")
s32 func_151EF610(void);
struct127 *func_1505EFD0(s32);
extern f32 D_800A3160;
extern f32 D_800A3164;
extern f32 D_800A3168;
extern f32 D_800A316C;
extern f32 D_800BE9A4;
extern u8 D_800BE9C0;

void func_15119938(Game144C70VertexState *arg0) {
    f32 dist;
    Game144C70Vertex *vertex;
    Game144C70Vertex *out;
    s32 offset;
    s32 i;
    f32 *pair;
    struct127 *player;
    f32 posX;
    f32 posY;
    f32 posZ;
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    f32 x;
    f32 y;
    f32 z;
    f32 sine;
    f32 rot[4][2];
    f32 rotCos;
    f32 rotSin;
    f32 cosine;
    f32 angle;

    vertex = arg0->vertices;
    out = arg0->outputs[D_800BE9C0];
    posX = arg0->x;
    posY = arg0->y;
    posZ = arg0->z;
    scaleX = arg0->scaleX;
    scaleY = arg0->scaleY;
    scaleZ = arg0->scaleZ;
    offset = arg0->unk4 * D_800A3160;
    if (arg0->active == 0) {
        func_151196D4(arg0);
    }
    if (arg0->timer >= 0x400) {
        arg0->phase += ((f32)(arg0->timer - 0x400) - arg0->phase) * D_800A3164 * D_800BE9A4;
        if (arg0->timer != 0x420) {
            arg0->timer--;
            if (arg0->timer == 0x400) {
                arg0->timer = 0;
                arg0->phase = 0.0f;
            }
        }
    } else {
        arg0->phase += (0.01953125f + 0.00390625f * (func_151EF610() % 6)) * D_800BE9A4;
        arg0->timer -= func_151EF610() % 3;
        if (arg0->timer < 0x14) {
            arg0->timer = 0xEC;
        }
    }
    for (i = 0; i < 4; i++) {
        if (arg0->timer >= 0x400) {
            rot[i][0] = func_15048A40(arg0->phase);
            rot[i][1] = func_150489B0(arg0->phase);
        } else {
            angle = arg0->phase * D_800A3168 - D_800A316C * i;
            if (angle <= 0.0f) {
                angle = 5.0f;
            } else {
                sine = func_15048A40(arg0->timer >> 1);
                angle = func_15047D60(angle) * (2.0f * sine) + 5.0f;
            }
            rot[i][0] = func_15048A40(angle);
            rot[i][1] = func_150489B0(angle);
        }
    }
    if (arg0->timer != 0x420) {
        player = func_1505EFD0(0);
        if (player != NULL) {
            x = player->x_position - arg0->x;
            y = player->y_position - arg0->y;
            z = player->z_position - arg0->z;
            dist = x * x + y * y + z * z;
            if (dist < 3072.0f) {
                if (player->unk31C->unk57 == 1) {
                    arg0->timer = 0x420;
                } else {
                    arg0->timer = 0x41F;
                }
            }
        }
    }
    for (i = 0; i < arg0->count; i++) {
        if (vertex->group != 0) {
            sine = func_15048A40(vertex->group + offset);
            cosine = func_150489B0(vertex->group + offset);
            pair = rot[vertex->group >> 8];
            rotCos = pair[0];
            rotSin = pair[1];
            z = vertex->y * rotCos + vertex->z * rotSin;
            y = vertex->y * rotSin - vertex->z * rotCos;
            if (y < 1.0f) {
                z -= y;
                y = 1.0f;
            }
            x = vertex->x * cosine + z * sine;
            z = z * cosine - vertex->x * sine;
        } else {
            x = vertex->x;
            y = vertex->y;
            z = vertex->z;
        }
        out->x = x * scaleX + posX;
        out->y = y * scaleY + posY;
        out->z = z * scaleZ + posZ;
        out++;
        vertex++;
    }
}
