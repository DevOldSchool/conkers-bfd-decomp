#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/particles/explosion_burst.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_loader_transfer_emission_groups.md
 */

f32 random_fraction(void);
void math_spherical_to_vector(s16, s16, f32, void *);
void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

void explosion_burst_create(void *arg0, void *arg1, f32 arg2, u8 arg3, s32 group) {
    SpriteEffectParams spawn;
    s32 i;
    ModelEffectParams burst;
    LightSettings flash;
    Vec3i pos;

    spawn.fadeTime = spawn.resizeTime = spawn.timer = (random_u32() % 31U) + 20;
    spawn.fadeRate = 0xFF / spawn.resizeTime;
    spawn.alpha = 0xFF;
    spawn.halfWidth = spawn.halfHeight = (random_fraction() * 608.0f + 808.0f) * arg2;
    spawn.resizeRate = (random_fraction() * 18.0f + 1016.0f) * 0.001f;
    spawn.texture = 0x16;
    spawn.modes = 0x2001;
    spawn.geometrySet = 0x200005;
    spawn.geometryClear = 0;
    spawn.frame = 0;
    spawn.frameSpeed = 0;
    spawn.colorAlpha = 0xFF;
    spawn.intensity = 0xFF;
    spawn.flags = 0x800E05;
    spawn.primMode = 3;
    spawn.envMode = 3;
    spawn.updateCallback = -1;
    spawn.expiredCallback = -1;
    spawn.offset.x = 0.0f;
    spawn.offset.y = 0.0f;
    spawn.offset.z = 0.0f;
    if (random_u32() & 1) {
        spawn.flags |= 0x40;
    }
    if (random_u32() & 1) {
        spawn.flags |= 0x80;
    }
    spawn.red2 = 0xFF;
    spawn.green2 = 0x8E;
    spawn.blue2 = 0x13;
    spawn.red = 0x2F;
    spawn.green = 0;
    spawn.blue = 0;
    spawn.position = *(Vec3f *)arg0;
    spawn.velocity = *(Vec3f *)arg1;
    spawn.gravity = 0.0f;
    sprite_effect_create(&spawn, 0, 0, arg3, group);
    i = (random_u32() & 7) + 5;
    burst.flags = 0x21E8;
    burst.modelIndex = 0x1B;
    burst.groundOffset = 0.0f;
    burst.rotation.x = 0.0f;
    burst.rotation.y = 0.0f;
    burst.rotation.z = 0.0f;
    burst.rotationSpeed.y = 0.0f;
    burst.callbackSet = 0;
    burst.visibility = 0;
    burst.updateCallback = 1;
    burst.updateCallback2 = 0;
    burst.groundCallback = 0;
    burst.secondListCallback = 0;
    burst.wallCallback = 0;
    burst.expiredCallback = 0;
    burst.impactCallback = 0;
    burst.matrixCallback = 0;
    burst.lightMode = 2;
    burst.actor = NULL;
    burst.actorKey = 0;
    burst.fadeTime = 0x14;
    burst.fadeRate = 0xC;
    burst.scale.x = 1.0f;
    burst.scale.y = 1.0f;
    burst.scale.z = 1.0f;
    burst.bounce = 0.2f;
    for (; i > 0; i--) {
        burst.position = *(Vec3f *)arg0;
        burst.timer = (random_u32() % 41U) + 29;
        burst.alpha = (random_u32() % 76U) + 180;
        math_spherical_to_vector((s16)(random_u32() & 0xFF), (s16)-(random_u32() % 65U),
                      (random_fraction() * 2031.0f + 1641.0f) * 0.01f, &burst.velocity);
        burst.xzScale = burst.yScale = (random_fraction() * 3047.0f + 1016.0f) * 0.0001f * arg2;
        burst.gravity = (random_fraction() * 99.0f + -206.0f) * 0.01f;
        burst.rotationSpeed.x = random_fraction() * 101.0f + -49.0f;
        burst.rotationSpeed.z = random_fraction() * 101.0f + -49.0f;
        model_effect_create(&burst, 3, 0xFF, 0, arg3, group);
    }
    flash.flags = 3;
    flash.updateCallback = -1;
    flash.timer = (random_u32() % 13U) + 8;
    flash.callbackSet = 0;
    pos.x = ((Vec3f *)arg0)->x;
    pos.y = ((Vec3f *)arg0)->y;
    pos.z = ((Vec3f *)arg0)->z;
    light_effect_create(&flash, &pos.x, (random_u32() % 31U) + 70, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, arg3, group);
}
typedef struct Game116D40EmitterState {
    Zone *target;
    f32 base;
    f32 range;
    f32 offset;
    f32 spread;
    f32 accumulator;
} Game116D40EmitterState;

f32 random_fraction(void);
void zone_random_point(Zone *, void *);
void math_spherical_to_vector(s16, s16, f32, void *);
void explosion_burst_create(void *, void *, f32, u8, s32);

void explosion_emitter_update(TimedEffect *arg0) {
    Game116D40EmitterState *state;
    Vec3f sp80;
    Vec3f sp74;
    f32 value;
    u32 first;
    u32 second;

    state = (Game116D40EmitterState *)(arg0 + 1);
    state->accumulator += (state->base + random_fraction() * state->range) * gFrameTimeStep;
    if (state->accumulator > 1.0f) {
        do {
            value = random_fraction() * state->spread + state->offset;
            zone_random_point(state->target, &sp80);
            first = random_u32();
            second = random_u32();
            math_spherical_to_vector((s16)(first & 0xFF),
                           (s16)(0x40 - (second % 129U)),
                           random_fraction() * 600.0f * 0.01f,
                           &sp74);
            explosion_burst_create(&sp80, &sp74, value, arg0->eventKey, arg0->link.group);
            state->accumulator -= 1.0f;
        } while (state->accumulator > 1.0f);
    }
}
