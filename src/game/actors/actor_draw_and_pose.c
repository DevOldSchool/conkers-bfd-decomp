#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "game_command.h"
#include "game_render_view.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/actors/actor_draw_and_pose.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_core_state_groups.md
 */

typedef struct Game58F80Command { u32 first, second; } Game58F80Command;
Gfx *actor_draw_sprite(Gfx *, s32);
s32 actor_draw(s32, s32, s32, s32, s32);
void *slingshot_draw_bands(s32, s32, s32);
s32 attachment_draw_all(s32, s32, s32);

Game58F80Command *actor_draw_all(Game58F80Command *commands, s32 mode, s16 viewport) {
    Actor *actor;
    s32 index;
    s32 active;

    { Game58F80Command *opening = commands++; opening->first = 0xDE000000; opening->second = (u32)gActorDrawSetupDL; }
    actor = gActors;
    for (index = 0; index != 25; index++, actor++) {
        gLastActivity = (index & 0xFFFFFF) | 0x01000000;
        active = actor->interaction_state;
        if (active == 0 || actor->drawType == 3 || actor->drawType == 5) continue;
        if (actor->drawType == 2) {
            if (mode != 2) continue;
        } else if (actor->id == 0xFF) continue;
        if (mode == 6) {
            if (actor->drawType != 7) continue;
        } else if (mode == 0) {
            if (!((actor->groundMaterial >> 9) & 1)) continue;
        } else if (mode == 1) {
            if (actor->drawType == 7 || actor->drawType == 1) continue;
            if (actor->drawType == 0 && actor_get_view_opacity(actor, viewport) < 0xFF) continue;
        } else if (mode == 2 && actor->drawType != 2) {
            if (actor->drawType == 7 || (actor->drawType != 0 && actor->drawType != 1)) continue;
            if (actor->drawType == 0 && actor_get_view_opacity(actor, viewport) == 0xFF) continue;
        }
        if (actor->drawType == 2) {
            commands = (Game58F80Command *)actor_draw_sprite((Gfx *)commands, index);
        } else {
            commands = (Game58F80Command *)actor_draw((s32)commands, index, viewport, mode, 0);
            if (index == 0) commands = slingshot_draw_bands((s32)commands, index, viewport);
        }
    }
    gLastActivity = 0x01FFFFFF;
    if (mode == 1) commands = (Game58F80Command *)attachment_draw_all((s32)commands, viewport, 0);
    else if (mode == 2) commands = (Game58F80Command *)attachment_draw_all((s32)commands, viewport, 1);
    else if (mode == 6) commands = (Game58F80Command *)attachment_draw_all((s32)commands, viewport, 2);
    { Game58F80Command *closing = commands++; closing->first = 0xDE000000; closing->second = (u32)gActorDrawCleanupDL; }
    gLastActivity = 0;
    return commands;
}
void actor_adjust_joint_matrices(s32);
void actor_build_pose(s32, s32);
void actor_advance_sprite_frame(s32);
void actor_update_visibility(s32);
void actor_follow_parent(s32);
void actor_apply_representation_override(Actor *);
void actor_update_model_box_points(void *);
void actor_update_look_tile_offsets(void *);
void detached_parts_update(s32);
void actor_build_vertices(void *);
s32 actor_blend_morph_vertices(s32, s32, s32);
void actor_update_blink_codes(s32);
void actor_update_tint(Actor *);

void actor_prepare_for_draw(Actor *actor, s32 actorIndex) {
    s32 type;

    type = actor->drawType;
    actor->jointMatrices = 0;
    if (type == 5) {
        actor_build_pose(actorIndex, 1);
        return;
    }
    if (actor->id == 0xFF || type == 3) {
        return;
    }
    if (type == 2) {
        actor_advance_sprite_frame(actorIndex);
        return;
    }
    if (actor->representationOverride != 0) {
        actor_apply_representation_override(actor);
    }
    actor_update_visibility(actorIndex);
    actor_build_pose(actorIndex, 0);
    actor_update_model_box_points(actor);
    if (actor->jointMatrices == 0) {
        actor->motionFlags = 2;
    } else {
        actor_adjust_joint_matrices(actorIndex);
        actor_update_look_tile_offsets(actor);
    }
    if (gDetachedPartsState[actorIndex * 0x10] != 0) {
        detached_parts_update(actorIndex);
    }
    if (actor->interaction_state == 0) {
        return;
    }
    actor_update_blink_codes(actorIndex);
    actor_follow_parent(actorIndex);
    if (actor->tintMode != 0) {
        actor_update_tint(actor);
    }
    if (actor->noShoveFlags & 0x4000) {
        actor_build_vertices(actor);
    }
    if (actor->morphBlend == 0) {
        return;
    }
    actor_blend_morph_vertices(actor->morph, actor->morphDuration, actorIndex);
}
void bzero(void *, s32);
void actor_advance_cull_candidate(void);
void actor_prepare_for_draw(Actor *, s32);
void actor_update_platform_riders(void);
void actor_save_platform_matrices(Actor *);
void attachment_update_all(void);
void actors_advance_visible_animations(s32);

void actor_prepare_all_for_draw(void) {
    s32 i;
    s32 j;
    s32 active;
    Actor *actor;
    Actor *owner;
    s16 flag;
    u8 ordered[25];
    u8 depth[25];
    s32 count;
    s32 maximum;

    actor_advance_cull_candidate();
    gActorMatricesFixed = 0;
    maximum = 0;
    gActorPlatformMask = 0;
    for (i = 0; i < 25; i++) {
        actor = &gActors[i];
        flag = actor->platformIndexPlusOne;
        if (flag != 0) {
            gActorPlatformMask |= 1 << (flag + 31);
        }
    }
    bzero(depth, 25);
    for (i = 0; i < 25; i++) {
        actor = &gActors[i];
        active = actor->interaction_state;
        if (active != 0) {
            if (actor->parentIndexPlusOne != 0) {
                owner = actor;
                depth[i] = 0;
                while (owner->parentIndexPlusOne != 0) {
                    owner = &gActors[owner->parentIndexPlusOne - 1];
                    depth[i]++;
                }
                if (maximum < depth[i]) {
                    maximum = depth[i];
                }
            } else {
                actor_prepare_for_draw(actor, i);
            }
        }
    }
    count = 0;
    if (maximum != 0) {
        for (i = 1; i <= maximum; i++) {
            for (j = 0; j < 25; j++) {
                if (i == depth[j]) {
                    ordered[count++] = j;
                }
            }
        }
        for (i = 0; i < count; i++) {
            actor_prepare_for_draw(&gActors[ordered[i]], ordered[i]);
        }
    }
    actor_update_platform_riders();
    for (i = 0; i < 25; i++) {
        actor = &gActors[i];
        if (actor->interaction_state != 0) {
            actor_save_platform_matrices(actor);
        }
    }
    attachment_update_all();
    if (gPaused == 0) {
        actors_advance_visible_animations(0);
    }
    gActorDrawPrepResetByte = 0;
}



s32 cutscene_controls_actor(void *);
void *ground_shadow_create(s32, s32, s32, s32, s32);

void actor_update_ground_shadows(void) {
    s32 index;
    s32 needed;
    s32 flag;
    u8 *effect;
    Actor *actor;

    actor = gActors; do {
        flag = actor->interaction_state;
        if (flag != 0) {
            flag = actor->id;
            needed = 0;
            if (actor->drawType != 3 && flag != 0xFF &&
                actor->unk123 == 0 && (actor->drawFlags & 0x10) != 0x10 &&
                actor->shadowSize != 0 && actor->parentIndexPlusOne == 0 &&
                (gCutsceneActorsOnly == 0 || gCutsceneDrawAllActors[0] != 0 || cutscene_controls_actor(actor) != 0) &&
                (actor->unk88 == 0 || actor->rootOffsetY >= -150)) {
                index = 0;
                if (gViewLastIndex >= 0) {
                    do {
                        if (actor_get_view_opacity(actor, index) != 0) {
                            needed = 1;
                        }
                        index++;
                    } while (gViewLastIndex >= index);
                }
            }
            if (needed != 0) {
                if (actor->groundShadow == 0) {
                    s32 kind;
                    if (actor->id == 0x4D) {
                        kind = 2;
                        flag = 1;
                    } else {
                        kind = 0;
                        flag = 0;
                    }
                    effect = ground_shadow_create(0, (s32)actor, kind, 0, flag);
                    actor->groundShadow = effect;
                }
            } else {
                effect = actor->groundShadow;
                if (effect != 0) {
                    effect_destroy(effect);
                    actor->groundShadow = 0;
                }
            }
        }
        actor++;
    } while (actor != &gAreaAttackActor);
}
void matrix_array_to_fixed(void *, u16);

