#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/model_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_clipping_resource_families.md
 */

typedef struct {
    s32 first;
    s32 second;
} ModelEffectTypePair;

/* The two effect kinds (0x19 and 0x48) that model_effect_send_event sends an event to.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const ModelEffectTypePair gModelEffectTypes = { 25, 72 };

typedef struct ModelGroundObject {
    u8 unk_00[0x4F];
    u8 flags;
} ModelGroundObject;

typedef struct ModelEffectState {
    u8 unk_0[0x10];
    f32 groundOffset;
    f32 bounce;
    f32 xzScale;
    f32 yScale;
    f32 rotationX;
    f32 rotationY;
    f32 rotationZ;
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    f32 positionX;
    f32 positionY;
    f32 positionZ;
    u8 unk_44[0xC];
    f32 rotationSpeedX;
    f32 rotationSpeedY;
    f32 rotationSpeedZ;
    u8 unk_5C[4];
    s32 flags;
    s16 timer;
    u8 unk_66[6];
    s32 visibility;
    u8 alpha;
    u8 updateCallback;
    u8 updateCallback2;
    u8 groundCallback;
    u8 unk_74[2];
    u8 expiredCallback;
    u8 impactCallback;
    u8 matrixCallback;
    s8 drawCallback;
    u8 lightMode;
    u8 unk_7B;
    u8 *actor;
    u8 actorKey;
    u8 unk_81;
    s16 fadeTime;
    s16 fadeRate;
    u8 unk_86[6];
    s32 **resourceNode;
    u8 matrices[2][0x40];
    f32 groundHeight;
    u8 groundPoints[0x14];
    s32 groundMaterial;
    u8 unk_12C[4];
    struct ModelGroundObject *groundObject;
    f32 origin[3];
    u8 unk_140[4];
    f32 inverseImpactSpeed;
    u8 collisionFlags;
    u8 impactPhase;
    s8 wallAngle;
    u8 unk_14B;
    u8 lightHeader[4];
} ModelEffectState;

void matrix_build_fixed(s32, f32, f32, f32, f32, f32, f32, f32, f32);

typedef s32 (*ModelEffectUpdateCallback)(ModelEffectState *);
typedef void (*ModelEffectExpiredCallback)(ModelEffectState *);
s32 vector_is_in_world(f32 *);

void model_effect_update(ModelEffectState *state) {
    s32 result;
    u8 dead;
    s16 remaining;

    dead = 0;
    state->flags &= ~0x200000;
    if ((state->flags & 0x10) && (state->collisionFlags & 0x18)) {
        result = gModelEffectImpactCallbacks[state->impactCallback](state);
        if (result == 0) {
            dead = 1;
        }
    } else if (state->updateCallback != 0) {
        result = gModelEffectUpdateCallbacks[state->updateCallback](state);
        if (result == 0) {
            dead = 1;
        }
    }
    if (state->updateCallback2 != 0 && !dead) {
        result = gModelEffectUpdateCallbacks2[state->updateCallback2](state);
        if (result == 0) {
            dead = 1;
        }
    }
    if ((state->flags & 0x80) && !dead) {
        state->timer -= gFrameTicks;
        if (state->timer < 0) {
            dead = 1;
        }
    }
    if ((state->flags & 0x2000) && !dead) {
        remaining = state->timer;
        if (remaining < state->fadeTime) {
            // RULE-EXCEPTION: reuse, result holds the fade alpha after the handler calls (0x15132324 mflo $v0 shares the handler-result register); with no result variable (handler calls inline, separate alpha) 30, result plus a separate alpha 64
            result = remaining * state->fadeRate;
            if (result < state->alpha) {
                state->alpha = result;
            }
        }
    }
    if (!dead && !(state->flags & 0x80000)) {
        dead = !vector_is_in_world(&state->positionX);
    }
    if (dead) {
        if (state->expiredCallback != 0) {
            gModelEffectExpiredCallbacks[state->expiredCallback](state);
        }
        effect_destroy(state);
    }
}

void model_effect_call_free_later(ModelEffect *effect) {
    u8 callbackIndex;

    if (effect->flags & 0x100) {
        callbackIndex = effect->callbackSet;
    } else {
        callbackIndex = 0;
    }
    gModelEffectFreeLaterCallbacks[callbackIndex]();
}

void model_effect_call_free(ModelEffect *effect) {
    u8 callbackIndex;

    if (effect->flags & 0x100) {
        callbackIndex = effect->callbackSet;
    } else {
        callbackIndex = 0;
    }
    gModelEffectFreeCallbacks[callbackIndex]();
}
typedef struct {
    u8 unk_0[0x66];
    u16 modelIndex;
    u8 unk_68[0x24];
    ModelResourceNode *node;
} ModelResourceOwner;

void memory_set_tag(void *, s32);
void model_effect_release_lights(ModelEffect *);

void model_effect_release_resource(u8 *effect) {
    ModelResourceOwner *owner;
    ModelResourceNode *node;

    owner = (ModelResourceOwner *) effect;
    gModelEffectCount--;
    gModelResourceUsers[owner->modelIndex]--;
    if (gModelResourceUsers[owner->modelIndex] == 0) {
        if (owner->node->keepLoaded != 0) {
            gModelResourceUsers[owner->modelIndex] = 1;
        } else {
            display_list_release_textures(
                *(struct TextureIdList **) (gModelResourceTextureLists + (owner->modelIndex * 4)));
            node = owner->node;
            if (node->prev == 0) {
                gModelResourcesHead = node->next;
                if (gModelResourcesHead != 0) {
                    gModelResourcesHead->prev = 0;
                } else {
                    gModelResourcesTail = 0;
                }
            } else {
                node->prev->next = node->next;
                node = owner->node;
                if (node->next != 0) {
                    node->next->prev = node->prev;
                } else {
                    gModelResourcesTail = node->prev;
                }
            }
            memory_set_tag(owner->node->resource, 4);
            memory_set_tag(owner->node, 4);
        }
    }
    model_effect_release_lights((ModelEffect *)owner);
}
void model_effect_release_resource(u8 *arg0);

void model_effect_free_later(void *effect) {
    model_effect_release_resource(effect);
    effect_free_later(effect);
}
void model_effect_free(void *effect) {
    model_effect_release_resource(effect);
    effect_free(effect);
}
void memory_set_tag(void *, s32);

void model_effect_release_lights(ModelEffect *effect) {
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
typedef struct ModelGroundHit {
    f32 height;
    u8 unk_4[0x14];
    s32 material;
    s8 flags;
    s8 active;
    u8 unk_1E[2];
    s32 object;
} ModelGroundHit;

typedef struct {
    u8 unk_0[0x10];
    u8 copy[0x50];
    s32 flags;
    u8 unk_64[0x28];
    ModelResourceNode *node;
    u8 unk_90[0x80];
    ModelGroundHit ground;
    f32 originX;
    f32 originY;
    f32 originZ;
    f32 speed;
    f32 inverseImpactSpeed;
    s8 collisionFlags;
    s8 impactPhase;
    u8 unk_14A[2];
    s32 maxLights;
    s8 lightCount;
    u8 unk_151[3];
    void *lights[4];
    void *ambient;
    s32 lightMask;
} ModelEffectAllocation;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void *memory_alloc(s32, s32, s32, s32);
void memory_free(void *);
void *memcpy(void *, const void *, u32);
s32 model_resource_load_by_lookup_selector(s32, struct ModelResourceNode *, void *);
void *light_alloc_array(s32);
void effect_unlink(void *);

void *model_effect_create_with_params(ModelEffectParams *src, s32 maxLights, s32 lightMask, ModelGroundHit *ground,
                                      s32 payloadSize, u8 eventKey,
                    s32 group) {
    ModelEffectAllocation *obj;
    ModelResourceNode *node;
    s32 i;

    if (gModelEffectCount >= 0x12D) {
        return NULL;
    }
    obj = effect_create((src->flags & 0x4000) ? 0x48 : 0x19, group, payloadSize + 0x170, 1, eventKey,
                        (src->flags & 0x400000) ? 2 : 1);
    if (obj == NULL) {
        return NULL;
    }
    if (gModelResourceUsers[src->modelIndex] == 0) {
        node = memory_alloc(0x10, 1, 2, (src->flags & 0x400000) ? 2 : 1);
        if (node == NULL) {
            effect_unlink(obj);
            memory_free(obj);
            return NULL;
        }
        if (model_resource_load_by_lookup_selector(src->modelIndex, node, obj) != 0) {
            node->next = gModelResourcesHead;
            if (node->next != NULL) {
                node->next->prev = node;
            } else {
                gModelResourcesTail = node;
            }
            gModelResourcesHead = node;
            node->prev = NULL;
            node->index = src->modelIndex;
            if (src->flags & 0x100000) {
                if (gLevel == LEVEL_W1_WINDMILL_EXPLODED || gLevel == LEVEL_THE_WINDMILL || gLevel == LEVEL_W2_HARBOUR || gMultiplayer != 0 ||
                    gLevel == LEVEL_W1_BRONTO_CAVERN) {
                    node->keepLoaded = 0;
                } else {
                    node->keepLoaded = 1;
                }
            } else {
                node->keepLoaded = 0;
            }
        } else {
            effect_unlink(obj);
            memory_free(obj);
            memory_free(node);
            return NULL;
        }
    } else {
        s32 count;

        node = gModelResourcesHead;
        count = 100;
        while (node->index != src->modelIndex) {
            count--;
            node = node->next;
            if (count <= 0) {
                break;
            }
        }
        if (count <= 0) {
            effect_unlink(obj);
            memory_free(obj);
            return NULL;
        }
    }
    gModelResourceUsers[src->modelIndex]++;
    obj->node = node;
    memcpy(obj->copy, src, 0x7C);
    obj->impactPhase = 0;
    obj->originX = 0.0f;
    obj->originY = 0.0f;
    obj->originZ = 0.0f;
    obj->speed = sqrtf(src->velocity.x * src->velocity.x + src->velocity.y * src->velocity.y + src->velocity.z * src->velocity.z);
    obj->collisionFlags = 0;
    obj->inverseImpactSpeed = 1.0f;
    if (ground != NULL) {
        obj->ground = *ground;
    } else {
        obj->ground.height = -10000.0f;
        obj->ground.object = 0;
        obj->ground.active = 0;
        obj->ground.flags = 0;
        obj->ground.material = 0;
    }
    gModelEffectCount++;
    obj->lightCount = 0;
    obj->maxLights = maxLights;
    obj->lightMask = lightMask;
    for (i = 0; i < 4; i++) {
        obj->lights[i] = NULL;
    }
    obj->ambient = NULL;
    if (maxLights != 0) {
        for (i = 0; i <= gViewLastIndex; i++) {
            obj->lights[i] = light_alloc_array(maxLights);
        }
        obj->ambient = light_alloc_ambient();
    }
    obj->flags &= ~0x200000;
    return obj;
}
void *model_effect_create_with_params(ModelEffectParams *, s32, s32, ModelGroundHit *, s32, u8, s32);

void *model_effect_create(ModelEffectParams *src, s32 maxLights, s32 lightMask, s32 payloadSize, u8 eventKey,
                          s32 group) {
    return model_effect_create_with_params(src, maxLights, lightMask, 0, payloadSize, eventKey, group);
}
typedef s32 (*ModelMatrixCallback)(void *, void *);

void model_effect_update_matrix(ModelEffectState *state) {
    s32 visibility;
    s32 flags;
    s32 matrixResult;

    state->flags &= ~0x200000;
    if (!(state->flags & 0x20000) && (!(state->flags & 0x400) || ((visibility = state->visibility) == 0) ||
         view_mask_is_hidden((s16 *)visibility) == 0)) {
        flags = *(u32 *)&state->flags;
        if (flags & 0x80000) {
            state->flags = flags | 0x200000;
            return;
        }
        matrixResult = gModelEffectMatrixCallbacks[state->matrixCallback](
            (u8 *)state + (gFrameBufferIndex << 6) + 0x90, state);
        if (matrixResult == -1) {
            effect_destroy(state);
            return;
        }
        if (matrixResult == 0) {
            state->flags &= 0xFFFBFFFF;
            return;
        }
        state->flags |= 0x240000;
    }
}

s32 *render_set_geometry_mode(s32 *, s32, s32);
void *render_set_env_color(void *, s32, s32, s32, s32, u8 *);
s32 effect_draw_lights(s32, u8 *, u8, u8 *, u8, s16, f32 *, u8, s32);
typedef s32 *(*ModelEffectDrawCallback)(s32 *, ModelEffectState *, s32);

typedef struct ModelDrawCommand {
    u32 w0;
    u32 w1;
} ModelDrawCommand;

s32 *model_effect_draw(s32 *gdl, ModelEffectState *effect, s16 viewport) {
    ModelEffectState *state = effect;
    u8 enabled;

    if (!(state->flags & 0x200000)) {
        return gdl;
    }
    if (state->flags & 0x20000) {
        return gdl;
    }
    if (!(state->flags & 0x40000)) {
        return gdl;
    }
    enabled = 1;
    if (state->alpha < 0xFF) {
        { ModelDrawCommand *command = (ModelDrawCommand *)gdl; gdl += 2; command->w0 = 0xDB060020; command->w1 = (u32)&gModelEffectFadedRenderLists; }
    } else {
        { ModelDrawCommand *command = (ModelDrawCommand *)gdl; gdl += 2; command->w0 = 0xDB060020; command->w1 = (u32)&gModelEffectFullAlphaRenderLists; }
    }
    if (state->flags & 0x10000) {
        if (state->drawCallback != -1) {
            gdl = gModelEffectDrawCallbacks[state->drawCallback](gdl, state, viewport);
        }
    }
    gdl = render_set_env_color(gdl, 0, 0, 0, state->alpha, &enabled);
    gdl = render_set_geometry_mode(gdl,
        ((state->flags & 0x800) ? 0x20000 : 0) | ((state->flags & 0x1000) ? 0x400000 : 0) | 1 | 4 | 0x200000,
        ((state->flags & 0x800) ? 0 : 0x20000) | ((state->flags & 0x1000) ? 0 : 0x400000) |
            0x600 | 0x10000 | 0x40000 | 0x80000);
    if (state->flags & 0x800) {
        gdl = (s32 *)effect_draw_lights((s32)gdl, state->lightHeader, state->lightMode, state->actor,
               state->actorKey, viewport,
                                    &state->positionX, (state->flags & 0x1000) ? 1 : 0, state->groundMaterial);
    }
    { ModelDrawCommand *command = (ModelDrawCommand *)gdl; gdl += 2; command->w0 = 0xDA380003; command->w1 = (u32)state->matrices[gFrameBufferIndex]; }
    { ModelDrawCommand *command = (ModelDrawCommand *)gdl; gdl += 2; command->w0 = 0xDE000000; command->w1 = **state->resourceNode; }
    return gdl;
}
void *memcpy(void *, const void *, u32);
s32 collision_find_ground(f32 *, u16, f32, void *);
f32 math_atan2(f32, f32);
s32 actor_collide_with_triangles(f32, f32, f32, void *, s32, s32);

typedef struct {
    s16 vertices[9];
} ModelGroundTriangle;

typedef struct {
    s32 interactionState;
    u8 unk_4[0x10];
    Vec3f position;
    u8 unk_20[8];
    f32 heightAboveGround;
    u8 unk_2C[0xB8];
    s16 collisionRadius;
    s16 collisionHalfHeight;
    u8 unk_E8[0x10];
    s32 noShoveFlags;
    u8 unk_FC[0x50];
    f32 xzScale;
    f32 yScale;
    u8 unk_154[0x2C];
    f32 groundY;
    u8 unk_184[4];
    s32 groundTriangle;
    ModelGroundTriangle groundVertices;
    u8 unk_19E[0x192];
} ModelCollisionProbe;

s32 model_effect_move_and_collide(ModelEffect *model) {
    Vec3f prior;
    Vec3f test;
    ModelCollisionProbe probe;
    f32 speed;

    if (model->flags & 7) {
        memcpy(&prior, &model->position, 0xC);
    }
    if (model->flags & 8) {
        model->velocity.y += model->gravity * gFrameTimeStep;
    }
    if (model->flags & 0x20) {
        model->position.x += model->velocity.x * gFrameTimeStep;
        model->position.y += model->velocity.y * gFrameTimeStep;
        model->position.z += model->velocity.z * gFrameTimeStep;
    }
    if (model->flags & 0x40) {
        model->rotation.x += model->rotationSpeed.x * gFrameTimeStep;
        model->rotation.y += model->rotationSpeed.y * gFrameTimeStep;
        model->rotation.z += model->rotationSpeed.z * gFrameTimeStep;
    }
    if (model->flags & 7) {
        test.x = model->position.x;
        test.y = prior.y;
        test.z = model->position.z;
        if (collision_find_ground(&test.x, 0, model->position.y - model->groundOffset, &model->ground) != 0) {
            if (model->ground.active == 1 || (model->ground.active == 2 && (model->ground.flags & 1))) {
                model->collisionFlags |= 1;
                if (model->flags & 0x10) {
                    speed = sqrtf(model->velocity.x * model->velocity.x +
                                  model->velocity.y * model->velocity.y +
                                  model->velocity.z * model->velocity.z);
                    if (speed > 1.0f) {
                        model->collisionFlags |= 8;
                        model->speed = speed;
                        model->inverseImpactSpeed = 1.0f / speed;
                    }
                }
                if (model->groundCallback != 0 &&
                    gModelEffectGroundCallbacks[model->groundCallback](model, prior.x, prior.y, prior.z,
                                                   model->ground.height, model->ground.points) == 0) {
                    return 0;
                }
                if (model->flags & 0x10) {
                    memcpy(&model->origin, &model->position, 0xC);
                }
            }
            if (model->ground.active == 3) {
                model->collisionFlags |= 2;
                if (model->secondListCallback != 0 &&
                    gModelEffectSecondListCallbacks[model->secondListCallback](model, prior.x, prior.y, prior.z,
                                                   model->ground.height) == 0) {
                    return 0;
                }
            }
        }
        if (model->flags & 4) {
            probe.interactionState = 4;
            probe.position.x = model->position.x;
            probe.position.y = model->position.y;
            probe.position.z = model->position.z;
            probe.groundTriangle = 0;
            probe.groundVertices = *(ModelGroundTriangle *)model->ground.points;
            probe.heightAboveGround = 1.0f;
            probe.xzScale = 1.0f;
            probe.collisionRadius = model->groundOffset;
            probe.yScale = 1.0f;
            probe.collisionHalfHeight = model->groundOffset;
            if (model->ground.flags & 2) {
                probe.groundY = model->ground.height;
            } else {
                probe.groundY = -10000.0f;
            }
            probe.noShoveFlags = 0;
            if (actor_collide_with_triangles(prior.x, prior.y, prior.z, &probe, 0, 0) != 0) {
                model->collisionFlags |= 4;
                if (model->flags & 0x10) {
                    speed = sqrtf(model->velocity.x * model->velocity.x +
                                  model->velocity.y * model->velocity.y +
                                  model->velocity.z * model->velocity.z);
                    if (speed > 1.0f) {
                        model->collisionFlags |= 0x10;
                        model->speed = speed;
                        model->inverseImpactSpeed = 1.0f / speed;
                        model->wallAngle = math_atan2(probe.position.x - model->position.x,
                            probe.position.z - model->position.z) * 40.743664f;
                    }
                }
                if (model->wallCallback != 0 &&
                    gModelEffectWallCallbacks[model->wallCallback](model, &probe, prior.x, prior.y, prior.z) == 0) {
                    return 0;
                }
                if (model->flags & 0x10) {
                    memcpy(&model->origin, &model->position, 0xC);
                }
            }
        }
    }
    return 1;
}
void *memcpy(void *, const void *, u32);

s32 model_effect_update_impact(ModelEffectState *state) {
    s32 unused;
    f32 amplitude;
    f32 cosine;
    f32 sine;

    state->scaleX = 1.0f;
    state->scaleY = 1.0f;
    state->scaleZ = 1.0f;
    if (state->flags & 0x40) {
        state->rotationX += state->rotationSpeedX * gFrameTimeStep;
        state->rotationY += state->rotationSpeedY * gFrameTimeStep;
        state->rotationZ += state->rotationSpeedZ * gFrameTimeStep;
    }
    state->impactPhase += (s32)(576.0f * state->inverseImpactSpeed) * gFrameTicks;
    if (state->impactPhase < 0x80) {
        amplitude = effect_cos_byte((u8)(state->impactPhase - 0x40));
        amplitude = (1.0f - state->bounce) * (1.0f - state->inverseImpactSpeed) * amplitude;
        if (state->collisionFlags & 8) {
            state->scaleX *= 1.0f + amplitude;
            state->scaleY *= 1.0f - amplitude;
            state->scaleZ *= 1.0f + amplitude;
            state->positionY = state->origin[1] - amplitude * state->groundOffset;
        }
        if (state->collisionFlags & 0x10) {
            cosine = effect_cos_byte((u8)(state->wallAngle - 0x40));
            sine = effect_cos_byte((u8)state->wallAngle);
            state->scaleX *= 1.0f - amplitude;
            state->scaleY *= 1.0f + amplitude;
            state->scaleZ *= 1.0f - amplitude;
            state->positionX = state->origin[0] - (amplitude * state->groundOffset) * sine;
            state->positionZ = state->origin[2] + (amplitude * state->groundOffset) * cosine;
return_active:
            return 1;
        }
    } else {
        memcpy(&state->positionX, state->origin, 0xC);
        state->impactPhase = 0;
        state->collisionFlags &= 0xFFE7;
    }
    return 1;
}

s32 model_effect_build_scaled_matrix(void *matrix, ModelEffectState *state) {
    matrix_build_fixed_scaled(matrix, state->xzScale, state->yScale, state->rotationX,
        state->rotationY, state->rotationZ, state->scaleX, state->scaleY,
        state->scaleZ, state->positionX, state->positionY, state->positionZ);
    return 1;
}
void swinging_beam_lamp_start_ramp(void *);
typedef void (*ModelEffectEventCallback)(void *, void *, u8);

void model_effect_call_event(ModelEffect *effect, EffectEvent *packet, u8 eventId) {
    ModelEffectEventCallback callback;
    s32 index;

    if (eventId == 0x1B && effect->modelIndex == 0x22) {
        swinging_beam_lamp_start_ramp(effect);
    }
    if (eventId == 0x2D) {
        // RULE-EXCEPTION: copy, a pointer local here puts index at 24(sp) (sw $v0,24($sp)); with packet it is at 28(sp)
        EffectEvent *event = packet;
        Actor *cur = event->subject.actor;

        if (cur == effect->actor) {
            effect->actor = event->unk_04.actor;
            effect->actorKey = event->unk_09;
        } else if (effect->actor == event->unk_04.actor) {
            effect->actor = cur;
            effect->actorKey = event->unk_08;
        }
    } else if (eventId == 0) {
        Actor *cur = packet->subject.actor;

        if (cur == effect->actor ||
            packet->unk_04.key == effect->actorKey) {
            effect->actor = 0;
            effect->actorKey = 0;
        }
    }
    index = (effect->flags & 0x100) ? effect->callbackSet : 0;
    callback = gModelEffectEventCallbacks[index];
    if (callback != 0) {
        callback(effect, packet, eventId);
    }
}
s32 *asset_load_relocated(u32 *, s32, s32 *, s32, ...);
s32 display_list_load_textures(s32, s32, s32, s32, void *);
void display_list_relocate(s8 *, s32);

/*
 * Look up the bank 9 asset by model index and load it into the resource node.
 * A null load returns zero. The caller supplies the index without a bounds check.
 */
