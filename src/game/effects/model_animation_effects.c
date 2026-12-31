#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_render_view.h"
#include "globals.h"
#include "game_effects.h"
#include "game_objects.h"

/*
 * Reviewed source unit: src/game/effects/model_animation_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_render_effect_lifecycles.md
 */

/* Raw identity-matrix entry reads only a0. Legacy callers also forward
 * an unused a1, so retain an unspecified argument list for those calls. */
void matrix_identity();

void *memcpy(void *, const void *, u32);
/* Raw callee forwards full-width a0 and stores full-width a1. */
s32 attached_model_create(s32, s32, void *, void *, void **, void *, struct AttachedModel **);
void *light_alloc_array(s32);

s32 animated_model_effect_create(s32 params, s32 animationId, f32 animationSpeed, s32 maxLights, s32 mask,
                                 s32 payloadSize, s32 eventKey, s32 group) {
    s32 effectType;
    s32 view;
    s32 flags;
    f32 *firstMatrix;
    f32 *secondMatrix;
    AnimatedModelEffect *effect;

    flags = *(u8 *)params;
    effectType = 0x36;
    if (flags & 0x80) {
        effectType = 0x5B;
    } else if (flags & 0x10) {
        effectType = 0x4C;
    }
    effect = effect_create(effectType, group, payloadSize + 0x120, 1, (u8) (s32) (u8) eventKey, 1U);
    if (effect == 0) {
        return 0;
    }
    memcpy(&effect->flags, (u8 *) params, 0x58);
    attached_model_create(effect->modelId, effect->animationSet, &effect->displayLists, &effect->partCount,
                          &effect->vertices, &effect->unk_78, &effect->model);
    firstMatrix = effect->matrices[0];
    matrix_identity(firstMatrix);
    secondMatrix = effect->matrices[1];
    matrix_identity(secondMatrix);
    effect->model->parentMatrix[0] = firstMatrix;
    effect->model->parentMatrix[1] = secondMatrix;
    attached_model_start_animation(effect->model, 1, animationId, animationSpeed, 0.0f, 0);
    effect->lights.maxLights = maxLights;
    effect->lights.mask = mask;
    effect->lights.count = 0;
    for (view = 0; view < 4; view++) {
        effect->lights.lights[view] = NULL;
    }
    effect->lights.ambient = 0;
    if (maxLights != 0) {
        for (view = 0; view <= gViewLastIndex; view++) {
            effect->lights.lights[view] = light_alloc_array(maxLights);
        }
        effect->lights.ambient = light_alloc_ambient();
    }
    return (s32) effect;
}
void memory_set_tag(void *, s32);

void animated_model_effect_release_lights(AnimatedModelEffect *effect) {
    s32 i;

    for (i = 0; i <= gViewLastIndex; i++) {
        if ((s32)effect->lights.lights[i] != 0) {
            memory_set_tag((void *)(s32)effect->lights.lights[i], 4);
        }
    }
    if ((s32)effect->lights.ambient != 0) {
        memory_set_tag((void *)(s32)effect->lights.ambient, 4);
    }
}
extern void animated_model_effect_release_lights(AnimatedModelEffect *effect);
extern void shared_model_release(s32 arg0);

void animated_model_effect_free_later(AnimatedModelEffect *effect) {
    animated_model_effect_release_lights(effect);
    shared_model_release(effect->modelId);
    attached_model_release(effect->model);
    effect_free_later(effect);
}
void animated_model_effect_free(AnimatedModelEffect *effect) {
    animated_model_effect_release_lights(effect);
    shared_model_release(effect->modelId);
    attached_model_release(effect->model);
    effect_free(effect);
}
void attached_model_build_matrices(void *);


