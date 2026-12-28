#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_6B320.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_lifecycle_groups.md
 */

typedef struct Game6B320MaskPair {
    u32 first;
    u32 second;
} Game6B320MaskPair;

/* Tables for the three kinds of detached body parts: the parent of each part (reached through D_80084454), the part masks of the three groups of kind 2 (through D_8008446C), and the part counts.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s8 D_80098890[31] = {
    -2, -2, -2, -1, -1, 4, 5, 6, 4, 8, 4, 10,
    4, 4, -2, -2, -2, -2, 3, 18, 19, 20, -1, 22,
    23, -1, 25, 26, -1, 28, 29,
};
const s8 D_800988B0[27] = {
    -2, -1, -1, 2, 3, -1, 5, 6, -1, 8, 9, -1,
    11, 12, -1, -1, -1, 16, -1, 18, -1, 20, -1, 22,
    23, 24, 25,
};
const s8 D_800988CC[45] = {
    -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2,
    -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2,
    -2, -1, 25, 26, 25, 28, 25, 30, -2, -2, -2, -2,
    -1, 36, 37, 36, 39, 36, 41, -2, -1,
};
const Game6B320MaskPair D_800988FC[3] = { { 0xFE000000, 0 }, { 0, 0x7F0 }, { 0, 0x1000 } };
const u8 D_80098914[3] = { 27, 31, 45 };

extern Game6B320MaskPair *D_8008446C[];
void detached_parts_add(s32, s32, s32, s32);

void actor_detach_parts(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_a0;

    temp_a0 = (Actor *)arg0 - gActors;
    if (arg2 != -1) {
        detached_parts_add(temp_a0, arg1, (&D_8008446C[arg1][arg2])->first, (&D_8008446C[arg1][arg2])->second);
        return;
    }
    detached_parts_add(temp_a0, arg1, -1, -1);
}

void detached_parts_add(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    DetachedPartSlot *slot;

    slot = &gDetachedParts[arg0];
    slot->mask[0] |= arg2;
    slot->mask[1] |= arg3;
    slot->kind = arg1;
    slot->state = 2;
}
void *memory_alloc(s32, s32, s32, s32);
s32 func_1503E1F4(s32, s32);
void func_1503E3C4(s32, s32, s32, DetachedPart *, s32);
void func_1503EA54(s32);
void func_1503E82C(s32);

void func_1503DF48(s32 arg0) {
    DetachedPartSlot *slot;
    DetachedPart *allocated;
    DetachedPart *particle;
    Actor *actor;
    s8 *list;
    s32 state;
    s32 count;
    s32 i;

    slot = &gDetachedParts[arg0];
    state = slot->state;
    if (state == 2) {
        actor = &gActors[arg0];
        actor->hiddenViews |= 0x80;
        state = 3;
        if (actor->jointMatrices == 0) {
            return;
        }
    }
    if (state == 3) {
        count = D_80098914[slot->kind];
        if (slot->parts == 0) {
            allocated = memory_alloc(count * sizeof(DetachedPart), 1, 0, 0);
            if (allocated == 0) {
                return;
            }
            slot->parts = allocated;
            for (i = 0; i < count; i++) {
                allocated[i].active = 0;
            }
        }
        list = D_80084454[slot->kind];
        for (i = 0; i < count; i++) {
            if (list[i] == -2) {
                continue;
            }
            particle = &slot->parts[i];
            if (func_1503E1F4(i, arg0) == 0 || particle->active != 0) {
                continue;
            }
            func_1503E3C4(arg0, i, 0, particle, 0);
            D_80084430[slot->kind](particle, arg0);
            particle->active = 1;
        }
        D_8008443C[slot->kind](arg0);
        state = 1;
        slot->state = 1;
    }
    if (state == 1) {
        D_80084448[slot->kind](arg0);
        if (slot->state != 0) {
            func_1503EA54(arg0);
            func_1503E82C(arg0);
        }
    }
}
/* mask[0] and mask[1] of gDetachedParts[0]; the code addresses them by their own symbols */

s32 func_1503E1F4(s32 arg0, s32 arg1) {
    if (arg0 < 0x20) {
        if (D_800C6664[arg1][0] & (1U << arg0)) {
            return 1;
        }
    } else {
        if (D_800C6668[arg1][0] & (1U << arg0)) {
            return 1;
        }
    }
    return 0;
}
void memory_free(s32);