s32 model_resource_load_by_lookup_selector(s32 modelIndex, ModelResourceNode *node, void *effect) {
    u32 sp2C;
    s32 sp28;

    node->resource = asset_load_relocated(&sp2C, 0, &sp28, 2, 9, gModelResourceAssetIndices[modelIndex]);
    if (node->resource == NULL) {
        return 0;
    }
    display_list_load_textures(*(s32 *)node->resource, 0, 1, 0x3E, gModelResourceTextureLists + modelIndex * 4);
    display_list_relocate(*(s8 **)node->resource, (s32)node->resource);
    return 1;
}

s32 model_effect_build_matrix(s32 matrix, ModelEffectState *state) {
    matrix_build_fixed(matrix, state->xzScale, state->yScale, state->rotationX,
                  state->rotationY, state->rotationZ, state->positionX,
                  state->positionY, state->positionZ);
    return 1;
}

s32 model_effect_move(ModelEffect *model) {
    f32 *rate = &gFrameTimeStep;

    model->position.x += model->velocity.x * *rate;
    model->position.y += (model->velocity.y * *rate) + (model->gravity * *rate * *rate * 0.5f);
    model->position.z += model->velocity.z * *rate;
    model->velocity.y += model->gravity * *rate;
    model->rotation.x += model->rotationSpeed.x * *rate;
    model->rotation.y += model->rotationSpeed.y * *rate;
    model->rotation.z += model->rotationSpeed.z * *rate;
    return 1;
}
s32 model_effect_move(ModelEffect *);
s32 collision_find_ground(f32 *, u16, f32, void *);
typedef s32 (*ModelGroundCallback)(void *, f32, f32, f32, f32, void *);

