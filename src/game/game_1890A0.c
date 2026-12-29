#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1890A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_reconciled_empty_stub_splits.md
 */

typedef struct Game1890A0State {
    u8 pad0[0x2F4];
    s32 attachedEffects;
} Game1890A0State;

typedef struct Game1890A0Node {
    u8 pad0[0x10];
    u8 *field10;
} Game1890A0Node;

s32 attached_effect_find();

s32 *render_set_geometry_mode(s32 *, s32, s32);
void *render_set_env_color(void *, s32, s32, s32, s32, u8 *);
void *render_set_prim_color(void *, s32, s32, s32, s32, s32, s32, u8 *);
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
s32 *render_set_combine_mode(s32 *, u8, u8 *);
void *render_set_other_mode(void *, s32, s32, u8 *);
void effect_get_prim_color(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void effect_get_env_color(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);

void *flat_quad_effect_draw(s32 *displayList, FlatQuadEffect *effect, s32 arg2) {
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
void func_1515BE48(void) {

}
void *memcpy(void *, const void *, u32);

void *actor_velocity_effect_create(void **arg0, s32 arg1, u8 arg2, s32 group) {
    Game1890A0Effect *result;
    void *allocation;

    if (*arg0 == 0) {
        return 0;
    }
    allocation = effect_create(0x32, group, arg1 + 0x50, 1, arg2, 1);
    result = allocation;
    if (result == 0) {
        return 0;
    }
    memcpy(&result->actor, arg0, 8);
    result->position.x = *(f32 *)((u8 *)*arg0 + 0x14);
    result->position.y = *(f32 *)((u8 *)*arg0 + 0x18);
    result->position.z = *(f32 *)((u8 *)*arg0 + 0x1C);
    result->previous.x = *(f32 *)((u8 *)*arg0 + 0x14);
    result->previous.y = *(f32 *)((u8 *)*arg0 + 0x18);
    result->previous.z = *(f32 *)((u8 *)*arg0 + 0x1C);
    result->field44 = 0;
    result->field48 = -1;
    result->field10 = 1;
    result->field14 = 0;
    result->backwards.x = 0.0f;
    result->backwards.y = 0.0f;
    result->backwards.z = 0.0f;
    return result;
}
/* Call context: actor_detach_effect: unique active project prototype */
/* Call context: effect_free_later: unique active project prototype */

void actor_velocity_effect_free_later(Game1890A0Effect *arg0) {
    actor_detach_effect(arg0, arg0->actor);
    effect_free_later(arg0);
}
void actor_velocity_effect_free(Game1890A0Effect *arg0) {
    actor_detach_effect(arg0, arg0->actor);
    effect_free(arg0);
}

void actor_velocity_effect_update(Game1890A0Effect *arg0) {
    s32 var_a1;
    Actor *actor;

    var_a1 = 0;
    if (arg0->flags & 1) {
        arg0->timer -= gFrameTicks;
        if (arg0->timer < 0) {
            var_a1 = 1;
        }
    }
    actor = arg0->actor;
    if ((actor->interaction_state == 0) || (actor->unique_id != arg0->actorKey)) {
        var_a1 = 1;
    }
    if (var_a1 == 0) {
        arg0->previous = arg0->position;
        actor = arg0->actor;
        arg0->position.x = actor->x_position;
        arg0->position.y = actor->y_position;
        arg0->position.z = actor->z_position;
        arg0->backwards.x = (arg0->previous.x - arg0->position.x) * gFrameTimeStepInverse;
        arg0->backwards.y = (arg0->previous.y - arg0->position.y) * gFrameTimeStepInverse;
        arg0->backwards.z = (arg0->previous.z - arg0->position.z) * gFrameTimeStepInverse;
    }
    if (var_a1 != 0) {
        effect_destroy(arg0);
    }
}
void effect_follow_owner_event(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void actor_velocity_effect_event(s32 arg0, s32 arg1, u8 arg2) {
    effect_follow_owner_event(arg1, (s32) arg2, arg0 + 0x18, arg0 + 0x1C, arg0);
}
s32 func_1515C0F8(Game1890A0State *arg0, u8 **arg1) {
    Game1890A0Node *sp1C;
    u8 *data;

    if (arg0 == 0) {
        return 0;
    }
    if (attached_effect_find(arg0->attachedEffects, 0x16, (void **) &sp1C, arg0) != 0) {
        data = sp1C->field10;
        *arg1 = data + 0x38;
        return 1;
    }
    return 0;
}

void func_1515C158(void) {
    EffectLink *node;
    s32 i;

    for (i = 0; i < 2; i++) {
        for (node = gEffectLists[i][50]; node != 0; node = node->next) {
            ((Game1890A0Effect *)node)->field44 = 0;
            ((Game1890A0Effect *)node)->field48 = -1;
        }
    }
}
void actor_get_hit_cylinder(Actor *arg0, Vec3f *arg1, f32 *arg2, f32 *arg3) {
    u8 temp_v0;
    f32 fallback;

    temp_v0 = arg0->id;
    if (((s32) temp_v0 < 0xBB) && (temp_v0 != 0xFF)) {
        *arg2 = (f32)arg0->hitRadius;
        *arg3 = (f32)arg0->hitHalfHeight;
        arg1->x = arg0->x_position;
        arg1->y = arg0->y_position + (f32)arg0->hitCenterY;
        arg1->z = arg0->z_position;
        return;
    }
    fallback = 1.0f;
    *arg2 = fallback;
    *arg3 = fallback;
    arg1->x = arg0->x_position;
    arg1->y = arg0->y_position;
    arg1->z = arg0->z_position;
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
