#include "types.h"
#define F3DEX_GBI_2
#include "game_functions.h"
#include "game_view.h"
#include "game_render_view.h"
#include <PR/gbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/placed_objects/placed_object_update_and_draw.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_code_selected_segments.md
 */

f32 math_atan2(f32, f32);
f32 math_angle_difference(f32, f32);
void sound_play_with_pan(s32, s32, s32, s32, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 fabsf(f32);
#pragma intrinsic(fabsf)

typedef struct Game13F9D0Transform {
    u8 transform[0x30];
    f32 position_x;
    f32 position_y;
    f32 position_z;
    u8 pad_3C[4];
} Game13F9D0Transform;

typedef struct AimTrackingParams {
    f32 nearSpeed;
    f32 farSpeed;
    f32 maxTurn;
    f32 yawMax;
    f32 yawMin;
    f32 yawMargin;
    f32 pitchMax;
    f32 pitchMin;
    f32 pitchMargin;
    f32 yaw;
    f32 pitch;
    f32 range;
    u16 sound;
    u16 delay;
} AimTrackingParams;

/* This unit's .data from 0x80089200. Not read: no code or data word refers to
 * the record. That it is this unit's is strong, not proven: the values fill
 * this structure and suit its members, but game_13D350 links here too.
 * Evidence: docs/evidence/data-layout/game_unread_data.md
 */
AimTrackingParams gAimTrackingParams = {
    0.1f, 0.05f, 15.0f, 90.0f, -90.0f, 30.0f, 40.0f, -20.0f, 20.0f, 145.0f, -10.0f, 1000.0f, 27, 0,
};

typedef struct AimTrackingState {
    f32 pitch;
    f32 yaw;
    u8 unk_08[8];
    s16 x;
    s16 y;
    s16 z;
    u8 unk_16[0x26];
    AimTrackingParams *params;
} AimTrackingState;

void aim_track_first_actor(AimTrackingState *aim) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 yaw;
    f32 pitch;
    f32 diff;
    f32 turn;
    f32 speed;
    AimTrackingParams *params;
    s32 volume;
    static s16 sAimTurnSoundDelay = 0;

    params = aim->params;
    dx = gActors[0].x_position - (f32)aim->x;
    dy = (gActors[0].y_position + 65.0f) - (f32)aim->y;
    dz = gActors[0].z_position - (f32)aim->z;
    gAimFirstActorDistanceSquared = dx * dx + dy * dy + dz * dz;
    if (params->range * params->range < gAimFirstActorDistanceSquared) {
        pitch = params->pitch;
        yaw = params->yaw;
        if (pitch < 0.0f) pitch += 360.0f;
        speed = params->farSpeed;
    } else {
        yaw = math_atan2(dx, dz);
        pitch = math_atan2(dy, sqrtf(dx * dx + dz * dz));
        yaw *= 57.295776f;
        pitch *= 57.295776f;
        if (pitch < 0.0f) {
            pitch += 360.0f;
        } else if (pitch >= 360.0f) {
            pitch -= 360.0f;
        }
        if (yaw < 0.0f) {
            yaw += 360.0f;
        } else if (yaw >= 360.0f) {
            yaw -= 360.0f;
        }
        diff = math_angle_difference(params->yaw, yaw);
        if (pitch > 180.0f) pitch -= 360.0f;
        if (params->yawMax + params->yawMargin < diff || diff < params->yawMin - params->yawMargin) {
            yaw = params->yaw;
            pitch = params->pitch;
            speed = params->farSpeed;
        } else {
            speed = params->nearSpeed;
            turn = (diff < params->yawMin) ? params->yawMin : ((params->yawMax < diff) ? params->yawMax : diff);
            yaw = params->yaw + turn;
            if (yaw < 0.0f) {
                yaw += 360.0f;
            } else if (yaw >= 360.0f) {
                yaw -= 360.0f;
            }
            if (params->pitchMax + params->pitchMargin < pitch || pitch < params->pitchMin - params->pitchMargin) {
                pitch = 0.0f;
            } else {
                pitch = (pitch < params->pitchMin) ? params->pitchMin : ((params->pitchMax < pitch) ? params->pitchMax : pitch);
            }
        }
        if (pitch < 0.0f) pitch += 360.0f;
    }
    turn = math_angle_difference(aim->yaw, yaw);
    // RULE-EXCEPTION: reuse, diff holds |turn| here; a separate local moves the spill homes down 4 (0x151125EC swc1 $f8,64(sp) becomes 60(sp)) and scores 68; reusing dx or dz instead also scores 0 (interchangeable)
    diff = fabsf(turn);
    if (params->maxTurn < diff) {
        turn = ((turn < 0.0f) ? -1.0f : 1.0f) * params->maxTurn;
    }
    aim->yaw += turn * speed;
    if (sAimTurnSoundDelay == 0 && diff > 4.0f) sAimTurnSoundDelay = -1;
    if (aim->yaw < 0.0f) {
        aim->yaw += 360.0f;
    } else if (aim->yaw >= 360.0f) {
        aim->yaw -= 360.0f;
    }
    // RULE-EXCEPTION: reuse, turn holds the pitch turn here; a separate local moves the spill homes down 4 (0x151125EC swc1 $f8,64(sp) becomes 60(sp)) and scores 68 (both separate: frame 0x68, 122); reusing diff or yaw instead also scores 0 (interchangeable)
    turn = math_angle_difference(aim->pitch, 360.0f - pitch);
    aim->pitch += turn * speed;
    if (sAimTurnSoundDelay == 0 && fabsf(turn) > 4.0f) sAimTurnSoundDelay = -1;
    if (aim->pitch < 0.0f) {
        aim->pitch += 360.0f;
    } else if (aim->pitch >= 360.0f) {
        aim->pitch -= 360.0f;
    }
    if (sAimTurnSoundDelay == -1 && params->delay != 0) {
        sAimTurnSoundDelay = params->delay;
        volume = 32000.0f - gAimFirstActorDistanceSquared * 0.1f;
        if (volume > 0) {
            sound_play_with_pan(params->sound, 0x7D00, 0x40, 0, 0);
        }
    } else if (sAimTurnSoundDelay > 0) {
        sAimTurnSoundDelay--;
    }
}