void actor_matrices_begin_frame(void) {
    f32 (**destination)[4][4];

    destination = &gActorMatrixNext;
    *destination = gActorMatrices[gFrameBufferIndex];
    gActorMatrixBufferStart = (s32)*destination;
    gActorMatricesUsed = 0;
}

u8 actor_get_sprite_texture(s32 actorIndex) {
    u8 textureIndex;

    textureIndex = gActorSpriteTextureIndex[actorIndex * 0x32C];
    if ((s32)textureIndex >= 0x46) {
        textureIndex = 0xB;
    }
    return textureIndex;
}
typedef struct Game58F80Sprite {
    s16 x, y, z;
    s16 width, height;
    u8 alpha, green, blue, mode;
    void *output;
} Game58F80Sprite;
s32 texture_source_load();
void *sprite_draw_projected(void *, s16 *);

Gfx *actor_draw_sprite(Gfx *gdl, s32 arg1) {
    Game58F80Sprite sprite;
    s32 width;
    s32 height;
    s32 texture;
    u8 scale;
    s16 angle;
    s32 alpha;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0x54(sp) that no instruction touches; without this local the frame is 0x78 not 0x80 (score 220)
    s32 half;

    if (gPaused != 0) {
        return gdl;
    }
    alpha = gActors[arg1].opacity;
    scale = gActors[arg1].spriteSize;
    angle = gActors[arg1].spriteFrame;
    if (alpha == 0) {
        return gdl;
    } else {
        height = width = scale * 19;
        if (gActors[arg1].interaction_state == 3) {
            height = width = scale * 15;
        }
        texture = actor_get_sprite_texture(arg1);
        gSPDisplayList(gdl++, gSpriteDrawSetupDL);
        gDPPipeSync(gdl++);
    }
    gdl = (Gfx *)texture_source_load((s32)gdl, gEffectTextureSources[texture], angle, &sprite, 0, 0, 0, 2, 3);
    sprite.x = gActors[arg1].x_position;
    half = scale / 2;
    sprite.y = gActors[arg1].y_position + half;
    sprite.mode = 0;
    sprite.alpha = alpha;
    sprite.width = width;
    sprite.height = height;
    sprite.z = gActors[arg1].z_position;
    gdl = sprite_draw_projected(gdl, &sprite.x);
    gSPDisplayList(gdl++, gSpriteDrawEndDL);
    return gdl;
}

void actor_advance_sprite_frame(s32 actorIndex) {
    s32 limit;
    s16 pos;
    s16 delta;

    if (gPaused == 0) {
        pos = gActors[actorIndex].spriteFrame;
        delta = gActors[actorIndex].spriteFrameStep;
        if (gActors[actorIndex].opacity != 0) {
            limit = gEffectTextureSources[actor_get_sprite_texture(actorIndex)]->frames << 8;
            pos += delta;
            if (pos >= limit) {
                pos -= limit;
            } else if (pos < 0) {
                pos += limit;
            }
            gActors[actorIndex].spriteFrame = pos;
        }
    }
}

void actor_assign_model(s32, s32, s32);

/* Semantic role: actor_update_distance_representation.
 * With override +1C9 zero, choose from the automatic prefix by view distance,
 * subject to kind, state, actor +3C and count checks; record applied ordinal +1C8.
 * These conditions do not establish unconditional distance bands.
 * See docs/evidence/assets/naming/actor_representation_selection_semantics.md.
 */
void actor_update_distance_representation(s32 arg0, s16 arg1, s32 arg2) {
    Camera *view;
    f32 delta;
    f32 distance;
    s32 selected;
    s32 maximum;
    s32 model;
    f32 ranges[4];
    u8 modelId;
    Actor *actor;

    actor = (Actor *)((u32)gActors + arg0 * sizeof(Actor));
    view = gCameras + arg1;
    if (actor->representationOverride == 0 && actor->drawType != 7) {
        ranges[0] = 500.0f;
        ranges[1] = 730.0f;
        ranges[2] = 1500.0f;
        ranges[3] = 2000.0f;
        maximum = actor->automaticRepresentationCount - 1;
        if (maximum != -1) {
            model = actor_get_override_or_base_representation_model(actor);
            delta = view->position.x - actor->x_position;
            distance = delta * delta;
            delta = view->position.y - actor->y_position;
            delta *= delta;
            distance += delta;
            delta = view->position.z - actor->z_position;
            delta *= delta;
            distance += delta;
            if (distance < ranges[0] * ranges[0]) {
                selected = 0;
            } else if (distance < ranges[1] * ranges[1]) {
                selected = 1;
            } else if (distance < ranges[2] * ranges[2]) {
                selected = 2;
            } else if (distance < ranges[3] * ranges[3]) {
                selected = 3;
            } else {
                selected = 4;
            }
            if (selected >= 2 && actor->xz_velocity < 3.0f) {
                selected--;
            }
            if (model != 0) {
                if (model == 0x5A && selected == 0) {
                    selected = 1;
                }
            } else if (gMultiplayer != 0) {
                selected = 1;
            }
            if (gCutsceneState[0] == 1) {
                selected = 0;
            }
            if (maximum < selected) {
                selected = maximum;
                if (maximum < 0) {
                    selected = 0;
                }
            }
            if (selected != -1 && selected != actor->representationIndex) {
                modelId = actor->representationModels[selected];
                actor_assign_model(arg0, modelId, 0);
                actor->representationIndex = selected;
            }
        }
    }
}

void actor_update_distance_representation(s32, s16, s32);
void actor_get_draw_rgb(s32, void *);
void actor_set_fog_alpha(Actor *, s32 *, s32);
void *actor_draw_model(Game58F80Command *, s32, void *, s32, s32, s32 *, s32, s32);
u8 actor_get_override_or_last_automatic_model(void *, s32 *);

s32 actor_draw(s32 gdl, s32 arg1, s32 viewport, s32 arg3, s32 arg4) {
    s32 selected;
    s32 opacity;
    s32 color[4];
    s32 mask;
    s32 model;
    s32 original;
    s32 exceeded;

    original = gdl;
    if (gCutsceneActorsOnly != 0 && gCutsceneDrawAllActors[0] == 0 &&
        cutscene_controls_actor((&gActors[arg1])) == 0) {
        return gdl;
    }
    mask = 1 << viewport;
    if (mask == (gActors[arg1].hiddenViews & mask)) {
        return gdl;
    }
    if (actor_get_view_opacity((&gActors[arg1]), viewport) == 0) {
        return gdl;
    }
    if (gActors[arg1].jointMatrices == 0) {
        return gdl;
    }
    if (arg3 != 4 && arg3 != 5 && arg3 != 3) {
        actor_update_distance_representation(arg1, viewport, arg3);
        selected = gActors[arg1].representationIndex;
    } else {
        actor_get_override_or_last_automatic_model((&gActors[arg1]), &selected);
    }
    actor_get_draw_rgb(arg1, color);
    if (gSceneHeader->fogEnd != 0) {
        actor_set_fog_alpha((&gActors[arg1]), color, viewport);
    } else {
        color[3] = 0xFF;
    }
    opacity = actor_get_view_opacity((&gActors[arg1]), viewport);
    if (opacity < 0xFF && gActors[arg1].camera != NULL && gActors[arg1].camera->movementMode == 0x100 &&
        viewport != gActors[arg1].playerIndex) {
        opacity = 0xFF;
    }
    if (arg3 == 4) {
        opacity = (opacity * gActorMotionTrailAlpha) >> 8;
        model = gActorMotionTrailMatrices;
    } else {
        model = (s32)gActors[arg1].jointMatrices;
    }
    gdl = (s32)actor_draw_model((void *)gdl, arg1, (void *)viewport, model, opacity, color, arg3, arg4);
    exceeded = (gDisplayListLimit < (Gfx *)gdl - gDisplayLists[gFrameBufferIndex]) ? 1 : 0;
    if (exceeded) {
        return original;
    }
    return gdl;
}

