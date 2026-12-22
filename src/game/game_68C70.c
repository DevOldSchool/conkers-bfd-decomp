#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_68C70.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_actor_classification_emitter.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1503B9BC
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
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
extern f32 D_80098838;
extern f32 D_8009883C;
extern f32 D_80098840;
extern f32 D_80098844;
extern f32 D_80098848;
extern f32 D_8009884C;
extern f32 D_80098850;
extern f32 D_80098854;
extern f32 D_80098858;
extern f32 D_8009885C;
extern s32 D_800BE9E4;
extern u8 D_800BEA0C;
extern u8 D_800BEAC0;
extern u8 D_800C35EA;
extern u8 D_800C3C9D;
extern u8 D_800C4000;
extern f32 D_800C4008[3];
extern s32 D_800DBFF4;
extern u8 D_800CC2D0[];
f32 fabsf(f32);
#pragma intrinsic(fabsf)
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1503B9BC CURRENT (32784) */
void func_1503B9BC(s32 arg0) {
    s32 k;
    u32 i;
    f32 inverse;
    f32 dir[3];
    f32 offsets[5][3];
    f32 limit;
    f32 target[3];
    f32 cosine;
    f32 sine;
    f32 speed;
    f32 sway;
    f32 facing;
    f32 turn;
    f32 tilt;
    f32 angle;
    f32 lift;
    f32 a;
    f32 b;
    f32 px;
    f32 py;
    f32 pz;
    s32 locked;
    f32 delta;
    f32 blend;
    f32 fade;
    s32 mode;
    s32 reset;
    u32 spin;
    Game68C70Target *other;
    f32 *lengths;
    Game68C70Actor *actor;
    Game68C70Leaf *leaf;
    f32 *weights;
    f32 x;
    f32 y;
    s32 bump;
    Game68C70Joint *joint;
    f32 z;

    actor = (Game68C70Actor *)(D_800CC2D0 + arg0 * 0x32C);
    locked = 0;
    if (actor->field_31C == NULL) {
        return;
    }
    leaf = actor->field_31C->field_11C;
    if (leaf == NULL) {
        func_1503B7C0(actor);
        leaf = actor->field_31C->field_11C;
    }
    mode = func_1503B95C(arg0, leaf);
    if (actor->joints == NULL) {
        D_800C4000 |= 1 << arg0;
        return;
    }
    if (D_800C4000 & (1 << arg0)) {
        D_800C4000 &= ~(1 << arg0);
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
    if (mode == 0) {
        if (D_800BE9E4 < leaf->field_4E) {
            if (D_800BEAC0 == 0) {
                leaf->field_4E -= D_800BE9E4;
            }
            mode = 2;
        } else {
            leaf->field_4E = 0;
        }
    }
    joint = actor->joints;
    D_800C4008[0] = joint->m[3][0];
    D_800C4008[1] = joint->m[3][1];
    D_800C4008[2] = joint->m[3][2];
    if (mode == 0) {
        for (i = 0x18; i < 0x1C; i++) {
            leaf->points[i - 0x18][0] = actor->joints[i].m[3][0];
            leaf->points[i - 0x18][1] = actor->joints[i].m[3][1];
            leaf->points[i - 0x18][2] = actor->joints[i].m[3][2];
        }
        return;
    }
    leaf->points[0][0] = actor->joints[0x18].m[3][0];
    leaf->points[0][1] = actor->joints[0x18].m[3][1];
    leaf->points[0][2] = actor->joints[0x18].m[3][2];
    if (actor->field_4 == 0x80 || actor->field_4 == 0xB0) {
        lengths = D_80098700;
    } else {
        lengths = D_800986F0;
    }
    for (k = 0; k < 5; k++) {
        offsets[k][0] = 0.0f;
        offsets[k][1] = 0.0f;
        offsets[k][2] = 0.0f;
    }
    speed = actor->field_3C;
    if (speed < 0.0f) {
        speed = 0.0f;
    } else if (speed > 60.0f) {
        speed = 60.0f;
    }
    if (actor->field_28 > 3.0f) {
        speed *= 0.5f;
    }
    sway = func_15047D60(leaf->field_3C * D_80098838) * speed;
    if (D_800BEAC0 == 0 && D_800BEA0C == 0) {
        leaf->field_3C += speed;
        if (leaf->field_3C >= 360.0f) {
            leaf->field_3C -= 360.0f;
        }
    }
    offsets[4][1] += func_15047D60((leaf->field_3C + 180.0f) * D_8009883C) * speed;
    offsets[0][1] += sway;
    other = actor->field_318;
    if (other != NULL && other->field_2C == 0x100 && other->field_388 > -17.0f) {
        bump = 0;
        facing = func_150484A0((other->field_2F8 + other->field_74C) - actor->field_14,
                               (other->field_300 + other->field_754) - actor->field_1C) * D_80098840 + 90.0f;
        if (facing >= 360.0f) {
            facing -= 360.0f;
        }
        turn = func_15048A70(actor->field_76 * 0.005493164f, facing);
        if (fabsf(turn) < 90.0f) {
            if (fabsf(turn) < 0.5f) {
                turn = 0.0f;
            }
            if (turn < -15.0f) {
                tilt = -15.0f;
            } else if (turn > 15.0f) {
                tilt = 15.0f;
            } else {
                tilt = turn;
            }
            if (tilt > 0.0f) {
                if (tilt < 23.0f) {
                    tilt = 23.0f;
                    bump = 1;
                }
            } else if (tilt > -23.0f) {
                tilt = -23.0f;
                bump = 1;
            }
            if (bump) {
                tilt = leaf->field_40 + (tilt - leaf->field_40) * D_80098844;
            }
            leaf->field_40 = tilt;
            leaf->field_4C = 0x3C;
            leaf->field_48 = 200.0f;
            locked = 1;
        }
    }
    angle = actor->field_40 * D_80098848;
    if (actor->field_84 == 0x122 || actor->field_84 == 0x128 || actor->field_84 == 0x129 || actor->field_84 == 0x12A) {
        angle -= D_8009884C;
    }
    sine = func_15047D60(angle);
    cosine = func_15047C00(angle);
    if (actor->field_84 == 0x24 || actor->field_84 == 0x22 || actor->field_84 == 0xD1) {
        D_800C4008[1] = leaf->points[0][1];
        if (actor->field_B8 > 0.0f) {
            D_800C4008[0] = leaf->points[0][0] + sine;
            D_800C4008[2] = leaf->points[0][2] + cosine;
        }
        offsets[0][1] -= sway;
        offsets[1][1] += sway;
    } else if (actor->field_28 < 0.5f) {
        speed = actor->field_3C;
        if (speed < 0.0f) {
            speed = 0.0f;
        } else if (speed > 30.0f) {
            speed = 30.0f;
        }
        lift = 60.0f - 2.0f * speed;
        if (D_800C35EA == 1 && D_800C3C9D < 0x64) {
            lift = lift * D_800C3C9D * D_80098850;
        }
        if (actor->field_4 == 0x80 || actor->field_4 == 0xB0) {
            weights = D_80098768;
        } else if (actor->field_84 == 0x1B || actor->field_84 == 0x18B) {
            offsets[0][1] = 0.0f;
            for (k = 1; k < 5; k++) {
                offsets[k][1] = 0.0f;
            }
            weights = D_80098754;
            lift = 60.0f;
        } else {
            weights = D_80098740;
        }
        if (actor->field_31C->field_78 == 0x3B && other != NULL && other->field_2C == 0x100 && other->field_388 > -17.0f) {
            lift = 0.0f;
        }
        offsets[0][1] += lift * weights[0];
        offsets[1][1] += lift * weights[1];
        offsets[2][1] += lift * weights[2];
        offsets[3][1] += lift * weights[3];
        offsets[4][1] += lift * weights[4];
        if (speed == 0.0f) {
            if (leaf->field_4C != 0 && locked == 0) {
                leaf->field_4C -= D_800BE9E4;
                if (leaf->field_4C <= 0) {
                    leaf->field_40 = 0.0f;
                    leaf->field_48 = func_150ADA20() % 100U;
                    spin = func_150ADA20() % 10U + 10;
                    if (func_150ADA20() & 1) {
                        leaf->field_44 = spin;
                    } else {
                        leaf->field_44 = -(f32)spin;
                    }
                    leaf->field_4C = 0;
                }
            } else {
                a = func_15047D60(leaf->field_40 * D_80098854) * leaf->field_48;
                b = func_15047D60((leaf->field_40 + 30.0f) * D_80098858) * leaf->field_48 * 5.0f;
                offsets[4][0] += cosine * b;
                offsets[0][0] += cosine * a;
                offsets[4][2] += -sine * b;
                offsets[0][2] += -sine * a;
                if (D_800BEAC0 == 0 && D_800BEA0C == 0 && locked == 0) {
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
            leaf->field_4C = 0xC8;
        }
    }
    if (mode == 2) {
        fade = (0x1E - leaf->field_4E) / 30.0f;
    }
    for (i = 0; i < 4; i++) {
        px = offsets[i][0] * actor->field_14C + leaf->points[i][0];
        py = offsets[i][1] * actor->field_150 + leaf->points[i][1];
        pz = offsets[i][2] * actor->field_14C + leaf->points[i][2];
        if (i == 0) {
            x = px - D_800C4008[0];
            y = py - D_800C4008[1];
            z = pz - D_800C4008[2];
        } else {
            x = px - leaf->points[i - 1][0];
            y = py - leaf->points[i - 1][1];
            z = pz - leaf->points[i - 1][2];
        }
        inverse = 1.0f / sqrtf(x * x + y * y + z * z);
        x *= inverse;
        y *= inverse;
        z *= inverse;
        target[0] = lengths[i] * x * actor->field_14C + leaf->points[i][0];
        target[1] = lengths[i] * y * actor->field_150 + leaf->points[i][1];
        target[2] = lengths[i] * z * actor->field_14C + leaf->points[i][2];
        if (D_800BEAC0 == 0 && D_800BEA0C == 0) {
            delta = target[0] - leaf->points[i + 1][0];
            if (reset == 0) {
                delta *= D_80098710[i];
            }
            leaf->points[i + 1][0] += delta;
            delta = target[1] - leaf->points[i + 1][1];
            if (reset == 0) {
                delta *= D_80098720[i];
            }
            leaf->points[i + 1][1] += delta;
            delta = target[2] - leaf->points[i + 1][2];
            if (reset == 0) {
                delta *= D_80098710[i];
            }
            leaf->points[i + 1][2] += delta;
        }
        dir[0] = leaf->points[i + 1][0] - leaf->points[i][0];
        dir[1] = leaf->points[i + 1][1] - leaf->points[i][1];
        dir[2] = leaf->points[i + 1][2] - leaf->points[i][2];
        inverse = 1.0f / sqrtf(dir[2] * dir[2] + (dir[0] * dir[0] + dir[1] * dir[1]));
        dir[0] *= inverse;
        dir[1] *= inverse;
        dir[2] *= inverse;
        limit = fabsf(func_15048360(dir[2] * z + (x * dir[0] + y * dir[1])) * D_8009885C);
        if (D_800BEAC0 == 0 && D_800BEA0C == 0) {
            if (D_80098730[i] < limit) {
                blend = 1.0f - D_80098730[i] / limit;
                if (reset != 0) {
                    blend = 1.0f;
                }
                leaf->points[i + 1][0] += (target[0] - leaf->points[i + 1][0]) * blend;
                leaf->points[i + 1][1] += (target[1] - leaf->points[i + 1][1]) * blend;
                leaf->points[i + 1][2] += (target[2] - leaf->points[i + 1][2]) * blend;
            }
        }
        dir[0] = leaf->points[i + 1][0] - leaf->points[i][0];
        dir[1] = leaf->points[i + 1][1] - leaf->points[i][1];
        dir[2] = leaf->points[i + 1][2] - leaf->points[i][2];
        inverse = 1.0f / sqrtf(dir[2] * dir[2] + (dir[0] * dir[0] + dir[1] * dir[1]));
        dir[0] *= inverse;
        dir[1] *= inverse;
        dir[2] *= inverse;
        leaf->points[i + 1][0] = lengths[i] * dir[0] * actor->field_14C + leaf->points[i][0];
        leaf->points[i + 1][1] = lengths[i] * dir[1] * actor->field_150 + leaf->points[i][1];
        leaf->points[i + 1][2] = lengths[i] * dir[2] * actor->field_14C + leaf->points[i][2];
    }
    func_1503CB98(arg0, mode, fade, leaf);
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1503B9BC */
#pragma GLOBAL_ASM("asm/nonmatchings/game_68C70/func_1503B9BC.s")
void func_15043EC8(void *, f32, f32, f32, f32, f32, f32);
void func_150440A0(void *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_150A9B0C(f32 *, f32, f32, f32, f32, f32, f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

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

    body = &((Game68C70Actor *)D_800CC2D0)[arg0];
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