/* Keeps the draw list references at the next 16-byte boundary in this combined unit. */
s32 gPlacedObjectDrawListRefAlignment[2] = { 0, 0 };

/* Per-view draw-list pointers and the two per-frame matrix pointers. */
PlacedDrawEntry **gPlacedObjectDrawListRefs[4] = { &gPlacedObjectDrawLists[0], &gPlacedObjectDrawListView1,
    &gPlacedObjectDrawListView2, &gPlacedObjectDrawListView3 };
u8 **gPlacedObjectMatrixBufferRefs[2] = { &gPlacedObjectMatrixBuffer0, &gPlacedObjectMatrixBuffer1 };
s32 cutscene_has_object_track(s32, s32);
s32 visibility_cull_point_xz(void *, s16, s16, s32, s32);
s32 player_get_stat(s16, s16);
s32 view_test_box(void *, void *, f32, f32, f32, f32, f32, f32);

void placed_object_update_visibility(s32 arg0) {
    s32 clear;
    u16 *drawCount;
    PlacedObject *entry;
    s32 slot;
    s32 distances[16];
    s32 view;
    s32 mask;
    s32 end;
    s32 start;
    s32 index;
    s32 range;
    s32 alpha;
    s32 count;

    for (view = 0; view <= gViewLastIndex; view++) {
        GameRenderView *record;

        drawCount = &gPlacedObjectDrawCounts[view];
        record = &gViews[view];
        if (player_get_stat(view, 0) == 0) {
            continue;
        }
        // RULE-EXCEPTION: pointer local aliasing a global, the count is cleared through gPlacedObjectDrawCounts[view] while drawCount reads it below; clearing through *drawCount scores 180 (0x15113000 lw t0,0(s8) moves after the count store)
        gPlacedObjectDrawCounts[view] = 0;
        for (index = 0; index < gPlacedObjectCount;) {
            count = gPlacedObjects[index].flags70 >> 4;
            end = index + count;
            // RULE-EXCEPTION: named complement mask, a loop invariant that only sizes the frame (reference slot 0xec unused); the inline ~(1 << view) without this local scores 149 (frame 0xe8 vs 0xf0)
            clear = ~(1 << view);
            mask = 0;
            start = index;
            for (; index <= end; index++) {
                entry = &gPlacedObjects[index];
                entry->viewMask &= clear;
                if (entry->disabled == 1 || (entry->flags70 & 8) || !(entry->flags & 1) || entry->alpha == 0) {
                    continue;
                }
                if (gCutsceneDrawAllObjects[arg0] == 0 && gCutsceneState[arg0] == 1 &&
                    cutscene_has_object_track(index, arg0) == 0) {
                    continue;
                }
                if (gCutsceneState[arg0] != 1 || cutscene_has_object_track(index, arg0) == 0) {
                    if ((entry->effectFlags & 0x100) && visibility_cull_point_xz(&entry->unk_98, entry->x,
                        entry->z, view, 0) != 0) {
                        continue;
                    }
                }
                slot = index - start;
                if (gCameras[view].actorExtension->firstPersonView != 0) {
                    range = gFarPlane;
                } else if (entry->range == 0) {
                    range = gFarPlane;
                } else if (entry->range == 1) {
                    range = 40000;
                } else {
                    range = entry->range;
                }
                distances[slot] = view_test_box(record, &gViewMatricesFloat[view << 6], entry->x, entry->y + entry->yOffset,
                                                         entry->z, entry->width, entry->depth, range);
                if (distances[slot] < 0) {
                    distances[slot] = -distances[slot];
                }
                if (distances[slot] == 0) {
                    entry->viewAlpha[view] = 0;
                    continue;
                }
                if (range < distances[slot]) {
                    entry->viewAlpha[view] = 0;
                    continue;
                }
                if (distances[slot] < range - 200) {
                    s32 step = gFrameTicks * 10;
                    if (entry->fadeRange != 0) {
                        if (distances[slot] < entry->fadeRange) {
                            if (step < entry->viewAlpha[view]) {
                                entry->viewAlpha[view] -= step;
                            } else {
                                entry->viewAlpha[view] = 0;
                            }
                        } else if (entry->viewAlpha[view] < 255 - step) {
                            entry->viewAlpha[view] += step;
                        } else {
                            entry->viewAlpha[view] = 255;
                        }
                        if (entry->viewAlpha[view] == 0) {
                            continue;
                        }
                    } else {
                        entry->viewAlpha[view] = 255;
                    }
                } else {
                    alpha = (range - distances[slot]) * 255 / 200;
                    if (alpha > 255) {
                        alpha = 255;
                    }
                    entry->viewAlpha[view] = alpha;
                }
                mask |= 1 << view;
            }
            if (mask != 0) {
                for (index = start; index <= end; index++) {
                    slot = index - start;
                    gPlacedObjects[index].viewMask |= 1 << view;
                    (*gPlacedObjectDrawListRefs[view])[*drawCount].index = index;
                    (*gPlacedObjectDrawListRefs[view])[*drawCount].viewDepth = distances[slot];
                    (*drawCount)++;
                }
            }
        }
    }
}

