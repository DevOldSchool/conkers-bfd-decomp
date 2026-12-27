#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_117FC0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

typedef struct Game117FC0Vec2 {
    f32 x;
    f32 y;
} Game117FC0Vec2;

typedef struct Game117FC0Effect {
    Game117FC0Vec2 position;
    Game117FC0Vec2 velocity;
    f32 height;
    f32 field14;
    f32 lifetime;
    Game71820Hit hit;
} Game117FC0Effect;

typedef struct Game117FC0Emitter {
    f32 values[15];
    u8 colour[4];
} Game117FC0Emitter;

typedef struct Game117FC0Actor {
    u8 pad0;
    u8 group;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[0x1B];
    Game117FC0Emitter emitter;
} Game117FC0Actor;

void *memcpy(void *, const void *, u32);
f32 random_fraction(void);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void moving_light_emitter_update(Game117FC0Actor *arg0) {
    s32 unused;
    Game117FC0Effect effect;
    LightSettings descriptor;
    s32 unusedB0;
    Game117FC0Vec2 end;
    Game117FC0Vec2 start;
    f32 speed;
    f32 length;
    f32 random;
    s32 position[3];
    LightEffect *result;
    Game117FC0Emitter *emitter;

    emitter = &arg0->emitter;
    emitter->values[12] += (emitter->values[10] + random_fraction() * emitter->values[11]) * gFrameTimeStep;
    if (emitter->values[12] > 1.0f) {
        effect.hit.object = 0;
        effect.hit.flags = 0;
        effect.hit.active = 0;
        effect.hit.field20 = 0;
        effect.hit.height = -10000.0f;
        effect.height = emitter->values[8];
        effect.field14 = emitter->values[9];
        descriptor.flags = 2;
        descriptor.updateCallback = 0x13;
        descriptor.timer = 0x12C;
        descriptor.callbackSet = 0;
        do {
            speed = emitter->values[13] + emitter->values[14] * random_fraction();
            if (speed != 0.0f) {
                random = random_fraction();
                start.x = emitter->values[0] + emitter->values[4] * random;
                start.y = emitter->values[1] + emitter->values[5] * random;
                random = random_fraction();
                end.x = emitter->values[2] + emitter->values[6] * random;
                end.y = emitter->values[3] + emitter->values[7] * random;
                effect.velocity.x = end.x - start.x;
                effect.velocity.y = end.y - start.y;
                length = sqrtf(effect.velocity.x * effect.velocity.x + effect.velocity.y * effect.velocity.y);
                if (length != 0.0f) {
                    random = 1.0f / length;
                    effect.velocity.x *= random;
                    effect.velocity.y *= random;
                    if (random_u32() & 1) {
                        effect.position = start;
                    } else {
                        effect.position = end;
                        effect.velocity.x = -effect.velocity.x;
                        effect.velocity.y = -effect.velocity.y;
                    }
                    effect.velocity.x *= speed;
                    effect.velocity.y *= speed;
                    effect.lifetime = length / speed;
                    position[0] = (s32)effect.position.x;
                    position[1] = (s32)emitter->values[8];
                    position[2] = (s32)effect.position.y;
                    result = light_effect_create(&descriptor, position,
                        emitter->colour[3], emitter->colour[0], emitter->colour[1],
                        emitter->colour[2], 0xFF, 0, 0x40, arg0->fieldC, arg0->group);
                    if (result != 0) {
                        memcpy(result + 1, &effect, 0x40);
                    }
                }
            }
            emitter->values[12] -= 1.0f;
        } while (emitter->values[12] > 1.0f);
    }
}
typedef struct Game117FC0Light {
    LightEffect light;
    Game117FC0Effect effect;
} Game117FC0Light;

s32 collision_find_ground(Vec3f *, u16, f32, Game71820Hit *);

s32 func_150EAE24(LightEffect *arg0) {
    Game117FC0Effect *effect = (Game117FC0Effect *)(arg0 + 1);
    Vec3f position;

    ((Game117FC0Light *)arg0)->effect.position.x += ((Game117FC0Light *)arg0)->effect.velocity.x * gFrameTimeStep;
    ((Game117FC0Light *)arg0)->effect.position.y += ((Game117FC0Light *)arg0)->effect.velocity.y * gFrameTimeStep;
    position.x = ((Game117FC0Light *)arg0)->effect.position.x;
    position.y = ((Game117FC0Light *)arg0)->effect.height;
    position.z = ((Game117FC0Light *)arg0)->effect.position.y;
    arg0->light->position[0] = (s16)(s32)((Game117FC0Light *)arg0)->effect.position.x;
    arg0->light->position[2] = (s16)(s32)((Game117FC0Light *)arg0)->effect.position.y;
    if (collision_find_ground(&position, 0, ((Game117FC0Light *)arg0)->effect.field14, &((Game117FC0Light *)arg0)->effect.hit) != 0) {
        arg0->light->position[1] = (s16)(s32)effect->hit.height;
    } else {
        arg0->light->position[1] = (s16)(s32)effect->height;
    }
    effect->lifetime -= gFrameTimeStep;
    if (effect->lifetime <= 0.0f) {
        return 0;
    }
    return 1;
}
