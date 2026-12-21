#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_68C70.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_actor_classification_emitter.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1503B9BC
 * - func_1503CB98
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game68C70Leaf {
    u8 pad0[0x44];
    f32 field_44;
    u8 pad48[4];
    s16 field_4C;
} Game68C70Leaf;

typedef struct Game68C70Nested {
    u8 pad0[0x11C];
    Game68C70Leaf *field_11C;
} Game68C70Nested;

typedef struct Game68C70Actor {
    u8 pad0[0x31C];
    Game68C70Nested *field_31C;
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
#pragma GLOBAL_ASM("asm/nonmatchings/game_68C70/func_1503B9BC.s")
void func_15043EC8(void *, f32, f32, f32, f32, f32, f32);
void func_150440A0(void *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_150A9B0C(f32 *, f32, f32, f32, f32, f32, f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern u8 D_800CC2D0[];

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1503CB98 CURRENT (385) */
typedef struct Game68C70Bone {
    f32 m[4][4];
} Game68C70Bone;
typedef struct Game68C70Body {
    u8 pad0[0x40];
    f32 field_40;
    u8 pad44[0x74];
    f32 field_B8;
    u8 padBC[8];
    f32 field_C4;
    u8 padC8[0x84];
    f32 field_14C;
    f32 field_150;
    u8 pad154[0x80];
    Game68C70Bone *field_1D4;
    u8 pad1D8[0x154];
} Game68C70Body;
typedef struct Game68C70Chain {
    f32 points[5][3];
    u8 pad3C[0x12];
    s8 field_4E;
} Game68C70Chain;
void func_1503CB98(s32 arg0, s32 mode, f32 blend, Game68C70Chain *chain) {
    f32 length;
    f32 normal[3];
    f32 x, y, z, nextX, nextY, nextZ;
    Game68C70Body *body;
    f32 inverse;
    f32 scale;
    Game68C70Bone *bones;
    Game68C70Bone matrix;
    f32 positions[5][3];
    Game68C70Bone *bone;
    Game68C70Bone *prev;
    s32 i;
    s32 joint;
    s32 k;
    s32 offset;
    Game68C70Bone *src;

    body = (Game68C70Body *)(D_800CC2D0 + arg0 * 0x32C);
    func_150A9B0C(matrix.m[0], body->field_B8, body->field_40, body->field_C4, 1.0f, 1.0f, 1.0f);
    offset = 0x600;
    joint = 0;
    i = 0;
    do {
        bone = (Game68C70Bone *)((u8 *)body->field_1D4 + offset);
        bones = body->field_1D4;
        if (joint == 0) {
            prev = &matrix;
        } else {
            prev = (Game68C70Bone *)(((u8 *)bones + offset) - 0x40);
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
            if (joint == 0) {
                for (k = 0, src = &bones[24]; k < 4; k++, src = &bones[k + 24]) {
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
        offset += 0x40;
        joint++;
        i++;
    } while (chain->points[i] < chain->points[4]);
    if (mode != 2) {
        chain->field_4E = 30;
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1503CB98 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_68C70/func_1503CB98.s")