void placed_objects_mark_updates(void) {
    s32 index;

    for (index = 0; index < gPlacedObjectCount; index++) {
        gPlacedObjects[index].viewMask &= ~0x40;
        if (((gPlacedObjects[index].viewMask & 0xF) || ((gPlacedObjects[index].flags70 & 4) == 4)) &&
            (gPlacedObjects[index].update != NULL)) {
            gPlacedObjects[index].viewMask |= 0x40;
        }
    }
}
typedef struct {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    u32 field_38;
    f32 field_3C;
} Game13F9D0Matrix;

Gfx *fog_display_list_passthrough(Gfx *, s32);
s32 placed_object_draw(s32, PlacedObject *, s32, s32, s32, s32);
struct Game18A8F0LightOutput;
Gfx *lights_write_commands(Gfx *, const struct Game18A8F0LightOutput *, u8, u8, const Ambient *);

s32 player_get_stat(s16, s16);
void matrix_to_fixed(void *, s32);
void matrix_identity_fixed(void *);
void matrix_scale(Game13F9D0Matrix *, f32, f32, f32);
void matrix_translate_local(f32 [4][4], f32, f32, f32);
void placed_object_build_transform(Game13F9D0Transform *, PlacedObject *);

void placed_objects_build_draw_matrices(void) {
    s32 i;
    s32 index;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0xCC that no instruction touches; without this local the frame is 0xD0 not 0xD8 (score 107)
    s32 visible;
    Game13F9D0Transform matrix;
    PlacedObject *motion;
    s32 view;
    Actor *actor;
    f32 (*parent)[4];
    f32 translation[3];

    for (view = 0; view <= gViewLastIndex; view++) {
        visible = player_get_stat(view, 0);
        if (visible == 0) {
            continue;
        }
        for (i = 0; i < gPlacedObjectDrawCounts[view]; i++) {
            index = (*gPlacedObjectDrawListRefs[view])[i].index;
            motion = &gPlacedObjects[index];
            if ((motion->flags70 & 1) == 1) {
                matrix_identity_fixed(*gPlacedObjectMatrixBufferRefs[gFrameBufferIndex] +
                                      ((*gPlacedObjectDrawListRefs[view])[i].index << 6));
                continue;
            }
            if (motion->transformSource == 3) {
                continue;
            }
            if (motion->transformSource < 3) {
                // RULE-EXCEPTION: frame, the reference reserves three homes 0x64..0x6C below translation that no instruction touches; without this block local the frame is 0xD0 not 0xD8 (score 199), one function-scope dest scores 291
                s32 dest;

                placed_object_build_transform(&matrix, motion);
                dest = (s32)(*gPlacedObjectMatrixBufferRefs[gFrameBufferIndex] +
                    ((*gPlacedObjectDrawListRefs[view])[i].index << 6));
                matrix_to_fixed(&matrix, dest);
            } else if (motion->transformSource >= 0x65 && motion->transformSource < 0x7D) {
                actor = &gActors[motion->transformSource - 100];
                if (actor->jointMatrices == NULL) {
                    // RULE-EXCEPTION: frame, the reference reserves three homes 0x64..0x6C below translation that no instruction touches; without this block local the frame is 0xD0 not 0xD8 (score 199), one function-scope dest scores 291
                    s32 dest;

                    matrix_scale((Game13F9D0Matrix *)&matrix, motion->scaleX, motion->scaleY, motion->scaleZ);
                    matrix.position_x = actor->x_position;
                    matrix.position_y = actor->y_position;
                    matrix.position_z = actor->z_position;
                    dest = (s32)(*gPlacedObjectMatrixBufferRefs[gFrameBufferIndex] +
                        ((*gPlacedObjectDrawListRefs[view])[i].index << 6));
                    matrix_to_fixed(&matrix, dest);
                } else {
                    // RULE-EXCEPTION: frame, the reference reserves three homes 0x64..0x6C below translation that no instruction touches; without this block local the frame is 0xD0 not 0xD8 (score 199), one function-scope dest scores 291
                    s32 dest;

                    translation[0] = translation[2] = 0.0f;
                    translation[1] = actor->objectOffsetY;
                    parent = actor->jointMatrices[0];
                    matrix_scale((Game13F9D0Matrix *)&matrix, motion->scaleX, motion->scaleY, motion->scaleZ);
                    matrix.position_x = parent[3][0];
                    matrix.position_y = parent[3][1];
                    matrix.position_z = parent[3][2];
                    matrix_translate_local((f32 (*)[4])&matrix, translation[0], translation[1], translation[2]);
                    motion->x = matrix.position_x;
                    motion->y = matrix.position_y;
                    motion->z = matrix.position_z;
                    dest = (s32)(*gPlacedObjectMatrixBufferRefs[gFrameBufferIndex] +
                        ((*gPlacedObjectDrawListRefs[view])[i].index << 6));
                    matrix_to_fixed(&matrix, dest);
                }
            } else {
                matrix_to_fixed(&gPlacedObjectSharedMatrix0[gFrameBufferIndex << 6],
                                (s32)(*gPlacedObjectMatrixBufferRefs[gFrameBufferIndex] +
                                ((*gPlacedObjectDrawListRefs[view])[i].index << 6)));
            }
        }
    }
}


