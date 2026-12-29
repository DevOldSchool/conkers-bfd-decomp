#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_15F680.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_clipping_resource_families.md
 */

typedef struct {
    s32 field0;
    s32 field4;
} Func15133E3CData;

/* The two effect kinds (0x19 and 0x48) that model_effect_send_event sends an event to.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Func15133E3CData gModelEffectTypes = { 25, 72 };

typedef struct Game15F680HitObject {
    u8 unk_00[0x4F];
    u8 unk_4F;
} Game15F680HitObject;

typedef struct Game15F680TransformState {
    u8 pad0[0x10];
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 rotationX;
    f32 rotationY;
    f32 rotationZ;
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    f32 positionX;
    f32 positionY;
    f32 positionZ;
    u8 pad44[0xC];
    f32 rotationSpeedX;
    f32 rotationSpeedY;
    f32 rotationSpeedZ;
    u8 pad5C[4];
    s32 flags60;
    s16 lifetime64;
    u8 pad66[6];
    s32 visibility;
    u8 alpha70;
    u8 update71;
    u8 secondary72;
    u8 collide73;
    u8 pad74[2];
    u8 cleanup76;
    u8 special77;
    u8 matrixCallback;
    s8 drawMode79;
    u8 field7A;
    u8 pad7B;
    u8 *actor;
    u8 actorKey;
    u8 pad81;
    s16 threshold82;
    s16 rate84;
    u8 pad86[6];
    s32 **displayList8C;
    u8 matrices90[2][0x40];
    f32 hitHeight110;
    u8 hitSurface114[0x14];
    s32 ground;
    u8 pad12C[4];
    struct Game15F680HitObject *hitObject130;
    f32 origin[3];
    u8 pad140[4];
    f32 field144;
    u8 flags148;
    u8 phase149;
    s8 angle14A;
    u8 pad14B;
    u8 field14C[4];
} Game15F680TransformState;

void matrix_build_fixed(s32, f32, f32, f32, f32, f32, f32, f32, f32);

typedef s32 (*Game15F680Update)(Game15F680TransformState *);
typedef void (*Game15F680Cleanup)(Game15F680TransformState *);
s32 vector_is_in_world(f32 *);

void model_effect_update(Game15F680TransformState *arg0) {
    s32 result;
    u8 dead;
    s16 remaining;

    dead = 0;
    arg0->flags60 &= ~0x200000;
    if ((arg0->flags60 & 0x10) && (arg0->flags148 & 0x18)) {
        result = D_80089988[arg0->special77](arg0);
        if (result == 0) {
            dead = 1;
        }
    } else if (arg0->update71 != 0) {
        result = gModelEffectUpdateCallbacks[arg0->update71](arg0);
        if (result == 0) {
            dead = 1;
        }
    }
    if (arg0->secondary72 != 0 && !dead) {
        result = gModelEffectUpdateCallbacks2[arg0->secondary72](arg0);
        if (result == 0) {
            dead = 1;
        }
    }
    if ((arg0->flags60 & 0x80) && !dead) {
        arg0->lifetime64 -= gFrameTicks;
        if (arg0->lifetime64 < 0) {
            dead = 1;
        }
    }
    if ((arg0->flags60 & 0x2000) && !dead) {
        remaining = arg0->lifetime64;
        if (remaining < arg0->threshold82) {
            // RULE-EXCEPTION: reuse, result holds the fade alpha after the handler calls (0x15132324 mflo $v0 shares the handler-result register); with no result variable (handler calls inline, separate alpha) 30, result plus a separate alpha 64
            result = remaining * arg0->rate84;
            if (result < arg0->alpha70) {
                arg0->alpha70 = result;
            }
        }
    }
    if (!dead && !(arg0->flags60 & 0x80000)) {
        dead = !vector_is_in_world(&arg0->positionX);
    }
    if (dead) {
        if (arg0->cleanup76 != 0) {
            gModelEffectExpiredCallbacks[arg0->cleanup76](arg0);
        }
        effect_destroy(arg0);
    }
}

void model_effect_call_free_later(ModelEffect *arg0) {
    u8 var_v0;

    if (arg0->flags & 0x100) {
        var_v0 = arg0->callbackSet;
    } else {
        var_v0 = 0;
    }
    gModelEffectFreeLaterCallbacks[var_v0]();
}

void model_effect_call_free(ModelEffect *arg0) {
    u8 var_v0;

    if (arg0->flags & 0x100) {
        var_v0 = arg0->callbackSet;
    } else {
        var_v0 = 0;
    }
    gModelEffectFreeCallbacks[var_v0]();
}
typedef struct {
    u8 pad0[0x66];
    u16 index;
    u8 pad68[0x24];
    ModelResourceNode *node;
} Game15F680Owner;

void memory_set_tag(void *, s32);
void model_effect_release_lights(ModelEffect *);

void model_effect_release_resource(u8 *arg0) {
    Game15F680Owner *owner;
    ModelResourceNode *node;

    owner = (Game15F680Owner *) arg0;
    gModelEffectCount--;
    gModelResourceUsers[owner->index]--;
    if (gModelResourceUsers[owner->index] == 0) {
        if (owner->node->keepLoaded != 0) {
            gModelResourceUsers[owner->index] = 1;
        } else {
            display_list_release_textures(*(struct Game13AAE0ValueList **) (D_800DC640 + (owner->index * 4)));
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

void model_effect_free_later(void *arg0) {
    model_effect_release_resource(arg0);
    effect_free_later(arg0);
}
void model_effect_free(void *arg0) {
    model_effect_release_resource(arg0);
    effect_free(arg0);
}
void memory_set_tag(void *, s32);

void model_effect_release_lights(ModelEffect *arg0) {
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
typedef struct Game15F680Params {
    f32 unk0;
    u8 pad4[0x14];
    s32 unk18;
    s8 unk1C;
    s8 unk1D;
    u8 pad1E[2];
    s32 unk20;
} Game15F680Params;

typedef struct {
    u8 pad0[0x10];
    u8 copy[0x50];
    s32 flags;
    u8 pad64[0x28];
    ModelResourceNode *node;
    u8 pad90[0x80];
    Game15F680Params params;
    f32 unk134;
    f32 unk138;
    f32 unk13C;
    f32 speed;
    f32 unk144;
    s8 unk148;
    s8 unk149;
    u8 pad14A[2];
    s32 unk14C;
    s8 unk150;
    u8 pad151[3];
    void *resources[4];
    void *unk164;
    s32 unk168;
} Game15F680Instance;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void *memory_alloc(s32, s32, s32, s32);
void memory_free(void *);
void *memcpy(void *, const void *, u32);
s32 model_resource_load_by_lookup_selector(s32, struct ModelResourceNode *, void *);
void *light_alloc_array(s32);
void effect_unlink(void *);

void *model_effect_create_with_params(ModelEffectParams *src, s32 arg1, s32 arg2, Game15F680Params *arg3, s32 arg4, u8 arg5,
                    s32 group) {
    Game15F680Instance *obj;
    ModelResourceNode *node;
    s32 i;

    if (gModelEffectCount >= 0x12D) {
        return NULL;
    }
    obj = effect_create((src->flags & 0x4000) ? 0x48 : 0x19, group, arg4 + 0x170, 1, arg5, (src->flags & 0x400000) ? 2 : 1);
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
    obj->unk149 = 0;
    obj->unk134 = 0.0f;
    obj->unk138 = 0.0f;
    obj->unk13C = 0.0f;
    obj->speed = sqrtf(src->velocity.x * src->velocity.x + src->velocity.y * src->velocity.y + src->velocity.z * src->velocity.z);
    obj->unk148 = 0;
    obj->unk144 = 1.0f;
    if (arg3 != NULL) {
        obj->params = *arg3;
    } else {
        obj->params.unk0 = -10000.0f;
        obj->params.unk20 = 0;
        obj->params.unk1D = 0;
        obj->params.unk1C = 0;
        obj->params.unk18 = 0;
    }
    gModelEffectCount++;
    obj->unk150 = 0;
    obj->unk14C = arg1;
    obj->unk168 = arg2;
    for (i = 0; i < 4; i++) {
        obj->resources[i] = NULL;
    }
    obj->unk164 = NULL;
    if (arg1 != 0) {
        for (i = 0; i <= gViewLastIndex; i++) {
            obj->resources[i] = light_alloc_array(arg1);
        }
        obj->unk164 = light_alloc_ambient();
    }
    obj->flags &= ~0x200000;
    return obj;
}
void *model_effect_create_with_params(ModelEffectParams *, s32, s32, Game15F680Params *, s32, u8, s32);

void *model_effect_create(ModelEffectParams *src, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 group) {
    return model_effect_create_with_params(src, arg1, arg2, 0, arg3, arg4, group);
}
typedef s32 (*Game15F680Callback)(void *, void *);

void model_effect_update_matrix(Game15F680TransformState *arg0) {
    s32 temp_a0;
    s32 temp_v0;
    s32 temp_v0_2;

    arg0->flags60 &= ~0x200000;
    if (!(arg0->flags60 & 0x20000) && (!(arg0->flags60 & 0x400) || ((temp_a0 = arg0->visibility) == 0) || view_mask_is_hidden((s16 *)temp_a0) == 0)) {
        temp_v0 = *(u32 *)&arg0->flags60;
        if (temp_v0 & 0x80000) {
            arg0->flags60 = temp_v0 | 0x200000;
            return;
        }
        temp_v0_2 = gModelEffectMatrixCallbacks[arg0->matrixCallback]((u8 *)arg0 + (gFrameBufferIndex << 6) + 0x90, arg0);
        if (temp_v0_2 == -1) {
            effect_destroy(arg0);
            return;
        }
        if (temp_v0_2 == 0) {
            arg0->flags60 &= 0xFFFBFFFF;
            return;
        }
        arg0->flags60 |= 0x240000;
    }
}

s32 *render_set_geometry_mode(s32 *, s32, s32);
void *render_set_env_color(void *, s32, s32, s32, s32, u8 *);
s32 effect_draw_lights(s32, u8 *, u8, u8 *, u8, s16, f32 *, u8, s32);
typedef s32 *(*ModelEffectDrawCallback)(s32 *, Game15F680TransformState *, s32);

typedef struct Game15F680Command {
    u32 w0;
    u32 w1;
} Game15F680Command;

s32 *model_effect_draw(s32 *gdl, Game15F680TransformState *arg1, s16 viewport) {
    Game15F680TransformState *state = arg1;
    u8 enabled;

    if (!(state->flags60 & 0x200000)) {
        return gdl;
    }
    if (state->flags60 & 0x20000) {
        return gdl;
    }
    if (!(state->flags60 & 0x40000)) {
        return gdl;
    }
    enabled = 1;
    if (state->alpha70 < 0xFF) {
        { Game15F680Command *command = (Game15F680Command *)gdl; gdl += 2; command->w0 = 0xDB060020; command->w1 = (u32)&gModelEffectFadedRenderLists; }
    } else {
        { Game15F680Command *command = (Game15F680Command *)gdl; gdl += 2; command->w0 = 0xDB060020; command->w1 = (u32)&gModelEffectFullAlphaRenderLists; }
    }
    if (state->flags60 & 0x10000) {
        if (state->drawMode79 != -1) {
            gdl = gModelEffectDrawCallbacks[state->drawMode79](gdl, state, viewport);
        }
    }
    gdl = render_set_env_color(gdl, 0, 0, 0, state->alpha70, &enabled);
    gdl = render_set_geometry_mode(gdl,
        ((state->flags60 & 0x800) ? 0x20000 : 0) | ((state->flags60 & 0x1000) ? 0x400000 : 0) | 1 | 4 | 0x200000,
        ((state->flags60 & 0x800) ? 0 : 0x20000) | ((state->flags60 & 0x1000) ? 0 : 0x400000) | 0x600 | 0x10000 | 0x40000 | 0x80000);
    if (state->flags60 & 0x800) {
        gdl = (s32 *)effect_draw_lights((s32)gdl, state->field14C, state->field7A, state->actor, state->actorKey, viewport,
                                    &state->positionX, (state->flags60 & 0x1000) ? 1 : 0, state->ground);
    }
    { Game15F680Command *command = (Game15F680Command *)gdl; gdl += 2; command->w0 = 0xDA380003; command->w1 = (u32)state->matrices90[gFrameBufferIndex]; }
    { Game15F680Command *command = (Game15F680Command *)gdl; gdl += 2; command->w0 = 0xDE000000; command->w1 = **state->displayList8C; }
    return gdl;
}
void *memcpy(void *, const void *, u32);
s32 collision_find_ground(f32 *, u16, f32, void *);
f32 math_atan2(f32, f32);
s32 actor_collide_with_triangles(f32, f32, f32, void *, s32, s32);

typedef struct {
    s16 v[9];
} Game15F680Surface;

typedef struct {
    s32 type;
    u8 pad04[0x10];
    Vec3f pos;
    u8 pad20[8];
    f32 scale28;
    u8 pad2C[0xB8];
    s16 heightE4;
    s16 heightE6;
    u8 padE8[0x10];
    s32 fieldF8;
    u8 padFC[0x50];
    f32 scale14C;
    f32 scale150;
    u8 pad154[0x2C];
    f32 floor180;
    u8 pad184[4];
    s32 field188;
    Game15F680Surface surface;
    u8 pad19E[0x192];
} Game15F680Probe;

s32 model_effect_move_and_collide(ModelEffect *arg0) {
    Vec3f prior;
    Vec3f test;
    Game15F680Probe probe;
    f32 speed;

    if (arg0->flags & 7) {
        memcpy(&prior, &arg0->position, 0xC);
    }
    if (arg0->flags & 8) {
        arg0->velocity.y += arg0->gravity * gFrameTimeStep;
    }
    if (arg0->flags & 0x20) {
        arg0->position.x += arg0->velocity.x * gFrameTimeStep;
        arg0->position.y += arg0->velocity.y * gFrameTimeStep;
        arg0->position.z += arg0->velocity.z * gFrameTimeStep;
    }
    if (arg0->flags & 0x40) {
        arg0->rotation.x += arg0->rotationSpeed.x * gFrameTimeStep;
        arg0->rotation.y += arg0->rotationSpeed.y * gFrameTimeStep;
        arg0->rotation.z += arg0->rotationSpeed.z * gFrameTimeStep;
    }
    if (arg0->flags & 7) {
        test.x = arg0->position.x;
        test.y = prior.y;
        test.z = arg0->position.z;
        if (collision_find_ground(&test.x, 0, arg0->position.y - arg0->unk_10, &arg0->ground) != 0) {
            if (arg0->ground.active == 1 || (arg0->ground.active == 2 && (arg0->ground.flags & 1))) {
                arg0->unk_148 |= 1;
                if (arg0->flags & 0x10) {
                    speed = sqrtf(arg0->velocity.x * arg0->velocity.x + arg0->velocity.y * arg0->velocity.y + arg0->velocity.z * arg0->velocity.z);
                    if (speed > 1.0f) {
                        arg0->unk_148 |= 8;
                        arg0->unk_140 = speed;
                        arg0->unk_144 = 1.0f / speed;
                    }
                }
                if (arg0->groundCallback != 0 &&
                    gModelEffectGroundCallbacks[arg0->groundCallback](arg0, prior.x, prior.y, prior.z,
                                                   arg0->ground.height, arg0->ground.points) == 0) {
                    return 0;
                }
                if (arg0->flags & 0x10) {
                    memcpy(&arg0->origin, &arg0->position, 0xC);
                }
            }
            if (arg0->ground.active == 3) {
                arg0->unk_148 |= 2;
                if (arg0->unk_74 != 0 &&
                    D_80089970[arg0->unk_74](arg0, prior.x, prior.y, prior.z,
                                                   arg0->ground.height) == 0) {
                    return 0;
                }
            }
        }
        if (arg0->flags & 4) {
            probe.type = 4;
            probe.pos.x = arg0->position.x;
            probe.pos.y = arg0->position.y;
            probe.pos.z = arg0->position.z;
            probe.field188 = 0;
            probe.surface = *(Game15F680Surface *)arg0->ground.points;
            probe.scale28 = 1.0f;
            probe.scale14C = 1.0f;
            probe.heightE4 = arg0->unk_10;
            probe.scale150 = 1.0f;
            probe.heightE6 = arg0->unk_10;
            if (arg0->ground.flags & 2) {
                probe.floor180 = arg0->ground.height;
            } else {
                probe.floor180 = -10000.0f;
            }
            probe.fieldF8 = 0;
            if (actor_collide_with_triangles(prior.x, prior.y, prior.z, &probe, 0, 0) != 0) {
                arg0->unk_148 |= 4;
                if (arg0->flags & 0x10) {
                    speed = sqrtf(arg0->velocity.x * arg0->velocity.x + arg0->velocity.y * arg0->velocity.y + arg0->velocity.z * arg0->velocity.z);
                    if (speed > 1.0f) {
                        arg0->unk_148 |= 0x10;
                        arg0->unk_140 = speed;
                        arg0->unk_144 = 1.0f / speed;
                        arg0->unk_14A = math_atan2(probe.pos.x - arg0->position.x, probe.pos.z - arg0->position.z) * 40.743664f;
                    }
                }
                if (arg0->wallCallback != 0 &&
                    gModelEffectWallCallbacks[arg0->wallCallback](arg0, &probe, prior.x, prior.y, prior.z) == 0) {
                    return 0;
                }
                if (arg0->flags & 0x10) {
                    memcpy(&arg0->origin, &arg0->position, 0xC);
                }
            }
        }
    }
    return 1;
}
void *memcpy(void *, const void *, u32);

s32 func_151332DC(Game15F680TransformState *arg0) {
    s32 unused;
    f32 amplitude;
    f32 cosine;
    f32 sine;

    arg0->scaleX = 1.0f;
    arg0->scaleY = 1.0f;
    arg0->scaleZ = 1.0f;
    if (arg0->flags60 & 0x40) {
        arg0->rotationX += arg0->rotationSpeedX * gFrameTimeStep;
        arg0->rotationY += arg0->rotationSpeedY * gFrameTimeStep;
        arg0->rotationZ += arg0->rotationSpeedZ * gFrameTimeStep;
    }
    arg0->phase149 += (s32)(576.0f * arg0->field144) * gFrameTicks;
    if (arg0->phase149 < 0x80) {
        amplitude = effect_cos_byte((u8)(arg0->phase149 - 0x40));
        amplitude = (1.0f - arg0->field14) * (1.0f - arg0->field144) * amplitude;
        if (arg0->flags148 & 8) {
            arg0->scaleX *= 1.0f + amplitude;
            arg0->scaleY *= 1.0f - amplitude;
            arg0->scaleZ *= 1.0f + amplitude;
            arg0->positionY = arg0->origin[1] - amplitude * arg0->field10;
        }
        if (arg0->flags148 & 0x10) {
            cosine = effect_cos_byte((u8)(arg0->angle14A - 0x40));
            sine = effect_cos_byte((u8)arg0->angle14A);
            arg0->scaleX *= 1.0f - amplitude;
            arg0->scaleY *= 1.0f + amplitude;
            arg0->scaleZ *= 1.0f - amplitude;
            arg0->positionX = arg0->origin[0] - (amplitude * arg0->field10) * sine;
            arg0->positionZ = arg0->origin[2] + (amplitude * arg0->field10) * cosine;
return_active:
            return 1;
        }
    } else {
        memcpy(&arg0->positionX, arg0->origin, 0xC);
        arg0->phase149 = 0;
        arg0->flags148 &= 0xFFE7;
    }
    return 1;
}

s32 model_effect_build_scaled_matrix(void *arg0, Game15F680TransformState *arg1) {
    matrix_build_fixed_scaled(arg0, arg1->field18, arg1->field1C, arg1->rotationX,
        arg1->rotationY, arg1->rotationZ, arg1->scaleX, arg1->scaleY,
        arg1->scaleZ, arg1->positionX, arg1->positionY, arg1->positionZ);
    return 1;
}
void func_151B9660(void *);
typedef void (*Game15F680EventCallback)(void *, void *, u8);

void model_effect_call_event(ModelEffect *arg0, EffectEvent *arg1, u8 arg2) {
    Game15F680EventCallback callback;
    s32 index;

    if (arg2 == 0x1B && arg0->modelIndex == 0x22) {
        func_151B9660(arg0);
    }
    if (arg2 == 0x2D) {
        // RULE-EXCEPTION: copy, a pointer local here puts index at 24(sp) (sw $v0,24($sp)); with arg1 it is at 28(sp)
        EffectEvent *event = arg1;
        Actor *cur = event->subject.actor;

        if (cur == arg0->actor) {
            arg0->actor = event->unk_04.actor;
            arg0->actorKey = event->unk_09;
        } else if (arg0->actor == event->unk_04.actor) {
            arg0->actor = cur;
            arg0->actorKey = event->unk_08;
        }
    } else if (arg2 == 0) {
        Actor *cur = arg1->subject.actor;

        if (cur == arg0->actor ||
            arg1->unk_04.key == arg0->actorKey) {
            arg0->actor = 0;
            arg0->actorKey = 0;
        }
    }
    index = (arg0->flags & 0x100) ? arg0->callbackSet : 0;
    callback = gModelEffectEventCallbacks[index];
    if (callback != 0) {
        callback(arg0, arg1, arg2);
    }
}
s32 *asset_load_relocated(u32 *, s32, s32 *, s32, ...);
s32 display_list_load_textures(s32, s32, s32, s32, void *);
void display_list_relocate(s8 *, s32);

/*
 * Descriptive role: model_resource_load_by_lookup_selector.
 * Maps arg0 through D_800A3880 to bank09, loads and relocates the model
 * resource, writes its base through arg1, and prepares its first display
 * list. Returns zero for a null load, otherwise one; downstream allocation
 * success is not checked here. No local selector bounds check is performed.
 */