s8 model_effect_move_and_test_ground(ModelEffectState *state) {
    s8 result;
    Vec3f prior;
    Vec3f test;
    s32 blocked;
    ModelGroundObject *object;

    result = 1;
    prior = *(Vec3f *)&state->positionX;
    model_effect_move((ModelEffect *)state);
    if ((state->flags & 1) && state->groundCallback && (state->positionY < prior.y)) {
        test.x = state->positionX;
        test.y = state->groundOffset + prior.y;
        test.z = state->positionZ;
        if (collision_find_ground(&test.x, 0, state->positionY - state->groundOffset, &state->groundHeight) != 0) {
            blocked = 0;
            if (state->groundObject != NULL) {
                object = state->groundObject;
                if ((object->flags & 0x60) == 0x40) {
                    blocked = 1;
                }
            }
            if (blocked == 0) {
                result = gModelEffectGroundCallbacks[state->groundCallback](state, prior.x, prior.y, prior.z,
                                                      state->groundHeight, state->groundPoints);
            }
        }
    }
    return result;
}
s32 model_effect_bounce(ModelEffect *effect, s32 priorX, s32 priorY, s32 priorZ, f32 groundHeight) {
    f32 bounce;

    effect->position.y = (effect->groundOffset + groundHeight);
    bounce = effect->bounce;
    effect->velocity.x = (effect->velocity.x * bounce);
    effect->velocity.y = (effect->velocity.y * -bounce);
    effect->velocity.z = (effect->velocity.z * bounce);
    effect->rotationSpeed.x = (effect->rotationSpeed.x * bounce);
    effect->rotationSpeed.y = (effect->rotationSpeed.y * bounce);
    effect->rotationSpeed.z = (effect->rotationSpeed.z * bounce);
    return 1;
}
s32 model_effect_stop_on_ground(ModelEffect *effect, s32 priorX, s32 priorY, s32 priorZ, f32 groundHeight) {
    effect->position.y = effect->groundOffset + groundHeight;
    effect->velocity.x = 0.0f;
    effect->velocity.y = 0.0f;
    effect->velocity.z = 0.0f;
    effect->rotationSpeed.x = 0.0f;
    effect->rotationSpeed.y = 0.0f;
    effect->rotationSpeed.z = 0.0f;
    return 1;
}
void matrix_to_fixed(void *, s32);