typedef struct Game13F9D0Command {
    u32 word0;
    u32 word1;
} Game13F9D0Command;

Gfx *placed_object_draw_all(Gfx *gdl, s32 arg1, s16 view) {
    s32 viewOffset;
    s32 flags;
    s32 index;
    PlacedDrawEntry ***table;

    if (arg1 == 0) {
        flags = 0;
    } else {
        flags = 0x10;
    }
    gdl = fog_display_list_passthrough(gdl, 0);
    gSPClearGeometryMode(gdl++, 0x400000 | G_LOD | G_TEXTURE_GEN_LINEAR | G_TEXTURE_GEN);
    gSPSetGeometryMode(gdl++, G_LIGHTING);
    viewOffset = view * 4;
    table = (PlacedDrawEntry ***)((u8 *)gPlacedObjectDrawListRefs + viewOffset);
    gdl = lights_write_commands(gdl, (struct Game18A8F0LightOutput *)gLevelLightBuffers[view], gLevelLightMax,
                         gLevelLightCount, &gLevelAmbientLights[view][gFrameBufferIndex]);
    for (index = 0; index < gPlacedObjectDrawCounts[view]; index++) {
        gdl = (Gfx *)placed_object_draw((s32)gdl, &gPlacedObjects[(**table)[index].index],
            (s32)(*gPlacedObjectMatrixBufferRefs[gFrameBufferIndex] + ((**table)[index].index << 6)), view,
            (**table)[index].viewDepth, flags);
    }
    gSPMatrix(gdl++, &gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPClearGeometryMode(gdl++, 0x400000 | G_LOD | G_CULL_FRONT);
    gSPSetGeometryMode(gdl++, G_LIGHTING);
    return gdl;
}
s32 placed_object_draw_effect_with_param_noop(s32, f32, f32, f32, f32, s32);
s32 placed_object_draw_effect_noop(s32, f32, f32, f32, s32);
s32 render_set_tint_colors(s32, s32, s32, s32);
s32 placed_object_emit_texture_segments(s32, PlacedObject *);
s32 level_w1_poo_boss_draw(s32);
s32 visibility_filter_tri1_commands(s32, s32, u8 *, s32, s32, s32);

s32 placed_object_draw(s32 gdl, PlacedObject *object, s32 matrixAddress, s32 view, s32 arg4, s32 pass) {
    s32 alpha;
    s32 start;
    s32 overflow;
    u16 flags;

    start = gdl;
    if (object->viewAlpha[view] == 0xFF && object->alpha == 0xFF) {
        alpha = 0xFF;
    } else {
        alpha = (object->viewAlpha[view] * object->alpha) / 255;
        if (alpha == 0) {
            return gdl;
        }
    }
    if (alpha == 0xFF) {
        if (pass == (object->flags & 0x10)) {
            return gdl;
        }
    } else if (pass != 0) {
        return gdl;
    }
    flags = object->effectFlags;
    if (object->effectFlags != 0) {
        if (flags & 1) {
            gdl = placed_object_draw_effect_with_param_noop(gdl, object->x, object->y + object->yOffset, object->z,
                object->angleY, view);
        } else if (flags & 0x10) {
            gdl = placed_object_draw_effect_with_param_noop(gdl, object->x, object->y + object->yOffset, object->z,
                object->unk_7C.w, view);
        } else if (flags & 0x20) {
            gdl = placed_object_draw_effect_noop(gdl, object->x, object->y + object->yOffset, object->z, view);
        }
    }
    { Game13F9D0Command *command = (Game13F9D0Command *)gdl; gdl += 8; command->word0 = 0xE7000000; command->word1 = 0; }
    if (alpha < 0xFF) {
        { Game13F9D0Command *command = (Game13F9D0Command *)gdl; gdl += 8; command->word0 = 0xDB060020; command->word1 = (u32)gPlacedObjectFadedRenderLists; }
    } else {
        { Game13F9D0Command *command = (Game13F9D0Command *)gdl; gdl += 8; command->word0 = 0xDB060020; command->word1 = (u32)gPlacedObjectFullAlphaRenderLists; }
    }
    if ((object->flags & 2) == 2) {
        { Game13F9D0Command *command = (Game13F9D0Command *)gdl; gdl += 8; command->word0 = 0xD9FFFFFF; command->word1 = 0x400000; }
    } else {
        { Game13F9D0Command *command = (Game13F9D0Command *)gdl; gdl += 8; command->word0 = 0xD9BFFFFF; command->word1 = 0; }
    }
    { Game13F9D0Command *command = (Game13F9D0Command *)gdl; gdl += 8; command->word0 = 0xD9FFFFFF; command->word1 = 0x20000; }
    gdl = placed_object_emit_texture_segments(render_set_tint_colors(gdl, 0xFF, alpha, view), object);
    if (pass == 0) {
        { Game13F9D0Command *command = (Game13F9D0Command *)gdl; gdl += 8; command->word0 = 0xD9FFFFFF; command->word1 = 0x110000; }
    }
    { Game13F9D0Command *command = (Game13F9D0Command *)gdl; gdl += 8; command->word0 = 0xDB060004; command->word1 = (u32)object->vertices[gFrameBufferIndex]; }
    { Game13F9D0Command *command = (Game13F9D0Command *)gdl; gdl += 8; command->word0 = 0xDA380003; command->word1 = matrixAddress; }
    { Game13F9D0Command *command = (Game13F9D0Command *)gdl; gdl += 8; command->word0 = 0xD9F7FFFF; command->word1 = 0; }
    if (object->effectFlags & 0x200) {
        gdl = level_w1_poo_boss_draw(gdl);
    }
    if ((object->flags70 & 2) == 2) {
        gdl = visibility_filter_tri1_commands((s32)object->commands, gdl, gViewMatricesFloat + (view << 6), 0, 0,
                            (s32)object->vertices[gFrameBufferIndex] + 0xFF000000);
    } else {
        { Game13F9D0Command *command = (Game13F9D0Command *)gdl; gdl += 8; command->word0 = 0xDE000000; command->word1 = (u32)object->commands; }
    }
    { Game13F9D0Command *command = (Game13F9D0Command *)gdl; gdl += 8; command->word0 = 0xD9EEFFFF; command->word1 = 0;
      command = (Game13F9D0Command *)gdl; gdl += 8; command->word0 = 0xE7000000; command->word1 = 0; }
    overflow = (gDisplayListLimit < (Gfx *)gdl - gDisplayLists[gFrameBufferIndex]) ? 1 : 0;
    if (overflow != 0) {
        return start;
    }
    return gdl;
}
s32 cutscene_has_object_track(s32, s32);
s32 player_get_stat(s16, s16);
void *ground_shadow_create(s32, s32, s32, s32, s32);

void placed_objects_update_shadows(void) {
    s32 player;
    s32 blocked;
    s32 index;
    s32 active;
    void *callback;
    PlacedObject *entry;

    for (index = 0; index < gPlacedObjectCount; index++) {
        blocked = 0;
        entry = &gPlacedObjects[index];
        for (player = 0; player < gViewLastIndex; player++) {
            if ((player_get_stat((s16)player, 0) == 0) || (entry->viewAlpha[player] != 0)) {
                continue;
            }
            blocked = 1;
            break;
        }
        if ((entry->flags70 & 8) || (entry->hasShadow == 0) || ((entry->flags & 0x10) == 0x10) ||
            (blocked != 0) ||
            ((gCutsceneDrawAllObjects[0] == 0) && (gCutsceneState[0] == 1) && (cutscene_has_object_track(index,
                0) == 0)) ||
            !(entry->flags & 1)) {
            active = 0;
        } else {
            active = 1;
        }
        if (active != 0) {
            if (entry->shadow == 0) {
                entry->shadow = ground_shadow_create(1, (s32)entry, 0, 1, 0);
            }
        } else {
            callback = entry->shadow;
            if (callback != 0) {
                effect_destroy(callback);
                entry->shadow = 0;
            }
        }
    }
}

typedef struct Game13F9D0Group {
    u16 unk0;
    u16 count;
    s32 unk4;
    u16 entries[8];
} Game13F9D0Group;

void placed_objects_update(s32 arg0) {
    s16 x;
    s16 y;
    s16 z;
    s32 count;
    s32 w;
    s32 i;
    s32 j;
    s32 value;
    PlacedObject *actor;

    x = 0;
    y = 0;
    count = gPlacedObjectCount - gPlacedObjectExtraCount;
    z = 0;
    w = 0;
    for (i = 0; i < count; i++) {
        actor = &gPlacedObjects[i];
        if (((actor->viewMask & 0x40) == 0x40) && (actor->disabled == 0)) {
            actor->update(actor);
        }
    }
    for (i = 0; i < gSceneGroupCount; i++) {
        if ((((Game13F9D0Group *)gSceneGroups)[i].entries[0] >> 12) == 2) {
            for (j = 0; j < ((Game13F9D0Group *)gSceneGroups)[i].count; j++) {
                value = ((Game13F9D0Group *)gSceneGroups)[i].entries[j];
                if ((value >> 12) == 2) {
                    actor = &gPlacedObjects[value & 0xFFF];
                    if (((actor->viewMask & 0x40) == 0x40) && (actor->disabled == 0)) {
                        if (j != 0) {
                            actor->velocityX = x;
                            actor->velocityY = y;
                            actor->velocityZ = z;
                            actor->unk_80.w = w;
                        }
                        actor->update(actor);
                    }
                    if (j == 0) {
                        x = actor->velocityX;
                        y = actor->velocityY;
                        z = actor->velocityZ;
                        w = actor->unk_80.w;
                    }
                }
            }
        }
    }
}

/* Semantic role: placed_object_test_actor_mask.
 * Require flag 0x80; -1 accepts that flag without consulting the actor mask.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
s32 placed_object_test_actor_mask(PlacedObject *placedObject, s32 actorIndexOrAny) {
    if (placedObject->flags & 0x80) {
        if (actorIndexOrAny == -1) {
            return 1;
        }
        if (gPlacedObjectContactMasks[placedObject - gPlacedObjects] &
            (1 << actorIndexOrAny)) {
            return 1;
        }
    }
    return 0;
}
/* Semantic role: placed_object_first_actor_mask_index.
 * Require flag 0x80 and scan bits 0..31; zero also represents no set bit.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
s32 placed_object_first_actor_mask_index(PlacedObject *placedObject) {
    s32 actorIndex;
    u32 actorMask;
    u32 actorBit;

    actorIndex = 0;
    if (placedObject->flags & 0x80) {
        actorMask = gPlacedObjectContactMasks[placedObject - gPlacedObjects];
        for (; actorIndex < 32; actorIndex++) {
            actorBit = actorMask;
            actorBit &= 1U << actorIndex;
            if (actorBit) {
                return actorIndex;
            }
        }
    }
    return 0;
}
void placed_object_carry_actor(Actor *, s32);

void placed_object_dispatch_contacts(void) {
    s32 index;
    s32 bit;
    Actor *actor;

    for (index = 0; index < gPlacedObjectCount; index++) {
        if (gPlacedObjectContactMasks[index] != 0) {
            for (bit = 0; bit < 25 && gPlacedObjectContactMasks[index] != 0; bit++) {
                if (gPlacedObjectContactMasks[index] & (1 << bit)) {
                    gPlacedObjectContactMasks[index] ^= 1 << bit;
                    if (gPlacedObjects[index].contact != NULL) {
                        actor = &gActors[bit];
                        if (gPlacedObjects[index].contactForAllActors != 0 || actor->playerIndex != 0xFF) {
                            gPlacedObjects[index].contact(&gPlacedObjects[index], actor);
                        }
                    }
                    if ((gPlacedObjects[index].flags & 4) == 4 &&
                        !(gPlacedObjects[index].flags & 8)) {
                        placed_object_carry_actor(&gActors[bit], index);
                    }
                }
            }
            gPlacedObjects[index].flags &= ~0x8C;
        }
    }
}
void guRotateF(f32 (*)[4], f32, f32, f32, f32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void matrix_multiply(void *, void *, void *);

void placed_object_move_point(s32 index, f32 *x, f32 *y, f32 *z) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 rx;
    f32 ry;
    f32 rz;
    f32 matrix[4][4];
    f32 rotation[4][4];
    f32 axes[3][3];

    axes[0][0] = 1.0f;
    axes[0][1] = 0.0f;
    axes[0][2] = 0.0f;
    axes[1][0] = 0.0f;
    axes[1][1] = 1.0f;
    axes[1][2] = 0.0f;
    axes[2][0] = 0.0f;
    axes[2][1] = 0.0f;
    axes[2][2] = 1.0f;
    dx = *x - gPlacedObjects[index].x;
    dy = *y - gPlacedObjects[index].y;
    dz = *z - gPlacedObjects[index].z;
    if (gPlacedObjects[index].angleX != 0.0f) {
        /* Double literals needed: 1.0f/0.0f reuse the axes constants (CURRENT 345). */
        guRotateF(matrix, gPlacedObjects[index].angleX, 1.0, 0.0, 0.0);
        matrix_transform_point(matrix, axes[1][0], axes[1][1], axes[1][2], &axes[1][0], &axes[1][1], &axes[1][2]);
        matrix_transform_point(matrix, axes[2][0], axes[2][1], axes[2][2], &axes[2][0], &axes[2][1], &axes[2][2]);
    }
    if (gPlacedObjects[index].angleZ != 0.0f) {
        guRotateF(matrix, gPlacedObjects[index].angleZ, axes[2][0], axes[2][1], axes[2][2]);
        matrix_transform_point(matrix, axes[1][0], axes[1][1], axes[1][2], &axes[1][0], &axes[1][1], &axes[1][2]);
        matrix_transform_point(matrix, axes[0][0], axes[0][1], axes[0][2], &axes[0][0], &axes[0][1], &axes[0][2]);
    }
    if (gPlacedObjects[index].angleY != 0.0f) {
        guRotateF(matrix, gPlacedObjects[index].angleY, axes[1][0], axes[1][1], axes[1][2]);
        matrix_transform_point(matrix, axes[0][0], axes[0][1], axes[0][2], &axes[0][0], &axes[0][1], &axes[0][2]);
        matrix_transform_point(matrix, axes[2][0], axes[2][1], axes[2][2], &axes[2][0], &axes[2][1], &axes[2][2]);
    }
    guRotateF(matrix, gPlacedObjects[index].spinX, axes[0][0], axes[0][1], axes[0][2]);
    guRotateF(rotation, gPlacedObjects[index].spinZ, axes[2][0], axes[2][1], axes[2][2]);
    matrix_multiply(matrix, rotation, matrix);
    guRotateF(rotation, gPlacedObjects[index].spinY, axes[1][0], axes[1][1], axes[1][2]);
    matrix_multiply(matrix, rotation, matrix);
    matrix_transform_point(matrix, dx, dy, dz, &rx, &ry, &rz);
    rx = gPlacedObjects[index].velocityX + (rx - dx);
    ry = gPlacedObjects[index].velocityY + (ry - dy);
    rz = gPlacedObjects[index].velocityZ + (rz - dz);
    *x += rx;
    *y += ry;
    *z += rz;
}
void placed_object_move_point(s32, f32 *, f32 *, f32 *);

