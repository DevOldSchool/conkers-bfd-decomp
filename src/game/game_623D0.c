#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "game_render_view.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_623D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_record_glyph_emitter_groups.md
 */

void actor_reflections_reset(void) {
    gActorReflectionCount = 0;
}
void bcopy(void *, void *, s32);
void matrix_multiply(void *, void *, void *);
void guMtxF2L(void *, void *);
void guMtxL2F(void *, void *);
void actor_hide_joints(void *);
void matrix_identity(void *);
void matrix_rotate(void *, f32, f32, f32);
s32 math_approximate_distance(s32, s32, s32, s32);

void func_15034F30(u8 *arg0, u8 *arg1, s32 arg2, f32 (*arg3)[4][4], f32 (*jointMatrices)[4][4], s32 arg5,
                   f32 arg6, f32 arg7, f32 arg8, f32 arg9, f32 arg10, f32 arg11, f32 arg12,
                   f32 arg13, f32 arg14, f32 arg15, f32 arg16, s32 arg17, s32 arg18) {
    f32 flip[4][4];
    f32 rotA[4][4];
    f32 rotB[4][4];
    s32 i;
    f32 (*src)[4];
    f32 dist;
    f32 temp[4][4];
    f32 (*saved)[4][4];

    matrix_identity(flip);
    if (arg2 == 1 || arg2 == 0) {
        flip[1][1] = -1.0f;
        for (i = 0; i < arg5; i++) {
            if (arg17 != 0) {
                guMtxL2F(temp, (i << 6) + (u8 *)arg3);
                src = temp;
            } else {
                arg3[i][0][3] = 0.0f;
                arg3[i][1][3] = 0.0f;
                arg3[i][2][3] = 0.0f;
                arg3[i][3][3] = 1.0f;
                src = (void *)((i << 6) + (u8 *)arg3);
            }
            matrix_multiply(src, flip, jointMatrices[i]);
            jointMatrices[i][3][1] = src[3][1] - 2.0f * (src[3][1] - arg7);
            if (arg18 != 0) {
                bcopy((i << 6) + (u8 *)jointMatrices, temp, 0x40);
                guMtxF2L(temp, (i << 6) + (u8 *)jointMatrices);
            }
        }
        dist = arg12 - arg7;
        if (arg15 < dist) {
            arg1[4] = 0;
        } else if (dist < arg14) {
            if (arg2 == 0) {
                if (dist < 10.0f) {
                    arg1[4] = arg16 / 10.0f * dist;
                } else {
                    arg1[4] = arg16;
                }
            } else {
                arg1[4] = arg16;
            }
        } else {
            dist -= arg14;
            dist = arg16 * dist / (arg15 - arg14);
            dist = arg16 - dist;
            arg1[4] = dist;
        }
    } else if (arg2 == 2) {
        flip[0][0] = -1.0f;
        matrix_rotate(rotA, 0.0f, -arg10, 0.0f);
        matrix_rotate(rotB, 0.0f, arg10, 0.0f);
        for (i = 0; i < arg5; i++) {
            if (arg17 != 0) {
                guMtxL2F(temp, (i << 6) + (u8 *)arg3);
                src = temp;
            } else {
                arg3[i][0][3] = 0.0f;
                arg3[i][1][3] = 0.0f;
                arg3[i][2][3] = 0.0f;
                arg3[i][3][3] = 1.0f;
                src = (void *)((i << 6) + (u8 *)arg3);
            }
            bcopy(src, jointMatrices[i], 0x40);
            jointMatrices[i][3][0] -= arg6;
            jointMatrices[i][3][1] -= arg7;
            jointMatrices[i][3][2] -= arg8;
            matrix_multiply(jointMatrices[i], rotA, jointMatrices[i]);
            matrix_multiply(jointMatrices[i], flip, jointMatrices[i]);
            matrix_multiply(jointMatrices[i], rotB, jointMatrices[i]);
            jointMatrices[i][3][0] += arg6;
            jointMatrices[i][3][1] += arg7;
            jointMatrices[i][3][2] += arg8;
            if (arg18 != 0) {
                bcopy((i << 6) + (u8 *)jointMatrices, temp, 0x40);
                guMtxF2L(temp, (i << 6) + (u8 *)jointMatrices);
            }
        }
        dist = math_approximate_distance(arg6, arg8, arg11, arg13);
        if (arg15 < dist) {
            arg1[4] = 0;
        } else if (dist < arg14) {
            arg1[4] = arg16;
        } else {
            dist -= arg14;
            dist = arg16 * dist / (arg15 - arg14);
            dist = arg16 - dist;
            arg1[4] = dist;
        }
    } else {
        return;
    }
    if (arg0 != NULL && ((Actor *)arg0)->hiddenJoints != 0) {
        saved = ((Actor *)arg0)->jointMatrices;
        ((Actor *)arg0)->jointMatrices = jointMatrices;
        actor_hide_joints(arg0);
        ((Actor *)arg0)->jointMatrices = saved;
    }
}

