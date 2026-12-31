#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/trails/trail_ring_burst.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_selected_particle_resource_groups.md
 */

f32 random_fraction(void);

void actor_create_trail_ring_burst(Actor *arg0, u8 arg1) {
    TrailEffectParams spawn;
    TrailMotionParams motion;
    s32 count;
    s32 active;
    TrailRenderParams options;
    f32 speed;
    f32 sinAngle;
    f32 cosAngle;
    f32 cosPitch;
    f32 sinPitch;
    u8 angle;
    u8 pitch;

    count = 30;
    active = 1;
    if (arg0 != 0) {
        options.renderFlags = 0;
        options.geometrySet = 1;
        options.geometryClear = 0x160600;
        options.renderMode = 3;
        options.combineMode = 0x10;
        options.renderFlags2 = 0x80;
        options.renderFlags3 = 0x20;
        options.primMode = 0;
        options.envMode = 9;
        spawn.callbackSet = 1;
        spawn.flags = 1;
        motion.texture = 8;
        motion.intensity = 0xFF - ((arg0->groundMaterial >> 5) & 3) * 64;
        motion.flags = 0x28;
        motion.alpha = 0xFF;
        do {
            angle = random_u32() & 0xFF;
            pitch = -(random_u32() % 21U + 0x28);
            sinPitch = effect_cos_byte(pitch);
            cosPitch = effect_cos_byte(pitch - 0x40);
            sinAngle = effect_cos_byte(angle);
            cosAngle = effect_cos_byte(angle - 0x40);
            speed = random_fraction() * 5.0f + 10.0f;
            spawn.position.x = arg0->x_position + 100.0f * cosAngle;
            spawn.position.y = arg0->y_position + 15.0f * random_fraction();
            spawn.position.z = arg0->z_position + 100.0f * sinAngle;
            spawn.capacity = random_u32() % 7U + 3;
            spawn.timer = random_u32() % 26U + 0x23;
            motion.width = random_fraction() * 6.0f + 2.0f;
            motion.gravity = random_fraction() + 1.0f;
            motion.velocity.x = speed * sinPitch * cosAngle;
            motion.velocity.y = -speed * cosPitch;
            motion.velocity.z = speed * sinPitch * sinAngle;
            if (trail_effect_create_with_motion(&spawn, &motion, 0, 1, 3, 0, 0, 0, 0, 0, 0,
                             &options, 0, arg1, 0) == 0) {
                active = 0;
            }
        } while (active != 0 && --count != 0);
    }
}
s32 trail_ring_burst_fade(TrailEffect *trail) {
    TrailMotion *motion;
    s32 alpha;

    motion = trail->data;
    alpha = trail->timer;
    alpha *= 32;
    if (alpha >= 0x100) {
        alpha = 0xFF;
    }
    motion->alpha = alpha;
    if ((alpha & 0xFF) < 0) {
        return 0;
    }
    return 1;
}
