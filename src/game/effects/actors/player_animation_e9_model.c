#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/actors/player_animation_e9_model.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_model_anchor_owner_cores.md
 */

void *model_effect_create_with_params(ModelEffectParams *, s32, s32, s32, s32, u8, s32);
void *memcpy(void *, const void *, u32);

void player_create_animation_e9_model(Actor *actor, u8 eventKey, s32 group) {
    ModelEffectParams params;
    struct {
        u8 joint;
    } attachment;
    ModelEffect *result;

    attachment.joint = 0;
    params.groundOffset = 1.0f;
    params.bounce = 1.0f;
    params.yScale = 1.0f;
    params.xzScale = 1.0f;
    params.rotation = gVectorZero;
    params.scale.x = 1.0f;
    params.scale.y = 1.0f;
    params.scale.z = 1.0f;
    params.position = gVectorZero;
    params.velocity = gVectorZero;
    params.rotationSpeed = gVectorZero;
    params.flags = 0x11900;
    params.timer = 0x12C;
    params.modelIndex = 0xF;
    params.callbackSet = 0;
    params.visibility = 0;
    params.alpha = 0x64;
    params.updateCallback = 0x17;
    params.updateCallback2 = 0;
    params.groundCallback = 0;
    params.secondListCallback = 0;
    params.wallCallback = 0;
    params.expiredCallback = 0;
    params.impactCallback = 0;
    params.matrixCallback = 5;
    params.drawCallback = -1;
    params.lightMode = 1;
    params.gravity = 0.0f;
    params.actor = actor;
    params.actorKey = actor->unique_id;
    params.fadeTime = 1;
    params.fadeRate = 0xFF;
    params.soundHandle = 0;
    result = model_effect_create_with_params(&params, 3, 0xFF, 0, 1, eventKey, group);
    if (result != 0) {
        memcpy(result + 1, &attachment, 1);
    }
}
s32 actor_animation_is_blending(void *);          /* extern */

s32 model_effect_update_animation_e9(ModelEffect *effect) {
    Actor *actor;

    actor = effect->actor;
    if (actor->animationId.uh != 0xE9) {
        return 0;
    }
    if (actor_animation_is_blending(actor) != 0) {
        effect->flags |= 0x20000;
    } else {
        effect->flags &= ~0x20000;
    }
    {
        f32 alpha = actor->animation_speed * 35.0f;

        if (alpha > 255.0f) {
            alpha = 255.0;
        } else if (alpha < 0.0f) {
            alpha = 0.0f;
        }
        effect->alpha = alpha;
    }
    return 1;
}