s32 model_resource_load_by_lookup_selector(s32 arg0, ModelResourceNode *arg1, void *arg2) {
    u32 sp2C;
    s32 sp28;

    arg1->resource = asset_load_relocated(&sp2C, 0, &sp28, 2, 9, D_800A3880[arg0]);
    if (arg1->resource == NULL) {
        return 0;
    }
    display_list_load_textures(*(s32 *)arg1->resource, 0, 1, 0x3E, D_800DC640 + arg0 * 4);
    display_list_relocate(*(s8 **)arg1->resource, (s32)arg1->resource);
    return 1;
}

s32 model_effect_build_matrix(s32 arg0, Game15F680TransformState *arg1) {
    matrix_build_fixed(arg0, arg1->field18, arg1->field1C, arg1->rotationX,
                  arg1->rotationY, arg1->rotationZ, arg1->positionX,
                  arg1->positionY, arg1->positionZ);
    return 1;
}

s32 model_effect_move(ModelEffect *arg0) {
    f32 *rate = &gFrameTimeStep;

    arg0->position.x += arg0->velocity.x * *rate;
    arg0->position.y += (arg0->velocity.y * *rate) + (arg0->gravity * *rate * *rate * 0.5f);
    arg0->position.z += arg0->velocity.z * *rate;
    arg0->velocity.y += arg0->gravity * *rate;
    arg0->rotation.x += arg0->rotationSpeed.x * *rate;
    arg0->rotation.y += arg0->rotationSpeed.y * *rate;
    arg0->rotation.z += arg0->rotationSpeed.z * *rate;
    return 1;
}
s32 model_effect_move(ModelEffect *);
s32 collision_find_ground(f32 *, u16, f32, void *);
typedef s32 (*Game15F680MotionCallback)(void *, f32, f32, f32, f32, void *);

