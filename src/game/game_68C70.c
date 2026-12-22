#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_68C70.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_actor_classification_emitter.md
 */

typedef struct Game68C70Leaf {
    f32 points[5][3];
    f32 field_3C;
    f32 field_40;
    f32 field_44;
    f32 field_48;
    s16 field_4C;
    u8 field_4E;
} Game68C70Leaf;

typedef struct Game68C70Nested {
    u8 pad0[0x78];
    u8 field_78;
    u8 pad79[0xA3];
    Game68C70Leaf *field_11C;
} Game68C70Nested;

typedef struct Game68C70Joint {
    f32 m[4][4];
} Game68C70Joint;

typedef struct Game68C70Target {
    u8 pad0[0x2C];
    s32 field_2C;
    u8 pad30[0x2C8];
    f32 field_2F8;
    u8 pad2FC[4];
    f32 field_300;
    u8 pad304[0x84];
    f32 field_388;
    u8 pad38C[0x3C0];
    f32 field_74C;
    u8 pad750[4];
    f32 field_754;
} Game68C70Target;

typedef struct Game68C70Actor {
    u8 pad0[4];
    u8 field_4;
    u8 pad5[0xF];
    f32 field_14;
    u8 pad18[4];
    f32 field_1C;
    u8 pad20[8];
    f32 field_28;
    u8 pad2C[0x10];
    f32 field_3C;
    f32 field_40;
    u8 pad44[0x32];
    u16 field_76;
    u8 pad78[0xC];
    u16 field_84;
    u8 pad86[0x32];
    f32 field_B8;
    u8 padBC[8];
    f32 field_C4;
    u8 padC8[0x84];
    f32 field_14C;
    f32 field_150;
    u8 pad154[0x80];
    Game68C70Joint *joints;
    u8 pad1D8[0x125];
    u8 field_2FD;
    u8 pad2FE[0x1A];
    Game68C70Target *field_318;
    Game68C70Nested *field_31C;
    u8 pad320[0xC];
} Game68C70Actor;

void *func_10003C40(s32, s32, s32, s32);
void func_100226F0(void *, s32);

void func_1503B7C0(Game68C70Actor *arg0) {
    arg0->field_31C->field_11C = func_10003C40(0x50, 1, 0, 0);
    func_100226F0(arg0->field_31C->field_11C, 0x50);
    arg0->field_31C->field_11C->field_44 = 30.0f;
    arg0->field_31C->field_11C->field_4C = (s16)(func_150ADA20() % 30U);
}

typedef struct Game68C70Status {
    s32 field_0;
    u8 pad4[0x80];
    u16 field_84;
    u8 pad86[0x275];
    u8 field_2FB;
} Game68C70Status;

extern u16 D_8009877C[90];
extern u16 D_80098830[3];

void func_1503B840(Game68C70Status *arg0) {
    s32 i;

    if (arg0->field_0 == 1) {
        for (i = 0; i < 3; i++) {
            if (arg0->field_84 == D_80098830[i]) {
                arg0->field_2FB |= 2;
                return;
            }
        }
        for (i = 0; i < 90; i++) {
            if (arg0->field_84 == D_8009877C[i]) {
                arg0->field_2FB |= 1;
                return;
            }
        }
    }
}
extern u8 D_800CC5CB;

s32 func_1503B95C(s32 arg0, void *arg1) {
    s32 temp_v0;

    temp_v0 = *(u8 *)((u8 *)&D_800CC5CB + (arg0 * 0x32C));
    if (temp_v0 & 2) {
        *(s8 *)((u8 *)arg1 + 0x4E) = 0;
        return 0;
    }
    if (temp_v0 & 1) {
        return 0;
    }
    return 1;
}
s32 func_1503B95C(s32, void *);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
f32 func_15048360(f32);
f32 func_150484A0(f32, f32);
f32 func_15048A70(f32, f32);
void func_1503CB98(s32 arg0, s32 arg1, f32 arg2, Game68C70Leaf *arg3);
extern f32 D_800986F0[4];
extern f32 D_80098700[4];
extern f32 D_80098710[4];
extern f32 D_80098720[4];
extern f32 D_80098730[4];
extern f32 D_80098740[5];
extern f32 D_80098754[5];
extern f32 D_80098768[5];
extern s32 D_800BE9E4;
extern u8 D_800BEA0C;
extern u8 D_800BEAC0;
extern u8 D_800C35EA;
extern u8 D_800C3C9D;
extern u8 D_800C4000;
extern f32 D_800C4008[3];
extern s32 D_800DBFF4;
extern Game68C70Actor D_800CC2D0[];
f32 fabsf(f32);
#pragma intrinsic(fabsf)
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