void *func_150356C8(void) {
    u8 count;

    count = gActorReflectionCount;
    if (count == 0xF) return 0;
    gActorReflectionCount = count + 1;
    return ((u8)gActorReflectionCount * 0xC) - 0xC + D_800C3F08;
}
s32 view_test_box(void *, void *, f32, f32, f32, f32, f32, f32);

s32 func_15035714(s32 arg0, Actor *arg1, u8 *arg2, f32 arg3) {
    f32 temp_fa0;
    f32 temp_ft4;
    f32 temp_ft5;
    f32 radius;
    f32 var_fv1;
    GameRenderView *sp28;
    s32 index;
    f32 delta;

    sp28 = gViews;
    index = arg1->id;
    radius = (f32)(u32)gModelDescriptors[index]->radius;
    temp_ft4 = radius;
    temp_ft5 = radius;
    temp_ft4 *= arg1->xz_scale;
    temp_ft5 *= arg1->y_scale;
    temp_fa0 = arg1->y_scale * gModelDescriptors[index]->height;
    if ((arg0 == 1) || (arg0 == 0)) {
        delta = (arg1->y_position + temp_fa0) - arg3;
        var_fv1 = arg3 - delta;
    } else {
        var_fv1 = arg1->y_position + temp_fa0;
    }
    if (view_test_box(sp28, &gViewMatricesFloat,
                      ((f32 (*)[4])arg2)[3][0], var_fv1,
                      ((f32 (*)[4])arg2)[3][2], temp_ft4, temp_ft5,
                      20000.0f) == 0) {
        return 1;
    }
    return 0;
}

typedef struct Game623D0Entry {
    s32 word;
    u8 field4; /* alpha */
    u8 field5; /* RGB */
    u8 field6;
    u8 field7;
    u8 field8; /* actor index */
    u8 actorId;
    u8 attachmentId;
    u8 fieldB; /* set for attachments */
} Game623D0Entry;

void actor_get_draw_rgb(s32, void *);
s32 attachment_resolve_matrices(ActorAttachment *, Actor *, s32 *, s32 *);
s32 math_approximate_length(s32, s32, s32);
s32 memory_alloc(s32, s32, s32, s32);


