#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/placed_objects/placed_object_smoke.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_timed_actor_emitter.md
 */

/* Two placed objects that give off smoke or steam: the object id of each (placed_object_smoke_emitter_create) and two points in the object's own space (placed_object_smoke_emitter_update), the second of which gives the direction the particles move in.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 gSmokeEmitterObjectIds[2] = { 247, 246 };
const f32 gSmokeEmitterOrigins[2][3] = { { -26.08121f, 28.21353f, 482.1082f }, { 22.96786f, 28.15965f, 437.60574f } };
const f32 gSmokeEmitterAimPoints[2][3] = { { -25.56817f, 28.21346f, 536.2602f }, { 22.96786f, 80.0f, 480.60574f } };

typedef struct SmokeEmitterObject {
    u8 unk_0[0x10];
    s16 x;
    u8 unk_12[2];
    s16 z;
} SmokeEmitterObject;

typedef struct SmokeEmitterState {
    u8 index;
    u8 unk_1[3];
    SmokeEmitterObject *object;
    s32 leaf;
    f32 accumulator;
} SmokeEmitterState;

void *memcpy(void *, const void *, u32);
void collision_select_layer(s32);
s32 spatial_tree_find_leaf(s32, s32);

s32 placed_object_smoke_emitter_create(u8 index, u8 eventKey, s32 group) {
    TimedEffect *result;
    SmokeEmitterState payload;

    if (index < 0) {
        return 0;
    }
    if (index >= 2) {
        return 0;
    }
    payload.index = index;
    payload.object = placed_object_find_by_id(gSmokeEmitterObjectIds[index]);
    if (payload.object == 0) {
        return 0;
    }
    collision_select_layer(0);
    payload.leaf = spatial_tree_find_leaf(payload.object->x, payload.object->z);
    payload.accumulator = 0.0f;
    result = timer_callback_object_create(0x12C, -1, 0x1F, -1, 0, 0x1F, 0x10, eventKey, group);
    if (result != 0) {
        memcpy(result + 1, &payload, 0x10U);
    }
    return (s32)result;
}
f32 random_fraction(void);
void placed_object_transform_point_list(SmokeEmitterObject *, f32 **, f32 **, s32);
void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);

void placed_object_smoke_emitter_update(TimedEffect *effect) {
    SmokeEmitterState *payload;
    s32 i;
    s16 mask;
    SpriteEffectParams descriptor;
    f32 extra;
    f32 offset[3];

    payload = (SmokeEmitterState *)(effect + 1);
    payload->accumulator += (204.0f + random_fraction() * 159.0f) * 0.001f * gFrameTimeStep;
    if (payload->accumulator > 1.0f) {
        i = 0;
        mask = 0;
        for (; i <= gViewLastIndex; i++) {
            mask |= 1 << i;
        }
        if (!(((s16 *)payload->leaf)[1] & mask)) {
            do {
                payload->accumulator -= 1.0f;
            } while (payload->accumulator > 1.0f);
            return;
        }
        {
            f32 *sources[2];
            f32 *targets[2];

            descriptor.texture = 0x29;
            descriptor.modes = 0x4403;
            descriptor.geometrySet = 0x200005;
            descriptor.fadeTime = 0x21;
            descriptor.fadeRate = 7;
            descriptor.flags = 0x1CE05;
            descriptor.primMode = 6;
            descriptor.envMode = 8;
            descriptor.updateCallback = 0x10;
            descriptor.expiredCallback = -1;
            descriptor.geometryClear = 0;
            descriptor.frame = 0;
            descriptor.frameSpeed = 0;
            descriptor.gravity = 0.0f;
            descriptor.drawCallback = -1;
            descriptor.callbackSet = 0;
            descriptor.resizeTime = 0x27;
            descriptor.red = 0xDD;
            descriptor.green = 0xD3;
            descriptor.blue = 0xCD;
            descriptor.colorAlpha = 0xFF;
            descriptor.red2 = 0x57;
            descriptor.green2 = 0x55;
            descriptor.blue2 = 0x5A;
            descriptor.intensity = 0xFF;
            extra = 0.962339f;
            descriptor.resizeRate = 1.011462f;
            sources[0] = gSmokeEmitterOrigins[payload->index];
            sources[1] = gSmokeEmitterAimPoints[payload->index];
            targets[0] = &descriptor.position.x;
            targets[1] = offset;
            placed_object_transform_point_list(payload->object, sources, targets, 2);
            offset[0] -= descriptor.position.x;
            offset[1] -= descriptor.position.y;
            offset[2] -= descriptor.position.z;
        }
        do {
            SpriteEffect *object;
            s32 second;
            f32 size;
            f32 speed;

            descriptor.flags &= ~0xC0;
            second = (random_u32() & 1) ? 0x80 : 0;
            descriptor.flags |= ((random_u32() & 1) ? 0x40 : 0) | second;
            descriptor.offset.x = 0.0f;
            descriptor.offset.y = 0.0f;
            descriptor.offset.z = 0.0f;
            descriptor.alpha = 0xFF;
            descriptor.timer = (random_u32() % 17U) + 0x32;
            size = random_fraction() * 165.0f + 357.0f;
            descriptor.halfWidth = size;
            descriptor.halfHeight = size;
            speed = (random_fraction() * 195.0f + 356.0f) * 0.001f;
            descriptor.velocity.x = offset[0] * speed;
            descriptor.velocity.y = offset[1] * speed;
            descriptor.velocity.z = offset[2] * speed;
            object = sprite_effect_create(&descriptor, 1, 4, effect->eventKey, effect->link.group);
            if (object != NULL) {
                memcpy(object + 1, &extra, 4);
            }
            payload->accumulator -= 1.0f;
        } while (payload->accumulator > 1.0f);
    }
}