void actor_get_tint(Actor *, s32 *, s32 *, s32 *, s32 *);

void actor_get_draw_colors(Actor *actor, s32 viewport, s32 arg2, s32 *color, s32 *primR, s32 *primG, s32 *primB,
                           s32 *envR, s32 *envG, s32 *envB, s32 *fogR, s32 *fogG, s32 *fogB, s32 *fogA) {
    u8 *first;
    u8 *second;

    first = gViewPrimitiveColors[viewport];
    *primR = first[0];
    second = gViewEnvironmentColors[viewport];
    *primG = first[1];
    *primB = first[2];
    *envR = second[0];
    *envG = second[1];
    *envB = second[2];
    *fogR = 0;
    *fogG = 0;
    *fogB = 0;
    *fogA = color[3];
    if (actor->tintMode != 0) {
        actor_get_tint(actor, fogR, fogG, fogB, fogA);
    }
}
/* Semantic role: actor_emit_model_display_lists.
 * Prepares the selected actor model and emits parts not suppressed by +0x94.
 * Mode 3 uses the secondary table; other modes use the primary table.
 * Also performs render-state setup and actor/model usage updates.
 * See docs/evidence/assets/naming/actor_model_display_list_semantics.md.
 */
#define SHL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
s32 actor_prepare_representation_model(void *, s32, s32, s32);
void *actor_set_texture_segments(Game58F80Command *, s32);
void *actor_emit_tile_sizes(Game58F80Command *, s32);
void model_refresh_release_timer(void *);
s32 attachment_draw_for_actor(s32, void *, s32, s32);
struct Game18A8F0LightOutput;
Gfx *lights_draw_nearest(Gfx *, s32, s32, s32, s32, u32, struct Game18A8F0LightOutput *, s32,
                   Ambient *, u8 *, s32, u8 *, s32, PointLight **);
void guMtxIdent(void *);

void *actor_draw_model(Game58F80Command *dl, s32 arg1, void *viewport, s32 arg3, s32 arg4, s32 *arg5, s32 arg6, s32 arg7) {
    Actor *actor;
    s32 i;
    s32 lod;
    s32 model;
    s32 mode;
    s32 enabled;
    s32 flags;
    s32 fogMode;
    s32 kind;
    s32 primR, primG, primB;
    s32 envR, envG, envB;
    s32 fogR, fogG, fogB, fogA;
    s32 view;

    actor = &gActors[arg1];
    model = actor->id;
    if ((arg6 == 3) || (arg6 == 4) || (arg6 == 5)) {
        model = actor_get_override_or_last_automatic_model(actor, &lod);
    } else {
        lod = actor->representationIndex;
    }
    if (actor_prepare_representation_model(actor, model, lod, (arg6 == 3) ? 0 : 1) != 0) {
        return dl;
    }
    view = gFrameBufferIndex;
    if (actor->representationVertices[lod][view] == NULL) {
        return dl;
    }
    if (arg7 != 0) {
        { Game58F80Command *g = dl++; g->first = 0xDE000000; g->second = (u32)gActorDrawSetupDL; }
    } else {
        { Game58F80Command *g = dl++; g->first = 0xE7000000; g->second = 0; }
    }
    dl = actor_emit_tile_sizes(actor_set_texture_segments(dl, arg1), arg1);
    { Game58F80Command *g = dl++; g->first = 0xDB06000C; g->second = arg3; }
    { Game58F80Command *g = dl++; g->first = 0xDB060004; g->second =
        (s32)actor->representationVertices[lod][view] - 0x38; }
    actor_get_draw_colors(actor, (s32)viewport, arg4, arg5, &primR, &primG, &primB, &envR, &envG, &envB, &fogR,
                          &fogG, &fogB, &fogA);
    if (arg6 == 5) {
        { Game58F80Command *g = dl++; g->first = 0xDB060020; g->second = (u32)gActorNoDepthRenderLists; }
    } else if (arg6 == 3) {
        { Game58F80Command *g = dl++; g->first = 0xDB060020; g->second = (u32)gActorNoDepthRenderLists; }
    } else if (arg4 < 0xFF) {
        { Game58F80Command *g = dl++; g->first = 0xDB060020; g->second = (u32)gActorFadedRenderLists; }
    } else {
        { Game58F80Command *g = dl++; g->first = 0xDB060020; g->second = (u32)gActorFullAlphaRenderLists; }
    }
    { Game58F80Command *g = dl++; g->first = 0xD9FFF9FF; g->second = 0; }
    if (arg6 == 0) {
        { Game58F80Command *g = dl++; g->first = 0xD9FFFFFF; g->second = 0x200; }
    } else {
        { Game58F80Command *g = dl++; g->first = 0xD9FFFFFF; g->second = 0x400; }
    }
    enabled = 1;
    fogMode = gSceneHeader->fogEnd;
    kind = actor->drawFlags & 0xC;
    if (kind == 0xC) {
        { Game58F80Command *g = dl++; g->first = 0xD9FFFFFF; g->second = 0x20000; }
        { Game58F80Command *g = dl++; g->first = 0xD9BFFFFF; g->second = 0; }
    } else if (kind != 8) {
        { Game58F80Command *g = dl++; g->first = 0xD9BDFFFF; g->second = 0; }
        enabled = 0;
    } else if (gAmbientLightChanged != 0) {
        { Game58F80Command *g = dl++; g->first = 0xD9FFFFFF; g->second = 0x420000; }
    } else {
        { Game58F80Command *g = dl++; g->first = 0xD9BDFFFF; g->second = 0; }
        enabled = 0;
    }
    if (arg6 == 3) {
        { Game58F80Command *g = dl++; g->first = 0xD9BDFFFF; g->second = 0; }
        enabled = 0;
    }
    if (enabled) {
        flags = (actor->unk_2FE == 0) ? 0xA : 2;
        if (gStrobeLightCount != 0) {
            flags |= 8;
        }
        dl = (Game58F80Command *)lights_draw_nearest((Gfx *)dl, (s32)viewport, (s32)actor->x_position,
            (s32)actor->y_position, (s32)actor->z_position, actor->groundMaterial,
            actor->viewLights[(s32)viewport], actor->lightCounts[0], (Ambient *)actor->ambientLight + gFrameBufferIndex,
            &actor->lightCounts[1], 2, actor->ambientColor, flags, gLevelLights);
    }
    mode = -1;
    for (i = 0; i < gModelDisplayListCounts[model]; i++) {
        if (!(actor->hiddenParts & (1 << i))) {
            if (!(actor->pad98 & (1 << i))) {
                if (mode != 0) {
                    { Game58F80Command *g = dl++; g->first = 0xE7000000; g->second = 0; }
                    mode = 0;
                    if (fogMode == 0) {
                        { Game58F80Command *g = dl++; g->first = 0xF8000000; g->second = (SHL(fogR, 24, 8) | SHL(fogG, 16, 8) | SHL(fogB, 8, 8) | SHL(fogA, 0, 8)); }
                    } else {
                        { Game58F80Command *g = dl++; g->first = 0xF8000000; g->second = (SHL(gFogColor[0], 24, 8) | SHL(gFogColor[1], 16, 8) | SHL(gFogColor[2], 8, 8) | SHL(fogA, 0, 8)); }
                    }
                    { Game58F80Command *g = dl++; g->first = 0xFA00F200; g->second = (SHL(primR, 24, 8) | SHL(primG, 16, 8) | SHL(primB, 8, 8) | SHL(0, 0, 8)); }
                    { Game58F80Command *g = dl++; g->first = 0xFB000000; g->second = (SHL(envR, 24, 8) | SHL(envG, 16, 8) | SHL(envB, 8, 8) | SHL(arg4, 0, 8)); }
                }
            } else if (mode != 1) {
                { Game58F80Command *g = dl++; g->first = 0xE7000000; g->second = 0; }
                { Game58F80Command *g = dl++; g->first = 0xF8000000; g->second = 0xFF; }
                { Game58F80Command *g = dl++; g->first = 0xFA00F200; g->second = 0; }
                { Game58F80Command *g = dl++; g->first = 0xFB000000; g->second = 0xFF; }
                mode = 1;
            }
            if (arg6 == 3) {
                if (gModelAltDisplayLists[model] != 0) {
                    { Game58F80Command *g = dl++; g->first = 0xDE000000; g->second = (u32)gModelAltDisplayLists[model][i]; }
                    continue;
                }
            } else {
                guMtxIdent(gActorModelIdentityMatrix);
                { Game58F80Command *g = dl++; g->first = 0xDA380003; g->second = (u32)gActorModelIdentityPhysical; }
                { Game58F80Command *g = dl++; g->first = 0xDE000000; g->second = (u32)gModelDisplayLists[model][i]; }
            }
        }
    }
    model_refresh_release_timer(actor);
    actor->unk_2FE = 1;
    if (arg6 == 0) {
        dl = (Game58F80Command *)attachment_draw_for_actor((s32)dl, actor, (s32)viewport, 1);
    }
    if (arg7 != 0) {
        { Game58F80Command *g = dl++; g->first = 0xDE000000; g->second = (u32)gActorDrawCleanupDL; }
    }
    if (arg6 == 0) {
        { Game58F80Command *g = dl++; g->first = 0xD9FFFDFF; g->second = 0x400; }
    }
    return dl;
}
void actor_get_draw_rgb(s32 actorIndex, void *color) {
    s32 *c = color;
    u8 *p = (u8 *)&gActors[actorIndex];

    if ((p[0x66] & 0xC) == 4) {
        c[0] = (p[0x1E0] + p[0x1DD]) / 2;
        c[1] = (p[0x1E1] + p[0x1DE]) / 2;
        c[2] = (p[0x1E2] + p[0x1DF]) / 2;
        c[0] = 0xFF - c[0];
        c[1] = 0xFF - c[1];
        c[2] = 0xFF - c[2];
        return;
    }
    c[2] = 0xFF;
    c[1] = 0xFF;
    c[0] = 0xFF;
}
void matrix_transform_point_w(void *, f32, f32, f32, f32 *, f32 *, f32 *, f32 *);