// Moves a character's five-point chain (joints 24 to 27): bob, steering, sway, then one constrained update per point.
void func_1503B9BC(s32 arg0) {
    Game68C70Actor *actor;
    s32 i;
    s32 j;
    f32 dir[3];
    f32 offsets[5][3];
    Game68C70Leaf *leaf;
    f32 goal[3];
    f32 cosH;
    f32 sinH;
    f32 x;
    f32 y;
    f32 z;
    f32 inv;
    f32 bob;
    f32 lift;
    f32 angle;
    f32 wrapped;
    f32 amount;
    f32 diff;
    f32 error;
    f32 turn;
    s32 steered;
    f32 delta;
    f32 bend;
    f32 blend;
    s32 state;
    s32 reset;
    f32 factor;
    Game68C70Target *target;
    f32 *lengths;
    f32 *table;
    Game68C70Joint *mtx;
    f32 heading;
    s32 k;
    s32 first;
    s32 snapped;
    s32 anim;
    s32 mask;
    s32 offset;

    actor = &D_800CC2D0[arg0];
    steered = 0;
    first = 24;
    if (actor->field_31C != NULL) {
        if (actor->field_31C->field_11C == NULL) {
            func_1503B7C0(actor);
        }
        leaf = actor->field_31C->field_11C;
        state = func_1503B95C(arg0, leaf);
        mask = 1 << arg0;
        if (actor->joints == NULL) {
            D_800C4000 |= mask;
            return;
        }
        if (D_800C4000 & mask) {
            D_800C4000 &= ~mask;
            reset = 1;
        } else {
            reset = 0;
        }
        if (D_800DBFF4 != 0 || actor->field_2FD != 0) {
            reset = 1;
        }
        if (reset) {
            leaf->field_44 = 30.0f;
            leaf->field_3C = 0.0f;
            leaf->field_40 = 0.0f;
            leaf->field_48 = 100.0f;
            leaf->field_4C = func_150ADA20() % 30U;
        }
        if (state == 0) {
            if (leaf->field_4E > D_800BE9E4) {
                if (D_800BEAC0 == 0) {
                    leaf->field_4E -= D_800BE9E4;
                }
                state = 2;
            } else {
                leaf->field_4E = 0;
            }
        }
        mtx = actor->joints;
        D_800C4008[0] = mtx->m[3][0];
        D_800C4008[1] = mtx->m[3][1];
        D_800C4008[2] = mtx->m[3][2];
        if (state == 0) {
            for (k = first; k < 28; k++) {
                offset = k * sizeof(Game68C70Joint);
                mtx = (Game68C70Joint *)((u8 *)actor->joints + offset);
                leaf->points[k - first][0] = mtx->m[3][0];
                leaf->points[k - first][1] = mtx->m[3][1];
                leaf->points[k - first][2] = mtx->m[3][2];
            }
            return;
        }
        mtx = &actor->joints[24];
        leaf->points[0][0] = mtx->m[3][0];
        leaf->points[0][1] = mtx->m[3][1];
        leaf->points[0][2] = mtx->m[3][2];
        if (actor->field_4 == 0x80 || actor->field_4 == 0xB0) {
            lengths = D_80098700;
        } else {
            lengths = D_800986F0;
        }
        for (j = 0; j < 5; j++) {
            offsets[j][0] = 0.0f;
            offsets[j][1] = 0.0f;
            offsets[j][2] = 0.0f;
        }
        x = actor->field_3C;
        x = (x < 0.0f) ? 0.0f : ((x > 60.0f) ? 60.0f : x);
        if (actor->field_28 > 3.0f) {
            x *= 0.5f;
        }
        bob = func_15047D60(leaf->field_3C * 0.017453292f) * x;
        if (D_800BEAC0 == 0 && D_800BEA0C == 0) {
            leaf->field_3C += x;
            if (leaf->field_3C >= 360.0f) {
                leaf->field_3C -= 360.0f;
            }
        }
        // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): z holds this second bob, then the
        // segment z. It is only in temporaries here (0x1503BF14); the one trace is that the loop's z gets
        // $f18 and its y $f20 (0x1503C76C, 0x1503C760), which needs z to appear first. The ROM does not show which local
        // was shared: amount, lift or heading in its place scores 120, a separate local 1158 (frame 0x158, not 0x150).
        z = func_15047D60((leaf->field_3C + 180.0f) * 0.017453292f) * x;
        offsets[0][1] += bob;
        offsets[4][1] += z;
        target = actor->field_318;
        if (target != NULL && target->field_2C == 0x100 && target->field_388 > -17.0f) {
            snapped = 0;
            angle = func_150484A0((target->field_2F8 + target->field_74C) - actor->field_14,
                                  (target->field_300 + target->field_754) - actor->field_1C) * 57.295776f + 90.0f;
            wrapped = angle;
            if (angle >= 360.0f) {
                wrapped = angle - 360.0f;
            }
            diff = func_15048A70(actor->field_76 * 0.005493164f, wrapped);
            error = fabsf(diff);
            if (error < 90.0f) {
                if (error < 0.5f) {
                    diff = 0.0f;
                }
                diff = (diff < -15.0f) ? -15.0f : ((diff > 15.0f) ? 15.0f : diff);
                if (diff > 0.0f) {
                    if (diff < 23.0f) {
                        diff = 23.0f;
                        snapped = 1;
                    }
                } else if (diff > -23.0f) {
                    diff = -23.0f;
                    snapped = 1;
                }
                if (snapped) {
                    turn = diff - leaf->field_40;
                    diff = leaf->field_40 + turn * 0.6f;
                }
                leaf->field_40 = diff;
                leaf->field_4C = 60;
                leaf->field_48 = 200.0f;
                steered = 1;
            }
        }
        heading = actor->field_40 * 0.017453292f;
        if (actor->field_84 == 0x122 || actor->field_84 == 0x128 || actor->field_84 == 0x129 || actor->field_84 == 0x12A) {
            heading -= 0.7853982f;
        }
        sinH = func_15047D60(heading);
        cosH = func_15047C00(heading);
        anim = D_800CC2D0[arg0].field_84;
        if (anim == 0x24 || anim == 0x22 || anim == 0xD1) {
            D_800C4008[1] = leaf->points[0][1];
            if (actor->field_B8 > 0.0f) {
                D_800C4008[0] = leaf->points[0][0] + sinH;
                D_800C4008[2] = leaf->points[0][2] + cosH;
            }
            offsets[0][1] -= bob;
            offsets[1][1] += bob;
        } else if (actor->field_28 < 0.5f) {
            x = actor->field_3C;
            x = (x < 0.0f) ? 0.0f : ((x > 30.0f) ? 30.0f : x);
            amount = 60.0f - 2.0f * x;
            if (D_800C35EA == 1 && D_800C3C9D < 100) {
                amount *= D_800C3C9D;
                amount *= 0.01f;
            }
            if (actor->field_4 == 0x80 || actor->field_4 == 0xB0) {
                table = D_80098768;
            } else if (anim == 0x1B || anim == 0x18B) {
                table = D_80098754;
                for (j = 0; j < 5; j++) {
                    offsets[j][1] = 0.0f;
                }
                amount = 60.0f;
            } else {
                table = D_80098740;
            }
            if (actor->field_31C->field_78 == 0x3B && target != NULL && target->field_2C == 0x100 && target->field_388 > -17.0f) {
                amount = 0;
            }
            offsets[0][1] += amount * table[0];
            offsets[1][1] += amount * table[1];
            offsets[2][1] += amount * table[2];
            offsets[3][1] += amount * table[3];
            offsets[4][1] += amount * table[4];
            if (x == 0.0f) {
                if (leaf->field_4C != 0 && !steered) {
                    leaf->field_4C -= D_800BE9E4;
                    if (leaf->field_4C <= 0) {
                        leaf->field_40 = 0.0f;
                        leaf->field_48 = func_150ADA20() % 100U;
                        // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): amount holds the lift
                        // scale (0x1503C2A8), then this drift rate (0x1503C4B4), both in $f24. The register fits one
                        // shared local but does not prove it; bob in its place scores 85, a separate local 1148
                        // (frame 0x158, not 0x150).
                        amount = func_150ADA20() % 10U + 10;
                        if (func_150ADA20() & 1) {
                            leaf->field_44 = amount;
                        } else {
                            leaf->field_44 = -amount;
                        }
                        leaf->field_4C = 0;
                    }
                } else {
                    bob = func_15047D60(leaf->field_40 * 0.017453292f) * leaf->field_48;
                    lift = func_15047D60((leaf->field_40 + 30.0f) * 0.017453292f) * leaf->field_48 * 5.0f;
                    offsets[4][0] += cosH * lift;
                    offsets[0][0] += cosH * bob;
                    offsets[4][2] += -sinH * lift;
                    offsets[0][2] += -sinH * bob;
                    if (D_800BEAC0 == 0 && D_800BEA0C == 0 && !steered) {
                        leaf->field_40 += leaf->field_44;
                        if (leaf->field_40 > 360.0f || leaf->field_40 < -360.0f) {
                            if (fabsf(leaf->field_44) > 15.0f) {
                                leaf->field_44 *= 0.5f;
                                leaf->field_48 *= 0.5f;
                                if (leaf->field_40 > 360.0f) {
                                    leaf->field_40 -= 360.0f;
                                } else {
                                    leaf->field_40 += 360.0f;
                                }
                            } else {
                                leaf->field_4C = func_150ADA20() % 200U;
                            }
                        }
                    }
                }
            } else if (D_800BEAC0 == 0 && D_800BEA0C == 0) {
                leaf->field_4C = 200;
            }
        }
        if (state == 2) {
            blend = (30 - leaf->field_4E) / 30.0f;
        }
        for (j = 1; j < 5; j++) {
            i = j - 1;
            // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): x holds the clamped walk speed
            // (0x1503BDF8, 0x1503C244), then this segment x (0x1503C74C), all in $f22. The register fits one shared
            // local but does not prove it; the speed in heading instead scores 420, a separate local 5084 (frame 0x158,
            // not 0x150).
            x = leaf->points[i][0] + offsets[i][0] * actor->field_14C;
            y = leaf->points[i][1] + offsets[i][1] * actor->field_150;
            z = leaf->points[i][2] + offsets[i][2] * actor->field_14C;
            if (i == 0) {
                x -= D_800C4008[0];
                y -= D_800C4008[1];
                z -= D_800C4008[2];
            } else {
                x -= leaf->points[i - 1][0];
                y -= leaf->points[i - 1][1];
                z -= leaf->points[i - 1][2];
            }
            inv = 1.0f / sqrtf(x * x + y * y + z * z);
            x *= inv;
            y *= inv;
            z *= inv;
            goal[0] = leaf->points[i][0] + lengths[i] * x * actor->field_14C;
            goal[1] = leaf->points[i][1] + lengths[i] * y * actor->field_150;
            goal[2] = leaf->points[i][2] + lengths[i] * z * actor->field_14C;
            if (D_800BEAC0 == 0 && D_800BEA0C == 0) {
                delta = goal[0] - leaf->points[j][0];
                if (!reset) {
                    delta *= D_80098710[i];
                }
                leaf->points[j][0] += delta;
                delta = goal[1] - leaf->points[j][1];
                if (!reset) {
                    delta *= D_80098720[i];
                }
                leaf->points[j][1] += delta;
                delta = goal[2] - leaf->points[j][2];
                if (!reset) {
                    delta *= D_80098710[i];
                }
                leaf->points[j][2] += delta;
            }
            dir[0] = leaf->points[j][0] - leaf->points[i][0];
            dir[1] = leaf->points[j][1] - leaf->points[i][1];
            dir[2] = leaf->points[j][2] - leaf->points[i][2];
            inv = 1.0f / sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
            dir[0] *= inv;
            dir[1] *= inv;
            dir[2] *= inv;
            bend = func_15048360(x * dir[0] + y * dir[1] + z * dir[2]);
            bend = fabsf(bend * 57.295776f);
            if (D_800BEAC0 == 0 && D_800BEA0C == 0 && D_80098730[i] < bend) {
                factor = D_80098730[i] / bend;
                factor = 1.0f - factor;
                if (reset) {
                    factor = 1.0f;
                }
                delta = goal[0] - leaf->points[j][0];
                leaf->points[j][0] += delta * factor;
                delta = goal[1] - leaf->points[j][1];
                leaf->points[j][1] += delta * factor;
                delta = goal[2] - leaf->points[j][2];
                leaf->points[j][2] += delta * factor;
            }
            dir[0] = leaf->points[j][0] - leaf->points[i][0];
            dir[1] = leaf->points[j][1] - leaf->points[i][1];
            dir[2] = leaf->points[j][2] - leaf->points[i][2];
            inv = 1.0f / sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
            dir[0] *= inv;
            dir[1] *= inv;
            dir[2] *= inv;
            leaf->points[j][0] = leaf->points[i][0] + dir[0] * lengths[i] * actor->field_14C;
            leaf->points[j][1] = leaf->points[i][1] + dir[1] * lengths[i] * actor->field_150;
            leaf->points[j][2] = leaf->points[i][2] + dir[2] * lengths[i] * actor->field_14C;
        }
        func_1503CB98(arg0, state, blend, leaf);
    }
}
void func_15043EC8(void *, f32, f32, f32, f32, f32, f32);
void func_150440A0(void *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_150A9B0C(f32 *, f32, f32, f32, f32, f32, f32);

void func_1503CB98(s32 arg0, s32 mode, f32 blend, Game68C70Leaf *chain) {
    f32 length;
    f32 normal[3];
    f32 x, y, z, nextX, nextY, nextZ;
    Game68C70Actor *body;
    f32 inverse;
    f32 scale;
    Game68C70Joint *bones;
    Game68C70Joint matrix;
    f32 positions[5][3];
    Game68C70Joint *bone;
    Game68C70Joint *prev;
    s32 i;
    // RULE-EXCEPTION: second counter, joint always equals i. The evidence is the score: one counter for both scores 1922.
    // The separate steps at 0x1503CEB4 ($s2 += 1) and 0x1503CEBC ($s4 += 12) fit two counters but do not prove them.
    s32 joint;
    s32 k;
    s32 offset;

    body = &D_800CC2D0[arg0];
    func_150A9B0C(matrix.m[0], body->field_B8, body->field_40, body->field_C4, 1.0f, 1.0f, 1.0f);
    offset = 24 * sizeof(Game68C70Joint);
    joint = 0;
    i = 0;
    do {
        bone = (Game68C70Joint *)((u8 *)body->joints + offset);
        bones = body->joints;
        if (joint == 0) {
            prev = &matrix;
        } else {
            prev = (Game68C70Joint *)((u8 *)bones + offset) - 1;
        }
        normal[0] = prev->m[1][0];
        normal[1] = prev->m[1][1];
        normal[2] = prev->m[1][2];
        length = sqrtf(normal[0] * normal[0] + normal[1] * normal[1] + normal[2] * normal[2]);
        if (length != 0.0f) {
            inverse = 1.0f / length;
            normal[0] *= inverse;
            normal[1] *= inverse;
            normal[2] *= inverse;
        }
        x = chain->points[i][0];
        y = chain->points[i][1];
        z = chain->points[i][2];
        nextX = chain->points[i + 1][0];
        nextY = chain->points[i + 1][1];
        nextZ = chain->points[i + 1][2];
        if (mode == 2) {
            // RULE-EXCEPTION: compiler-deleted copy, interchangeable. The reference reads the first fill row through this
            // variable's register (0x1503CD20 addiu $v0,$v1,0x600; 0x1503CD24 lwc1 0x30($v0)); one `src = &bones[24]` at
            // the fill scores 285. The copy's position is a guess: before the chain->points loads it also scores 0, as do
            // k running from 24 and stepping src with `bones + 24 + k`.
            Game68C70Joint *src = bones;

            if (joint == 0) {
                src += 24;
                for (k = 0; k < 4; k++, src = &bones[k + 24]) {
                    positions[k][0] = src->m[3][0];
                    positions[k][1] = src->m[3][1];
                    positions[k][2] = src->m[3][2];
                }
                positions[4][0] = (positions[3][0] - positions[2][0]) + positions[3][0];
                positions[4][1] = (positions[3][1] - positions[2][1]) + positions[3][1];
                positions[4][2] = (positions[3][2] - positions[2][2]) + positions[3][2];
            }
            x += (positions[i][0] - x) * blend;
            y += (positions[i][1] - y) * blend;
            z += (positions[i][2] - z) * blend;
            nextX += (positions[i + 1][0] - nextX) * blend;
            nextY += (positions[i + 1][1] - nextY) * blend;
            nextZ += (positions[i + 1][2] - nextZ) * blend;
        }
        if ((x == nextX) && (z == nextZ)) {
            x += 1.0f;
        }
        func_150440A0(bone, x, y, z, nextX, nextY, nextZ, normal[0], normal[1], normal[2]);
        scale = body->field_14C;
        func_15043EC8(bone, scale, body->field_150, scale, x, y, z);
        offset += sizeof(Game68C70Joint);
        joint++;
        i++;
    } while (&chain->points[i] < &chain->points[4]);
    if (mode != 2) {
        chain->field_4E = 30;
    }
}