s32 model_effect_copy_joint_matrix(void *destMatrix, ModelEffect *effect) {
    f32 matrix[18];
    f32 (*jointMatrices)[4][4];
    Actor *actor;

    actor = effect->actor;
    if ((actor == 0) || (actor->interaction_state == 0) ||
        (actor->id == 0xFF) ||
        (actor->unique_id != effect->actorKey)) {
        return -1;
    }
    jointMatrices = actor->jointMatrices;
    if (jointMatrices == NULL) {
        return 0;
    }
    if ((actor->hiddenViews & 0xF) == 0xF) {
        return 0;
    }
    if (gActorMatricesFixed != 0) {
        memcpy(destMatrix,
                      jointMatrices[*(u8 *)(effect + 1)],
                      0x40);
    } else {
        memcpy(matrix,
                      jointMatrices[*(u8 *)(effect + 1)],
                      0x40);
        matrix[3] = 0.0f;
        matrix[7] = 0.0f;
        matrix[11] = 0.0f;
        matrix[15] = 1.0f;
        matrix_to_fixed(matrix, (s32)destMatrix);
    }
    return 1;
}
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 model_effect_bounce_until_slow(ModelEffect *effect, f32 priorX, f32 priorY, f32 priorZ,
                                   f32 groundHeight, s32 points) {
    f32 verticalSpeed;
    f32 bounce;

    bounce = effect->bounce;
    effect->position.y = (effect->groundOffset + groundHeight);
    effect->velocity.x = (effect->velocity.x * bounce);
    effect->velocity.y = (effect->velocity.y * -bounce);
    effect->velocity.z = (effect->velocity.z * bounce);
    effect->rotationSpeed.x = (effect->rotationSpeed.x * bounce);
    effect->rotationSpeed.y = (effect->rotationSpeed.y * bounce);
    effect->rotationSpeed.z = (effect->rotationSpeed.z * bounce);
    verticalSpeed = fabsf(effect->velocity.y);
    if (verticalSpeed < 4.0f) {
        effect->velocity.x = 0.0f;
        effect->flags = (effect->flags & ~0x69);
        effect->velocity.y = 0.0f;
        effect->velocity.z = 0.0f;
        effect->rotationSpeed.x = 0.0f;
        effect->rotationSpeed.y = 0.0f;
        effect->rotationSpeed.z = 0.0f;
        effect->gravity = 0.0f;
    }
    return 1;
}
s32 model_effect_bounce_until_slow(ModelEffect *, f32, f32, f32, f32, s32);
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);