void actor_set_fog_alpha(Actor *actor, s32 *color, s32 viewport) {
    f32 fogStartInverseW;
    f32 fogEndInverseW;
    f32 step;
    f32 inverseFar;
    f32 inverseNear;
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    f32 amount;

    if (gFarPlane != 0.0f) {
        inverseFar = 1.0f / gFarPlane;
    } else {
        inverseFar = 0.001f;
    }
    if (gNearPlane != 0.0f) {
        inverseNear = 1.0f / gNearPlane;
    } else {
        inverseNear = 0.001f;
    }
    step = (inverseFar - inverseNear) * 0.001f;
    fogEndInverseW = (f32)(u32)gFogEnd * step + inverseNear;
    fogStartInverseW = (f32)(u32)gFogStart * step + inverseNear;
    matrix_transform_point_w(gViewCombinedMatrices + (viewport << 6), actor->x_position,
                 actor->y_position, actor->z_position, &x, &y, &z, &w);
    w = (w != 0.0f) ? 1.0f / w : 0.001f;
    if (w < 0) {
        amount = 0;
    } else if (w >= fogStartInverseW) {
        amount = 0;
    } else if (w <= fogEndInverseW) {
        amount = 1.0f;
    } else {
        amount = (w - fogStartInverseW) / (fogEndInverseW - fogStartInverseW);
    }
    color[3] = (1.0f - amount) * 255.0f;
}

void rom_read(s32, s32, s32, s32);
void rom_read_direct(s32, s32, s32);

typedef struct AnimationFrameDescriptor {
    u8 unk_00[5];
    u8 frameStride;
    u8 unk_06[2];
    u8 frameIntervalMinusOne;
    u8 unk_09[0x1C7];
} AnimationFrameDescriptor;

typedef struct AnimationFrameTracks {
    u8 unk_00[8];
    f32 animationTime[2];
    f32 animationSpeed[2];
    f32 duration[2];
    u8 unk_20[8];
    s32 frameRom[2];
    s32 frameData[2];
    u8 nextFrameOffset[2];
    u8 unk_3A[2];
    s16 blendRemaining;
    u8 unk_3E[2];
    AnimationFrameDescriptor descriptors[2];
} AnimationFrameTracks;

void animation_read_frame_data(AnimationFrameTracks *model, Actor *actor, s32 output) {
    s32 index;
    s32 wrap;
    u32 frameStride;
    u32 length;
    s32 frame;
    s32 source;
    u8 offset;
    s32 passes;

    passes = 1;
    if (actor != NULL) {
        if (actor->animationId.uh == 0xFFFF) {
            actor_reset_animation(actor);
        }
        model = (struct AnimationFrameTracks *)actor->animation;
    }
    if (model == NULL) {
        return;
    }
    if (model->blendRemaining > 0) {
        passes = 2;
    }
    for (index = 0; index < passes; index++) {
        frameStride = model->descriptors[index].frameStride;
        wrap = 0;
        if (frameStride == 0) {
            model->nextFrameOffset[index] = 0;
            continue;
        }
        if (model->frameRom[index] != 0) {
            f32 position;
            f32 limit;
            s32 frameInterval;

            position = model->animationTime[index];
            limit = model->duration[index];
            frame = position;
            if (limit <= (f32)frame) {
                frame = limit - 1.0f;
            }
            frameInterval = model->descriptors[index].frameIntervalMinusOne + 1;
            if (frameInterval >= 2) {
                if (limit - 1.0f <= (f32)frame) {
                    frame = (limit - 1.0f + (f32)(frameInterval - 1)) / (f32)frameInterval;
                } else {
                    frame /= frameInterval;
                }
            }
            source = model->frameRom[index] + frameStride * frame;
            offset = source & 3;
            source -= offset;
            if (limit <= position + 1) {
                wrap = 1;
                length = frameStride;
            } else {
                length = frameStride * 2;
                model->nextFrameOffset[index] = frameStride;
            }
            length += offset;
            output += 15;
            output = (u32)output >> 4;
            output <<= 4;
            model->frameData[index] = offset + output;
            if (length < 200) {
                rom_read_direct(source, output, length);
            } else {
                rom_read(source, output, (length + 15) & ~15, 1);
            }
            output += length;
            if (wrap) {
                source = model->frameRom[index];
                output += 15;
                output = (u32)output >> 4;
                output <<= 4;
                offset = source & 1;
                source -= offset;
                length = offset + frameStride;
                if (length < 200) {
                    rom_read_direct(source, output, length);
                } else {
                    rom_read(source, output, (length + 15) & ~15, 1);
                }
                model->nextFrameOffset[index] = output + offset - model->frameData[index];
                output += length;
            }
        }
    }
}

s32 model_get_joint_count(s32 arg0) {
    switch (arg0) {
        case 0x3B:
        case 0x75:
        case 0x82:
        case 0x88:
        case 0x90:
        case 0x96:
        case 0x98:
        case 0x9C:
        case 0x9D:
        case 0x9F:
        case 0xA0:
        case 0xB1:
        case 0xB2:
        case 0xB4:
            return gModelJointCounts[arg0] - 4;
        default:
            return gModelJointCounts[arg0];
    }
}

s32 model_load_bank01_resources(s32, s32, void *, s32, s32);
s32 actor_allocate_animation(u8 *, s32, s32, f32);
void actor_build_joint_commands(GameCommand *, s32);
void animation_build_matrices(s32 *, s32, void *, s32, s32, s16 *, s32, s32);