/* Queue reflected matrices and colour for an actor and its attachments. */
void actor_reflection_queue(s32 mode, s32 index, f32 x, f32 y, f32 z, f32 pitch, f32 yaw,
                   f32 nearDist, f32 farDist, f32 alpha) {
    Actor *actor;
    Game623D0Entry *entry;
    s32 color[3];
    s32 matrix;
    s32 bones;
    ActorAttachment *part;
    ActorAttachment *next;
    s32 parentMatrix;
    s32 limit;
    s32 fade;
    f32 distance;
    s32 opacity;
    s32 partAlpha;
    s32 fixed;
    f32 fadeStart;
    s32 partBones;
    f32 (*dest)[4][4];

    limit = 1400;
    if (gActorReflectionCount == 15) {
        return;
    }
    if (mode == 0 && (gActors + index)->interaction_state != 1) {
        return;
    }
    actor = gActors + index;
    if (actor->jointMatrices == NULL || (actor->hiddenViews & 15) == 15) {
        return;
    }

    opacity = actor->opacity;
    if (opacity == 0) {
        return;
    }
    bones = model_get_joint_count(actor->id);
    if ((u32)(gActorMatrixCount << 6) < (u32)(gActorMatrixNext + bones) - gActorMatrixBufferStart) {
        return;
    }

    limit = (gCutsceneState[0] == 1) ? 10000 : limit;
    distance = math_approximate_length(gCameras->position.x - actor->x_position,
                              gCameras->position.y - actor->y_position,
                              gCameras->position.z - actor->z_position);
    if (distance > limit) {
        return;
    }
    fadeStart = limit - 200;
    if (distance > fadeStart) {
        fade = ((limit - distance) * 256.0f) / fadeStart;
    } else {
        fade = 256;
    }
    if (opacity != 255) {
        fade = (fade * opacity) >> 8;
    }

    entry = func_150356C8();
    if (entry == NULL) {
        return;
    }
    entry->word = (s32)gActorMatrixNext;
    actor_get_draw_rgb(index, color);
    entry->field5 = color[0];
    entry->field6 = color[1];
    entry->field7 = color[2];
    entry->field8 = index;
    entry->fieldB = 0;
    /* Read the ID from the table for both the actor and its attachments. */
    entry->actorId = (gActors + index)->unique_id;
    matrix = (s32)actor->jointMatrices;
    dest = (void *)entry->word;
    func_15034F30((u8 *)actor, (u8 *)entry, mode, (void *)matrix, dest,
                  bones, x, y, z, pitch, yaw,
                  actor->x_position, actor->y_position, actor->z_position,
                  nearDist, farDist, alpha, 0, 0);
    entry->field4 = (entry->field4 * fade) >> 8;
    if (func_15035714(mode, actor, (u8 *)matrix, y)) {
        gActorReflectionCount--;
        return;
    }
    /* Reserve four rows per bone only if the reflection passed culling. */
    gActorMatrixNext = (void *)((f32 (*)[4])gActorMatrixNext + bones * 4);
    gActorMatricesUsed += bones;

    part = gActorAttachments;
    while (part != NULL) {
        next = part->next;
        if ((gActors + index)->unique_id != part->actorId || part->opacity == 0) {
            part = next;
            continue;
        }
        entry = func_150356C8();
        if (entry == NULL) {
            return;
        }
        entry->field5 = color[0];
        entry->field6 = color[1];
        entry->field7 = color[2];
        entry->field8 = index;
        entry->fieldB = 1;
        entry->actorId = (gActors + index)->unique_id;
        entry->attachmentId = part->id;
        if (!attachment_resolve_matrices(part, actor, &matrix, &parentMatrix)) {
            part = next;
            continue;
        }

        partBones = 1;
        if (part->model != NULL) {
            partBones = part->model->jointCount;
        }
        if (part->reflections[gFrameBufferIndex] == NULL) {
            part->reflections[gFrameBufferIndex] = (void *)memory_alloc(partBones << 6, 1, 2, 0);
        }
        entry->word = (s32)part->reflections[gFrameBufferIndex];
        dest = (void *)entry->word;
        partAlpha = ((s32)alpha * part->opacity) >> 8;
        fixed = (part->matrices == 0 && part->model == NULL) ? 0 : 1;
        func_15034F30(NULL, (u8 *)entry, mode, (void *)matrix, dest,
                      partBones, x, y, z, pitch, yaw,
                      actor->x_position, actor->y_position, actor->z_position,
                      nearDist, farDist, partAlpha, fixed, 1);
        entry->field4 = (entry->field4 * fade) >> 8;
        part = next;
    }
}


