#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/flat_quad_and_actor_velocity.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_reconciled_empty_stub_splits.md
 */

typedef struct ActorVelocityOwner {
    u8 unk_0[0x2F4];
    s32 attachedEffects;
} ActorVelocityOwner;

typedef struct ActorVelocityAttachment {
    u8 unk_0[0x10];
    u8 *object;
} ActorVelocityAttachment;

s32 attached_effect_find();

s32 *render_set_geometry_mode(s32 *, s32, s32);
void *render_set_env_color(void *, s32, s32, s32, s32, u8 *);
void *render_set_prim_color(void *, s32, s32, s32, s32, s32, s32, u8 *);
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
s32 *render_set_combine_mode(s32 *, u8, u8 *);
void *render_set_other_mode(void *, s32, s32, u8 *);
void effect_get_prim_color(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void effect_get_env_color(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);

void *flat_quad_effect_draw(s32 *displayList, FlatQuadEffect *effect, s32 view) {
    Gfx *gdl;
    u8 state;
    s16 primRed, primGreen, primBlue, primAlpha;
    s16 envRed, envGreen, envBlue, envAlpha;
    s32 flags;

    state = 1;
    effect_get_prim_color(&primRed, &primGreen, &primBlue, &primAlpha, effect->colorA[0], effect->colorA[1],
                          effect->colorA[2], effect->colorA[3],
        effect->colorB[0], effect->colorB[1], effect->colorB[2], effect->colorB[3], effect->colorScale,
            effect->primMode);
    effect_get_env_color(&envRed, &envGreen, &envBlue, &envAlpha, effect->colorA[0], effect->colorA[1],
                         effect->colorA[2], effect->colorA[3],
        effect->colorB[0], effect->colorB[1], effect->colorB[2], effect->colorB[3], effect->colorScale,
            effect->envMode);
    gdl = render_set_env_color(render_set_geometry_mode(displayList, effect->geometrySet, effect->geometryClear),
        envRed, envGreen, envBlue, envAlpha, &state);
    gdl = render_set_prim_color(gdl, 0, 0, primRed, primGreen, primBlue, primAlpha, &state);
    gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[effect->texture],
        effect->frame, 0, 0, 0, effect->texture, 0, 0, &state, 3);
    gdl = (Gfx *)render_set_combine_mode((s32 *)gdl, effect->combineMode, &state);
    if (effect->flags & 2) {
        flags = 0x100000;
    } else {
        flags = 0;
    }
    gdl = render_set_other_mode(gdl, flags | 0x80000 | gTextureLutMode | 0x2000 | 0xC00 | 0x80 | 0x20,
        gRenderModes[effect->renderMode][0] | gRenderModes[effect->renderMode][1], &state);
    gSPVertex(gdl++, effect->vertices, 4, 0);
    gSP1Triangle(gdl++, 0, 1, 2, 0);
    gSP1Triangle(gdl++, 0, 2, 3, 0);
    return gdl;
}
void flat_quad_noop(void) {

}
void *memcpy(void *, const void *, u32);

void *actor_velocity_effect_create(void **params, s32 payloadSize, u8 eventKey, s32 group) {
    ActorVelocityEffect *result;
    void *allocation;

    if (*params == 0) {
        return 0;
    }
    allocation = effect_create(0x32, group, payloadSize + 0x50, 1, eventKey, 1);
    result = allocation;
    if (result == 0) {
        return 0;
    }
    memcpy(&result->actor, params, 8);
    result->position.x = *(f32 *)((u8 *)*params + 0x14);
    result->position.y = *(f32 *)((u8 *)*params + 0x18);
    result->position.z = *(f32 *)((u8 *)*params + 0x1C);
    result->previous.x = *(f32 *)((u8 *)*params + 0x14);
    result->previous.y = *(f32 *)((u8 *)*params + 0x18);
    result->previous.z = *(f32 *)((u8 *)*params + 0x1C);
    result->unk_44 = 0;
    result->unk_48 = -1;
    result->unk_10 = 1;
    result->unk_14 = 0;
    result->backwards.x = 0.0f;
    result->backwards.y = 0.0f;
    result->backwards.z = 0.0f;
    return result;
}
/* Call context: actor_detach_effect: unique active project prototype */
/* Call context: effect_free_later: unique active project prototype */