void actor_build_joint_matrices(f32 *rootMatrix, s32 actorIndex) {
    GameCommand commands[21];
    s32 model;
    u8 *handlerNumbers;
    s16 height;
    s32 size;

    model = gActors[actorIndex].id;
    handlerNumbers = NULL;
    if (gModelVertices[model] == 0) {
        // RULE-EXCEPTION: once-used copy, this block-scoped local is the scheduling boundary before 0x1502DBF4..0x1502DBFC (lbu $t4, lw $a2, or $a0); passing the field directly scores 739
        void *node;

        node = gActors[actorIndex].spawnRecord;
        if (model_load_bank01_resources(model, 0, node, 1, gActors[actorIndex].unk_AC) != 0) {
            gActors[actorIndex].jointMatrices = 0;
            return;
        }
        if (gModelVertices[model] == 0) {
            gActors[actorIndex].jointMatrices = 0;
            return;
        }
    }
    if (gActors[actorIndex].animation == NULL && actor_allocate_animation((u8 *)&gActors[actorIndex], 0, 0,
        1.0f) != 0) {
        return;
    }
    if (gModelJointCounts[model] >= 2 && gActors[actorIndex].animation == NULL) {
        return;
    }
    size = model_get_joint_count(model);
    if ((u32)(gActorMatrixCount << 6) < (s32)(gActorMatrixNext + size) - gActorMatrixBufferStart) {
        gActors[actorIndex].jointMatrices = 0;
        return;
    }
    model_refresh_release_timer(&gActors[actorIndex]);
    gActors[actorIndex].jointMatrices = gActorMatrixNext;
    // RULE-EXCEPTION: block, the boundary keeps the jointMatrices store at 0x1502DCF4 before the reload at 0x1502DCF8; both buffers at function scope score 1260. The ROM does not fix where the block ends: closing it at the end of the function also scores 0
    {
        u8 output[0x320];
        u8 jointHandlers[0x44];

        if (gModelDescriptors[model]->jointTable != 0) {
            const u8 *pair;
            s32 matrixSlot;

            gActorLookSlot = 0;
            bzero(jointHandlers, gModelJointCounts[model]);
            pair = gJointHandlerLists[gModelDescriptors[model]->jointTable - 1];
            while (*pair != 0xFF) {
                matrixSlot = *pair++;
                jointHandlers[matrixSlot] = *pair++;
            }
            handlerNumbers = jointHandlers;
        }
        actor_build_joint_commands(commands, actorIndex);
        animation_read_frame_data(NULL, &gActors[actorIndex], (s32)output);
        if (gCutsceneState[0] != 1) {
            height = gActors[actorIndex].rootOffsetY * gActors[actorIndex].y_scale;
        } else {
            height = 0;
        }
        animation_build_matrices((s32 *)&gActorMatrixNext, (s32)rootMatrix,
                                 (struct AnimationFrameTracks *)gActors[actorIndex].animation,
                                 gModelJoints[model], size,
                                 &commands[0].opcode, (s32)handlerNumbers, height);
    }
    gActors[actorIndex].modAngle = gAnimationFirstSlotYaw;
    if (gAnimationClipTravel != 0) {
        f32 phase;

        phase = gAnimationRootTravel1024 / 32768.0f;
        if (gActors[actorIndex].motionFlags & 4) {
            gActors[actorIndex].unk_1F8 -= gAnimationClipTravel * 0.03125f;
        }
        gActors[actorIndex].unk1F4 = phase - gActors[actorIndex].unk_1F8;
        gActors[actorIndex].unk_1F8 = phase;
        if (gActors[actorIndex].motionFlags & 2) {
            gActors[actorIndex].motionFlags &= ~3;
            gActors[actorIndex].unk1F4 = gActors[actorIndex].xz_velocity;
        } else {
            gActors[actorIndex].motionFlags |= 1;
        }
        if (gActors[actorIndex].animationRateControl & 0x40) {
            f32 speed;
            AnimationFrameTracks *anim;

            anim = (struct AnimationFrameTracks *)gActors[actorIndex].animation;
            // RULE-EXCEPTION: reuse, every step sums into $fv0 (0x1502DEF0..0x1502DF00) and the frame has no home for a second f32; a separate ratio local gives frame 0x428 and scores 214
            speed = gAnimationClipTravel * 0.03125f;
            speed = gActors[actorIndex].xz_scale * speed;
            speed /= anim->duration[0];
            speed = gActors[actorIndex].xz_velocity / speed;
            anim->animationSpeed[0] = speed * 0.5f;
        }
    }
    gActorMatricesUsed += size;
}


f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void *actor_find_child(void *, s32);
void matrix_set_scaled_rotation(f32 *, f32, f32, f32, f32, f32, f32);
void bcopy(void *, void *, s32);
void actor_build_joint_matrices(f32 *, s32);

void actor_build_pose(s32 actorIndex, s32 rootOnly) {
    f32 mtx[4][4];
    f32 (*pose)[4][4];
    f32 scale;
    f32 len;
    s32 i;
    s32 j;
    s32 max;
    s32 visible;
    Actor *owner;
    Actor *child;
    Actor *actor;

    actor = (&gActors[actorIndex]);
    if (actor->xz_scale == 0.0f) {
        actor->xz_scale = 0.1f;
        actor->targetXzScale = 0.1f;
    }
    if (actor->y_scale == 0.0f) {
        actor->y_scale = 0.1f;
        actor->targetYScale = 0.1f;
    }
    visible = ((actor->drawFlags & 0x20) == 0x20) ? 0 : 1;
    if (actor->extension != NULL && actor->extension->firstPersonView != 0) {
        visible = 0;
    }
    if ((1 << actorIndex) & gActorPlatformMask) {
        visible = 0;
    }
    if (actor->id == 0x8A) {
        child = actor_find_child(actor, 0);
        if (child != NULL && child->extension != NULL && child->extension->firstPersonView != 0) {
            visible = 0;
        }
    }
    if (visible != 0) {
        if ((actor->hiddenViews & 0xF) == 0xF) {
            return;
        }
        max = 0;
        for (i = 0; i <= gViewCurrent; i++) {
            s32 level = actor_get_view_opacity(actor, i);
            if (max < level) {
                max = level;
            }
        }
        if (max == 0) {
            return;
        }
    }
    gDebugActorIndex = actorIndex;
    if (actor->parentIndexPlusOne != 0 && !(actor->unk101 & 0x10)) {
        s32 index;
        index = actor->parentIndexPlusOne - 1;
        pose = gActors[index].jointMatrices;
        if (pose == NULL) {
            return;
        }
        pose += actor->parentJoint;
        if (!(actor->unk101 & 4)) {
            for (i = 0; i < 3; i++) {
                if (i == 1) {
                    scale = actor->y_scale;
                } else {
                    scale = actor->xz_scale;
                }
                for (j = 0; j < 3; j++) {
                    mtx[i][j] = (*pose)[i][j] * scale;
                }
                mtx[i][3] = 0.0f;
                mtx[3][i] = (*pose)[3][i];
            }
            mtx[3][3] = 1.0f;
        } else {
            for (i = 0; i < 3; i++) {
                len = sqrtf((*pose)[i][0] * (*pose)[i][0] + (*pose)[i][1] * (*pose)[i][1] + (*pose)[i][2] * (*pose)[i][2]);
                if (i == 1) {
                    scale = actor->y_scale / len;
                } else {
                    scale = actor->xz_scale / len;
                }
                for (j = 0; j < 3; j++) {
                    mtx[i][j] = (*pose)[i][j] * scale;
                }
                mtx[i][3] = 0.0f;
                mtx[3][i] = (*pose)[3][i];
            }
            mtx[3][3] = 1.0f;
        }
    } else {
        matrix_set_scaled_rotation(mtx[0], actor->pitch, actor->yaw, actor->roll,
                      actor->xz_scale, actor->y_scale, actor->xz_scale);
        if (actor->unk101 & 0x10) {
            pose = gActors[actor->parentIndexPlusOne - 1].jointMatrices;
            owner = (&gActors[actor->parentIndexPlusOne - 1]);
            if (pose == NULL) {
                mtx[3][0] = 0;
                mtx[3][1] = 0;
                mtx[3][2] = 0;
            } else {
                pose += actor->parentJoint;
                mtx[3][0] = (*pose)[3][0];
                mtx[3][1] = (*pose)[3][1];
                mtx[3][2] = (*pose)[3][2];
            }
        } else {
            owner = actor;
            mtx[3][0] = actor->x_position;
            mtx[3][1] = actor->y_position + actor->y_scale * actor->modelOffsetY;
            mtx[3][2] = actor->z_position;
        }
        if (owner->animation != NULL && ((AnimationFrameTracks *)owner->animation)->frameRom[0] == 0) {
            mtx[3][1] += owner->rootOffsetY;
        }
    }
    if (rootOnly != 0) {
        gActors[actorIndex].jointMatrices = gActorMatrixNext;
        bcopy(mtx, gActors[actorIndex].jointMatrices, 0x40);
        gActorMatrixNext++;
        gActorMatricesUsed++;
    } else {
        actor_build_joint_matrices(mtx[0], actorIndex);
    }
}

