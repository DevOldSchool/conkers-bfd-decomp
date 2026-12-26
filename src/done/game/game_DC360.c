#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_DC360.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_selected_particle_resource_groups.md
 */

f32 func_150ADA68(void);

typedef struct GameDC360Spawn {
    f32 x, y, z;
    s16 lifetime, flags;
    s32 callbackSet;
    u8 updateCallback3, capacity;
} GameDC360Spawn;

typedef struct GameDC360Motion {
    f32 width, vx, vy, vz, gravity;
    u8 pad14[4];
    u8 flags, texture, intensity, alpha;
    u8 pad1C[4];
} GameDC360Motion;

typedef struct GameDC360Options {
    s32 renderFlags, geometrySet, geometryClear, renderMode, combineMode, renderFlags2, renderFlags3;
    u8 primMode, envMode;
} GameDC360Options;

void func_150AEEB0(struct127 *arg0, u8 arg1) {
    f32 speed;
    GameDC360Spawn spawn;
    GameDC360Motion motion;
    s32 count, active;
    GameDC360Options options;
    f32 sinAngle, cosAngle, cosPitch, sinPitch;
    u8 angle, pitch;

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
            angle = func_150ADA20() & 0xFF;
            pitch = -(func_150ADA20() % 21U + 0x28);
            sinPitch = effect_cos_byte(pitch);
            cosPitch = effect_cos_byte(pitch - 0x40);
            sinAngle = effect_cos_byte(angle);
            cosAngle = effect_cos_byte(angle - 0x40);
            speed = func_150ADA68() * 5.0f + 10.0f;
            spawn.x = arg0->x_position + 100.0f * cosAngle;
            spawn.y = arg0->y_position + 15.0f * func_150ADA68();
            spawn.z = arg0->z_position + 100.0f * sinAngle;
            spawn.capacity = func_150ADA20() % 7U + 3;
            spawn.lifetime = func_150ADA20() % 26U + 0x23;
            motion.width = func_150ADA68() * 6.0f + 2.0f;
            motion.gravity = func_150ADA68() + 1.0f;
            motion.vx = speed * sinPitch * cosAngle;
            motion.vy = -speed * cosPitch;
            motion.vz = speed * sinPitch * sinAngle;
            if (func_15147DA0(&spawn, &motion, 0, 1, 3, 0, 0, 0, 0, 0, 0,
                             &options, 0, arg1, 0) == 0) {
                active = 0;
            }
        } while (active != 0 && --count != 0);
    }
}
s32 func_150AF1C0(TrailEffect *arg0) {
    TrailMotion *motion;
    s32 var_v1;

    motion = arg0->data;
    var_v1 = arg0->timer;
    var_v1 *= 32;
    if (var_v1 >= 0x100) {
        var_v1 = 0xFF;
    }
    motion->alpha = var_v1;
    if ((var_v1 & 0xFF) < 0) {
        return 0;
    }
    return 1;
}