void func_1503E260(s32 arg0) {
    s32 i;
    u8 *list;
    s32 count;

    if (gDetachedParts[arg0].state != 0) {
        list = D_80084460[gDetachedParts[arg0].kind];
        if (list != 0) {
            count = D_80098914[gDetachedParts[arg0].kind];
            for (i = 0; i < count; i++) {
                if (list[i] != 0xFF && func_1503E1F4(i, arg0) != 0) {
                    gActors[arg0].hiddenParts |= 1 << list[i];
                }
            }
        }
        gDetachedParts[arg0].state = 0;
        if (gDetachedParts[arg0].parts != 0) {
            memory_free((s32)gDetachedParts[arg0].parts);
        }
        gDetachedParts[arg0].parts = 0;
        gActors[arg0].hiddenViews &= 0xFF7F;
    }
}
/* Call context: bcopy: unique active project prototype */
/* Call context: matrix_decompose: unique active declaration in the allowed source */
/* Call context: matrix_multiply: unique active declaration in the allowed source */
void bcopy(void *, void *, s32);
void matrix_decompose(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void matrix_multiply(void *, void *, void *);

void matrix_invert_affine(void *, void *);
f32 sqrtf(f32);
#pragma intrinsic (sqrtf)

void func_1503E3C4(s32 arg0, s32 arg1, s32 arg2, DetachedPart *arg3, s32 arg4) {
    s8 var_v0;
    f32 matrix[4][4];
    f32 inverse[4][4];
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_ft4;
    f32 temp_fv0;
    f32 var_fv1;
    Actor *temp_s1;

    temp_s1 = &gActors[arg0];
    bcopy(&temp_s1->jointMatrices[arg1 + arg2], matrix, 0x40);
    if (arg4 != 0) {
        var_v0 = -1;
    } else {
        var_v0 = D_80084454[gDetachedParts[arg0].kind][arg1];
    }
    if (var_v0 != -1) {
        matrix_invert_affine(temp_s1->jointMatrices[var_v0], inverse);
        matrix[1][3] = 0.0f;
        matrix[0][3] = 0.0f;
        matrix[2][3] = 0.0f;
        matrix[3][3] = 1.0f;
        matrix_multiply((u8 *)matrix, inverse, (u8 *)matrix);
    }
    matrix_decompose((u8 *)matrix, (s32)&arg3->startPos[0], (s32)&arg3->startPos[1], (s32)&arg3->startPos[2],
                  (s32)&arg3->startRot[0], (s32)&arg3->startRot[1], (s32)&arg3->startRot[2],
                  (s32)&arg3->startScale[0], (s32)&arg3->startScale[1], (s32)&arg3->startScale[2]);
    arg3->pos[1] = arg3->startPos[1];
    arg3->pos[2] = arg3->startPos[2];
    arg3->rot[0] = arg3->startRot[0];
    temp_fv0 = arg3->startPos[0];
    arg3->rot[1] = arg3->startRot[1];
    arg3->pos[0] = temp_fv0;
    arg3->rot[2] = arg3->startRot[2];
    arg3->scale[0] = arg3->startScale[0];
    arg3->scale[1] = arg3->startScale[1];
    arg3->scale[2] = arg3->startScale[2];
    temp_fa0 = temp_fv0 - temp_s1->x_position;
    temp_fa1 = (arg3->pos[1] - temp_s1->y_position) - 30.0f;
    temp_ft4 = arg3->pos[2] - temp_s1->z_position;
    var_fv1 = sqrtf((temp_fa0 * temp_fa0) + (temp_fa1 * temp_fa1) + (temp_ft4 * temp_ft4));
    if (var_fv1 == 0.0f) {
        var_fv1 = 1.0f;
    }
    var_fv1 = 1.0f / var_fv1;
    arg3->velocity[0] = temp_fa0 * var_fv1;
    arg3->velocity[1] = temp_fa1 * var_fv1;
    arg3->velocity[2] = temp_ft4 * var_fv1;
}
f32 math_atan2(f32, f32);
/* Used-input contract: raw callers set only f12; the matched callee
 * overwrites its other reconstructed parameter before every read. */
f32 math_asin_lookup(f32);
void vector_scale(void *, f32, void *);
f32 math_cos(f32);
void vector_cross(f32 *, f32 *, f32 *);
f32 vector_dot(f32 *, f32 *);
f32 vector_magnitude(f32 *);

void matrix_decompose(u8 *arg0, s32 arg1, s32 arg2, s32 arg3,
                   s32 arg4, s32 arg5, s32 arg6, s32 arg7,
                   s32 arg8, s32 arg9) {
    f32 matrix[4][4];
    s32 i;
    f32 cross[3];
    f32 epsilon;
    f32 length;
    f32 angle_x;
    f32 angle_y;
    f32 angle_z;
    f32 scale;

    bcopy(arg0, matrix, 0x40);
    *(f32 *)arg1 = matrix[3][0];
    *(f32 *)arg2 = matrix[3][1];
    *(f32 *)arg3 = matrix[3][2];
    epsilon = 0.0001f;
    for (i = 0; i < 3; i++) {
        length = vector_magnitude(matrix[i]);
        if (length == 0.0f) {
            length = epsilon;
        }
        if (i == 0) {
            *(f32 *)arg7 = length;
        } else if (i == 1) {
            *(f32 *)arg8 = length;
        } else {
            *(f32 *)arg9 = length;
        }
        vector_scale(matrix[i], 1.0f / length, matrix[i]);
    }
    vector_cross(matrix[1], matrix[2], cross);
    if (vector_dot(matrix[0], cross) < 0.0f) {
        *(f32 *)arg7 = -*(f32 *)arg7;
        *(f32 *)arg8 = -*(f32 *)arg8;
        *(f32 *)arg9 = -*(f32 *)arg9;
        for (i = 0; i < 3; i++) {
            matrix[i][0] = -matrix[i][0];
            matrix[i][1] = -matrix[i][1];
            matrix[i][2] = -matrix[i][2];
        }
    }
    angle_y = math_asin_lookup(-matrix[0][2]);
    if (math_cos(angle_y) != 0.0f) {
        angle_x = math_atan2(matrix[1][2], matrix[2][2]);
        angle_z = math_atan2(matrix[0][1], matrix[0][0]);
    } else {
        angle_x = math_atan2(matrix[1][0], matrix[1][1]);
        angle_z = 0.0f;
    }
    scale = 57.295776f;
    *(f32 *)arg4 = angle_x * scale;
    *(f32 *)arg5 = angle_y * scale;
    *(f32 *)arg6 = angle_z * scale;
}
/* Call context: matrix_scale_translate: matched US definition in src/game/game_71240.c */
/* Call context: matrix_multiply: unique active project prototype */
void matrix_scale_translate(void *, f32, f32, f32, f32, f32, f32);
void matrix_multiply(void *, void *, void *);

void matrix_scale(void *, f32, f32, f32);
void matrix_translate(void *, f32, f32, f32);
void matrix_rotate(void *, f32, f32, f32);

void func_1503E82C(s32 arg0) {
    s32 count;
    s32 i;
    s8 *list;
    s32 parentIndex;
    f32 (*bone)[4];
    f32 matrix[4][4];

    if (gActors[arg0].jointMatrices != 0) {
        count = D_80098914[gDetachedParts[arg0].kind];
        list = D_80084454[gDetachedParts[arg0].kind];
        for (i = 0; i < count; i++) {
            if ((list[i] == -2) || (gDetachedParts[arg0].parts[i].active == 0)) {
                continue;
            }
            bone = gActors[arg0].jointMatrices[i];
            parentIndex = D_80084454[gDetachedParts[arg0].kind][i];
            if (parentIndex != -1) {
                matrix_translate(matrix, gDetachedParts[arg0].parts[i].pos[0], gDetachedParts[arg0].parts[i].pos[1], gDetachedParts[arg0].parts[i].pos[2]);
                matrix_multiply(matrix, gActors[arg0].jointMatrices[parentIndex], matrix);
                matrix_rotate(bone, gDetachedParts[arg0].parts[i].rot[0], gDetachedParts[arg0].parts[i].rot[1], gDetachedParts[arg0].parts[i].rot[2]);
                matrix_multiply(bone, matrix, bone);
                matrix_scale(matrix, gDetachedParts[arg0].parts[i].scale[0],
                             gDetachedParts[arg0].parts[i].scale[1],
                             gDetachedParts[arg0].parts[i].scale[2]);
                matrix_multiply(matrix, bone, bone);
            } else {
                matrix_rotate(bone, gDetachedParts[arg0].parts[i].rot[0], gDetachedParts[arg0].parts[i].rot[1], gDetachedParts[arg0].parts[i].rot[2]);
                matrix_scale_translate(bone, gDetachedParts[arg0].parts[i].scale[0],
                             gDetachedParts[arg0].parts[i].scale[1],
                             gDetachedParts[arg0].parts[i].scale[2], gDetachedParts[arg0].parts[i].pos[0], gDetachedParts[arg0].parts[i].pos[1], gDetachedParts[arg0].parts[i].pos[2]);
            }
        }
    }
}
void func_1503EA54(s32 arg0) {
    s32 count;
    s32 i;
    f32 dt;
    DetachedPart *p;

    count = D_80098914[gDetachedParts[arg0].kind];
    dt = gFrameTicks;
    for (i = 0; i < count; i++) {
        if (gDetachedParts[arg0].parts[i].active == 0) {
            continue;
        }
        if (D_80084454[gDetachedParts[arg0].kind][i] != -1) {
            continue;
        }
        p = &gDetachedParts[arg0].parts[i];
        p->pos[0] += p->velocity[0] * dt;
        p->pos[1] += p->velocity[1] * dt;
        p->pos[2] += p->velocity[2] * dt;
        p->rot[0] += p->spin[0] * dt;
        p->rot[1] += p->spin[1] * dt;
        p->rot[2] += p->spin[2] * dt;
        p->velocity[1] += p->gravity * dt;
    }
}

void func_1503EB70(void) {
}

void func_1503EB78(DetachedPart *arg0, f32 arg1, f32 arg2, s32 arg3) {
    s32 i;
    f32 scale[3];
    s32 mask;
    s32 base;

    if (arg3 != 0) {
        mask = 0x80;
        base = 0x7F;
    } else {
        mask = 0xFF;
        base = 0;
    }
    arg1 *= 0.02745098f;
    arg2 *= 0.02745098f;
    scale[0] = scale[2] = arg1;
    scale[1] = arg2;
    for (i = 0; i < 3; i++) {
        arg0->velocity[i] *= (f32)(s32)((random_u32() & mask) + base) * scale[i] + 2.0f;
    }
    for (i = 0; i < 3; i++) {
        arg0->spin[i] = (f32)(s32)((random_u32() & 0xFF) - 0x80) * 0.03125f;
    }
    arg0->gravity = -0.3f;
}
void collision_select_layer(s32);
s32 collision_get_level_height(s32, s32, s32, s32 *);

void func_1503ECA0(s32 arg0) {
    DetachedPart *entity;
    DetachedPartSlot *slot;
    f32 smallScale;
    f32 largeScale;
    f32 floor;
    f32 velocityY;
    s32 index;
    s32 offset;
    DetachedPart *particle;
    s32 count;

    collision_select_layer(0);
    slot = &gDetachedParts[arg0];
    index = 0;
    count = D_80098914[slot->kind];
    offset = 0;
    if (count > 0) {
        smallScale = 0.4f;
        largeScale = 0.8f;
        do {
            entity = slot->parts;
            if (((DetachedPart *)((u8 *)slot->parts + offset))->active != 0) {
                particle = (DetachedPart *)((u8 *)entity + offset);
                if (D_80084454[slot->kind][index] == -1 && particle->gravity != 0.0f) {
                    floor = collision_get_level_height((s32)particle->pos[0], (s32)particle->pos[1],
                                          (s32)particle->pos[2], 0) + 5;
                    if (particle->pos[1] < floor) {
                        velocityY = particle->velocity[1];
                        particle->pos[1] = floor;
                        if (velocityY < -4.0f) {
                            particle->velocity[0] = particle->velocity[0] * largeScale;
                            particle->velocity[1] = velocityY * -0.5f;
                            particle->velocity[2] = particle->velocity[2] * largeScale;
                            particle->spin[0] = particle->spin[0] * -1.0f;
                            particle->spin[1] = particle->spin[1] * smallScale;
                            particle->spin[2] = particle->spin[2] * -1.0f;
                        } else {
                            particle->spin[2] = 0.0f;
                            particle->spin[1] = 0.0f;
                            particle->spin[0] = 0.0f;
                            particle->gravity = 0.0f;
                            particle->velocity[2] = 0.0f;
                            particle->velocity[1] = 0.0f;
                            particle->velocity[0] = 0.0f;
                        }
                    }
                }
            }
            index++;
            offset += 0x68;
        } while (index != count);
    }
}
void func_1503EEB8(void) {

}
void actor_remove(u8 *, s32);
void func_1503ECA0(s32);

void func_1503EEC0(s32 arg0) {
    DetachedPartSlot *temp_v1;
    s32 timer;

    func_1503ECA0(arg0);
    temp_v1 = &gDetachedParts[arg0];
    timer = temp_v1->timer;
    timer -= gFrameTicks;
    temp_v1->timer = timer;
    if (timer <= 0) {
        actor_remove((u8 *)&gActors[arg0], 1);
    }
}
s32 func_1503EF4C(s32 arg0, s32 arg1, s32 arg2) {
    Game6B320MaskPair *base;
    u32 tmp1;
    u32 *tmp2;
    Game6B320MaskPair *pair;
    u32 first;

    base = D_8008446C[arg0];
    pair = (Game6B320MaskPair *)((u8 *)base + (arg1 * sizeof(*pair)));
    first = pair->first;
    tmp2 = D_800C6668[arg2];
    if ((first == 0 || D_800C6664[arg2][0] & (tmp1 = first)) && (((*pair).second == 0) || *tmp2 & (*pair).second)) {
        return 1;
    }
    return 0;
}

void func_1503EFC4(s32 arg0) {
    DetachedPartSlot *slot;
    s32 count;
    s32 i;

    slot = &gDetachedParts[arg0];
    slot->timer = 0x78;
    count = D_80098914[slot->kind];
    for (i = 0; i < count; i++) {
        slot->parts[i].velocity[1] =
            (f32)((s32)(random_u32() % 20U) - 5);
    }
}
/* Call context: func_1503EB78: unique active project prototype */
void func_1503EB78(DetachedPart *, f32, f32, s32);

void func_1503F078(void *arg0, s32 arg1) {
    func_1503EB78(arg0, 2.0f, 2.0f, 0);
}
void func_1503EB78(DetachedPart *arg0, f32 arg1, f32 arg2, s32 arg3);

void func_1503F0AC(void *arg0, u8 arg1) {
    func_1503EB78(arg0, 1.0f, 2.0f, 1);
}
/* Call context: func_1503EB78: unique active project prototype */

void func_1503F0D8(void *arg0, s32 arg1) {
    func_1503EB78(arg0, 2.06f, 3.0f, 1);
}
void func_1503F108(s32 arg0) {
    gDetachedParts[arg0].timer = 0x8C;
    gActors[arg0].hiddenParts = 6;
    gDetachedParts[arg0].parts[4].velocity[1] = 10.0f;
}
s32 func_1503EF4C(s32, s32, s32);

void func_1503F16C(s32 arg0) {
    Actor *entity;

    *(s16 *)((u8 *)&D_800C666C + arg0 * 0x10) = 0x12C;
    if (func_1503EF4C(2, 0, arg0) != 0) {
        entity = &gActors[arg0];
        entity->hiddenParts |= 0x40;
        entity->hiddenParts &= ~0x200;
    }
    if (func_1503EF4C(2, 1, arg0) != 0) {
        entity = &gActors[arg0];
        entity->hiddenParts |= 0x80;
        entity->hiddenParts &= ~0x100;
    }
    if (func_1503EF4C(2, 2, arg0) != 0) {
        entity = &gActors[arg0];
        entity->hiddenParts &= ~0x400;
    }
}
void func_1503E260(s32);

void func_1503F2B0(s32 arg0) {
    DetachedPartSlot *slot;
    Actor *entity;

    func_1503ECA0(arg0);
    slot = &gDetachedParts[arg0];
    slot->timer -= gFrameTicks;
    if (slot->timer > 0) {
        return;
    }
    func_1503E260(arg0);
    if (func_1503EF4C(2, 0, arg0) != 0) {
        entity = &gActors[arg0];
        entity->hiddenParts |= 8;
    }
    if (func_1503EF4C(2, 1, arg0) != 0) {
        entity = &gActors[arg0];
        entity->hiddenParts |= 4;
    }
    if (func_1503EF4C(2, 2, arg0) != 0) {
        entity = &gActors[arg0];
        entity->hiddenParts |= 2;
    }
}
void *memcpy(void *, const void *, u32);
void guMtxL2F(void *, s32);
void matrix_decompose(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void actor_matrix_decompose(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4,
                   s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    u8 sp30[0x40];

    if (gActorMatricesFixed != 0) {
        guMtxL2F(sp30, arg0);
    } else {
        memcpy(sp30, (void *)arg0, 0x40U);
    }
    matrix_decompose(sp30, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
}

/*
 * This unit's .data section, 0x80084430-0x80084478 plus end-of-object padding to 0x80084480:
 * six three-entry tables indexed by the same state, the last three pointing into this
 * unit's .rodata.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*D_80084430[])(void *, s32) = {
    func_1503F078, (void (*)(void *, s32))func_1503F0AC, func_1503F0D8,
};
void (*D_8008443C[])(s32) = { func_1503EFC4, func_1503F108, func_1503F16C };
void (*D_80084448[])(s32) = { func_1503EEC0, func_1503EEC0, func_1503F2B0 };
s8 *D_80084454[] = { (s8 *)D_800988B0, (s8 *)D_80098890, (s8 *)D_800988CC };
u8 *D_80084460[] = { NULL, NULL, NULL };
Game6B320MaskPair *D_8008446C[] = { NULL, NULL, (Game6B320MaskPair *)D_800988FC };