s32 model_effect_bounce_with_sound(void *effect, f32 priorX, f32 priorY, f32 priorZ, f32 groundHeight, s32 points) {
    model_effect_bounce_until_slow(effect, priorX, priorY, priorZ, groundHeight, points);
    if (random_u32() & 1) {
        sound_play((random_u32() % 9U) + 0x2DE, 0x2EE0U, 0, 0, 0,
                      priorX, priorY, priorZ, 0x1F4, 0x3E8);
    }
    return 1;
}
s32 fragment_bounce_with_sound(void *effect, f32 priorX, f32 priorY, f32 priorZ, f32 groundHeight, s32 points) {
    model_effect_bounce_until_slow(effect, priorX, priorY, priorZ, groundHeight, points);
    if (random_u32() & 1) {
        sound_play((random_u32() % 10U) + 0x1B8, 0x5DC0U, 0, 0, 0,
                      (s32)priorX, (s32)priorY, (s32)priorZ, 0x1F4, 0x3E8);
    }
    return 1;
}
void model_effect_destroy_with_actor_event(ModelEffect *effect, EffectEvent *payload, u8 eventId) {
    s32 subjectAddress;

    if (eventId == 0) {
        subjectAddress = payload->subject.address;
        if ((subjectAddress == (s32)effect->actor) ||
            (effect->actorKey == payload->unk_04.key)) {
            effect_destroy(effect);
        }
    }
}
void effect_send_event(void *, s32, s32, u8);