void placed_object_carry_actor(Actor *actor, s32 index) {
    if (actor == 0 || index >= gPlacedObjectCount) {
        return;
    }
    placed_object_move_point(index, &actor->x_position, &actor->y_position, &actor->z_position);
    actor->moveAngle += gPlacedObjects[index].spinY * 182.04445f;
    if ((actor->unk137 != 0) && ((index + 1) == gActorLedgeContacts[((s32)(actor - gActors))])) {
        actor->facingAngle = actor->moveAngle;
    }
}


void matrix_multiply(void *, void *, void *);
void matrix_rotate(void *, f32, f32, f32);

/* Semantic role: placed_object_build_orientation.
 * Compose placement-derived X/Y/Z rotations, expressed in degrees.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
void placed_object_build_orientation(Game13F9D0Transform *orientation, PlacedObject *placedObject) {
    Game13F9D0Transform xzRotation;

    matrix_rotate(orientation, 0.0f, placedObject->angleY, 0.0f);
    matrix_rotate(&xzRotation, placedObject->angleX, 0.0f, placedObject->angleZ);
    matrix_multiply(&xzRotation, orientation, orientation);
}
void matrix_scale(Game13F9D0Matrix *, f32, f32, f32);

/* Semantic role: placed_object_build_transform.
 * Add the vertical offset to Y; pass the placement scale floats to the scale matrix.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
void placed_object_build_transform(Game13F9D0Transform *transform,
                   PlacedObject *placedObject) {
    Game13F9D0Matrix scaleMatrix;

    placed_object_build_orientation(transform, placedObject);
    transform->position_x = (f32)placedObject->x;
    transform->position_y = (f32)placedObject->y + placedObject->yOffset;
    transform->position_z = (f32)placedObject->z;
    matrix_scale(&scaleMatrix, placedObject->scaleX, placedObject->scaleY, placedObject->scaleZ);
    matrix_multiply(&scaleMatrix, transform, transform);
}
/* Semantic role: placed_object_find_by_id.
 * Return the first matching object address; zero ID or no match returns zero.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
void *placed_object_find_by_id(u8 objectId) {
    s32 index;

    if (objectId == 0) {
        return NULL;
    }
    for (index = 0; index < gPlacedObjectCount; index++) {
        if (objectId == gPlacedObjects[index].objectId) {
            return &gPlacedObjects[index];
        }
    }
    return NULL;
}
/* Call context: memory_free: unique active project prototype */
void memory_free(s32);