s8 model_effect_move_and_test_ground(Game15F680TransformState *state) {
    s8 result;
    Vec3f prior;
    Vec3f test;
    s32 blocked;
    Game15F680HitObject *object;

    result = 1;
    prior = *(Vec3f *)&state->positionX;
    model_effect_move((ModelEffect *)state);
    if ((state->flags60 & 1) && state->collide73 && (state->positionY < prior.y)) {
        test.x = state->positionX;
        test.y = state->field10 + prior.y;
        test.z = state->positionZ;
        if (collision_find_ground(&test.x, 0, state->positionY - state->field10, &state->hitHeight110) != 0) {
            blocked = 0;
            if (state->hitObject130 != NULL) {
                object = state->hitObject130;
                if ((object->unk_4F & 0x60) == 0x40) {
                    blocked = 1;
                }
            }
            if (blocked == 0) {
                result = gModelEffectGroundCallbacks[state->collide73](state, prior.x, prior.y, prior.z,
                                                      state->hitHeight110, state->hitSurface114);
            }
        }
    }
    return result;
}
s32 model_effect_bounce(ModelEffect *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4) {
    f32 temp_fv0;

    arg0->position.y = (arg0->unk_10 + arg4);
    temp_fv0 = arg0->unk_14;
    arg0->velocity.x = (arg0->velocity.x * temp_fv0);
    arg0->velocity.y = (arg0->velocity.y * -temp_fv0);
    arg0->velocity.z = (arg0->velocity.z * temp_fv0);
    arg0->rotationSpeed.x = (arg0->rotationSpeed.x * temp_fv0);
    arg0->rotationSpeed.y = (arg0->rotationSpeed.y * temp_fv0);
    arg0->rotationSpeed.z = (arg0->rotationSpeed.z * temp_fv0);
    return 1;
}
s32 model_effect_stop_on_ground(ModelEffect *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4) {
    arg0->position.y = arg0->unk_10 + arg4;
    arg0->velocity.x = 0.0f;
    arg0->velocity.y = 0.0f;
    arg0->velocity.z = 0.0f;
    arg0->rotationSpeed.x = 0.0f;
    arg0->rotationSpeed.y = 0.0f;
    arg0->rotationSpeed.z = 0.0f;
    return 1;
}
void matrix_to_fixed(void *, s32);

