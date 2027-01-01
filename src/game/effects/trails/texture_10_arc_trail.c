#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/trails/texture_10_arc_trail.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_subranges.md
 */

f32 random_fraction(void);

s32 arc_point_texture_10_trail(s32 arcMode, s32 pointIndex, f32 x, f32 y, f32 z,
                  s32 originXBits, s32 originYBits, s32 originZBits, s32 heading, s32 baseAngle,
                  s32 radiusBits, s32 userParam, s32 userValueBits, s32 userData, u8 eventKey) {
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
    position.position.x = x;
    position.position.y = y;
    position.position.z = z;
    do {
        angle = (random_u32() % 13U) - 63;
        angleSin = effect_cos_byte(angle);
        angleCos = effect_cos_byte(angle - 64);
        directionSin = effect_cos_byte(heading);
        directionCos = effect_cos_byte(heading - 64);
        speed = random_fraction() * 17.4f + 25.5f;
        position.capacity = random_u32() % 9U + 5;
        position.timer = (random_u32() & 0x3F) + 90;
        motion.width = random_fraction() * 20.2f + 24.7f;
        motion.gravity = random_fraction() * 0.2f + 0.4f;
        motion.velocity.x = speed * angleSin * directionCos;
        motion.velocity.y = -speed * angleCos;
        motion.velocity.z = speed * angleSin * directionSin;
        trail_effect_create_with_motion(&position, &motion, 0, 1, 5, 0, 0, 0, 0, 0, 0,
                      &descriptor, 0, eventKey, 0);
        count--;
    } while (count != 0);
    return 1;
}
s32 arc_trail_fade(TrailEffect *trail) {
    s32 alpha;
    TrailMotion *motion;

    motion = trail->data;
    alpha = trail->timer;
    alpha *= 8;
    if (alpha >= 0x100) {
        alpha = 0xFF;
    }
    motion->alpha = alpha;
    if ((alpha & 0xFF) < 0) {
        return 0;
    }
    return 1;
}
