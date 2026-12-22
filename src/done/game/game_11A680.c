#include "types.h"
#include <PR/os_cont.h>
#include "game_functions.h"
#include "game_vec.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_11A680.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_resource_helpers.md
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
typedef struct Game11A680State {
    u8 unk_0[0x75];
    u8 unk_75;
    u8 unk_76[2];
    u8 unk_78;
    u8 unk_79[0xB];
    u8 unk_84;
    u8 unk_85[0x9B];
    u8 unk_120;
    u8 unk_121[7];
    u8 unk_128;
    s8 unk_129;
    s8 unk_12A;
    u8 unk_12B;
    u16 unk_12C;
    u8 unk_12E[0x3E];
    f32 unk_16C;
    f32 unk_170;
    u8 unk_174[0x23];
    u8 unk_197;
    u8 unk_198[0x20];
    f32 unk_1B8;
    f32 unk_1BC;
} Game11A680State;

u16 func_1505A630(f32, f32, s32);

f32 func_150ED234(struct127 *arg0, struct127 *arg1) {
    return func_150ED1D0((f32)(func_1505A630(arg1->x_position - arg0->x_position,
                                            arg0->z_position - arg1->z_position, 0) + 0x4000) * 0.005493164f,
                         arg0->unk40);
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 func_15047C00(f32);
f32 func_15047D60(f32);
f32 func_15048408(f32);
f32 func_150484A0(f32, f32);
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_151EFEB8(void *, s32);

f32 func_150ED298(struct127 *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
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

    if (arg0->unk1D4 != 0) {
        // RULE-EXCEPTION: reread, the reference keeps the field in $v1 with $v0 unused (0x150ED2AC lw $v1,0x1D4($a0)); copying before the test, or using the field directly, scores 15
        transform = (s32)arg0->unk1D4;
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
        x = arg0->x_position;
        y = arg0->y_position;
        z = arg0->z_position;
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
extern OSContPad **D_800BE728;
extern struct127 D_800CC2D0[26];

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
        if ((D_800BE728[var_v0]->button & 0x10) != 0) {
            temp_v1 = (u8 *)&D_800CC2D0[var_v0];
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
typedef struct Game11A680Camera {
    u8 unk_0[0x2BC];
    Vec3f unk_2BC;
    u8 unk_2C8[0x30];
    Vec3f unk_2F8;
    u8 unk_304[0xD0];
    Game11A680State *unk_3D4;
    u8 unk_3D8[0x5C8];
} Game11A680Camera;

s32 func_1508DAEC(s32, s32);
s32 func_1507BB28(s32, s32);
s32 func_15052F9C(void *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_1505327C(void *, f32, f32, s32, s32);
s32 func_1514D3B0(void *, s16, s32, s32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
s32 func_151452C4(void *, void *, Vec3f *, f32, Vec3f *, Vec3f *, f32 *, f32 *);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
extern OSContPad D_800BE748[4];
extern u16 D_800BE710[4];
extern Game11A680Camera *D_800DBFF0;
extern f32 D_800BE9A4;

void func_150ED748(struct127 *arg0) {
    s32 other;
    s8 camera;
    s32 active;
    u8 hasPad;
    u8 idx;
    u16 yaw;

    active = 1;
    if (D_800BE616) {
        other = arg0->unk127;
    } else {
        other = 0;
    }
    arg0->unk_2FC = 0;
    arg0->unk124 = 0;
    hasPad = 0;
    idx = arg0->unk124;
    yaw = arg0->unk7A;
    arg0->unk247 = 0x10;
    arg0->unk248 = 8;
    if (!D_800BE616) {
        if (arg0->unk13C) {
            hasPad = 1;
            if (fabsf(arg0->xz_velocity) > 5.0f) {
                arg0->unkD0 = 1;
                arg0->unk114 = 2.0f;
                if (arg0->xz_velocity < 0.0f) {
                    arg0->unkD0 = 2;
                }
            }
        }
    } else {
        idx = arg0->unk127;
        if (arg0->unk127 != 0xFF) {
            if (!D_800CC2D0[arg0->unk127].unk31C->unk84) {
                hasPad = 1;
            }
            if (D_800CC2D0[idx].health) {
                if (D_800CC2D0[idx].unk31C->unk128 & 0x80) {
                    if (((Game11A680State *)D_800CC2D0[idx].unk31C)->unk_12C) {
                        arg0->immune = 0xFF;
                        if (D_800BE9E4 < ((Game11A680State *)D_800CC2D0[idx].unk31C)->unk_12C) {
                            ((Game11A680State *)D_800CC2D0[idx].unk31C)->unk_12C -= D_800BE9E4;
                        } else {
                            ((Game11A680State *)D_800CC2D0[idx].unk31C)->unk_12C = 0;
                            func_1508DAEC(idx, 0);
                            arg0->immune = 0;
                        }
                    }
                } else if ((D_800CC2D0[idx].unk31C->unk128 & 0x10) && !((Game11A680State *)D_800CC2D0[idx].unk31C)->unk_12C) {
                    func_1508DAEC(idx, 0);
                }
            }
        }
    }
    if (hasPad) {
        struct127 *actor;
        OSContPad *pad;
        s32 flags;
        u16 buttons;
        f32 speed;
        s8 steer;
        u8 status;
        s16 scale;
        s32 slot;

        actor = &D_800CC2D0[idx];
        active = actor->health;
        speed = 0.0f;
        flags = 0;
        if (active) {
            pad = &D_800BE748[idx];
            steer = pad->stick_x;
            arg0->unk247 = 0x32;
            arg0->unk248 = 0x32;
            speed = 0.64f;
            status = actor->unk31C->unk128;
            if ((status & 1) && (D_800BE728[idx]->button & 0x8000) &&
                ((Game11A680State *)actor->unk31C)->unk_12C) {
                arg0->unk247 = 0x1C;
                arg0->unk248 = 0x1C;
                pad->stick_y = 0x50;
                speed *= 2.0f;
                if (D_800BE9E4 < ((Game11A680State *)actor->unk31C)->unk_12C) {
                    ((Game11A680State *)actor->unk31C)->unk_12C -= D_800BE9E4;
                } else {
                    ((Game11A680State *)actor->unk31C)->unk_12C = 0;
                    func_1508DAEC(idx, 0);
                }
            }
            scale = 18.0f - arg0->xz_velocity * (0.32f / speed);
            scale = (scale * 0.5f + 9.0f) * D_800BE9A4;
            buttons = D_800BE728[idx]->button;
            if (scale < 10) {
                scale = 10;
            }
            if ((buttons & 0x10) && ((actor->unk31C->unk128 & 2) || (!D_800BE616))) {
                speed = 0.0f;
                flags = 0x1F;
                steer = 0;
                arg0->unk22B = 0;
                arg0->xz_velocity = 0.0f;
            }
            arg0->unk22B += (steer - arg0->unk22B) / 4;
            if (D_800BE616) {
                arg0->unk22B = steer;
            }
            if ((!steer) && (arg0->unk22B >= -4) && (arg0->unk22B < 5)) {
                arg0->unk22B = 0;
            }
            arg0->unk78 = arg0->unk7A - arg0->unk22B * scale;
            arg0->unkF4 |= 0x40;
            slot = idx;
            if ((D_800BE616) && (idx < 2) && (D_800E0BCE[idx])) {
                slot = D_800E0BCE[idx];
            }
            if (D_800BE710[slot] & 0x2000) {
                arg0->unk21C = 0;
                arg0->unk218 = (struct216 *)func_1507BB28(0, 2);
            }
        }
        if (arg0->disable_run) {
            speed = 0.0f;
            arg0->disable_run--;
        }
        arg0->unk44 = D_800BE748[idx].stick_y * speed;
        actor->unk31C->unk75 = flags;
        actor->unk31C->unk78 = flags;
    } else if (D_800C3E78 < D_8008FD8C) {
        func_1504C854((struct Game77BE0State *)arg0);
        if ((idx < 4) && (D_800BE728[idx]->button & 0x2000)) {
            D_800CC288 = 0x2000;
        }
        if (D_800CC288 & 0x2000) {
            arg0->unk244 = 1;
        }
    }
    arg0->unk247 = 0x32;
    arg0->unk248 = 0x32;
    if ((!D_800BE616) || (D_800C3E78 >= D_8008FD8C) || (!arg0->unk31C->unk120)) {
        func_15052590((struct Game7FA40Owner *)arg0);
    }
    if (!arg0->interaction_state) {
        return;
    }
    if (arg0->unk232 == 0xD) {
        func_15052F9C(arg0, 180.0f, 5, 0x44, 1, 0x10, 0xFF, 0, 0, 0);
    } else if ((!D_800BE616) && (D_800CC268 & 1)) {
        if ((!D_800CC2D0[arg0->unk124].unk65) && (!D_800CC2D0[arg0->unk124].unk31C->unk78) && (arg0->unk25C & 0x400)) {
            if ((D_800CC2D0[arg0->unk124].unk44 > 15.0f) && (D_800CC2D0[arg0->unk124].y_velocity > 10.0f)) {
                func_1505327C(arg0, 68.0f, 4.0f, 0xD, 5);
            } else if ((!D_800CC2D0[arg0->unk124].disable_run) && (D_800CC2D0[arg0->unk124].unk28 > 70.0f) && (!D_800CC2D0[arg0->unk124].stunned) &&
                       (func_1505A6F8(&D_800CC2D0[arg0->unk124], arg0) < 100.0f)) {
                func_15052F9C(arg0, 180.0f, 5, 0x44, 1, 0x10, 0xFF, 0, 1, 0);
            }
        }
    }
    {
        s32 left;
        s32 right;

        right = 0;

        if (arg0->health) {
            f32 turn;
            f32 drive;
            // RULE-EXCEPTION: constant local (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM loads 1.0f and multiplies by it at 0x150EDFB8-0x150EDFC4; a folded literal drops the mul.s and scores 2974.
            f32 gain = 1.0f;
            s16 delta;

            turn = arg0->unk44;
            drive = arg0->xz_velocity;
            delta = (s16)(arg0->unk7A - yaw) / 70;
            if (fabsf(turn) > 4.0f) {
                drive = drive * 0.6f + turn * (0.4f * gain);
            }
            left = (s32)drive + delta;
            right = (s32)drive - delta;
        } else {
            left = 0;
        }
        func_150ED638(arg0, left, right);
    }
    if ((arg0->id == 0x77) || (arg0->id == 0x28)) {
        s32 braking;

        if ((arg0->xz_velocity > 5.0f) && (arg0->unk44 <= 0.0f)) {
            braking = 1;
        } else if ((arg0->xz_velocity < -5.0f) && (arg0->unk44 >= 0.0f)) {
            braking = 1;
        } else {
            braking = 0;
        }
        if (braking) {
            func_1514D3B0(arg0, 0x19, 0xD, 0);
        } else {
            func_1514D3B0(arg0, 0x19, 0xE, 0);
        }
        // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): braking holds the test and then the animation base; the ROM keeps both in $v1 (test at 0x150EE0A8 and 0x150EE0EC, results at 0x150EE0F8 and 0x150EE0FC); an inline ternary scores 93, a separate local 410.
        braking = braking ? 0xC : 0xF;
        arg0->unk_6C[0] = braking + 0xA;
        arg0->unk_6C[1] = 0x13;
    }
    if (D_800CC2D0[other].unk31C->unk84) {
        if (((Game11A680State *)arg0->unk31C)->unk_129 >= 0) {
            f32 dx;
            f32 dz;
            struct127 *target;
            f32 radius;
            f32 angle;
            f32 offsetX;
            f32 offsetZ;
            f32 tilt;
            f32 heading;
            f32 distance;
            f32 pitch;
            f32 yaw;

            target = &D_800CC2D0[((Game11A680State *)arg0->unk31C)->unk_129];
            dx = target->x_position - arg0->x_position;
            dz = target->z_position - arg0->z_position;
            distance = sqrtf(dx * dx + dz * dz);
            // RULE-EXCEPTION: in-place update (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows one sqrt.s, div.s, mul.s chain at 0x150EE1C0-0x150EE1C8 and not where the statement was split; one statement scores 720, a separate local 323.
            distance = target->xz_velocity * (distance / 200.0f);
            angle = target->unk40 * 0.017453292f;
            offsetX = func_15047D60(angle) * distance;
            offsetZ = func_15047C00(angle) * distance;
            target->x_position += offsetX;
            target->z_position += offsetZ;
            heading = func_150ED234(arg0, target) * 0.017453292f;
            pitch = func_15047D60(heading) * func_15047C00(arg0->unkC4 * 0.017453292f);
            yaw = func_15047C00(heading) * func_15047C00(arg0->unkB8 * 0.017453292f);
            tilt = func_150484A0(pitch * 1000.0f, yaw * 1000.0f);
            radius = ((Game11A680State *)arg0->unk31C)->unk_12A * 400.0f;
            ((Game11A680State *)arg0->unk31C)->unk_1BC -=
                func_150ED1D0(tilt * 57.295776f + ((Game11A680State *)arg0->unk31C)->unk_12A * 10.0f, ((Game11A680State *)arg0->unk31C)->unk_1BC) * 0.125f;
            ((Game11A680State *)arg0->unk31C)->unk_1B8 += func_150ED298(arg0, ((Game11A680State *)arg0->unk31C)->unk_1B8 - arg0->unkB8, target->x_position,
                                                    target->y_position, target->z_position, radius) *
                                      0.001f;
            target->x_position -= offsetX;
            target->z_position -= offsetZ;
        } else {
            ((Game11A680State *)arg0->unk31C)->unk_1BC *= 0.9f;
            ((Game11A680State *)arg0->unk31C)->unk_1B8 *= 0.9f;
        }
    } else if (hasPad && active) {
        f32 step;
        f32 dz;
        f32 limit;
        struct127 *target;
        f32 best;
        s32 i;
        s32 bestIndex;
        s32 count;

        best = 0.0f;
        step = 3.0f * D_800BE9A4;
        bestIndex = -1;
        camera = 0;
        count = D_8008FD8C;
        if ((D_800BE616) && (other < 2) && (D_800E0BCE[other])) {
            camera = D_800E0BCE[other] + 1;
        } else {
            if (D_800BE748[other].button & 1) {
                ((Game11A680State *)arg0->unk31C)->unk_1BC += step;
            }
            if (D_800BE748[other].button & 2) {
                ((Game11A680State *)arg0->unk31C)->unk_1BC -= step;
            }
        }
        if (D_800CC2D0[idx].unk31C->unk197) {
            camera = other + 1;
        }
        if (!D_800BE616) {
            count = 25;
        }
        if (!camera) {
            for (i = 0; i < count; i++) {
                f32 weight;

                if (i != other) {
                    if (!D_800BE616 && !(D_800CC2D0[i].unkF8 & 0x40)) {
                        continue;
                    }
                    weight = func_150ED1D0(func_150ED234(arg0, &D_800CC2D0[i]), ((Game11A680State *)arg0->unk31C)->unk_1BC);
                    if (weight < 0.0f) {
                        weight = -weight;
                    }
                    weight = 35.0f - weight;
                    if (weight < 0.0f) {
                        weight = 0.0f;
                    }
                    if (weight > 0.0f) {
                        f32 dx;

                        dx = arg0->x_position - D_800CC2D0[i].x_position;
                        dz = arg0->z_position - D_800CC2D0[i].z_position;
                        // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): dx holds the x offset and then the distance; the ROM's mov.s $f2,$f0 at 0x150EE610 writes the distance over dx; a separate local adds instructions.
                        dx = sqrtf(dx * dx + dz * dz);
                        if (dx < 7000.0f) {
                            if (dx < 1.0f) {
                                dx = 1.0f;
                            }
                            weight /= dx;
                            if (best < weight) {
                                best = weight;
                                bestIndex = i;
                            }
                        }
                    }
                }
            }
            if (bestIndex != -1) {
                f32 turn;

                target = &D_800CC2D0[bestIndex];
                // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): limit holds the aim height and then the clamp limit; the ROM keeps the height (0x150EE6D8, 0x150EE710) and the limit (0x150EE74C) in $f14; a separate height gets $f0 and scores 330.
                if (D_800BE616) {
                    limit = target->y_position + 40.0f;
                } else {
                    limit = target->unk_1AA;
                }
                turn = func_150ED298(arg0, 0.0f, target->x_position, limit, target->z_position, 0.0f) * 0.001f;
                limit = 4.0f * D_800BE9A4;
                if (turn > limit) {
                    turn = limit;
                }
                if (turn < -limit) {
                    turn = -limit;
                }
                ((Game11A680State *)arg0->unk31C)->unk_1B8 += turn;
            } else {
                ((Game11A680State *)arg0->unk31C)->unk_1B8 *= 0.9f;
            }
        } else {
            s32 j;
            s32 result;
            f32 hitX;
            f32 hitY;
            f32 hitZ;
            Vec3f dir;
            f32 inv;
            f32 range;
            Vec3f point;
            Vec3f normal;
            f32 hitDist;
            f32 hitTime;
            Game11A680Camera *cam;
            Game11A680State *state;

            cam = &D_800DBFF0[camera - 1];
            state = cam->unk_3D4;
            if (cam->unk_3D4->unk_197) {
                f32 pitch;
                f32 turn;
                s32 snap = 1;

                pitch = -state->unk_170;
                turn = state->unk_16C;
                pitch -= arg0->unkB8;
                turn = arg0->unk40 - 90.0f - turn;
                while (pitch > 180.0f) {
                    pitch -= 360.0f;
                }
                while (pitch < -180.0f) {
                    pitch += 360.0f;
                }
                while (turn > 180.0f) {
                    turn -= 360.0f;
                }
                while (turn < -180.0f) {
                    turn += 360.0f;
                }
                // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test here, so its name, purpose, wording and position are a guess.
                // Other deleted tests give the same code. Its basic block puts -180.0f in $f12 and 360.0f in $f14 (0x150EE83C, 0x150EE844), and snap also owns
                // a stack word the ROM never touches. The rules checker does not flag it; without it the function scores 170.
                if (snap) {
                    ((Game11A680State *)arg0->unk31C)->unk_1B8 = pitch;
                    ((Game11A680State *)arg0->unk31C)->unk_1BC = turn;
                }
            } else {
                dir.x = cam->unk_2BC.x - cam->unk_2F8.x;
                dir.y = cam->unk_2BC.y - cam->unk_2F8.y;
                dir.z = cam->unk_2BC.z - cam->unk_2F8.z;
                inv = 1.0f / sqrtf(dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y));
                dir.x *= inv;
                dir.y *= inv;
                dir.z *= inv;
                range = 100000.0f;
                result = func_150AC9C0(cam->unk_2F8.x, cam->unk_2F8.y, cam->unk_2F8.z, dir.x, dir.y, dir.z, NULL,
                                       NULL, &hitX, &hitY, &hitZ, &range, NULL, NULL, 0.0f);
                if (result) {
                    result = 1;
                }
                for (j = 0; j < D_8008FD8C; j++) {
                    if (arg0->unk_128 != D_800CC2D0[j].unk_128) {
                        hitX = D_800CC2D0[j].x_position - cam->unk_2F8.x;
                        hitZ = D_800CC2D0[j].z_position - cam->unk_2F8.z;
                        if (sqrtf(hitX * hitX + hitZ * hitZ) + 200.0f < range) {
                            if (func_151452C4(&cam->unk_2F8, &dir, (Vec3f *)&D_800CC2D0[j].x_position, 150.0f, &point, &normal,
                                              &hitDist, &hitTime) &&
                                (hitDist < range)) {
                                range = hitDist;
                                result = 2;
                            }
                        }
                    }
                }
                state->unk_128 &= ~0x40;
                if (result) {
                    if (result == 2) {
                        state->unk_128 |= 0x40;
                    }
                    hitX = dir.x * range + cam->unk_2F8.x;
                    hitY = dir.y * range + cam->unk_2F8.y;
                    hitZ = dir.z * range + cam->unk_2F8.z;
                    ((Game11A680State *)arg0->unk31C)->unk_1B8 += func_150ED298(arg0, 0.0f, hitX, hitY, hitZ, 0.0f) * 0.001f;
                } else {
                    ((Game11A680State *)arg0->unk31C)->unk_1B8 *= 0.9f;
                }
            }
        }
    }
    if (((Game11A680State *)arg0->unk31C)->unk_1B8 < -20.0f) {
        ((Game11A680State *)arg0->unk31C)->unk_1B8 = -20.0f;
    }
    if (((Game11A680State *)arg0->unk31C)->unk_1B8 > 80.0f) {
        ((Game11A680State *)arg0->unk31C)->unk_1B8 = 80.0f;
    }
    if (((Game11A680State *)arg0->unk31C)->unk_1BC > 360.0f) {
        ((Game11A680State *)arg0->unk31C)->unk_1BC -= 360.0f;
    }
    if (((Game11A680State *)arg0->unk31C)->unk_1BC < 0.0f) {
        ((Game11A680State *)arg0->unk31C)->unk_1BC += 360.0f;
    }
    arg0->unk2E4.h[0] = ((Game11A680State *)arg0->unk31C)->unk_1BC * 50.0f;
    arg0->unk2E4.h[1] = -(s16)(((Game11A680State *)arg0->unk31C)->unk_1B8 * 50.0f);
}
void func_151254F4(void *, s32);
void func_1517F488(s32, s32, s32, s32, s32, s32);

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
        D_800BE748[var_a1].button &= 0xFFEF;
        temp_v1 = (u8 *)&D_800CC2D0[var_a1];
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