void animated_model_effect_update(AnimatedModelEffect *effect) {
    s32 result;
    u8 stopped;

    stopped = 0;
    if (effect->flags & 1) {
        effect->timer -= gFrameTicks;
        if (effect->timer < 0) {
            stopped = 1;
        }
    }
    if (!stopped) {
        if (effect->updateCallback != -1) {
            result = gAnimatedModelEffectUpdateCallbacks[effect->updateCallback](effect);
            if (result == 0) {
                stopped = 1;
            }
        }
        if (effect->updateCallback2 != -1) {
            result = gAnimatedModelEffectUpdateCallbacks2[effect->updateCallback2](effect);
            if (result == 0) {
                stopped = 1;
            }
        }
    }
    if (!stopped) {
        attached_model_build_matrices(effect->model);
    }
    if (!stopped && (effect->flags & 0x20)) {
        s16 timer = effect->timer;

        if (timer < effect->fadeTime) {
            // RULE-EXCEPTION: reuse, result holds the callback status then the fade alpha; the reference computes the alpha into $v0 (0x151573EC mflo $v0) with the timer in $v1; a separate alpha local scores 30 (v0/v1 swapped)
            result = timer * effect->fadeRate;
            if (result < effect->alpha) {
                effect->alpha = result;
            }
        }
    }
    if (stopped) {
        effect_destroy(effect);
    }
}
typedef struct AnimatedModelVisibility {
    s16 unk_0;
    s16 bits;
} AnimatedModelVisibility;

typedef struct AnimatedModelEffectDrawState {
    u8 unk_0[0x10];
    u8 flags;
    u8 unk_11[2];
    s8 preCallback;
    s8 postCallback;
    u8 unk_15[0xB];
    s32 state;
    s32 geometrySet;
    s32 geometryClear;
    s32 presetIndex;
    u8 unk_30[3];
    u8 combine;
    s32 modeBits1;
    s32 modeBits2;
    s8 primColorMode;
    s8 envColorMode;
    u8 unk_3E[2];
    u8 color1[4];
    u8 color0[4];
    u8 unk_48[4];
    s32 actor;
    u8 actorKey;
    u8 attachmentMode;
    u8 unk_52[2];
    u8 position[0xC];
    AnimatedModelVisibility *visibility;
    u8 unk_64[4];
    u8 *model;
    u32 *displayLists;
    u8 partCount;
    u8 unk_71[3];
    u32 vertices;
    u8 unk_78[0x84];
    u8 lights[4];
} AnimatedModelEffectDrawState;