void actor_matrices_to_fixed(void) {
    if ((u16)gActorMatricesUsed != 0) {
        matrix_array_to_fixed(gActorMatrices[gFrameBufferIndex], (u16)gActorMatricesUsed);
    }
    gActorMatricesFixed = 1;
}

void actor_visibility_distance_noop(s32, s32);
s32 view_test_box(void *, void *, f32, f32, f32, f32, f32, f32);
s32 visibility_cull_actor(void *, s32, s32);
void actor_fade(Actor *, u8, u8, u8, u8);

void actor_update_visibility(s32 arg0) {
    Actor *actor;
    s32 i;
    s32 bit;
    s32 max;
    f32 width;
    f32 offset;
    f32 limit;
    f32 base;
    ModelDescriptor **slot;
    u16 minDrawDistance;
    s32 failed;
    s32 dist;
    s32 range;
    s32 state;
    s32 prev;
    s32 type;
    u8 *viewport;

    bit = 1;
    actor = &gActors[arg0];
    type = actor->id;
    if (actor->drawType == 7) {
        actor->hiddenViews &= ~0xF;
        return;
    }
    prev = actor->hiddenViews;
    actor->hiddenViews |= 0xF;
    if (gCutsceneActorsOnly != 0 && gCutsceneDrawAllActors[0] == 0 && cutscene_controls_actor(actor) == 0) {
        return;
    }
    if (actor->playerIndex != 0xFF && !(gPlayerMask & (1 << actor->playerIndex))) {
        return;
    }
    if ((actor->unk101 & 1) == 1) {
        return;
    }
    if (actor->opacity == 0) {
        return;
    }
    if (actor->parentIndexPlusOne != 0) {
        actor->hiddenViews = gActors[actor->parentIndexPlusOne - 1].hiddenViews;
        return;
    }
    slot = &gModelDescriptors[type];
    width = (f32)(*slot)->radius * actor->xz_scale;
    offset = (f32)(*slot)->radius * actor->y_scale;
    limit = (f32)((*slot)->height + actor->rootOffsetY) * actor->y_scale;
    actor->scaledRadius = width;
    range = actor->drawDistance;
    if (gCutsceneState[0] == 1 && gCutsceneUseActorDrawDistance[0] == 0) {
        range = 0;
    }
    max = 0;
    if (actor->unk101 & 0x80) {
        base = 0.0f;
    } else {
        minDrawDistance = (*slot)->minDrawDistance;
        if (minDrawDistance == 0) {
            base = actor->collisionRadius;
        } else if (minDrawDistance == 1) {
            base = 0.0f;
        } else {
            base = minDrawDistance * actor->xz_scale;
        }
    }
    for (i = 0; i <= gViewLastIndex; i++) {
        GameRenderView *view;
        s32 reach;
        view = &gViews[i];
        viewport = &gViewMatricesFloat[i * 0x40];
        failed = 0;
        if (gCameras[i].actorExtension->firstPersonView != 0) {
            reach = 100000;
        } else {
            reach = range;
        }
        dist = view_test_box(view, viewport, actor->x_position, actor->y_position + limit, actor->z_position, width, offset, 20000.0f);
        if (dist == 0) {
            failed = 1;
        } else {
            if (dist < 0) {
                dist = -dist;
            }
            if (max < dist) {
                max = dist;
            }
            if ((actor->drawFlags & 0x80) != 0x80 && dist <= base && gCutsceneState[0] != 1) {
                failed = 1;
            }
        }
        if (failed == 0) {
            if (reach != 0 && i != arg0) {
                if (reach < dist) {
                    state = 8;
                } else {
                    state = 9;
                }
                actor_fade(actor, state, 0, 0, i);
            } else {
                actor->viewFadeFlags |= (1 << i) << 4;
                actor_fade(actor, 9, 0, 0, i);
                state = -1;
            }
            if ((actor->noShoveFlags & 0x800000) && state != 8 && gCutsceneState[0] != 1) {
                if (visibility_cull_actor(actor, i, prev) != 0) {
                    failed = 1;
                }
            }
        } else {
            state = 10;
        }
        if (state != -1) {
            actor_fade(actor, state, 1, 0, i);
        }
        if (failed == 0) {
            actor->hiddenViews &= ~bit;
        }
        if (actor_get_view_opacity(actor, i) == 0) {
            actor->hiddenViews |= bit;
        }
        bit <<= 1;
    }
    actor_visibility_distance_noop((s32)actor, max);
    if (actor->camera != NULL && (actor->camera->movementMode == 0x10000 || actor->extension->firstPersonView != 0)) {
        actor->hiddenViews |= 1 << arg0;
    }
    if (gCutsceneState[0] != 1) {
        if (actor->forcedHiddenViews != 0) {
            actor->hiddenViews |= actor->forcedHiddenViews;
        }
    }
}
void actor_visibility_distance_noop(s32 actor, s32 maxDistance) {
}
void actor_start_pulsing_tint(Actor *actor, s32 red, s32 green, s32 blue, s32 alpha, s32 phaseStep) {
    actor->tintMode = 4;
    actor->tintParam0 = 0;
    actor->tintParam1 = phaseStep;
    actor->tintData.w = (alpha << 0x18) | (red << 0x10) | (green << 8) | blue;
    actor->tintParam2 = 0xFF;
}
void actor_end_pulsing_tint(Actor *actor) {
    actor->tintMode = 5;
}
void actor_start_decreasing_black_tint(Actor *actor, s32 step) {
    actor->tintMode = 2;
    actor->tintParam0 = 0xFF;
    actor->tintParam1 = step;
}
void actor_start_increasing_black_tint(Actor *actor, s32 step) {
    actor->tintMode = 3;
    actor->tintParam0 = 0xFF;
    actor->tintParam1 = step;
}
void actor_request_tint(Actor *actor, s32 red, s32 green, s32 blue, s32 alpha, s32 startFull, s32 step) {
    u8 previousMode;

    previousMode = actor->tintMode;
    if ((previousMode != 6) && (previousMode != 7)) {
        if (startFull != 0) {
            actor->tintParam0 = 0xFF;
        } else {
            actor->tintParam0 = 0;
        }
        actor->tintData.w = (s32) ((alpha << 0x18) | (red << 0x10) | (green << 8) | blue);
        actor->tintParam1 = (s8) step;
    }
    actor->tintMode = 6U;
}

void actor_update_tint(Actor *actor) {
    switch (actor->tintMode) {
    case 2:
    case 3: {
        s32 lo = actor->tintParam1 * gFrameTicks;
        u8 v1 = actor->tintParam0;

        if (lo < (s32) v1) {
            actor->tintParam0 = (u8) (v1 - lo);
        } else {
            actor->tintParam0 = 0U;
        }
    }
        break;
    case 5: {
        s32 t1 = gFrameTicks * 0xA;
        u8 v1 = actor->tintParam2;

        if (t1 < (s32) v1) {
            actor->tintParam2 = (u8) (v1 - t1);
        } else {
            actor->tintMode = 0U;
        }
    }
        /* fallthrough */
    case 4:
        actor->tintParam0 += actor->tintParam1 * gFrameTicks;
        break;
    case 6: {
        s32 lo = actor->tintParam1 * gFrameTicks;
        u8 v1 = actor->tintParam0;

        if ((s32) v1 < (0xFF - lo)) {
            actor->tintParam0 = (u8) (v1 + lo);
        } else {
            actor->tintParam0 = 0xFFU;
        }
        actor->tintMode = 7U;
    }
        break;
    case 7: {
        s32 lo = actor->tintParam1 * gFrameTicks;
        u8 v1 = actor->tintParam0;

        if (lo < (s32) v1) {
            actor->tintParam0 = (u8) (v1 - lo);
        } else {
            actor->tintMode = 0U;
        }
    }
        break;
    }
}
f32 cosf(f32);