s32 model_effect_copy_joint_matrix(void *arg0, ModelEffect *arg1) {
    f32 matrix[18];
    f32 (*jointMatrices)[4][4];
    Actor *actor;

    actor = arg1->actor;
    if ((actor == 0) || (actor->interaction_state == 0) ||
        (actor->id == 0xFF) ||
        (actor->unique_id != arg1->actorKey)) {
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
        memcpy(arg0,
                      jointMatrices[*(u8 *)(arg1 + 1)],
                      0x40);
    } else {
        memcpy(matrix,
                      jointMatrices[*(u8 *)(arg1 + 1)],
                      0x40);
        matrix[3] = 0.0f;
        matrix[7] = 0.0f;
        matrix[11] = 0.0f;
        matrix[15] = 1.0f;
        matrix_to_fixed(matrix, (s32)arg0);
    }
    return 1;
}
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 model_effect_bounce_until_slow(ModelEffect *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5) {
    f32 temp_ft1;
    f32 temp_ft5;

    temp_ft5 = arg0->unk_14;
    arg0->position.y = (arg0->unk_10 + arg4);
    arg0->velocity.x = (arg0->velocity.x * temp_ft5);
    arg0->velocity.y = (arg0->velocity.y * -temp_ft5);
    arg0->velocity.z = (arg0->velocity.z * temp_ft5);
    arg0->rotationSpeed.x = (arg0->rotationSpeed.x * temp_ft5);
    arg0->rotationSpeed.y = (arg0->rotationSpeed.y * temp_ft5);
    arg0->rotationSpeed.z = (arg0->rotationSpeed.z * temp_ft5);
    temp_ft1 = fabsf(arg0->velocity.y);
    if (temp_ft1 < 4.0f) {
        arg0->velocity.x = 0.0f;
        arg0->flags = (arg0->flags & ~0x69);
        arg0->velocity.y = 0.0f;
        arg0->velocity.z = 0.0f;
        arg0->rotationSpeed.x = 0.0f;
        arg0->rotationSpeed.y = 0.0f;
        arg0->rotationSpeed.z = 0.0f;
        arg0->gravity = 0.0f;
    }
    return 1;
}
s32 model_effect_bounce_until_slow(ModelEffect *, f32, f32, f32, f32, s32);
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);

