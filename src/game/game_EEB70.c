#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_EEB70.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_subranges.md
 */

f32 random_fraction(void);

s32 func_150C16C0(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                  s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                  s32 arg10, s32 arg11, s32 arg12, s32 arg13, u8 arg14) {
    s32 count;
    TrailEffectParams position;
    TrailMotionParams motion;
    TrailRenderParams descriptor;
    f32 speed, angleSin, angleCos, directionSin, directionCos;
    s16 angle;

    descriptor.geometrySet = 1;
    descriptor.geometryClear = 0x160600;
    descriptor.renderMode = 3;
    descriptor.combineMode = 0x10;
    count = 1;
    descriptor.renderFlags = 0;
    descriptor.renderFlags2 = 0x80;
    descriptor.renderFlags3 = 0x20;
    descriptor.primMode = 0;
    descriptor.envMode = 9;
    position.callbackSet = 1;
    position.flags = 1;
    motion.texture = 10;
    motion.intensity = 0xFF;
    motion.flags = 40;
    motion.alpha = 0xFF;
    position.position.x = arg2;
    position.position.y = arg3;
    position.position.z = arg4;
    do {
        angle = (random_u32() % 13U) - 63;
        angleSin = effect_cos_byte(angle);
        angleCos = effect_cos_byte(angle - 64);
        directionSin = effect_cos_byte(arg8);
        directionCos = effect_cos_byte(arg8 - 64);
        speed = random_fraction() * 17.4f + 25.5f;
        position.capacity = random_u32() % 9U + 5;
        position.timer = (random_u32() & 0x3F) + 90;
        motion.width = random_fraction() * 20.2f + 24.7f;
        motion.gravity = random_fraction() * 0.2f + 0.4f;
        motion.velocity.x = speed * angleSin * directionCos;
        motion.velocity.y = -speed * angleCos;
        motion.velocity.z = speed * angleSin * directionSin;
        trail_effect_create_with_motion(&position, &motion, 0, 1, 5, 0, 0, 0, 0, 0, 0,
                      &descriptor, 0, arg14, 0);
        count--;
    } while (count != 0);
    return 1;
}
s32 func_150C1978(TrailEffect *arg0) {
    s32 var_v1;
    TrailMotion *motion;

    motion = arg0->data;
    var_v1 = arg0->timer;
    var_v1 *= 8;
    if (var_v1 >= 0x100) {
        var_v1 = 0xFF;
    }
    motion->alpha = var_v1;
    if ((var_v1 & 0xFF) < 0) {
        return 0;
    }
    return 1;
}