void model_effect_send_event(s32 event, u8 code) {
    ModelEffectTypePair types;

    types = gModelEffectTypes;
    effect_send_event(&types, 2, event, code);
}
/* Call context: model_effect_bind_texture: unique active project prototype */
s32 model_effect_bind_texture(s32, u16, u8, s32);

/* What model_effect_bind_texture draws with: a row of gTextureSources, a segment and a minimum asset user count. */
typedef struct ModelTextureBinding {
    u16 texture;
    u8 segment;
    s32 minUsers;
} ModelTextureBinding;

/* The binding starts one word into this payload. */
typedef struct ModelOffsetTexture {
    u8 unk_00[4];
    ModelTextureBinding use;
} ModelOffsetTexture;

void model_effect_bind_payload_texture(s32 gdl, ModelEffect *effect, s32 viewport) {
    model_effect_bind_texture(gdl, ((ModelTextureBinding *)(effect + 1))->texture,
                              ((ModelTextureBinding *)(effect + 1))->segment,
                              ((ModelTextureBinding *)(effect + 1))->minUsers);
}
/* Call context: model_effect_bind_texture: unique active project prototype */

void model_effect_bind_offset_texture(s32 gdl, ModelEffect *effect, s32 viewport) {
    model_effect_bind_texture(gdl, ((ModelOffsetTexture *)(effect + 1))->use.texture,
                              ((ModelOffsetTexture *)(effect + 1))->use.segment,
                              ((ModelOffsetTexture *)(effect + 1))->use.minUsers);
}
typedef struct Game15F680TextureLocals {
    s32 offset;
    u8 pad4[6];
    u8 count;
    u8 mode;
} Game15F680TextureLocals;

s32 flat_asset_load(s32, s32 *, s32, s32);