void actor_get_tint(Actor *actor, s32 *red, s32 *green, s32 *blue, s32 *outAlpha) {
    f32 value;
    u32 packed;

    switch (actor->tintMode) {
    case 1:
        *red = actor->tintParam0;
        *green = actor->tintParam1;
        *blue = actor->tintParam2;
        packed = actor->tintData.w;
        if (packed >= 0x100U) {
            value = *(f32 *)packed;
            value = value < 0.0f ? 0.0f : (value > 255.0f ? 255.0f : value);
            *outAlpha = (s32)(value * 2.55f);
            return;
        }
        *outAlpha = packed;
        return;
    case 2:
    case 3:
        *red = 0;
        *green = 0;
        *blue = 0;
        *outAlpha = actor->tintParam0;
        if (actor->tintMode == 3) {
            *outAlpha = 0xFF - *outAlpha;
        }
        return;
    case 4:
    case 5: {
        s32 alpha;

        alpha = (actor->tintData.w >> 24) & 0xFF;
        *red = (actor->tintData.w >> 16) & 0xFF;
        *green = (actor->tintData.w >> 8) & 0xFF;
        *blue = actor->tintData.w & 0xFF;
        value = cosf((f32)(u32)actor->tintParam0 * 0.024543693f);
        *outAlpha = (s32)((f32)alpha + (64.0f * ((value + 1.0f) * 0.5f)));
        *outAlpha += ((0xFF - *outAlpha) * (0xFF - actor->tintParam2)) >> 8;
    } break;
    case 6:
    case 7: {
        s32 alpha;

        alpha = (actor->tintData.w >> 24) & 0xFF;
        *red = (actor->tintData.w >> 16) & 0xFF;
        *green = (actor->tintData.w >> 8) & 0xFF;
        *blue = actor->tintData.w & 0xFF;
        *outAlpha = 0xFF - ((actor->tintParam0 * alpha) >> 8);
    } break;
    }
}

s32 actor_get_blink_step(s32 actorIndex, s32 channel) {
    s32 control = gActorBlinkControl[(actorIndex * 0x32C) + channel];
    s32 step;
    if (control >= 2) {
        if (control >= 4) {
            step = 2;
        } else {
            step = control - 2;
        }
    } else {
        step = control;
    }
    return step;
}
void actor_update_lady_cog_eye_parts(Actor *);

void actor_update_blink_codes(s32 actorIndex) {
    u8 state;
    s32 i;

    for (i = 0; i != 2; i++) {
        if (gActors[actorIndex].blinkCode[i] >= 10) {
            continue;
        }
        state = actor_get_blink_step(actorIndex, i);
        if (state == 0) {
            if (gActors[actorIndex].blinkCode[i] > 0) {
                gActors[actorIndex].blinkCode[i]--;
            }
        } else if (state == 1) {
            if (gActors[actorIndex].blinkCode[i] < 2) {
                gActors[actorIndex].blinkCode[i]++;
            }
        } else {
            gActors[actorIndex].blinkCode[i] = 1;
        }
    }
    actor_update_lady_cog_eye_parts(&gActors[actorIndex]);
}
typedef struct Game58F80TileCommand {
    u32 word0;
    u32 word1;
} Game58F80TileCommand;

ModelExpression *actor_get_expression_record(Actor *, s32);

void *actor_set_texture_segments(Game58F80Command *dl, s32 actorIndex) {
    ModelTexture *tiles;
    u8 selected[2];
    Actor *actor;
    ModelExpression *record;
    u8 kind;
    s32 index;

    actor = &gActors[actorIndex];
    kind = actor->id;
    record = NULL;
    for (index = 0; index != 2; index++) {
        s32 values[2];
        u8 selection = actor->blinkCode[index];

        if (selection >= 10) {
            selected[index] = selection - 10;
        } else {
            selected[index] = gModelDescriptors[kind]->choices[index][selection];
            if (actor->expression && !record) {
                record = actor_get_expression_record(actor, actor->expression);
            }
            if (record) {
                values[0] = record->blinkCode[0];
                values[1] = record->blinkCode[1];
                if (record) {
                    if (values[index] != gModelDescriptors[kind]->choices[index][2]) {
                        if (!actor->blinkCode[index]) {
                            selected[index] = values[index];
                        }
                    } else {
                        selected[index] = values[index];
                    }
                }
            }
        }
    }
    tiles = gModelTextures[actor->id];
    if (tiles) {
        { Game58F80Command *g = dl++; g->first = 0xDB060018; g->second = tiles[selected[0]].address; }
        { Game58F80Command *g = dl++; g->first = 0xDB06001C; g->second = tiles[selected[1]].address; }
        { Game58F80Command *g = dl++; g->first = 0xDB060028; g->second = tiles[actor->textureIndex[0]].address; }
        { Game58F80Command *g = dl++; g->first = 0xDB06002C; g->second = tiles[actor->textureIndex[1]].address; }
    }
    return dl;
}

void actor_follow_parent(s32 actorIndex) {
    Actor *actor = (Actor *)((u32)gActors + actorIndex * 0x32C);
    Actor *parent;
    f32 (*transform)[4][4];
    u8 *src;
    u8 *dst;
    s32 i;

    if (actor->parentIndexPlusOne != 0) {
        parent = &gActors[actor->parentIndexPlusOne - 1];
        if ((actor->unk101 & 2) != 2) {
            transform = parent->jointMatrices;
            if (transform == NULL) {
                actor->x_position = parent->x_position;
                actor->y_position = parent->y_position;
                actor->z_position = parent->z_position;
            } else {
                transform += actor->parentJoint;
                actor->x_position = (*transform)[3][0];
                actor->y_position = (*transform)[3][1];
                actor->z_position = (*transform)[3][2];
            }
            actor->groundY = parent->groundY;
            actor->y_velocity = -4.0f;
            if (!(actor->unk101 & 0x20)) {
                actor->moveAngle = parent->moveAngle;
                actor->xz_velocity = parent->xz_velocity;
                actor->yaw = parent->yaw;
                actor->moveAngle = parent->moveAngle;
                actor->facingAngle = parent->facingAngle;
                actor->targetAngle = parent->targetAngle;
            }
            if (!(actor->unk101 & 0x40)) {
                actor->opacity = parent->opacity;
                actor->targetOpacity = parent->targetOpacity;
                actor->opacityStep = parent->opacityStep;
                actor->fadeMode = parent->fadeMode;
                actor->viewFadeFlags = parent->viewFadeFlags;
                for (i = 0, src = (u8 *)parent, dst = (u8 *)actor; i <= gViewLastIndex; i++, src++, dst++) {
                    dst[0xB] = src[0xB];
                }
            }
        }
    }
}

void actor_apply_platform_motion(Actor *, f32 *, f32 *, f32 *, s32);

void actor_update_platform_riders(void) {
    s32 i;

    for (i = 0; i < 25; i++) {
        if (gActors[i].interaction_state == 0) {
            continue;
        }
        if (gActors[i].platformIndexPlusOne == 0) {
            continue;
        }
        gActors[i].y_position = gActors[i].groundY;
        actor_apply_platform_motion(&gActors[gActors[i].platformIndexPlusOne - 1], &gActors[i].x_position,
                                    &gActors[i].y_position, &gActors[i].z_position,
                                    gActors[i].groundTriangleIndex);
        if (gActors[i].y_position < gActors[i].groundY) {
            gActors[i].y_position = gActors[i].groundY;
        } else {
            gActors[i].groundY = gActors[i].y_position;
        }
    }
}
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);