s32 model_effect_bounce_with_sound(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5) {
    model_effect_bounce_until_slow(arg0, arg1, arg2, arg3, arg4, arg5);
    if (random_u32() & 1) {
        sound_play((random_u32() % 9U) + 0x2DE, 0x2EE0U, 0, 0, 0,
                      arg1, arg2, arg3, 0x1F4, 0x3E8);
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
void model_effect_destroy_with_actor_event(ModelEffect *arg0, EffectEvent *arg1, u8 arg2) {
    s32 temp_v0;

    if (arg2 == 0) {
        temp_v0 = arg1->subject.address;
        if ((temp_v0 == (s32)arg0->actor) ||
            (arg0->actorKey == arg1->unk_04.key)) {
            effect_destroy(arg0);
        }
    }
}
void effect_send_event(void *, s32, s32, u8);

void model_effect_send_event(s32 arg0, u8 arg1) {
    Func15133E3CData sp18;

    sp18 = gModelEffectTypes;
    effect_send_event(&sp18, 2, arg0, arg1);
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
    { Game15F680Command *command = (Game15F680Command *)gdl; gdl += sizeof(Game15F680Command); command->w0 = _SHIFTL(0xDB, 24, 8) | _SHIFTL(6, 16, 8) | _SHIFTL(segment * 4, 0, 16); command->w1 = data; }
    if (format == 2) {
        { Game15F680Command *command = (Game15F680Command *)gdl; gdl += sizeof(Game15F680Command); command->w0 = _SHIFTL(0xDB, 24, 8) | _SHIFTL(6, 16, 8) | _SHIFTL((segment + 1) * 4, 0, 16); command->w1 = data + unpackedSize - (size == 1 ? 0x200 : 0x20); }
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

typedef s32 (*Game15F680Sweep)(void *, void *, f32, f32, f32);
typedef void (*Game15F680Hook)(void);

s32 model_effect_move_with_gravity_and_spin(ModelEffect *);
s32 ground_impact_fragment_update(ModelEffect *);
s32 stomp_fragment_update(ModelEffect *);
void func_151B5E94(void *);
void func_151B6254(ModelEffect *);
s32 impact_ring_fragment_update(ModelEffect *);
s32 swinging_beam_lamp_swing(ModelEffect *);
s32 rocket_update(ModelEffect *);
s32 shot_impact_model_swing(u8 *);
s32 model_effect_bob_and_spin(void *);
s32 model_effect_update_expanding(u8 *);
s32 lab_model_update_swing(ModelEffect *);
s32 func_150E971C(void *);
s32 model_effect_update_pulse(u8 *);
s32 func_150F78B4(void *);
s32 func_150F81BC(void *);
s32 func_1519ED24(void *);
s32 func_150F48D0(void *);
s32 func_151C7038(ModelEffect *);
s32 dog_fish_life_model_update(ModelEffect *);
s32 func_150B963C(void *);
s32 falling_fragment_split_at_ground(void *);
s32 fragment_test_ground_height(void *);
s32 fragment_fade_by_height_and_time(void *);
s32 explosion_debris_update_trail(void *);
s32 func_150C7670(void *);
s32 func_150F4A38(void *);
s32 func_150B89E0(void *, f32, f32, f32, f32, s32);
s32 func_150BCFB8(ModelEffect *, s32, s32, s32, f32);
s32 model_effect_bounce_on_ground(void *, s32, s32, s32, f32, void *);
s32 explosion_debris_hit_ground(void *, f32, s32, f32, f32);
s32 pipe_fragment_hit_ground(void *, s32, s32, s32, f32);
s32 head_model_land(void *, s32, s32, s32, f32, s32);
s32 head_part_land(void *, s32, s32, s32, f32, s32);
s32 func_150C01DC(void *, s32, s32, s32, f32);
s32 func_150C0648(ModelEffect *, f32, f32, f32, f32, s32);
s32 func_150B8F44(void *, void *, f32, f32, f32);
void explosion_debris_expire(void *);
void func_151B5FCC(ModelEffect *);
s32 func_150B9D14(void *, void *);
s32 func_150C773C(void *, s32);
s32 func_151B9310(s32, void *);
void rocket_free_later(void *);
void cutscene_model_with_trail_free_later(void *);
void rocket_free(void *);
void cutscene_model_with_trail_free(void *);
void rocket_receive_event(u8 *, u8 *, u8);
void fragment_model_event(void *, s32, u8);
void func_150F4CFC(void *, u8, u8);
s32 func_150AE2A0(Game15F680TransformState *);

/*
 * This unit's complete .data section, the particle callback tables at
 * 0x800898B0-0x80089A1C plus end-of-object padding to 0x80089A20.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game15F680Update gModelEffectUpdateCallbacks[] = {
    NULL,
    (Game15F680Update)model_effect_move_and_collide,
    (Game15F680Update)model_effect_move_with_gravity_and_spin,
    (Game15F680Update)ground_impact_fragment_update,
    (Game15F680Update)stomp_fragment_update,
    (Game15F680Update)func_151B5E94,
    (Game15F680Update)func_151B6254,
    (Game15F680Update)impact_ring_fragment_update,
    (Game15F680Update)model_effect_move,
    (Game15F680Update)swinging_beam_lamp_swing,
    (Game15F680Update)rocket_update,
    (Game15F680Update)func_150AE2A0,
    (Game15F680Update)shot_impact_model_swing,
    (Game15F680Update)model_effect_move_and_test_ground,
    (Game15F680Update)model_effect_bob_and_spin,
    (Game15F680Update)model_effect_update_expanding,
    (Game15F680Update)lab_model_update_swing,
    (Game15F680Update)func_150E971C,
    (Game15F680Update)model_effect_update_pulse,
    (Game15F680Update)func_150F78B4,
    (Game15F680Update)func_150F81BC,
    (Game15F680Update)func_1519ED24,
    (Game15F680Update)func_150F48D0,
    (Game15F680Update)func_151C7038,
    (Game15F680Update)dog_fish_life_model_update,
};
Game15F680Update gModelEffectUpdateCallbacks2[] = {
    NULL,
    (Game15F680Update)func_150B963C,
    (Game15F680Update)falling_fragment_split_at_ground,
    (Game15F680Update)fragment_test_ground_height,
    (Game15F680Update)fragment_fade_by_height_and_time,
    (Game15F680Update)explosion_debris_update_trail,
    (Game15F680Update)func_150C7670,
    (Game15F680Update)func_150F4A38,
};
s32 (*gModelEffectGroundCallbacks[])(void *, f32, f32, f32, f32, void *) = {
    NULL,
    (Game15F680MotionCallback)func_150B89E0,
    (Game15F680MotionCallback)func_150BCFB8,
    (Game15F680MotionCallback)model_effect_bounce_on_ground,
    (Game15F680MotionCallback)explosion_debris_hit_ground,
    (Game15F680MotionCallback)pipe_fragment_hit_ground,
    (Game15F680MotionCallback)model_effect_bounce,
    (Game15F680MotionCallback)model_effect_stop_on_ground,
    (Game15F680MotionCallback)head_model_land,
    (Game15F680MotionCallback)head_part_land,
    (Game15F680MotionCallback)model_effect_bounce_until_slow,
    (Game15F680MotionCallback)fragment_bounce_with_sound,
    (Game15F680MotionCallback)model_effect_bounce_with_sound,
    (Game15F680MotionCallback)func_150C01DC,
    (Game15F680MotionCallback)func_150C0648,
};
s32 (*D_80089970[])(void *, f32, f32, f32, f32) = {
    NULL,
};
s32 (*gModelEffectWallCallbacks[])(void *, void *, f32, f32, f32) = {
    NULL,
    (Game15F680Sweep)func_150B8F44,
};
Game15F680Cleanup gModelEffectExpiredCallbacks[] = {
    NULL,
    (Game15F680Cleanup)explosion_debris_expire,
    (Game15F680Cleanup)func_151B5FCC,
};
Game15F680Update D_80089988[] = {
    (Game15F680Update)func_151332DC,
};
s32 (*gModelEffectMatrixCallbacks[])(void *, void *) = {
    (Game15F680Callback)model_effect_build_scaled_matrix,
    (Game15F680Callback)func_150B9D14,
    (Game15F680Callback)model_effect_build_matrix,
    (Game15F680Callback)func_150C773C,
    (Game15F680Callback)func_151B9310,
    (Game15F680Callback)model_effect_copy_joint_matrix,
};
ModelEffectDrawCallback gModelEffectDrawCallbacks[] = {
    (ModelEffectDrawCallback)model_effect_bind_payload_texture,
    (ModelEffectDrawCallback)model_effect_bind_offset_texture,
    (ModelEffectDrawCallback)model_effect_bind_texture_list,
};
void (*gModelEffectFreeLaterCallbacks[])(void) = {
    (Game15F680Hook)model_effect_free_later,
    (Game15F680Hook)rocket_free_later,
    (Game15F680Hook)model_effect_free_later,
    (Game15F680Hook)model_effect_free_later,
    (Game15F680Hook)model_effect_free_later,
    (Game15F680Hook)model_effect_free_later,
    (Game15F680Hook)model_effect_free_later,
    (Game15F680Hook)cutscene_model_with_trail_free_later,
    (Game15F680Hook)model_effect_free_later,
};
void (*gModelEffectFreeCallbacks[])(void) = {
    (Game15F680Hook)model_effect_free,
    (Game15F680Hook)rocket_free,
    (Game15F680Hook)model_effect_free,
    (Game15F680Hook)model_effect_free,
    (Game15F680Hook)model_effect_free,
    (Game15F680Hook)model_effect_free,
    (Game15F680Hook)model_effect_free,
    (Game15F680Hook)cutscene_model_with_trail_free,
    (Game15F680Hook)model_effect_free,
};
void (*gModelEffectEventCallbacks[])(void *, void *, u8) = {
    NULL,
    (Game15F680EventCallback)rocket_receive_event,
    NULL,
    NULL,
    NULL,
    (Game15F680EventCallback)model_effect_destroy_with_actor_event,
    (Game15F680EventCallback)fragment_model_event,
    NULL,
    (Game15F680EventCallback)func_150F4CFC,
};
