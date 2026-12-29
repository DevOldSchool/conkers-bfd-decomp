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
 * Reviewed source unit: src/game/game_1844C0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_render_effect_lifecycles.md
 */

/* Raw identity-matrix entry reads only a0. Legacy callers also forward
 * an unused a1, so retain an unspecified argument list for those calls. */
void matrix_identity();

void *memcpy(void *, const void *, u32);
/* Raw callee forwards full-width a0 and stores full-width a1. */
s32 attached_model_create(s32, s32, void *, void *, void **, void *, struct AttachedModel **);
void *light_alloc_array(s32);

s32 animated_model_effect_create(s32 arg0, s32 arg1, f32 animationSpeed, s32 maxLights, s32 mask, s32 arg5, s32 arg6, s32 group) {
    s32 var_s0;
    s32 var_s1;
    s32 temp_v0_2;
    f32 *temp_s0;
    f32 *temp_s1;
    AnimatedModelEffect *temp_v0;

    temp_v0_2 = *(u8 *)arg0;
    var_s0 = 0x36;
    if (temp_v0_2 & 0x80) {
        var_s0 = 0x5B;
    } else if (temp_v0_2 & 0x10) {
        var_s0 = 0x4C;
    }
    temp_v0 = effect_create(var_s0, group, arg5 + 0x120, 1, (u8) (s32) (u8) arg6, 1U);
    if (temp_v0 == 0) {
        return 0;
    }
    memcpy(&temp_v0->flags, (u8 *) arg0, 0x58);
    attached_model_create(temp_v0->modelId, temp_v0->animationSet, &temp_v0->unk_6C, &temp_v0->unk_70,
                          &temp_v0->unk_74, &temp_v0->unk_78, &temp_v0->model);
    temp_s0 = temp_v0->matrices[0];
    matrix_identity(temp_s0);
    temp_s1 = temp_v0->matrices[1];
    matrix_identity(temp_s1);
    temp_v0->model->parentMatrix[0] = temp_s0;
    temp_v0->model->parentMatrix[1] = temp_s1;
    attached_model_start_animation(temp_v0->model, 1, arg1, animationSpeed, 0.0f, 0);
    temp_v0->lights.maxLights = maxLights;
    temp_v0->lights.mask = mask;
    temp_v0->lights.count = 0;
    for (var_s1 = 0; var_s1 < 4; var_s1++) {
        temp_v0->lights.lights[var_s1] = NULL;
    }
    temp_v0->lights.ambient = 0;
    if (maxLights != 0) {
        for (var_s1 = 0; var_s1 <= gViewLastIndex; var_s1++) {
            temp_v0->lights.lights[var_s1] = light_alloc_array(maxLights);
        }
        temp_v0->lights.ambient = light_alloc_ambient();
    }
    return (s32) temp_v0;
}
void memory_set_tag(void *, s32);

void animated_model_effect_release_lights(AnimatedModelEffect *arg0) {
    s32 i;

    for (i = 0; i <= gViewLastIndex; i++) {
        if ((s32)arg0->lights.lights[i] != 0) {
            memory_set_tag((void *)(s32)arg0->lights.lights[i], 4);
        }
    }
    if ((s32)arg0->lights.ambient != 0) {
        memory_set_tag((void *)(s32)arg0->lights.ambient, 4);
    }
}
extern void animated_model_effect_release_lights(AnimatedModelEffect *arg0);
extern void shared_model_release(s32 arg0);