s32 model_effect_bind_texture(s32 gdl, u16 texture, u8 segment, s32 minUsers) {
    s32 source;
    u8 format;
    u8 size;
    s32 data;
    s32 unpackedSize;

    source = *gTextureSources[texture].image.table;
    format = gTextureSources[texture].format;
    size = gTextureSources[texture].size;
    data = flat_asset_load(source, &unpackedSize, minUsers, 0);
    { ModelDrawCommand *command = (ModelDrawCommand *)gdl; gdl += sizeof(ModelDrawCommand); command->w0 = _SHIFTL(0xDB, 24, 8) | _SHIFTL(6, 16, 8) | _SHIFTL(segment * 4, 0, 16); command->w1 = data; }
    if (format == 2) {
        { ModelDrawCommand *command = (ModelDrawCommand *)gdl; gdl += sizeof(ModelDrawCommand); command->w0 = _SHIFTL(0xDB, 24, 8) | _SHIFTL(6, 16, 8) | _SHIFTL((segment + 1) * 4, 0, 16); command->w1 = data + unpackedSize - (size == 1 ? 0x200 : 0x20); }
    }
    return gdl;
}
s32 model_effect_bind_texture(s32, u16, u8, s32);               /* extern */

/* The payload of a model that changes textures: the first `count` entries are in use. */
typedef struct ModelTextureList {
    u8 count;
    u8 unk_01[3];
    ModelTextureBinding uses[1];
} ModelTextureList;

s32 model_effect_bind_texture_list(s32 gdl, ModelEffect *effect, s32 viewport) {
    s32 index;
    ModelTextureBinding *use;
    ModelTextureList *records;
    u8 *countPtr;
    s32 next;

    records = (ModelTextureList *)(effect + 1);
    countPtr = &records->count;
    index = 0;
    if (records->count > 0) {
        do {
            use = &records->uses[index];
            next = model_effect_bind_texture(gdl, use->texture, use->segment, use->minUsers);
            index = (u8)(index + 1);
            gdl = next;
        } while (index < *countPtr);
    }
    return gdl;
}

typedef s32 (*ModelWallCallback)(void *, void *, f32, f32, f32);
typedef void (*ModelEffectFreeCallback)(void);

s32 model_effect_move_with_gravity_and_spin(ModelEffect *);
s32 ground_impact_fragment_update(ModelEffect *);
s32 stomp_fragment_update(ModelEffect *);
void pulsing_model_2_update(void *);
void pulsing_model_3_update(ModelEffect *);
s32 impact_ring_fragment_update(ModelEffect *);
s32 swinging_beam_lamp_swing(ModelEffect *);
s32 rocket_update(ModelEffect *);
s32 shot_impact_model_swing(u8 *);
s32 model_effect_bob_and_spin(void *);
s32 model_effect_update_expanding(u8 *);
s32 lab_model_update_swing(ModelEffect *);
s32 model_effect_move_and_test_mark_height(void *);
s32 model_effect_update_pulse(u8 *);
s32 slow_bullet_update(void *);
s32 cutscene_slow_bullet_update(void *);
s32 cutscene_track_model_update(void *);
s32 drifting_model_update(void *);
s32 model_effect_update_animation_e9(ModelEffect *);
s32 dog_fish_life_model_update(ModelEffect *);
s32 model_0d_debris_track_conker(void *);
s32 falling_fragment_split_at_ground(void *);
s32 fragment_test_ground_height(void *);
s32 fragment_fade_by_height_and_time(void *);
s32 explosion_debris_update_trail(void *);
s32 spark_model_alpha_from_light(void *);
s32 drifting_model_update_fade_and_sound(void *);
s32 model_0d_debris_hit_ground(void *, f32, f32, f32, f32, s32);
s32 model_effect_bounce_or_settle(ModelEffect *, s32, s32, s32, f32);
s32 model_effect_bounce_on_ground(void *, s32, s32, s32, f32, void *);
s32 explosion_debris_hit_ground(void *, f32, s32, f32, f32);
s32 pipe_fragment_hit_ground(void *, s32, s32, s32, f32);
s32 head_model_land(void *, s32, s32, s32, f32, s32);
s32 head_part_land(void *, s32, s32, s32, f32, s32);
s32 rock_fragment_break_on_ground(void *, s32, s32, s32, f32);
s32 impact_debris_split_or_bounce(ModelEffect *, f32, f32, f32, f32, s32);
s32 model_0d_debris_hit_wall(void *, void *, f32, f32, f32);
void explosion_debris_expire(void *);
void pulsing_model_2_stop_sound(ModelEffect *);
s32 model_effect_matrix_look_at_point(void *, void *);
s32 model_effect_set_identity_matrix(void *, s32);
s32 swinging_beam_lamp_build_matrix(s32, void *);
void rocket_free_later(void *);
void cutscene_model_with_trail_free_later(void *);
void rocket_free(void *);
void cutscene_model_with_trail_free(void *);
void rocket_receive_event(u8 *, u8 *, u8);
void fragment_model_event(void *, s32, u8);
void drifting_model_event(void *, u8, u8);
s32 model_effect_sway_rotation_xz(ModelEffectState *);

