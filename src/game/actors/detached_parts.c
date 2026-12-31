#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/actors/detached_parts.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_lifecycle_groups.md
 */

typedef struct DetachedPartMaskPair {
    u32 first;
    u32 second;
} DetachedPartMaskPair;

/* The parent table and part count are selected by kind. Only kind 2 has
 * group masks. Each group can select parts in both 32-bit words.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s8 gDetachedPartParentsKind1[31] = {
    -2, -2, -2, -1, -1, 4, 5, 6, 4, 8, 4, 10,
    4, 4, -2, -2, -2, -2, 3, 18, 19, 20, -1, 22,
    23, -1, 25, 26, -1, 28, 29,
};
const s8 gDetachedPartParentsKind0[27] = {
    -2, -1, -1, 2, 3, -1, 5, 6, -1, 8, 9, -1,
    11, 12, -1, -1, -1, 16, -1, 18, -1, 20, -1, 22,
    23, 24, 25,
};
const s8 gDetachedPartParentsKind2[45] = {
    -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2,
    -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2,
    -2, -1, 25, 26, 25, 28, 25, 30, -2, -2, -2, -2,
    -1, 36, 37, 36, 39, 36, 41, -2, -1,
};
const DetachedPartMaskPair gDetachedPartMasksKind2[3] = { { 0xFE000000, 0 }, { 0, 0x7F0 }, { 0, 0x1000 } };
const u8 gDetachedPartCounts[3] = { 27, 31, 45 };

extern DetachedPartMaskPair *gDetachedPartGroupMasks[];
void detached_parts_add(s32, s32, s32, s32);

void actor_detach_parts(void *actor, s32 kind, s32 group) {
    s32 actorIndex;

    actorIndex = (Actor *)actor - gActors;
    if (group != -1) {
        detached_parts_add(actorIndex, kind, (&gDetachedPartGroupMasks[kind][group])->first,
                           (&gDetachedPartGroupMasks[kind][group])->second);
        return;
    }
    detached_parts_add(actorIndex, kind, -1, -1);
}

void detached_parts_add(s32 actorIndex, s32 kind, s32 firstMask, s32 secondMask) {
    DetachedPartSlot *slot;

    slot = &gDetachedParts[actorIndex];
    slot->mask[0] |= firstMask;
    slot->mask[1] |= secondMask;
    slot->kind = kind;
    slot->state = 2;
}
void *memory_alloc(s32, s32, s32, s32);
s32 detached_parts_is_selected(s32, s32);
void detached_part_capture_transform(s32, s32, s32, DetachedPart *, s32);
void detached_parts_integrate(s32);
void detached_parts_apply_matrices(s32);

void detached_parts_update(s32 actorIndex) {
    DetachedPartSlot *slot;
    DetachedPart *allocated;
    DetachedPart *particle;
    Actor *actor;
    s8 *list;
    s32 state;
    s32 count;
    s32 i;

    slot = &gDetachedParts[actorIndex];
    state = slot->state;
    if (state == 2) {
        actor = &gActors[actorIndex];
        actor->hiddenViews |= 0x80;
        state = 3;
        if (actor->jointMatrices == 0) {
            return;
        }
    }
    if (state == 3) {
        count = gDetachedPartCounts[slot->kind];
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
        list = gDetachedPartParents[slot->kind];
        for (i = 0; i < count; i++) {
            if (list[i] == -2) {
                continue;
            }
            particle = &slot->parts[i];
            if (detached_parts_is_selected(i, actorIndex) == 0 || particle->active != 0) {
                continue;
            }
            detached_part_capture_transform(actorIndex, i, 0, particle, 0);
            gDetachedPartLaunchers[slot->kind](particle, actorIndex);
            particle->active = 1;
        }
        gDetachedPartsStartHandlers[slot->kind](actorIndex);
        state = 1;
        slot->state = 1;
    }
    if (state == 1) {
        gDetachedPartsUpdateHandlers[slot->kind](actorIndex);
        if (slot->state != 0) {
            detached_parts_integrate(actorIndex);
            detached_parts_apply_matrices(actorIndex);
        }
    }
}
/* mask[0] and mask[1] of gDetachedParts[0]; the code addresses them by their own symbols */

