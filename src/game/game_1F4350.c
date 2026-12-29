#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1F4350.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_model_anchor_owner_cores.md
 */

void *model_effect_create_with_params(ModelEffectParams *, s32, s32, s32, s32, u8, s32);
void *memcpy(void *, const void *, u32);

void func_151C6EA0(Actor *arg0, u8 arg1, s32 group) {
    ModelEffectParams params;
    struct {
        u8 flags;
    } state;
    ModelEffect *result;

    state.flags = 0;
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
    params.actor = arg0;
    params.actorKey = arg0->unique_id;
    params.fadeTime = 1;
    params.fadeRate = 0xFF;
    params.soundHandle = 0;
    result = model_effect_create_with_params(&params, 3, 0xFF, 0, 1, arg1, group);
    if (result != 0) {
        memcpy(result + 1, &state, 1);
    }
}
s32 func_15142A5C(void *);          /* extern */

s32 func_151C7038(ModelEffect *arg0) {
    Actor *target;

    target = arg0->actor;
    if (target->animationId.uh != 0xE9) {
        return 0;
    }
    if (func_15142A5C(target) != 0) {
        arg0->flags |= 0x20000;
    } else {
        arg0->flags &= ~0x20000;
    }
    {
        f32 value = target->animation_speed * 35.0f;

        if (value > 255.0f) {
            value = 255.0;
        } else if (value < 0.0f) {
            value = 0.0f;
        }
        arg0->alpha = value;
    }
    return 1;
}
