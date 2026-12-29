#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1E34C0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_compact_display_resource_pairs.md
 */

void *memcpy(void *, const void *, u32);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

void *pulsing_model_3_create(Vec3f *arg0, Vec3f *arg1,
                   f32 arg2, Vec3f *arg3, Vec3f *arg4,
                   f32 arg5, s16 arg6, u8 arg7, s32 arg8, f32 arg9,
                   u8 arg10, u8 arg11, u8 arg12, s32 group) {
    ModelEffect *result;
    ModelEffectParams spawn;
    f32 extra[2];
    s32 step;

    extra[1] = arg2;
    extra[0] = 0.0f;
    spawn.yScale = arg2;
    spawn.xzScale = arg2;
    spawn.groundOffset = 8.1f * arg2;
    spawn.bounce = arg9;
    spawn.rotation = *arg3;
    spawn.scale.x = 1.0f;
    spawn.scale.y = 1.0f;
    spawn.scale.z = 1.0f;
    spawn.position = *arg0;
    spawn.flags = 0x3900;
    spawn.gravity = arg5;
    if (arg6 == -1) {
        spawn.timer = 300;
        step = 0x100 >> arg10;
    } else {
        step = 0x100 >> arg10;
        spawn.timer = arg6 + step;
        spawn.flags = 0x3980;
    }
    if (arg1 != 0) {
        spawn.velocity = *arg1;
        spawn.flags |= 0x20;
    } else {
        spawn.velocity.x = 0.0f;
        spawn.velocity.y = 0.0f;
        spawn.velocity.z = 0.0f;
    }
    if (arg4 != 0) {
        spawn.rotationSpeed = *arg4;
        spawn.flags |= 0x40;
    } else {
        spawn.rotationSpeed.x = 0.0f;
        spawn.rotationSpeed.y = 0.0f;
        spawn.rotationSpeed.z = 0.0f;
    }
    if (arg11 != 0) {
        spawn.flags |= 1;
    }
    spawn.modelIndex = 3;
    spawn.callbackSet = 0;
    spawn.visibility = 0;
    spawn.alpha = arg7;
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
    result = model_effect_create(&spawn, 3, 0xFF, 8, arg12, group);
    if (result != 0) {
        memcpy((u8 *)(result + 1), extra, sizeof(extra));
    }
    return result;
}
f32 sinf(f32);
s8 model_effect_move_and_test_ground(void *);

void func_151B6254(ModelEffect *arg0) {
    f32 *extra = (f32 *)(arg0 + 1);

    extra[0] += 0.55600005f * gFrameTimeStep;
    while (6.2831855f < extra[0]) {
        extra[0] -= 6.2831855f;
    }
    {
        f32 wave = sinf(extra[0]);
        f32 value = wave * (0.061000004f * extra[1]) + extra[1];

        arg0->yScale = value;
        arg0->xzScale = value;
    }
    model_effect_move_and_test_ground(arg0);
}