s32 detached_parts_is_selected(s32 partIndex, s32 actorIndex) {
    if (partIndex < 0x20) {
        if (gDetachedPartsFirstMask[actorIndex][0] & (1U << partIndex)) {
            return 1;
        }
    } else {
        if (gDetachedPartsSecondMask[actorIndex][0] & (1U << partIndex)) {
            return 1;
        }
    }
    return 0;
}
void memory_free(s32);

void detached_parts_release(s32 actorIndex) {
    s32 i;
    u8 *list;
    s32 count;

    if (gDetachedParts[actorIndex].state != 0) {
        list = gDetachedPartHideMaps[gDetachedParts[actorIndex].kind];
        if (list != 0) {
            count = gDetachedPartCounts[gDetachedParts[actorIndex].kind];
            for (i = 0; i < count; i++) {
                if (list[i] != 0xFF && detached_parts_is_selected(i, actorIndex) != 0) {
                    gActors[actorIndex].hiddenParts |= 1 << list[i];
                }
            }
        }
        gDetachedParts[actorIndex].state = 0;
        if (gDetachedParts[actorIndex].parts != 0) {
            memory_free((s32)gDetachedParts[actorIndex].parts);
        }
        gDetachedParts[actorIndex].parts = 0;
        gActors[actorIndex].hiddenViews &= 0xFF7F;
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

void detached_part_capture_transform(s32 actorIndex, s32 partIndex, s32 jointOffset, DetachedPart *part,
                                     s32 ignoreParent) {
    s8 parentIndex;
    f32 matrix[4][4];
    f32 inverse[4][4];
    f32 dx;
    f32 dy;
    f32 dz;
    f32 temp_fv0;
    f32 var_fv1;
    Actor *actor;

    actor = &gActors[actorIndex];
    bcopy(&actor->jointMatrices[partIndex + jointOffset], matrix, 0x40);
    if (ignoreParent != 0) {
        parentIndex = -1;
    } else {
        parentIndex = gDetachedPartParents[gDetachedParts[actorIndex].kind][partIndex];
    }
    if (parentIndex != -1) {
        matrix_invert_affine(actor->jointMatrices[parentIndex], inverse);
        matrix[1][3] = 0.0f;
        matrix[0][3] = 0.0f;
        matrix[2][3] = 0.0f;
        matrix[3][3] = 1.0f;
        matrix_multiply((u8 *)matrix, inverse, (u8 *)matrix);
    }
    matrix_decompose((u8 *)matrix, (s32)&part->startPos[0], (s32)&part->startPos[1], (s32)&part->startPos[2],
                  (s32)&part->startRot[0], (s32)&part->startRot[1], (s32)&part->startRot[2],
                  (s32)&part->startScale[0], (s32)&part->startScale[1], (s32)&part->startScale[2]);
    part->pos[1] = part->startPos[1];
    part->pos[2] = part->startPos[2];
    part->rot[0] = part->startRot[0];
    temp_fv0 = part->startPos[0];
    part->rot[1] = part->startRot[1];
    part->pos[0] = temp_fv0;
    part->rot[2] = part->startRot[2];
    part->scale[0] = part->startScale[0];
    part->scale[1] = part->startScale[1];
    part->scale[2] = part->startScale[2];
    dx = temp_fv0 - actor->x_position;
    dy = (part->pos[1] - actor->y_position) - 30.0f;
    dz = part->pos[2] - actor->z_position;
    var_fv1 = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
    if (var_fv1 == 0.0f) {
        var_fv1 = 1.0f;
    }
    var_fv1 = 1.0f / var_fv1;
    part->velocity[0] = dx * var_fv1;
    part->velocity[1] = dy * var_fv1;
    part->velocity[2] = dz * var_fv1;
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

void matrix_decompose(u8 *source, s32 outX, s32 outY, s32 outZ,
                   s32 outAngleX, s32 outAngleY, s32 outAngleZ, s32 outScaleX,
                   s32 outScaleY, s32 outScaleZ) {
    f32 matrix[4][4];
    s32 i;
    f32 cross[3];
    f32 epsilon;
    f32 length;
    f32 angleX;
    f32 angleY;
    f32 angleZ;
    f32 degreesPerRadian;

    bcopy(source, matrix, 0x40);
    *(f32 *)outX = matrix[3][0];
    *(f32 *)outY = matrix[3][1];
    *(f32 *)outZ = matrix[3][2];
    epsilon = 0.0001f;
    for (i = 0; i < 3; i++) {
        length = vector_magnitude(matrix[i]);
        if (length == 0.0f) {
            length = epsilon;
        }
        if (i == 0) {
            *(f32 *)outScaleX = length;
        } else if (i == 1) {
            *(f32 *)outScaleY = length;
        } else {
            *(f32 *)outScaleZ = length;
        }
        vector_scale(matrix[i], 1.0f / length, matrix[i]);
    }
    vector_cross(matrix[1], matrix[2], cross);
    if (vector_dot(matrix[0], cross) < 0.0f) {
        *(f32 *)outScaleX = -*(f32 *)outScaleX;
        *(f32 *)outScaleY = -*(f32 *)outScaleY;
        *(f32 *)outScaleZ = -*(f32 *)outScaleZ;
        for (i = 0; i < 3; i++) {
            matrix[i][0] = -matrix[i][0];
            matrix[i][1] = -matrix[i][1];
            matrix[i][2] = -matrix[i][2];
        }
    }
    angleY = math_asin_lookup(-matrix[0][2]);
    if (math_cos(angleY) != 0.0f) {
        angleX = math_atan2(matrix[1][2], matrix[2][2]);
        angleZ = math_atan2(matrix[0][1], matrix[0][0]);
    } else {
        angleX = math_atan2(matrix[1][0], matrix[1][1]);
        angleZ = 0.0f;
    }
    degreesPerRadian = 57.295776f;
    *(f32 *)outAngleX = angleX * degreesPerRadian;
    *(f32 *)outAngleY = angleY * degreesPerRadian;
    *(f32 *)outAngleZ = angleZ * degreesPerRadian;
}
/* Call context: matrix_scale_translate: matched US definition in src/game/math/matrix_transforms.c */
/* Call context: matrix_multiply: unique active project prototype */
void matrix_scale_translate(void *, f32, f32, f32, f32, f32, f32);
void matrix_multiply(void *, void *, void *);

void matrix_scale(void *, f32, f32, f32);
void matrix_translate(void *, f32, f32, f32);
void matrix_rotate(void *, f32, f32, f32);

void detached_parts_apply_matrices(s32 actorIndex) {
    s32 count;
    s32 i;
    s8 *list;
    s32 parentIndex;
    f32 (*bone)[4];
    f32 matrix[4][4];

    if (gActors[actorIndex].jointMatrices != 0) {
        count = gDetachedPartCounts[gDetachedParts[actorIndex].kind];
        list = gDetachedPartParents[gDetachedParts[actorIndex].kind];
        for (i = 0; i < count; i++) {
            if ((list[i] == -2) || (gDetachedParts[actorIndex].parts[i].active == 0)) {
                continue;
            }
            bone = gActors[actorIndex].jointMatrices[i];
            parentIndex = gDetachedPartParents[gDetachedParts[actorIndex].kind][i];
            if (parentIndex != -1) {
                matrix_translate(matrix, gDetachedParts[actorIndex].parts[i].pos[0],
                                 gDetachedParts[actorIndex].parts[i].pos[1],
                                 gDetachedParts[actorIndex].parts[i].pos[2]);
                matrix_multiply(matrix, gActors[actorIndex].jointMatrices[parentIndex], matrix);
                matrix_rotate(bone, gDetachedParts[actorIndex].parts[i].rot[0],
                              gDetachedParts[actorIndex].parts[i].rot[1], gDetachedParts[actorIndex].parts[i].rot[2]);
                matrix_multiply(bone, matrix, bone);
                matrix_scale(matrix, gDetachedParts[actorIndex].parts[i].scale[0],
                             gDetachedParts[actorIndex].parts[i].scale[1],
                             gDetachedParts[actorIndex].parts[i].scale[2]);
                matrix_multiply(matrix, bone, bone);
            } else {
                matrix_rotate(bone, gDetachedParts[actorIndex].parts[i].rot[0],
                              gDetachedParts[actorIndex].parts[i].rot[1], gDetachedParts[actorIndex].parts[i].rot[2]);
                matrix_scale_translate(bone, gDetachedParts[actorIndex].parts[i].scale[0],
                             gDetachedParts[actorIndex].parts[i].scale[1],
                             gDetachedParts[actorIndex].parts[i].scale[2],
                                 gDetachedParts[actorIndex].parts[i].pos[0],
                                 gDetachedParts[actorIndex].parts[i].pos[1],
                                 gDetachedParts[actorIndex].parts[i].pos[2]);
            }
        }
    }
}
void detached_parts_integrate(s32 actorIndex) {
    s32 count;
    s32 i;
    f32 dt;
    DetachedPart *p;

    count = gDetachedPartCounts[gDetachedParts[actorIndex].kind];
    dt = gFrameTicks;
    for (i = 0; i < count; i++) {
        if (gDetachedParts[actorIndex].parts[i].active == 0) {
            continue;
        }
        if (gDetachedPartParents[gDetachedParts[actorIndex].kind][i] != -1) {
            continue;
        }
        p = &gDetachedParts[actorIndex].parts[i];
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

void detached_part_randomize_motion(DetachedPart *part, f32 horizontalFactor, f32 verticalFactor, s32 alternateMask) {
    s32 i;
    f32 scale[3];
    s32 mask;
    s32 base;

    if (alternateMask != 0) {
        mask = 0x80;
        base = 0x7F;
    } else {
        mask = 0xFF;
        base = 0;
    }
    horizontalFactor *= 0.02745098f;
    verticalFactor *= 0.02745098f;
    scale[0] = scale[2] = horizontalFactor;
    scale[1] = verticalFactor;
    for (i = 0; i < 3; i++) {
        part->velocity[i] *= (f32)(s32)((random_u32() & mask) + base) * scale[i] + 2.0f;
    }
    for (i = 0; i < 3; i++) {
        part->spin[i] = (f32)(s32)((random_u32() & 0xFF) - 0x80) * 0.03125f;
    }
    part->gravity = -0.3f;
}
void collision_select_layer(s32);
s32 collision_get_level_height(s32, s32, s32, s32 *);

void detached_parts_bounce(s32 actorIndex) {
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
    slot = &gDetachedParts[actorIndex];
    index = 0;
    count = gDetachedPartCounts[slot->kind];
    offset = 0;
    if (count > 0) {
        smallScale = 0.4f;
        largeScale = 0.8f;
        do {
            entity = slot->parts;
            if (((DetachedPart *)((u8 *)slot->parts + offset))->active != 0) {
                particle = (DetachedPart *)((u8 *)entity + offset);
                if (gDetachedPartParents[slot->kind][index] == -1 && particle->gravity != 0.0f) {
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
void detached_parts_bounce(s32);

void detached_parts_update_until_actor_removal(s32 actorIndex) {
    DetachedPartSlot *slot;
    s32 timer;

    detached_parts_bounce(actorIndex);
    slot = &gDetachedParts[actorIndex];
    timer = slot->timer;
    timer -= gFrameTicks;
    slot->timer = timer;
    if (timer <= 0) {
        actor_remove((u8 *)&gActors[actorIndex], 1);
    }
}
s32 detached_parts_test_group(s32 kind, s32 group, s32 actorIndex) {
    DetachedPartMaskPair *base;
    u32 tmp1;
    u32 *secondMask;
    DetachedPartMaskPair *pair;
    u32 first;

    base = gDetachedPartGroupMasks[kind];
    pair = (DetachedPartMaskPair *)((u8 *)base + (group * sizeof(*pair)));
    first = pair->first;
    secondMask = gDetachedPartsSecondMask[actorIndex];
    if ((first == 0 || gDetachedPartsFirstMask[actorIndex][0] & (tmp1 = first)) && (((*pair).second == 0) ||
        *secondMask & (*pair).second)) {
        return 1;
    }
    return 0;
}

void detached_parts_start_kind_0(s32 actorIndex) {
    DetachedPartSlot *slot;
    s32 count;
    s32 i;

    slot = &gDetachedParts[actorIndex];
    slot->timer = 0x78;
    count = gDetachedPartCounts[slot->kind];
    for (i = 0; i < count; i++) {
        slot->parts[i].velocity[1] =
            (f32)((s32)(random_u32() % 20U) - 5);
    }
}
/* Call context: detached_part_randomize_motion: unique active project prototype */
void detached_part_randomize_motion(DetachedPart *, f32, f32, s32);

void detached_part_launch_kind_0(void *part, s32 actorIndex) {
    detached_part_randomize_motion(part, 2.0f, 2.0f, 0);
}
void detached_part_randomize_motion(DetachedPart *arg0, f32 arg1, f32 arg2, s32 arg3);

void detached_part_launch_kind_1(void *part, u8 actorIndex) {
    detached_part_randomize_motion(part, 1.0f, 2.0f, 1);
}
/* Call context: detached_part_randomize_motion: unique active project prototype */

void detached_part_launch_kind_2(void *part, s32 actorIndex) {
    detached_part_randomize_motion(part, 2.06f, 3.0f, 1);
}
void detached_parts_start_kind_1(s32 actorIndex) {
    gDetachedParts[actorIndex].timer = 0x8C;
    gActors[actorIndex].hiddenParts = 6;
    gDetachedParts[actorIndex].parts[4].velocity[1] = 10.0f;
}
s32 detached_parts_test_group(s32, s32, s32);

void detached_parts_start_kind_2(s32 actorIndex) {
    Actor *entity;

    *(s16 *)((u8 *)&gDetachedPartsTimer + actorIndex * 0x10) = 0x12C;
    if (detached_parts_test_group(2, 0, actorIndex) != 0) {
        entity = &gActors[actorIndex];
        entity->hiddenParts |= 0x40;
        entity->hiddenParts &= ~0x200;
    }
    if (detached_parts_test_group(2, 1, actorIndex) != 0) {
        entity = &gActors[actorIndex];
        entity->hiddenParts |= 0x80;
        entity->hiddenParts &= ~0x100;
    }
    if (detached_parts_test_group(2, 2, actorIndex) != 0) {
        entity = &gActors[actorIndex];
        entity->hiddenParts &= ~0x400;
    }
}
void detached_parts_release(s32);

void detached_parts_update_until_release(s32 actorIndex) {
    DetachedPartSlot *slot;
    Actor *entity;

    detached_parts_bounce(actorIndex);
    slot = &gDetachedParts[actorIndex];
    slot->timer -= gFrameTicks;
    if (slot->timer > 0) {
        return;
    }
    detached_parts_release(actorIndex);
    if (detached_parts_test_group(2, 0, actorIndex) != 0) {
        entity = &gActors[actorIndex];
        entity->hiddenParts |= 8;
    }
    if (detached_parts_test_group(2, 1, actorIndex) != 0) {
        entity = &gActors[actorIndex];
        entity->hiddenParts |= 4;
    }
    if (detached_parts_test_group(2, 2, actorIndex) != 0) {
        entity = &gActors[actorIndex];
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
void (*gDetachedPartLaunchers[])(void *, s32) = {
    detached_part_launch_kind_0, (void (*)(void *, s32))detached_part_launch_kind_1, detached_part_launch_kind_2,
};
void (*gDetachedPartsStartHandlers[])(s32) = { detached_parts_start_kind_0, detached_parts_start_kind_1,
    detached_parts_start_kind_2 };
void (*gDetachedPartsUpdateHandlers[])(s32) = { detached_parts_update_until_actor_removal,
    detached_parts_update_until_actor_removal, detached_parts_update_until_release };
s8 *gDetachedPartParents[] = { (s8 *)gDetachedPartParentsKind0, (s8 *)gDetachedPartParentsKind1,
    (s8 *)gDetachedPartParentsKind2 };
u8 *gDetachedPartHideMaps[] = { NULL, NULL, NULL };
DetachedPartMaskPair *gDetachedPartGroupMasks[] = { NULL, NULL, (DetachedPartMaskPair *)gDetachedPartMasksKind2 };