void animated_model_effect_free_later(AnimatedModelEffect *arg0) {
    animated_model_effect_release_lights(arg0);
    shared_model_release(arg0->modelId);
    attached_model_release(arg0->model);
    effect_free_later(arg0);
}
void animated_model_effect_free(AnimatedModelEffect *arg0) {
    animated_model_effect_release_lights(arg0);
    shared_model_release(arg0->modelId);
    attached_model_release(arg0->model);
    effect_free(arg0);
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
typedef struct Game1844C0Mask {
    s16 pad0;
    s16 bits;
} Game1844C0Mask;

typedef struct Game1844C0RenderActor {
    u8 pad0[0x10];
    u8 flags;
    u8 pad11[2];
    s8 preCallback;
    s8 postCallback;
    u8 pad15[0xB];
    s32 state;
    s32 geometry0;
    s32 geometry1;
    s32 presetIndex;
    u8 pad30[3];
    u8 combine;
    s32 flags34;
    s32 flags38;
    s8 colorMode0;
    s8 colorMode1;
    u8 pad3E[2];
    u8 color1[4];
    u8 color0[4];
    u8 pad48[4];
    s32 owner;
    u8 generation;
    u8 attachmentMode;
    u8 pad52[2];
    u8 position[0xC];
    Game1844C0Mask *mask;
    u8 pad64[4];
    u8 *textures;
    u32 *lists;
    u8 listCount;
    u8 pad71[3];
    u32 segment4;
    u8 pad78[0x84];
    u8 attachments[4];
} Game1844C0RenderActor;

typedef Gfx *(*AnimatedModelPreDrawCallback)(Gfx *, Game1844C0RenderActor *, s16, u8 *, u8 *);
typedef Gfx *(*AnimatedModelPostDrawCallback)(Gfx *, Game1844C0RenderActor *, s16, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_prim_color(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);
void effect_get_prim_color(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void effect_get_env_color(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
s32 effect_draw_lights(s32, void *, u8, s32, u8, s16, void *, u8, s32);

Gfx *animated_model_effect_draw(Gfx *gdl, Game1844C0RenderActor *arg1, s16 viewport) {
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
    if (arg1->preCallback != -1) {
        u8 proceed;
        gdl = gAnimatedModelEffectDrawCallbacks[arg1->preCallback](gdl, arg1, viewport, &sync, &proceed);
        if (proceed == 0) {
            return gdl;
        }
    }
    if ((arg1->flags & 8) && arg1->mask != NULL && !(arg1->mask->bits & (1 << viewport))) {
        return gdl;
    }
    gdl = render_set_geometry_mode(gdl, arg1->geometry0, arg1->geometry1);
    effect_get_prim_color(&red0, &green0, &blue0, &alpha0,
        arg1->color1[0], arg1->color1[1], arg1->color1[2], arg1->color1[3],
        arg1->color0[0], arg1->color0[1], arg1->color0[2], arg1->color0[3],
        255, arg1->colorMode0);
    effect_get_env_color(&red1, &green1, &blue1, &alpha1,
        arg1->color1[0], arg1->color1[1], arg1->color1[2], arg1->color1[3],
        arg1->color0[0], arg1->color0[1], arg1->color0[2], arg1->color0[3],
        255, arg1->colorMode1);
    gdl = render_set_env_color(gdl, red1, green1, blue1, alpha1, &sync);
    gdl = render_set_prim_color(gdl, 0, 0, red0, green0, blue0, alpha0, &sync);
    gdl = render_set_combine_mode(gdl, arg1->combine, &sync);
    gdl = render_set_other_mode(gdl, arg1->state | 0x80000 | 0x2000 | 0xC00 | arg1->flags34 | arg1->flags38,
                        gRenderModes[arg1->presetIndex][0] | gRenderModes[arg1->presetIndex][1], &sync);
    if (arg1->flags & 2) {
        if (arg1->flags & 4) {
            attached = 1;
        } else {
            attached = 0;
        }
        gdl = (Gfx *)effect_draw_lights((s32)gdl, arg1->attachments, arg1->attachmentMode,
            arg1->owner, arg1->generation, viewport, arg1->position, attached, 0);
    }
    gDPPipeSync(gdl++);
    gDPSetFogColor(gdl++, 0, 0, 0, 255);
    gSPSegment(gdl++, 3, *(u32 *)(arg1->textures + gFrameBufferIndex * 4 + 0x3E8));
    gSPSegment(gdl++, 1, arg1->segment4);
    if (arg1->color1[3] < 0xFF || arg1->color0[3] < 0xFF) {
        gSPSegment(gdl++, 8, (arg1->flags & 0x40) ? gAnimatedModelFadedRenderLists : gModelEffectFadedRenderLists);
    } else {
        gSPSegment(gdl++, 8, (arg1->flags & 0x40) ? gAnimatedModelFullAlphaRenderLists : gModelEffectFullAlphaRenderLists);
    }
    {
        s32 i;
        for (i = 0; i < arg1->listCount; i++) {
            gSPDisplayList(gdl++, arg1->lists[i]);
        }
    }
    if (arg1->postCallback != -1) {
        gdl = gAnimatedModelEffectPostDrawCallbacks[arg1->postCallback](gdl, arg1, viewport, &sync);
    }
    return gdl;
}

s32 func_15157860(s32 arg0) {
    matrix_identity((s32)((u8 *)arg0 + (gFrameBufferIndex << 6) + 0x7C), arg0);
    return 1;
}
void effect_send_event(void *arg0, s32 arg1, s32 arg2, u8 arg3);
void *memcpy(void *, const void *, u32);
s32 animated_model_effect_create(s32, s32, f32, s32, s32, s32, s32, s32);

s32 animated_model_effect_create_with_motion(void *arg0, void *arg1, s32 arg2, f32 animationSpeed, s32 maxLights,
                  s32 mask, s32 arg6, u8 arg7, s32 group) {
    s32 temp_v0;

    temp_v0 = animated_model_effect_create((s32)arg0, arg2, animationSpeed, maxLights, mask, arg6 + 0x38,
                            (s32)arg7, group);
    if (temp_v0 == 0) {
        return 0;
    }
    {
        s32 sp2C = temp_v0;
    memcpy((void *)(temp_v0 + 0x120), arg1, 0x38);
    return sp2C;
    }
}
/* Call context: matrix_rotate: unique active project prototype */
void matrix_rotate(void *, f32, f32, f32);

s32 func_15157918(AnimatedModelEffect *arg0) {
    f32 *rotation;

    rotation = (f32 *)(arg0 + 1);
    matrix_rotate(arg0->matrices[gFrameBufferIndex], rotation[0], rotation[1], rotation[2]);
    arg0->matrices[gFrameBufferIndex][12] = arg0->position.x;
    arg0->matrices[gFrameBufferIndex][13] = arg0->position.y;
    arg0->matrices[gFrameBufferIndex][14] = arg0->position.z;
    arg0->matrices[gFrameBufferIndex][0] *= rotation[3];
    arg0->matrices[gFrameBufferIndex][1] *= rotation[3];
    arg0->matrices[gFrameBufferIndex][2] *= rotation[3];
    arg0->matrices[gFrameBufferIndex][4] *= rotation[3];
    arg0->matrices[gFrameBufferIndex][5] *= rotation[3];
    arg0->matrices[gFrameBufferIndex][6] *= rotation[3];
    arg0->matrices[gFrameBufferIndex][8] *= rotation[3];
    arg0->matrices[gFrameBufferIndex][9] *= rotation[3];
    arg0->matrices[gFrameBufferIndex][10] *= rotation[3];
    return 1;
}
/* Slot 0 of gAnimatedModelEffectUpdateCallbacks receives the live owner. The selected constructor
 * paths reserve 0x158 bytes and copy 0x38 bytes at +0x120. These partial
 * views name only observed fields; unknown bytes remain opaque. The local
 * vector is the actual 12-byte velocity snapshot. Timing globals and the
 * live owner remain stable apart from these writes during normal execution,
 * with matching nontrapping binary32 operations.
 */

typedef struct Game1844C0MotionExtension {
    f32 value00;
    f32 value04;
    f32 value08;
    u8 unknown0C[4];
    Vec3f velocity10;
    f32 rate1C;
    f32 rate20;
    f32 rate24;
    f32 acceleration28;
    f32 damping2C;
    u8 flags30;
} Game1844C0MotionExtension;

s32 animated_model_effect_move(AnimatedModelEffect *arg0) {
    Game1844C0MotionExtension *motion;
    Vec3f initialVelocity;
    u32 remaining;
    f32 accelerationX;
    f32 accelerationY;
    f32 accelerationZ;

    motion = (Game1844C0MotionExtension *)(arg0 + 1);
    if (motion->flags30 & 1U) {
        initialVelocity = motion->velocity10;
        if (motion->flags30 & 8U) {
            remaining = (u32)gFrameTicks;
            if (remaining != 0U) {
                do {
                    motion->velocity10.x = motion->velocity10.x * motion->damping2C;
                    motion->velocity10.z = motion->velocity10.z * motion->damping2C;
                    remaining -= 1U;
                } while (remaining != 0U);
            }
        }
        if (motion->flags30 & 4U) {
            motion->velocity10.y = motion->velocity10.y + motion->acceleration28 * gFrameTimeStep;
            accelerationY = motion->acceleration28;
        } else {
            accelerationY = 0.0f;
        }
        accelerationX = (motion->velocity10.x - initialVelocity.x) * gFrameTimeStepInverse;
        accelerationZ = (motion->velocity10.z - initialVelocity.z) * gFrameTimeStepInverse;
        arg0->position.x = arg0->position.x + (initialVelocity.x + (0.5f * accelerationX) * gFrameTimeStep) * gFrameTimeStep;
        arg0->position.y = arg0->position.y + (initialVelocity.y + (0.5f * accelerationY) * gFrameTimeStep) * gFrameTimeStep;
        arg0->position.z = arg0->position.z + (initialVelocity.z + (0.5f * accelerationZ) * gFrameTimeStep) * gFrameTimeStep;
    }
    if (motion->flags30 & 2U) {
        motion->value00 = motion->value00 + motion->rate1C * gFrameTimeStep;
        motion->value04 = motion->value04 + motion->rate20 * gFrameTimeStep;
        motion->value08 = motion->value08 + motion->rate24 * gFrameTimeStep;
    }
    return 1;
}
void effect_follow_owner_event(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void animated_model_effect_event(s32 arg0, s32 arg1, u8 arg2) {
    effect_follow_owner_event(arg1, (s32) arg2, arg0 + 0x4C, arg0 + 0x50, arg0);
}
s32 func_15157DC8(AnimatedModelEffect *arg0) {
    func_15157DEC(arg0, (Game1844C0Transform *)(arg0 + 1));
    return 1;
}
void func_15157DEC(AnimatedModelEffect *arg0, Game1844C0Transform *arg1) {
    matrix_rotate(arg0->matrices[gFrameBufferIndex], arg1->angles.x, arg1->angles.y, arg1->angles.z);
    arg0->matrices[gFrameBufferIndex][12] = arg0->position.x;
    arg0->matrices[gFrameBufferIndex][13] = arg0->position.y;
    arg0->matrices[gFrameBufferIndex][14] = arg0->position.z;
    arg0->matrices[gFrameBufferIndex][0] *= arg1->scale;
    arg0->matrices[gFrameBufferIndex][1] *= arg1->scale;
    arg0->matrices[gFrameBufferIndex][2] *= arg1->scale;
    arg0->matrices[gFrameBufferIndex][4] *= arg1->scaleY;
    arg0->matrices[gFrameBufferIndex][5] *= arg1->scaleY;
    arg0->matrices[gFrameBufferIndex][6] *= arg1->scaleY;
    arg0->matrices[gFrameBufferIndex][8] *= arg1->scale;
    arg0->matrices[gFrameBufferIndex][9] *= arg1->scale;
    arg0->matrices[gFrameBufferIndex][10] *= arg1->scale;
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

typedef s32 (*Game1844C0Update)(AnimatedModelEffect *);

s32 life_pickup_update(void *);
s32 animated_model_effect_bob_and_spin(u8 *);
s32 func_150FB29C(struct AnimatedModelEffect *);
s32 life_pickup_build_matrix(struct AnimatedModelEffect *);
s32 func_151D6E60(u8 *);
s32 func_150FB188(void *);
s32 dog_fish_life_pickup_update(s32);
s32 animated_model_allow_draw(s32, s32, s32, s32, s8 *);
s32 animated_model_bind_texture_pair(void *, u8 *, s32, s32, s8 *);
void animated_model_bind_ortho_pair(s32, s32, s32, s32, s32);

/*
 * This unit's complete .data section, 0x8008AD60-0x8008ADD0: two display
 * lists that native code does not reference (the records at 0x8008BF9C,
 * 0x8008C414 and 0x8008C720, which carry this unit's callbacks, point at them)
 * and the update, draw, pre-draw and post-draw callback tables. game_F2730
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

Game1844C0Update gAnimatedModelEffectUpdateCallbacks[] = {
    (Game1844C0Update)animated_model_effect_move,
    (Game1844C0Update)life_pickup_update,
    (Game1844C0Update)animated_model_effect_bob_and_spin,
    (Game1844C0Update)func_150FB29C,
};
Game1844C0Update gAnimatedModelEffectUpdateCallbacks2[] = {
    (Game1844C0Update)func_15157860,
    (Game1844C0Update)func_15157918,
    (Game1844C0Update)life_pickup_build_matrix,
    (Game1844C0Update)func_151D6E60,
    (Game1844C0Update)func_150FB188,
    (Game1844C0Update)func_15157DC8,
    (Game1844C0Update)dog_fish_life_pickup_update,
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