typedef struct Game35D6CCommand { u32 word0, word1; } Game35D6CCommand;

Gfx *func_15035D6C(Gfx *gdl, ActorAttachment *arg1, s32 r, s32 g, s32 b) {
    u8 *entry;
    s32 alpha;
    s32 i;
    s32 j;

    if ((u8)gActorReflectionCount == 0) {
        return gdl;
    }
    gSPSetGeometryMode(gdl++, 0x200);
    for (i = 0; i < (u8)gActorReflectionCount; i++) {
        entry = &D_800C3F08[i * 12];
        if (entry[11] != 1) {
            continue;
        }
        if (arg1->actorId != entry[9]) {
            continue;
        }
        if (arg1->id != entry[10]) {
            continue;
        }
        alpha = (arg1->opacity * entry[4]) >> 8;
        gDPPipeSync(gdl++);
        gSPSegment(gdl++, 3, *(u32 *)entry);
        gDPSetEnvColor(gdl++, r, g, b, alpha);
        if (alpha < 255) {
            gSPSegment(gdl++, 8, D_80082FC0);
        } else {
            gSPSegment(gdl++, 8, D_80083140);
        }
        for (j = 0; j < arg1->partCount; j++) {
            if (!(arg1->hiddenParts & (1 << j))) {
                gSPDisplayList(gdl++, arg1->displayLists[j]);
            }
        }
    }
    gSPClearGeometryMode(gdl++, 0x200);
    return gdl;
}

void *actor_draw_model(void *, s32, void *, s32, s32, s32 *, s32, s32);

void *actor_draw_queued_models(Game35D6CCommand *gfx, void *viewport) {
    Game623D0Entry *entry;
    s32 colors[4];
    s32 i;

    if ((u8)gActorReflectionCount == 0) {
        return gfx;
    }
    { Game35D6CCommand *g = gfx++; g->word0 = 0xD9FFFFFF; g->word1 = 0x200004; }
    { Game35D6CCommand *g = gfx++; g->word0 = 0xD9EEFFFF; g->word1 = 0; }
    { Game35D6CCommand *g = gfx++; g->word0 = 0xE2001E01; g->word1 = 0; }
    for (i = 0; i < (u8)gActorReflectionCount; i++) {
        entry = &((Game623D0Entry *)D_800C3F08)[i];
        if (entry->fieldB != 0) {
            continue;
        }
        colors[0] = entry->field5;
        colors[1] = entry->field6;
        colors[2] = entry->field7;
        colors[3] = 0xFF;
        gfx = actor_draw_model(gfx, entry->field8, viewport, entry->word, entry->field4, colors, 0, 1);
    }
    return gfx;
}
void actor_reflection_queue(s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
void actor_get_size(void *, s16 *, s16 *, s16 *);

void actor_queue_water_reflections(void) {
    Actor *actor;
    s16 height;
    s16 output1;
    s16 output2;
    s32 index;

    if (!(gCameras->specialFlags & 1)) {
        for (index = 0; index != 25; index++) {
            actor = &gActors[index];
            if (actor->interaction_state != 0 && (actor->drawType == 0 || actor->drawType == 1)) {
                if (actor->waterY != -10000.0f && actor->waterY < actor->y_position &&
                    actor->groundY < actor->waterY && actor->heightAboveGround > 5.0f) {
                    actor_get_size(actor, &height, &output1, &output2);
                    if ((f32)height < actor->waterY - actor->groundY) {
                        actor_reflection_queue(1, index, actor->x_position, actor->waterY,
                                       actor->z_position, 0.0f, 0.0f, 100.0f,
                                       150.0f, 127.0f);
                    }
                }
            }
        }
    }
}