typedef Gfx *(*AnimatedModelPreDrawCallback)(Gfx *, AnimatedModelEffectDrawState *, s16, u8 *, u8 *);
typedef Gfx *(*AnimatedModelPostDrawCallback)(Gfx *, AnimatedModelEffectDrawState *, s16, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_prim_color(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);
void effect_get_prim_color(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void effect_get_env_color(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
s32 effect_draw_lights(s32, void *, u8, s32, u8, s16, void *, u8, s32);

Gfx *animated_model_effect_draw(Gfx *gdl, AnimatedModelEffectDrawState *effect, s16 viewport) {
    s32 attached;
    u8 sync;
    s16 red0;
    s16 green0;
    s16 blue0;
    s16 alpha0;
    s16 red1;
    s16 green1;
    s16 blue1;
    s16 alpha1;

    sync = 1;
    if (effect->preCallback != -1) {
        u8 proceed;
        gdl = gAnimatedModelEffectDrawCallbacks[effect->preCallback](gdl, effect, viewport, &sync, &proceed);
        if (proceed == 0) {
            return gdl;
        }
    }
    if ((effect->flags & 8) && effect->visibility != NULL && !(effect->visibility->bits & (1 << viewport))) {
        return gdl;
    }
    gdl = render_set_geometry_mode(gdl, effect->geometrySet, effect->geometryClear);
    effect_get_prim_color(&red0, &green0, &blue0, &alpha0,
        effect->color1[0], effect->color1[1], effect->color1[2], effect->color1[3],
        effect->color0[0], effect->color0[1], effect->color0[2], effect->color0[3],
        255, effect->primColorMode);
    effect_get_env_color(&red1, &green1, &blue1, &alpha1,
        effect->color1[0], effect->color1[1], effect->color1[2], effect->color1[3],
        effect->color0[0], effect->color0[1], effect->color0[2], effect->color0[3],
        255, effect->envColorMode);
    gdl = render_set_env_color(gdl, red1, green1, blue1, alpha1, &sync);
    gdl = render_set_prim_color(gdl, 0, 0, red0, green0, blue0, alpha0, &sync);
    gdl = render_set_combine_mode(gdl, effect->combine, &sync);
    gdl = render_set_other_mode(gdl, effect->state | 0x80000 | 0x2000 | 0xC00 | effect->modeBits1 | effect->modeBits2,
                        gRenderModes[effect->presetIndex][0] | gRenderModes[effect->presetIndex][1], &sync);
    if (effect->flags & 2) {
        if (effect->flags & 4) {
            attached = 1;
        } else {
            attached = 0;
        }
        gdl = (Gfx *)effect_draw_lights((s32)gdl, effect->lights, effect->attachmentMode,
            effect->actor, effect->actorKey, viewport, effect->position, attached, 0);
    }
    gDPPipeSync(gdl++);
    gDPSetFogColor(gdl++, 0, 0, 0, 255);
    gSPSegment(gdl++, 3, *(u32 *)(effect->model + gFrameBufferIndex * 4 + 0x3E8));
    gSPSegment(gdl++, 1, effect->vertices);
    if (effect->color1[3] < 0xFF || effect->color0[3] < 0xFF) {
        gSPSegment(gdl++, 8, (effect->flags & 0x40) ? gAnimatedModelFadedRenderLists : gModelEffectFadedRenderLists);
    } else {
        gSPSegment(gdl++, 8,
                   (effect->flags & 0x40) ? gAnimatedModelFullAlphaRenderLists : gModelEffectFullAlphaRenderLists);
    }
    {
        s32 i;
        for (i = 0; i < effect->partCount; i++) {
            gSPDisplayList(gdl++, effect->displayLists[i]);
        }
    }
    if (effect->postCallback != -1) {
        gdl = gAnimatedModelEffectPostDrawCallbacks[effect->postCallback](gdl, effect, viewport, &sync);
    }
    return gdl;
}

s32 animated_model_set_identity(s32 effect) {
    matrix_identity((s32)((u8 *)effect + (gFrameBufferIndex << 6) + 0x7C), effect);
    return 1;
}
void effect_send_event(void *arg0, s32 arg1, s32 arg2, u8 arg3);
void *memcpy(void *, const void *, u32);
s32 animated_model_effect_create(s32, s32, f32, s32, s32, s32, s32, s32);

s32 animated_model_effect_create_with_motion(void *params, void *motion, s32 animationId, f32 animationSpeed,
                                             s32 maxLights, s32 mask, s32 payloadSize, u8 eventKey, s32 group) {
    s32 effect;

    effect = animated_model_effect_create((s32)params, animationId, animationSpeed, maxLights, mask,
                                          payloadSize + 0x38, (s32)eventKey, group);
    if (effect == 0) {
        return 0;
    }
    {
        s32 result = effect;
    memcpy((void *)(effect + 0x120), motion, 0x38);
    return result;
    }
}
/* Call context: matrix_rotate: unique active project prototype */
void matrix_rotate(void *, f32, f32, f32);

s32 animated_model_build_motion_matrix(AnimatedModelEffect *effect) {
    f32 *transform;

    transform = (f32 *)(effect + 1);
    matrix_rotate(effect->matrices[gFrameBufferIndex], transform[0], transform[1], transform[2]);
    effect->matrices[gFrameBufferIndex][12] = effect->position.x;
    effect->matrices[gFrameBufferIndex][13] = effect->position.y;
    effect->matrices[gFrameBufferIndex][14] = effect->position.z;
    effect->matrices[gFrameBufferIndex][0] *= transform[3];
    effect->matrices[gFrameBufferIndex][1] *= transform[3];
    effect->matrices[gFrameBufferIndex][2] *= transform[3];
    effect->matrices[gFrameBufferIndex][4] *= transform[3];
    effect->matrices[gFrameBufferIndex][5] *= transform[3];
    effect->matrices[gFrameBufferIndex][6] *= transform[3];
    effect->matrices[gFrameBufferIndex][8] *= transform[3];
    effect->matrices[gFrameBufferIndex][9] *= transform[3];
    effect->matrices[gFrameBufferIndex][10] *= transform[3];
    return 1;
}
/* Slot 0 of gAnimatedModelEffectUpdateCallbacks receives the live owner. The selected constructor
 * paths reserve 0x158 bytes and copy 0x38 bytes at +0x120. These partial
 * views name only observed fields; unknown bytes remain opaque. The local
 * vector is the actual 12-byte velocity snapshot. Timing globals and the
 * live owner remain stable apart from these writes during normal execution,
 * with matching nontrapping binary32 operations.
 */

typedef struct AnimatedModelMotion {
    f32 angleX;
    f32 angleY;
    f32 angleZ;
    u8 scaleBytes[4];
    Vec3f velocity;
    f32 spinX;
    f32 spinY;
    f32 spinZ;
    f32 gravity;
    f32 damping;
    u8 flags;
} AnimatedModelMotion;

s32 animated_model_effect_move(AnimatedModelEffect *effect) {
    AnimatedModelMotion *motion;
    Vec3f initialVelocity;
    u32 remaining;
    f32 accelerationX;
    f32 accelerationY;
    f32 accelerationZ;

    motion = (AnimatedModelMotion *)(effect + 1);
    if (motion->flags & 1U) {
        initialVelocity = motion->velocity;
        if (motion->flags & 8U) {
            remaining = (u32)gFrameTicks;
            if (remaining != 0U) {
                do {
                    motion->velocity.x = motion->velocity.x * motion->damping;
                    motion->velocity.z = motion->velocity.z * motion->damping;
                    remaining -= 1U;
                } while (remaining != 0U);
            }
        }
        if (motion->flags & 4U) {
            motion->velocity.y = motion->velocity.y + motion->gravity * gFrameTimeStep;
            accelerationY = motion->gravity;
        } else {
            accelerationY = 0.0f;
        }
        accelerationX = (motion->velocity.x - initialVelocity.x) * gFrameTimeStepInverse;
        accelerationZ = (motion->velocity.z - initialVelocity.z) * gFrameTimeStepInverse;
        effect->position.x = effect->position.x +
            (initialVelocity.x + (0.5f * accelerationX) * gFrameTimeStep) * gFrameTimeStep;
        effect->position.y = effect->position.y +
            (initialVelocity.y + (0.5f * accelerationY) * gFrameTimeStep) * gFrameTimeStep;
        effect->position.z = effect->position.z +
            (initialVelocity.z + (0.5f * accelerationZ) * gFrameTimeStep) * gFrameTimeStep;
    }
    if (motion->flags & 2U) {
        motion->angleX = motion->angleX + motion->spinX * gFrameTimeStep;
        motion->angleY = motion->angleY + motion->spinY * gFrameTimeStep;
        motion->angleZ = motion->angleZ + motion->spinZ * gFrameTimeStep;
    }
    return 1;
}
void effect_follow_owner_event(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void animated_model_effect_event(s32 effect, s32 event, u8 code) {
    effect_follow_owner_event(event, (s32) code, effect + 0x4C, effect + 0x50, effect);
}
s32 animated_model_build_payload_matrix(AnimatedModelEffect *effect) {
    animated_model_build_matrix(effect, (AnimatedModelTransform *)(effect + 1));
    return 1;
}
void animated_model_build_matrix(AnimatedModelEffect *effect, AnimatedModelTransform *transform) {
    matrix_rotate(effect->matrices[gFrameBufferIndex], transform->angles.x, transform->angles.y, transform->angles.z);
    effect->matrices[gFrameBufferIndex][12] = effect->position.x;
    effect->matrices[gFrameBufferIndex][13] = effect->position.y;
    effect->matrices[gFrameBufferIndex][14] = effect->position.z;
    effect->matrices[gFrameBufferIndex][0] *= transform->scale;
    effect->matrices[gFrameBufferIndex][1] *= transform->scale;
    effect->matrices[gFrameBufferIndex][2] *= transform->scale;
    effect->matrices[gFrameBufferIndex][4] *= transform->scaleY;
    effect->matrices[gFrameBufferIndex][5] *= transform->scaleY;
    effect->matrices[gFrameBufferIndex][6] *= transform->scaleY;
    effect->matrices[gFrameBufferIndex][8] *= transform->scale;
    effect->matrices[gFrameBufferIndex][9] *= transform->scale;
    effect->matrices[gFrameBufferIndex][10] *= transform->scale;
}
typedef struct AnimatedModelMatrixCommand {
    u32 word0;
    void *word1;
} AnimatedModelMatrixCommand;

AnimatedModelMatrixCommand *animated_model_load_ortho(AnimatedModelMatrixCommand *gdl, s32 effect,
                                       s32 viewport, s32 sync, u8 *proceed) {
    { AnimatedModelMatrixCommand *command = gdl++; command->word0 = 0xDA380003; command->word1 = &gMatrixIdentity; }
    { AnimatedModelMatrixCommand *command = gdl++; command->word0 = 0xDA380007; command->word1 = &gEffectOrthoMatrices[viewport]; }
    *proceed = 1;
    return gdl;
}

AnimatedModelMatrixCommand *animated_model_restore_view(AnimatedModelMatrixCommand *gdl, s32 effect, s32 viewport,
    s32 sync) {
    { AnimatedModelMatrixCommand *command = gdl++; command->word0 = 0xDA380007; command->word1 = &gViews[viewport].matrices[gFrameBufferIndex]; }
    { AnimatedModelMatrixCommand *command = gdl++; command->word0 = 0xDA380005; command->word1 = gViewMatrices[gFrameBufferIndex] + (viewport << 6); }
    return gdl;
}
void animated_model_effect_send_event(s32 arg0, u8 arg1) {
    effect_send_event(&gAnimatedModelEffectTypes, 3, arg0, arg1);
}

typedef s32 (*AnimatedModelUpdate)(AnimatedModelEffect *);

s32 life_pickup_update(void *);
s32 animated_model_effect_bob_and_spin(u8 *);
s32 animated_model_fade_in(struct AnimatedModelEffect *);
s32 life_pickup_build_matrix(struct AnimatedModelEffect *);
s32 animated_model_build_money_matrix(u8 *);
s32 animated_model_build_million_matrix(void *);
s32 dog_fish_life_pickup_update(s32);
s32 animated_model_allow_draw(s32, s32, s32, s32, s8 *);
s32 animated_model_bind_texture_pair(void *, u8 *, s32, s32, s8 *);
void animated_model_bind_ortho_pair(s32, s32, s32, s32, s32);

/*
 * This unit's complete .data section, 0x8008AD60-0x8008ADD0: two display
 * lists that native code does not reference (the records at 0x8008BF9C,
 * 0x8008C414 and 0x8008C720, which carry this unit's callbacks, point at them)
 * and the update, draw, pre-draw and post-draw callback tables. dog_fish_life_pickup
 * also calls gLifePickupMatrixCallback, the third secondary update entry.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx gAnimatedModelSetupDL[] = {
    gsDPPipeSync(),
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPTexture(32768, 32768, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx gAnimatedModelEndDL[] = {
    gsSPTexture(0, 0, 0, 0, 0),
    gsSPEndDisplayList(),
};

AnimatedModelUpdate gAnimatedModelEffectUpdateCallbacks[] = {
    (AnimatedModelUpdate)animated_model_effect_move,
    (AnimatedModelUpdate)life_pickup_update,
    (AnimatedModelUpdate)animated_model_effect_bob_and_spin,
    (AnimatedModelUpdate)animated_model_fade_in,
};
AnimatedModelUpdate gAnimatedModelEffectUpdateCallbacks2[] = {
    (AnimatedModelUpdate)animated_model_set_identity,
    (AnimatedModelUpdate)animated_model_build_motion_matrix,
    (AnimatedModelUpdate)life_pickup_build_matrix,
    (AnimatedModelUpdate)animated_model_build_money_matrix,
    (AnimatedModelUpdate)animated_model_build_million_matrix,
    (AnimatedModelUpdate)animated_model_build_payload_matrix,
    (AnimatedModelUpdate)dog_fish_life_pickup_update,
};
AnimatedModelPreDrawCallback gAnimatedModelEffectDrawCallbacks[] = {
    (AnimatedModelPreDrawCallback)animated_model_allow_draw,
    (AnimatedModelPreDrawCallback)animated_model_bind_texture_pair,
    (AnimatedModelPreDrawCallback)animated_model_bind_ortho_pair,
    (AnimatedModelPreDrawCallback)animated_model_load_ortho,
};
AnimatedModelPostDrawCallback gAnimatedModelEffectPostDrawCallbacks[] = {
    (AnimatedModelPostDrawCallback)animated_model_restore_view,
};