void actor_apply_platform_motion(Actor *platform, f32 *x, f32 *y, f32 *z, s32 triangleIndex) {
    f32 delta[3];
    f32 hit[3];
    s32 idx[3];
    s32 j;
    s32 k;
    s32 found;
    s32 model;
    f32 (*mtx)[4][4];
    Vtx *verts[3];
    f32 tri[2][3][3];
    f32 e1[2][3];
    f32 e2[2][3];
    s32 i;
    f32 u;
    f32 v;

    model = platform->id;
    if (gModelTriangleOffsets[model] == NULL) {
        return;
    }
    for (i = 0; i < 3; i++) {
        verts[i] = (Vtx *)(gModelTriangleOffsets[model][triangleIndex][i] + (u8 *)gModelVertices[model]);
    }
    j = 0;
    found = 0;
    do {
        if (j == gModelVertexBatchCounts[model]) {
            return;
        }
        for (i = 0; i < 3; i++) {
            if (!((1 << i) & found)) {
                if (verts[i] >= gModelVertexBatches[model][j].vertices &&
                    verts[i] < gModelVertexBatches[model][j].vertices + gModelVertexBatches[model][j].count) {
                    found = (1 << i) | found;
                    idx[i] = gModelVertexBatches[model][j].matrix;
                }
            }
        }
        j++;
    } while (found != 7);
    if (platform->savedJointMatrices == NULL || platform->jointMatrices == NULL) {
        return;
    }
    mtx = platform->savedJointMatrices;
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            mtx = platform->jointMatrices;
        }
        for (k = 0; k < 3; k++) {
            matrix_transform_point(&mtx[idx[k]], verts[k]->v.ob[0], verts[k]->v.ob[1], verts[k]->v.ob[2],
                          &tri[i][k][0], &tri[i][k][1], &tri[i][k][2]);
        }
    }
    for (i = 0; i < 2; i++) {
        for (k = 0; k < 3; k++) {
            e1[i][k] = tri[i][1][k] - tri[i][0][k];
            e2[i][k] = tri[i][2][k] - tri[i][0][k];
        }
    }
    delta[0] = *x - tri[0][0][0];
    delta[1] = *y - tri[0][0][1];
    delta[2] = *z - tri[0][0][2];
    u = e1[0][0] * e2[0][2] - e1[0][2] * e2[0][0];
    if (u != 0.0f) {
        u = (delta[0] * e2[0][2] - delta[2] * e2[0][0]) / u;
    } else {
        u = -100.0f;
    }
    if (u < 0.0f || u > 1.0f) {
        return;
    }
    if (e2[0][2] != 0.0f) {
        v = (delta[2] - u * e1[0][2]) / e2[0][2];
    } else {
        v = -100.0f;
    }
    if (v < 0.0f || v > 1.0f) {
        return;
    }
    for (i = 0; i < 3; i++) {
        hit[i] = u * e1[1][i] + e2[1][i] * v;
    }
    delta[1] = u * e1[0][1] + e2[0][1] * v;
    *x += hit[0] + tri[1][0][0] - delta[0] - tri[0][0][0];
    *y += hit[1] + tri[1][0][1] - delta[1] - tri[0][0][1];
    *z += hit[2] + tri[1][0][2] - delta[2] - tri[0][0][2];
}
extern void *memory_alloc(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void bcopy(void *arg0, void *arg1, s32 arg2);

void actor_save_platform_matrices(Actor *actor) {
    s32 modelId;
    f32 (*copy)[4][4];

    if ((actor->noShoveFlags & 0x4000) == 0 ||
        actor->hitVertices == NULL ||
        actor->jointMatrices == NULL) {
        return;
    }
    modelId = actor->id;
    if (actor->savedJointMatrices == NULL) {
        copy = memory_alloc(gModelJointCounts[modelId] << 6, 1, 1, 2);
        actor->savedJointMatrices = copy;
        if (copy == NULL) {
            return;
        }
    }
    bcopy(actor->jointMatrices, actor->savedJointMatrices, gModelJointCounts[modelId] << 6);
}
void *actor_scroll_tile_four(void *, void *);

void *actor_emit_tile_sizes(Game58F80Command *dl, s32 actorIndex) {
    Actor *actor;
    ModelTexture **table;
    ModelTexture *extent;
    s32 kind;
    s32 tile;
    s32 i;
    s32 uls;
    s32 ult;
    s32 lrs;
    s32 lrt;

    actor = &gActors[actorIndex];
    kind = actor->id;
    if (kind == 0x89 || kind == 0xBA) {
        return actor_scroll_tile_four(dl, actor);
    }
    if (kind == 0) {
        tile = 14;
    } else if (kind == 0x96) {
        tile = 7;
    } else if (kind == 0x28) {
        tile = 4;
    } else if (kind == 1 || kind == 2 || kind == 3 || kind == 4) {
        tile = 5;
    } else {
        tile = 0;
    }
    table = &gModelTextures[kind];
    if (*table != NULL) {
        for (i = 0; i != 2; i++) {
            extent = &(*table)[tile];
            uls = (u16)(gActors[actorIndex].tileOffsets[i] + 2);
            ult = (u16)((&gActors[actorIndex].tileOffsets[2])[i] + 2);
            lrs = (u16)(extent->width * 4 - 2);
            lrt = (u16)(extent->height * 4 - 2);
            { Game58F80Command *g = dl++; g->first = (((u16)uls & 0xFFF) << 12) | 0xF2000000 | ((u16)ult & 0xFFF); g->second = (((5 - i) & 7) << 24) | (((u16)lrs & 0xFFF) << 12) | ((u16)lrt & 0xFFF); }
        }
    }
    return dl;
}
void actor_assign_model(s32, s32, s32);
void actor_play_animation(void *, u16, f32, f32, f32, f32, s32);

/* Semantic role: actor_apply_representation_override.
 * Zero returns; 0xFF clears the override and applies entry zero. Other selectors
 * apply a changed, in-range one-based entry, then check routes and expression.
 * Rejected nonzero selectors remain stored and still inhibit automatic choice.
 * See docs/evidence/assets/naming/actor_representation_selection_semantics.md.
 */
void actor_apply_representation_override(Actor *actor) {
    s32 next;
    AnimationRoute *old;
    s32 selection;

    if (actor->representationOverride == 0) {
        return;
    }
    old = gModelAnimationRoutes[actor->id];
    if (actor->representationOverride == 0xFF) {
        actor->representationOverride = 0;
        next = 0;
    } else {
        next = actor->representationOverride - 1;
        if (next >= actor->representationCount || next == actor->representationIndex) {
            return;
        }
    }
    selection = actor->representationModels[next];
    actor_assign_model(actor - gActors, selection, 0);
    actor->representationIndex = next;
    if (gCutsceneState[0] == 1) {
        gCutsceneActorsOnly = 0;
    }
    if (old != gModelAnimationRoutes[selection]) {
        if (actor->animationId.uh >= gModelAnimationRouteCounts[selection]) {
            actor->animationId.uh = 0xFFFF;
            actor_play_animation(actor, 0, 1.0f, 0.0f, 0.0f, 0.0f, 0);
        } else {
            s32 anim = actor->animationId.uh;

            actor->animationId.uh = 0xFFFF;
            actor_play_animation(actor, anim, 1.0f, 0.0f, 0.0f, 0.0f, 0);
        }
    }
    if (gCutsceneState[0] == 1) {
        gCutsceneActorsOnly = 1;
    }
    actor_restore_default_expression(actor);
}

typedef struct {
    u8 pad0[0x2E];
    u8 timer;
} ModelReleaseSettings;

typedef struct {
    u8 pad0[4];
    u8 id;
    u8 pad5[0x144 - 5];
    ModelReleaseSettings *sub;
} ModelReleaseActor;

void model_refresh_release_timer(void *object) {
    ModelReleaseActor *actor = object;
    u8 id = actor->id;
    u8 *slot;

    if ((gMemoryExpanded == 0) && (gLevel == LEVEL_FRONTEND)) {
        gModelReleaseTimers[id] = 2;
        return;
    }
    slot = &gModelReleaseTimers[id];
    if (*slot != 0xFF) {
        if (actor->sub != NULL) {
            if (actor->sub->timer != 0xFF) {
                if (actor->sub->timer != 0) {
                    if (*slot < actor->sub->timer * 30) {
                        *slot = actor->sub->timer * 30;
                    }
                } else {
                    goto set3;
                }
            }
        } else {
set3:
            *slot = 3;
        }
    }
}

/*
 * This unit's .data section, 0x80084160-0x800841B8 plus end-of-object padding to 0x800841C0:
 * the display lists actor_draw_all and actor_draw_model open and close their command
 * lists with (game_BC510 calls them too). 0x00400000 has no name in this GBI.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx gActorDrawSetupDL[] = {
    gsDPPipeSync(),
    gsSPMatrix(&gMatrixIdentityPhysical, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPSetGeometryMode(G_SHADE | G_LIGHTING | G_SHADING_SMOOTH | 0x00400000),
    gsSPClearGeometryMode(G_FOG | G_LOD),
    gsDPSetConvert(0, 0, 0, 0, 0, 255),
    gsSPEndDisplayList(),
};
Gfx gActorDrawCleanupDL[] = {
    gsDPPipeSync(),
    gsSPClearGeometryMode(G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_LOD | 0x00400000),
    gsDPSetEnvColor(0, 0, 0, 0),
    gsDPSetPrimColor(0, 0, 0, 0, 0, 255),
    gsSPEndDisplayList(),
};
