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
 * Reviewed source unit: src/game/rendering/actor_reflections.c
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

void actor_build_reflection_matrices(u8 *actor, u8 *entry, s32 mode, f32 (*sourceMatrices)[4][4],
                                     f32 (*jointMatrices)[4][4], s32 jointCount, f32 planeX, f32 planeY,
                                     f32 planeZ, f32 pitch, f32 yaw, f32 actorX, f32 actorY, f32 actorZ,
                                     f32 nearDist, f32 farDist, f32 alpha, s32 fixed, s32 isAttachment) {
    f32 flip[4][4];
    f32 rotA[4][4];
    f32 rotB[4][4];
    s32 i;
    f32 (*src)[4];
    f32 dist;
    f32 temp[4][4];
    f32 (*saved)[4][4];

    matrix_identity(flip);
    if (mode == 1 || mode == 0) {
        flip[1][1] = -1.0f;
        for (i = 0; i < jointCount; i++) {
            if (fixed != 0) {
                guMtxL2F(temp, (i << 6) + (u8 *)sourceMatrices);
                src = temp;
            } else {
                sourceMatrices[i][0][3] = 0.0f;
                sourceMatrices[i][1][3] = 0.0f;
                sourceMatrices[i][2][3] = 0.0f;
                sourceMatrices[i][3][3] = 1.0f;
                src = (void *)((i << 6) + (u8 *)sourceMatrices);
            }
            matrix_multiply(src, flip, jointMatrices[i]);
            jointMatrices[i][3][1] = src[3][1] - 2.0f * (src[3][1] - planeY);
            if (isAttachment != 0) {
                bcopy((i << 6) + (u8 *)jointMatrices, temp, 0x40);
                guMtxF2L(temp, (i << 6) + (u8 *)jointMatrices);
            }
        }
        dist = actorY - planeY;
        if (farDist < dist) {
            entry[4] = 0;
        } else if (dist < nearDist) {
            if (mode == 0) {
                if (dist < 10.0f) {
                    entry[4] = alpha / 10.0f * dist;
                } else {
                    entry[4] = alpha;
                }
            } else {
                entry[4] = alpha;
            }
        } else {
            dist -= nearDist;
            dist = alpha * dist / (farDist - nearDist);
            dist = alpha - dist;
            entry[4] = dist;
        }
    } else if (mode == 2) {
        flip[0][0] = -1.0f;
        matrix_rotate(rotA, 0.0f, -yaw, 0.0f);
        matrix_rotate(rotB, 0.0f, yaw, 0.0f);
        for (i = 0; i < jointCount; i++) {
            if (fixed != 0) {
                guMtxL2F(temp, (i << 6) + (u8 *)sourceMatrices);
                src = temp;
            } else {
                sourceMatrices[i][0][3] = 0.0f;
                sourceMatrices[i][1][3] = 0.0f;
                sourceMatrices[i][2][3] = 0.0f;
                sourceMatrices[i][3][3] = 1.0f;
                src = (void *)((i << 6) + (u8 *)sourceMatrices);
            }
            bcopy(src, jointMatrices[i], 0x40);
            jointMatrices[i][3][0] -= planeX;
            jointMatrices[i][3][1] -= planeY;
            jointMatrices[i][3][2] -= planeZ;
            matrix_multiply(jointMatrices[i], rotA, jointMatrices[i]);
            matrix_multiply(jointMatrices[i], flip, jointMatrices[i]);
            matrix_multiply(jointMatrices[i], rotB, jointMatrices[i]);
            jointMatrices[i][3][0] += planeX;
            jointMatrices[i][3][1] += planeY;
            jointMatrices[i][3][2] += planeZ;
            if (isAttachment != 0) {
                bcopy((i << 6) + (u8 *)jointMatrices, temp, 0x40);
                guMtxF2L(temp, (i << 6) + (u8 *)jointMatrices);
            }
        }
        dist = math_approximate_distance(planeX, planeZ, actorX, actorZ);
        if (farDist < dist) {
            entry[4] = 0;
        } else if (dist < nearDist) {
            entry[4] = alpha;
        } else {
            dist -= nearDist;
            dist = alpha * dist / (farDist - nearDist);
            dist = alpha - dist;
            entry[4] = dist;
        }
    } else {
        return;
    }
    if (actor != NULL && ((Actor *)actor)->hiddenJoints != 0) {
        saved = ((Actor *)actor)->jointMatrices;
        ((Actor *)actor)->jointMatrices = jointMatrices;
        actor_hide_joints(actor);
        ((Actor *)actor)->jointMatrices = saved;
    }
}

void *actor_reserve_reflection(void) {
    u8 count;

    count = gActorReflectionCount;
    if (count == 0xF) return 0;
    gActorReflectionCount = count + 1;
    return ((u8)gActorReflectionCount * 0xC) - 0xC + gActorReflections;
}
s32 view_test_box(void *, void *, f32, f32, f32, f32, f32, f32);

s32 actor_reflection_is_culled(s32 mode, Actor *actor, u8 *matrix, f32 planeY) {
    f32 height;
    f32 radiusXZ;
    f32 radiusY;
    f32 radius;
    f32 centerY;
    GameRenderView *views;
    s32 index;
    f32 delta;

    views = gViews;
    index = actor->id;
    radius = (f32)(u32)gModelDescriptors[index]->radius;
    radiusXZ = radius;
    radiusY = radius;
    radiusXZ *= actor->xz_scale;
    radiusY *= actor->y_scale;
    height = actor->y_scale * gModelDescriptors[index]->height;
    if ((mode == 1) || (mode == 0)) {
        delta = (actor->y_position + height) - planeY;
        centerY = planeY - delta;
    } else {
        centerY = actor->y_position + height;
    }
    if (view_test_box(views, &gViewMatricesFloat,
                      ((f32 (*)[4])matrix)[3][0], centerY,
                      ((f32 (*)[4])matrix)[3][2], radiusXZ, radiusY,
                      20000.0f) == 0) {
        return 1;
    }
    return 0;
}