void actor_velocity_effect_free_later(ActorVelocityEffect *effect) {
    actor_detach_effect(effect, effect->actor);
    effect_free_later(effect);
}
void actor_velocity_effect_free(ActorVelocityEffect *effect) {
    actor_detach_effect(effect, effect->actor);
    effect_free(effect);
}

void actor_velocity_effect_update(ActorVelocityEffect *effect) {
    s32 expired;
    Actor *actor;

    expired = 0;
    if (effect->flags & 1) {
        effect->timer -= gFrameTicks;
        if (effect->timer < 0) {
            expired = 1;
        }
    }
    actor = effect->actor;
    if ((actor->interaction_state == 0) || (actor->unique_id != effect->actorKey)) {
        expired = 1;
    }
    if (expired == 0) {
        effect->previous = effect->position;
        actor = effect->actor;
        effect->position.x = actor->x_position;
        effect->position.y = actor->y_position;
        effect->position.z = actor->z_position;
        effect->backwards.x = (effect->previous.x - effect->position.x) * gFrameTimeStepInverse;
        effect->backwards.y = (effect->previous.y - effect->position.y) * gFrameTimeStepInverse;
        effect->backwards.z = (effect->previous.z - effect->position.z) * gFrameTimeStepInverse;
    }
    if (expired != 0) {
        effect_destroy(effect);
    }
}
void effect_follow_owner_event(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void actor_velocity_effect_event(s32 effect, s32 event, u8 code) {
    effect_follow_owner_event(event, (s32) code, effect + 0x18, effect + 0x1C, effect);
}
s32 actor_get_reverse_velocity(ActorVelocityOwner *actor, u8 **velocityOut) {
    ActorVelocityAttachment *attachment;
    u8 *effect;

    if (actor == 0) {
        return 0;
    }
    if (attached_effect_find(actor->attachedEffects, 0x16, (void **) &attachment, actor) != 0) {
        effect = attachment->object;
        *velocityOut = effect + 0x38;
        return 1;
    }
    return 0;
}

void actor_velocity_effect_reset_frame(void) {
    EffectLink *node;
    s32 group;

    for (group = 0; group < 2; group++) {
        for (node = gEffectLists[group][50]; node != 0; node = node->next) {
            ((ActorVelocityEffect *)node)->unk_44 = 0;
            ((ActorVelocityEffect *)node)->unk_48 = -1;
        }
    }
}
void actor_get_hit_cylinder(Actor *actor, Vec3f *center, f32 *radius, f32 *halfHeight) {
    u8 modelIndex;
    f32 fallback;

    modelIndex = actor->id;
    if (((s32) modelIndex < 0xBB) && (modelIndex != 0xFF)) {
        *radius = (f32)actor->hitRadius;
        *halfHeight = (f32)actor->hitHalfHeight;
        center->x = actor->x_position;
        center->y = actor->y_position + (f32)actor->hitCenterY;
        center->z = actor->z_position;
        return;
    }
    fallback = 1.0f;
    *radius = fallback;
    *halfHeight = fallback;
    center->x = actor->x_position;
    center->y = actor->y_position;
    center->z = actor->z_position;
}
void actor_get_collision_cylinder(void *arg0, void *arg1, f32 *arg2, f32 *arg3) {
    u8 temp_v0;
    f32 fallback;

    temp_v0 = ((Actor *)arg0)->id;
    if (((s32) temp_v0 < 0xBB) && (temp_v0 != 0xFF)) {
        *arg2 = (f32)((Actor *)arg0)->collisionRadius;
        *arg3 = (f32)((Actor *)arg0)->collisionHalfHeight;
        ((Vec3f *)arg1)->x = ((Actor *)arg0)->x_position;
        ((Vec3f *)arg1)->y = ((Actor *)arg0)->y_position + (f32)((Actor *)arg0)->collisionCenterY;
        ((Vec3f *)arg1)->z = ((Actor *)arg0)->z_position;
        return;
    }
    fallback = 1.0f;
    *arg2 = fallback;
    *arg3 = fallback;
    ((Vec3f *)arg1)->x = ((Actor *)arg0)->x_position;
    ((Vec3f *)arg1)->y = ((Actor *)arg0)->y_position;
    ((Vec3f *)arg1)->z = ((Actor *)arg0)->z_position;
}