/*
 * This unit's complete .data section, the particle callback tables at
 * 0x800898B0-0x80089A1C plus end-of-object padding to 0x80089A20.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
ModelEffectUpdateCallback gModelEffectUpdateCallbacks[] = {
    NULL,
    (ModelEffectUpdateCallback)model_effect_move_and_collide,
    (ModelEffectUpdateCallback)model_effect_move_with_gravity_and_spin,
    (ModelEffectUpdateCallback)ground_impact_fragment_update,
    (ModelEffectUpdateCallback)stomp_fragment_update,
    (ModelEffectUpdateCallback)pulsing_model_2_update,
    (ModelEffectUpdateCallback)pulsing_model_3_update,
    (ModelEffectUpdateCallback)impact_ring_fragment_update,
    (ModelEffectUpdateCallback)model_effect_move,
    (ModelEffectUpdateCallback)swinging_beam_lamp_swing,
    (ModelEffectUpdateCallback)rocket_update,
    (ModelEffectUpdateCallback)model_effect_sway_rotation_xz,
    (ModelEffectUpdateCallback)shot_impact_model_swing,
    (ModelEffectUpdateCallback)model_effect_move_and_test_ground,
    (ModelEffectUpdateCallback)model_effect_bob_and_spin,
    (ModelEffectUpdateCallback)model_effect_update_expanding,
    (ModelEffectUpdateCallback)lab_model_update_swing,
    (ModelEffectUpdateCallback)model_effect_move_and_test_mark_height,
    (ModelEffectUpdateCallback)model_effect_update_pulse,
    (ModelEffectUpdateCallback)slow_bullet_update,
    (ModelEffectUpdateCallback)cutscene_slow_bullet_update,
    (ModelEffectUpdateCallback)cutscene_track_model_update,
    (ModelEffectUpdateCallback)drifting_model_update,
    (ModelEffectUpdateCallback)model_effect_update_animation_e9,
    (ModelEffectUpdateCallback)dog_fish_life_model_update,
};
ModelEffectUpdateCallback gModelEffectUpdateCallbacks2[] = {
    NULL,
    (ModelEffectUpdateCallback)model_0d_debris_track_conker,
    (ModelEffectUpdateCallback)falling_fragment_split_at_ground,
    (ModelEffectUpdateCallback)fragment_test_ground_height,
    (ModelEffectUpdateCallback)fragment_fade_by_height_and_time,
    (ModelEffectUpdateCallback)explosion_debris_update_trail,
    (ModelEffectUpdateCallback)spark_model_alpha_from_light,
    (ModelEffectUpdateCallback)drifting_model_update_fade_and_sound,
};
s32 (*gModelEffectGroundCallbacks[])(void *, f32, f32, f32, f32, void *) = {
    NULL,
    (ModelGroundCallback)model_0d_debris_hit_ground,
    (ModelGroundCallback)model_effect_bounce_or_settle,
    (ModelGroundCallback)model_effect_bounce_on_ground,
    (ModelGroundCallback)explosion_debris_hit_ground,
    (ModelGroundCallback)pipe_fragment_hit_ground,
    (ModelGroundCallback)model_effect_bounce,
    (ModelGroundCallback)model_effect_stop_on_ground,
    (ModelGroundCallback)head_model_land,
    (ModelGroundCallback)head_part_land,
    (ModelGroundCallback)model_effect_bounce_until_slow,
    (ModelGroundCallback)fragment_bounce_with_sound,
    (ModelGroundCallback)model_effect_bounce_with_sound,
    (ModelGroundCallback)rock_fragment_break_on_ground,
    (ModelGroundCallback)impact_debris_split_or_bounce,
};
s32 (*gModelEffectSecondListCallbacks[])(void *, f32, f32, f32, f32) = {
    NULL,
};
s32 (*gModelEffectWallCallbacks[])(void *, void *, f32, f32, f32) = {
    NULL,
    (ModelWallCallback)model_0d_debris_hit_wall,
};
ModelEffectExpiredCallback gModelEffectExpiredCallbacks[] = {
    NULL,
    (ModelEffectExpiredCallback)explosion_debris_expire,
    (ModelEffectExpiredCallback)pulsing_model_2_stop_sound,
};
ModelEffectUpdateCallback gModelEffectImpactCallbacks[] = {
    (ModelEffectUpdateCallback)model_effect_update_impact,
};
s32 (*gModelEffectMatrixCallbacks[])(void *, void *) = {
    (ModelMatrixCallback)model_effect_build_scaled_matrix,
    (ModelMatrixCallback)model_effect_matrix_look_at_point,
    (ModelMatrixCallback)model_effect_build_matrix,
    (ModelMatrixCallback)model_effect_set_identity_matrix,
    (ModelMatrixCallback)swinging_beam_lamp_build_matrix,
    (ModelMatrixCallback)model_effect_copy_joint_matrix,
};
ModelEffectDrawCallback gModelEffectDrawCallbacks[] = {
    (ModelEffectDrawCallback)model_effect_bind_payload_texture,
    (ModelEffectDrawCallback)model_effect_bind_offset_texture,
    (ModelEffectDrawCallback)model_effect_bind_texture_list,
};
void (*gModelEffectFreeLaterCallbacks[])(void) = {
    (ModelEffectFreeCallback)model_effect_free_later,
    (ModelEffectFreeCallback)rocket_free_later,
    (ModelEffectFreeCallback)model_effect_free_later,
    (ModelEffectFreeCallback)model_effect_free_later,
    (ModelEffectFreeCallback)model_effect_free_later,
    (ModelEffectFreeCallback)model_effect_free_later,
    (ModelEffectFreeCallback)model_effect_free_later,
    (ModelEffectFreeCallback)cutscene_model_with_trail_free_later,
    (ModelEffectFreeCallback)model_effect_free_later,
};
void (*gModelEffectFreeCallbacks[])(void) = {
    (ModelEffectFreeCallback)model_effect_free,
    (ModelEffectFreeCallback)rocket_free,
    (ModelEffectFreeCallback)model_effect_free,
    (ModelEffectFreeCallback)model_effect_free,
    (ModelEffectFreeCallback)model_effect_free,
    (ModelEffectFreeCallback)model_effect_free,
    (ModelEffectFreeCallback)model_effect_free,
    (ModelEffectFreeCallback)cutscene_model_with_trail_free,
    (ModelEffectFreeCallback)model_effect_free,
};
void (*gModelEffectEventCallbacks[])(void *, void *, u8) = {
    NULL,
    (ModelEffectEventCallback)rocket_receive_event,
    NULL,
    NULL,
    NULL,
    (ModelEffectEventCallback)model_effect_destroy_with_actor_event,
    (ModelEffectEventCallback)fragment_model_event,
    NULL,
    (ModelEffectEventCallback)drifting_model_event,
};
