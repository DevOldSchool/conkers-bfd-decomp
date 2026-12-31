#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/lighting/moving_ground_light_emitter.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

typedef struct MovingLightXZ {
    f32 x;
    f32 z;
} MovingLightXZ;

typedef struct MovingLightMotion {
    MovingLightXZ position;
    MovingLightXZ velocity;
    f32 height;
    f32 lowerY;
    f32 lifetime;
    CollisionSurfaceHit hit;
} MovingLightMotion;

typedef struct MovingLightSettings {
    f32 values[15];
    u8 colour[4];
} MovingLightSettings;

typedef struct MovingLightEmitter {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[0x1B];
    MovingLightSettings emitter;
} MovingLightEmitter;

void *memcpy(void *, const void *, u32);
f32 random_fraction(void);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void moving_light_emitter_update(MovingLightEmitter *owner) {
    s32 unused;
    MovingLightMotion effect;
    LightSettings descriptor;
    s32 unusedB0;
    MovingLightXZ end;
    MovingLightXZ start;
    f32 speed;
    f32 length;
    f32 factor;
    s32 position[3];
    LightEffect *result;
    MovingLightSettings *emitter;

    emitter = &owner->emitter;
    emitter->values[12] += (emitter->values[10] + random_fraction() * emitter->values[11]) * gFrameTimeStep;
    if (emitter->values[12] > 1.0f) {
        effect.hit.surfaceFlags = 0;
        effect.hit.flags = 0;
        effect.hit.active = 0;
        effect.hit.placedObject = 0;
        effect.hit.height = -10000.0f;
        effect.height = emitter->values[8];
        effect.lowerY = emitter->values[9];
        descriptor.flags = 2;
        descriptor.updateCallback = 0x13;
        descriptor.timer = 0x12C;
        descriptor.callbackSet = 0;
        do {
            speed = emitter->values[13] + emitter->values[14] * random_fraction();
            if (speed != 0.0f) {
                factor = random_fraction();
                start.x = emitter->values[0] + emitter->values[4] * factor;
                start.z = emitter->values[1] + emitter->values[5] * factor;
                factor = random_fraction();
                end.x = emitter->values[2] + emitter->values[6] * factor;
                end.z = emitter->values[3] + emitter->values[7] * factor;
                effect.velocity.x = end.x - start.x;
                effect.velocity.z = end.z - start.z;
                length = sqrtf(effect.velocity.x * effect.velocity.x + effect.velocity.z * effect.velocity.z);
                if (length != 0.0f) {
                    factor = 1.0f / length;
                    effect.velocity.x *= factor;
                    effect.velocity.z *= factor;
                    if (random_u32() & 1) {
                        effect.position = start;
                    } else {
                        effect.position = end;
                        effect.velocity.x = -effect.velocity.x;
                        effect.velocity.z = -effect.velocity.z;
                    }
                    effect.velocity.x *= speed;
                    effect.velocity.z *= speed;
                    effect.lifetime = length / speed;
                    position[0] = (s32)effect.position.x;
                    position[1] = (s32)emitter->values[8];
                    position[2] = (s32)effect.position.z;
                    result = light_effect_create(&descriptor, position,
                        emitter->colour[3], emitter->colour[0], emitter->colour[1],
                        emitter->colour[2], 0xFF, 0, 0x40, owner->eventKey, owner->group);
                    if (result != 0) {
                        memcpy(result + 1, &effect, 0x40);
                    }
                }
            }
            emitter->values[12] -= 1.0f;
        } while (emitter->values[12] > 1.0f);
    }
}
typedef struct MovingLightEffect {
    LightEffect light;
    MovingLightMotion effect;
} MovingLightEffect;

s32 collision_find_ground(Vec3f *, u16, f32, CollisionSurfaceHit *);

s32 light_effect_move_over_ground(LightEffect *light) {
    MovingLightMotion *effect = (MovingLightMotion *)(light + 1);
    Vec3f position;

    ((MovingLightEffect *)light)->effect.position.x += ((MovingLightEffect *)light)->effect.velocity.x * gFrameTimeStep;
    ((MovingLightEffect *)light)->effect.position.z += ((MovingLightEffect *)light)->effect.velocity.z * gFrameTimeStep;
    position.x = ((MovingLightEffect *)light)->effect.position.x;
    position.y = ((MovingLightEffect *)light)->effect.height;
    position.z = ((MovingLightEffect *)light)->effect.position.z;
    light->light->position[0] = (s16)(s32)((MovingLightEffect *)light)->effect.position.x;
    light->light->position[2] = (s16)(s32)((MovingLightEffect *)light)->effect.position.z;
    if (collision_find_ground(&position, 0, ((MovingLightEffect *)light)->effect.lowerY,
         &((MovingLightEffect *)light)->effect.hit) != 0) {
        light->light->position[1] = (s16)(s32)effect->hit.height;
    } else {
        light->light->position[1] = (s16)(s32)effect->height;
    }
    effect->lifetime -= gFrameTimeStep;
    if (effect->lifetime <= 0.0f) {
        return 0;
    }
    return 1;
}
