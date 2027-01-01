#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/pulsing_model_3.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_compact_display_resource_pairs.md
 */

void *memcpy(void *, const void *, u32);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

void *pulsing_model_3_create(Vec3f *position, Vec3f *velocity,
                   f32 baseScale, Vec3f *rotation, Vec3f *rotationSpeed,
                   f32 gravity, s16 lifetime, u8 alpha, s32 arg8, f32 bounce,
                   u8 fadeShift, u8 enableGroundCallback, u8 eventKey, s32 group) {
    ModelEffect *result;
    ModelEffectParams spawn;
    f32 extra[2];
    s32 step;

    extra[1] = baseScale;
    extra[0] = 0.0f;
    spawn.yScale = baseScale;
    spawn.xzScale = baseScale;
    spawn.groundOffset = 8.1f * baseScale;
    spawn.bounce = bounce;
    spawn.rotation = *rotation;
    spawn.scale.x = 1.0f;
    spawn.scale.y = 1.0f;
    spawn.scale.z = 1.0f;
    spawn.position = *position;
    spawn.flags = 0x3900;
    spawn.gravity = gravity;
    if (lifetime == -1) {
        spawn.timer = 300;
        step = 0x100 >> fadeShift;
    } else {
        step = 0x100 >> fadeShift;
        spawn.timer = lifetime + step;
        spawn.flags = 0x3980;
    }
    if (velocity != 0) {
        spawn.velocity = *velocity;
        spawn.flags |= 0x20;
    } else {
        spawn.velocity.x = 0.0f;
        spawn.velocity.y = 0.0f;
        spawn.velocity.z = 0.0f;
    }
    if (rotationSpeed != 0) {
        spawn.rotationSpeed = *rotationSpeed;
        spawn.flags |= 0x40;
    } else {
        spawn.rotationSpeed.x = 0.0f;
        spawn.rotationSpeed.y = 0.0f;
        spawn.rotationSpeed.z = 0.0f;
    }
    if (enableGroundCallback != 0) {
        spawn.flags |= 1;
    }
    spawn.modelIndex = 3;
    spawn.callbackSet = 0;
    spawn.visibility = 0;
    spawn.alpha = alpha;
    spawn.updateCallback = 6;
    spawn.updateCallback2 = 0;
    spawn.groundCallback = 6;
    spawn.secondListCallback = 0;
    spawn.wallCallback = 0;
    spawn.expiredCallback = 0;
    spawn.impactCallback = 0;
    spawn.matrixCallback = 2;
    spawn.lightMode = 0;
    spawn.actor = 0;
    spawn.actorKey = 0;
    spawn.fadeTime = step;
    spawn.fadeRate = 0xFF / step;
    result = model_effect_create(&spawn, 3, 0xFF, 8, eventKey, group);
    if (result != 0) {
        memcpy((u8 *)(result + 1), extra, sizeof(extra));
    }
    return result;
}
f32 sinf(f32);
s8 model_effect_move_and_test_ground(void *);

void pulsing_model_3_update(ModelEffect *model) {
    f32 *extra = (f32 *)(model + 1);

    extra[0] += 0.55600005f * gFrameTimeStep;
    while (6.2831855f < extra[0]) {
        extra[0] -= 6.2831855f;
    }
    {
        f32 wave = sinf(extra[0]);
        f32 value = wave * (0.061000004f * extra[1]) + extra[1];

        model->yScale = value;
        model->xzScale = value;
    }
    model_effect_move_and_test_ground(model);
}