void placed_object_free_vertices(void) {
    s32 i;
    Vtx *handle;

    // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING), all four `i == 5` below:
    // the ROM shows no test here, so their wording, constant and position are a guess; without them 0x15114A1C
    // addiu $sp,$sp,-0x40 becomes -0x38, because one register fewer is saved: the ROM saves and restores $s3
    // (0x15114A38, 0x15114B74) without ever using it.
    for (i = 0; i < gPlacedObjectCount; i++) {
        if ((gPlacedObjects[i].flags70 & 1) != 1) {
            handle = gPlacedObjectVertices[i];
            if (handle != 0) {
                if (gPlacedObjects[i].transformSource != 3 && !(gPlacedObjects[i].viewMask & 0x80)) {
                    if (i == 5) {
                    }
                    memory_free((s32)handle);
                    if (i == 5) {
                    }
                    gPlacedObjectVertices[i] = 0;
                } else if (gPlacedObjectVertexFreeDelay[i] != 0) {
                    gPlacedObjectVertexFreeDelay[i]--;
                } else {
                    if (i == 5) {
                    }
                    memory_free((s32)handle);
                    if (i == 5) {
                    }
                    gPlacedObjectVertices[i] = 0;
                }
            }
        } else if (!(gPlacedObjects[i].viewMask & 0x80)) {
            gPlacedObjectVertices[i] = 0;
        }
    }
}