typedef struct ActorReflection {
    s32 matrices;
    u8 alpha;
    u8 red;
    u8 green;
    u8 blue;
    u8 actorIndex;
    u8 actorId;
    u8 attachmentId;
    u8 isAttachment;
} ActorReflection;

void actor_get_draw_rgb(s32, void *);
s32 attachment_resolve_matrices(ActorAttachment *, Actor *, s32 *, s32 *);
s32 math_approximate_length(s32, s32, s32);
s32 memory_alloc(s32, s32, s32, s32);


/* Queue reflected matrices and colour for an actor and its attachments. */
void actor_reflection_queue(s32 mode, s32 index, f32 x, f32 y, f32 z, f32 pitch, f32 yaw,
                   f32 nearDist, f32 farDist, f32 alpha) {
    Actor *actor;
    ActorReflection *entry;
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

    entry = actor_reserve_reflection();
    if (entry == NULL) {
        return;
    }
    entry->matrices = (s32)gActorMatrixNext;
    actor_get_draw_rgb(index, color);
    entry->red = color[0];
    entry->green = color[1];
    entry->blue = color[2];
    entry->actorIndex = index;
    entry->isAttachment = 0;
    /* Read the ID from the table for both the actor and its attachments. */
    entry->actorId = (gActors + index)->unique_id;
    matrix = (s32)actor->jointMatrices;
    dest = (void *)entry->matrices;
    actor_build_reflection_matrices((u8 *)actor, (u8 *)entry, mode, (void *)matrix, dest, bones, x, y, z, pitch,
                                    yaw, actor->x_position, actor->y_position, actor->z_position, nearDist,
                                    farDist, alpha, 0, 0);
    entry->alpha = (entry->alpha * fade) >> 8;
    if (actor_reflection_is_culled(mode, actor, (u8 *)matrix, y)) {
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
        entry = actor_reserve_reflection();
        if (entry == NULL) {
            return;
        }
        entry->red = color[0];
        entry->green = color[1];
        entry->blue = color[2];
        entry->actorIndex = index;
        entry->isAttachment = 1;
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
        entry->matrices = (s32)part->reflections[gFrameBufferIndex];
        dest = (void *)entry->matrices;
        partAlpha = ((s32)alpha * part->opacity) >> 8;
        fixed = (part->matrices == 0 && part->model == NULL) ? 0 : 1;
        actor_build_reflection_matrices(NULL, (u8 *)entry, mode, (void *)matrix, dest, partBones, x, y, z,
                                        pitch, yaw, actor->x_position, actor->y_position, actor->z_position,
                                        nearDist, farDist, partAlpha, fixed, 1);
        entry->alpha = (entry->alpha * fade) >> 8;
        part = next;
    }
}


typedef struct Game35D6CCommand { u32 word0, word1; } Game35D6CCommand;

Gfx *attachment_draw_reflections(Gfx *gdl, ActorAttachment *attachment, s32 r, s32 g, s32 b) {
    u8 *entry;
    s32 alpha;
    s32 i;
    s32 j;

    if ((u8)gActorReflectionCount == 0) {
        return gdl;
    }
    gSPSetGeometryMode(gdl++, 0x200);
    for (i = 0; i < (u8)gActorReflectionCount; i++) {
        entry = &gActorReflections[i * 12];
        if (entry[11] != 1) {
            continue;
        }
        if (attachment->actorId != entry[9]) {
            continue;
        }
        if (attachment->id != entry[10]) {
            continue;
        }
        alpha = (attachment->opacity * entry[4]) >> 8;
        gDPPipeSync(gdl++);
        gSPSegment(gdl++, 3, *(u32 *)entry);
        gDPSetEnvColor(gdl++, r, g, b, alpha);
        if (alpha < 255) {
            gSPSegment(gdl++, 8, gActorFadedRenderLists);
        } else {
            gSPSegment(gdl++, 8, gActorFullAlphaRenderLists);
        }
        for (j = 0; j < attachment->partCount; j++) {
            if (!(attachment->hiddenParts & (1 << j))) {
                gSPDisplayList(gdl++, attachment->displayLists[j]);
            }
        }
    }
    gSPClearGeometryMode(gdl++, 0x200);
    return gdl;
}

void *actor_draw_model(void *, s32, void *, s32, s32, s32 *, s32, s32);

void *actor_draw_queued_models(Game35D6CCommand *gfx, void *viewport) {
    ActorReflection *entry;
    s32 colors[4];
    s32 i;

    if ((u8)gActorReflectionCount == 0) {
        return gfx;
    }
    { Game35D6CCommand *g = gfx++; g->word0 = 0xD9FFFFFF; g->word1 = 0x200004; }
    { Game35D6CCommand *g = gfx++; g->word0 = 0xD9EEFFFF; g->word1 = 0; }
    { Game35D6CCommand *g = gfx++; g->word0 = 0xE2001E01; g->word1 = 0; }
    for (i = 0; i < (u8)gActorReflectionCount; i++) {
        entry = &((ActorReflection *)gActorReflections)[i];
        if (entry->isAttachment != 0) {
            continue;
        }
        colors[0] = entry->red;
        colors[1] = entry->green;
        colors[2] = entry->blue;
        colors[3] = 0xFF;
        gfx = actor_draw_model(gfx, entry->actorIndex, viewport, entry->matrices, entry->alpha, colors, 0, 1);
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