void placed_object_remove(u32 index) {
    u32 threshold;

    if (index < gPlacedObjectCount) {
        if (gPlacedObjects[index].shadow != NULL) {
            effect_destroy(gPlacedObjects[index].shadow);
            gPlacedObjects[index].shadow = NULL;
        }
        gPlacedObjects[index].flags70 |= 8;
        gPlacedObjects[index].disabled = 1;
    }
    index = gPlacedObjectCount - 1;
    threshold = gPlacedObjectCount - gPlacedObjectExtraCount;
    while (gPlacedObjectCount != 0 && (gPlacedObjects[index].flags70 & 8)) {
        if (index >= threshold && gPlacedObjectExtraCount != 0) {
            gPlacedObjectExtraCount--;
        } else {
            threshold--;
        }
        gPlacedObjectCount--;
        index--;
    }
}
s32 placed_object_update_sound_position(void *source, s32 arg1, s32 *arg2, s32 arg3) {
    PlacedObject *owner;

    owner = ((SoundSource *)source)->owner;
    if ((owner != 0) && ((*arg2 != 0) || (((SoundSource *)source)->key == 0))) {
        ((SoundSource *)source)->key = 1;
        ((SoundSource *)source)->x = owner->x;
        ((SoundSource *)source)->y = owner->y;
        ((SoundSource *)source)->z = owner->z;
        return 0;
    }
    return 1;
}
u16 sound_start_at_position(u16, s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void sound_stop(u16);
void sound_stop_later(u16);
s32 sound_get_id(u16);

void placed_object_play_sound(PlacedObject *object, s32 soundId, s32 volume,
                   s16 nearDistance, s32 farDistance, s32 flags) {
    u16 sound;

    if ((flags & 1) && (object->sound != 0) && (sound_get_id(object->sound) == soundId)) {
        return;
    }
    if (soundId == -1) {
        if (object->sound != 0) {
            sound_stop(object->sound);
            object->sound = 0;
        }
        return;
    }
    if (flags & 8) {
        sound = 0;
    } else {
        sound = object->sound;
    }
    if (flags & 4) {
        sound_start_at_position(sound, soundId, volume, 0, 0, -1, object->x, object->y, object->z, nearDistance,
                                (s16)farDistance);
        if (!(flags & 8)) {
            object->sound = 0;
        }
    } else if (flags & 2) {
        if (sound != 0) {
            sound_stop_later(sound);
            sound = 0;
        }
        object->sound = sound_start_at_position(sound, soundId, volume, 0, 0, -1, object->x, object->y, object->z,
                                        nearDistance, (s16)farDistance);
    } else {
        if (sound != 0) {
            sound_stop_later(sound);
        }
        object->sound = sound_start_dynamic(soundId, object->x, object->y, object->z, volume, (s16)farDistance,
                                        nearDistance,
                                    placed_object_update_sound_position, (s32)object, 0, 0, 0);
    }
}

extern s32 sound_set_dynamic_volume_and_pitch(s32 (*arg0)(void *, s32, s32 *, s32), s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void placed_object_set_sound_volume_and_pitch(s32 owner, s32 volume, s32 cents) {
    sound_set_dynamic_volume_and_pitch(placed_object_update_sound_position, owner, 0, volume, cents);
}
/* Call context: game_raise_syscall: unique active project prototype */
void game_raise_syscall(void);

void collision_check_layer_pointers(s32 arg0, s32 arg1, s32 arg2) {
    s32 i;
    s32 j;
    s16 *(*entries)[3];

    if ((gLevel == LEVEL_W1_INSIDE_SAFE) || (gLevel == LEVEL_W5_BANK) || (gLevel == LEVEL_W2_HARBOUR)) {
        for (i = 0; i < 2; i++) {
            entries = gCollisionLayerTriangles[i];
            for (j = 0; j < gCollisionLayerCounts[i]; j++) {
                if ((((s32)entries[j][0] & 0xF0000000) != 0x80000000) ||
                    (((s32)entries[j][1] & 0xF0000000) != 0x80000000) ||
                    (((s32)entries[j][2] & 0xF0000000) != 0x80000000) ||
                    ((s32)entries[j][0] & 3) || ((s32)entries[j][1] & 3) || ((s32)entries[j][2] & 3)) {
                    gLastActivity = 0x0C00005A;
                    game_raise_syscall();
                }
            }
        }
        gCollisionLayerCheckInput0 = arg0;
        gCollisionLayerCheckInput1 = arg1;
        gCollisionLayerCheckInput2 = arg2;
    }
}
