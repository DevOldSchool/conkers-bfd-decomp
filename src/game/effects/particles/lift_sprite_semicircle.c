#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/particles/lift_sprite_semicircle.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

void *memory_alloc_block(s32, s32, s32, s32, s32);
void *memcpy(void *, const void *, u32);
f32 random_fraction(void);
void math_polar_to_xz(f32, f32, f32 *, f32 *);
void placed_object_transform_points(void *, Vec3f *, Vec3f *, s32);

void lift_emit_semicircle_sprites(void *lift, u8 eventKey, s32 group) {
    u8 *result;
    SpriteEffectParams spawn;
    Vec3f *localPoints;
    Vec3f *worldPoints;
    s32 flags;
    f32 extra;
    s16 count;
    s16 remaining;
    s16 i;
    s32 flag;
    s32 flag2;

    count = remaining = random_u32() % 11U + 25;
    if (count > 0) {
        localPoints = memory_alloc_block((count + 1) * sizeof(Vec3f), 3, 1, 0, 1);
        worldPoints = memory_alloc_block((count + 1) * sizeof(Vec3f), 3, 1, 0, 1);
        if (localPoints == NULL || worldPoints == NULL) {
            return;
        }
        i = 0;
        if (count > 0) {
            do {
                math_polar_to_xz(random_fraction() * 3.1415927f + 3.1415927f, 114.0f, &localPoints[i].x,
                                 &localPoints[i].z);
                localPoints[i].x += 111.0f;
                localPoints[i].y = -90.0f;
                i++;
            } while (i < count);
            i = 0;
        }
        localPoints[count].x = 111.0f;
        localPoints[count].y = -90.0f;
        localPoints[count].z = 0.0f;
        placed_object_transform_points(lift, localPoints, worldPoints, count + 1);
        spawn.texture = 0x6C;
        spawn.modes = 0x5103;
        spawn.geometrySet = 0x200005;
        spawn.red = 0xE7;
        spawn.green = 0xE7;
        spawn.blue = 0xB6;
        spawn.red2 = 0x9E;
        spawn.green2 = 0x9E;
        spawn.blue2 = 0x62;
        spawn.geometryClear = 0;
        spawn.frame = 0;
        spawn.frameSpeed = 0;
        spawn.colorAlpha = 0xFF;
        spawn.intensity = 0xFF;
        spawn.offset.x = 0.0f;
        spawn.offset.y = 0.0f;
        spawn.offset.z = 0.0f;
        spawn.fadeTime = 25;
        spawn.fadeRate = 10;
        spawn.flags = 0x80CE07;
        spawn.primMode = 8;
        spawn.envMode = 6;
        spawn.updateCallback = 16;
        spawn.expiredCallback = -1;
        spawn.drawCallback = -1;
        spawn.callbackSet = 0;
        spawn.resizeRate = 1.040569f;
        extra = 0.853381f;
        do {
            f32 speed;

            spawn.flags &= ~0xC0;
            if (random_u32() & 1) {
                flag = 0x80;
            } else {
                flag = 0;
            }
            if (random_u32() & 1) {
                flag2 = 0x40;
            } else {
                flag2 = 0;
            }
            // RULE-EXCEPTION: once-used local, flags is or'ed separately before the motionFlags update (0x1518D020 or $t5,$v0,$s0); inline 29, unused declaration 20
            flags = flag2 | flag;
            spawn.flags |= flags;
            speed = (random_fraction() * 202.0f + 250.0f) * 0.001f;
            spawn.resizeTime = spawn.timer = random_u32() % 26U + 25;
            spawn.halfHeight = random_fraction() * 105.0f + 150.0f;
            spawn.halfWidth = spawn.halfHeight;
            spawn.position = worldPoints[i];
            spawn.velocity.x = (worldPoints[i].x - worldPoints[count].x) * speed;
            spawn.velocity.y = (worldPoints[i].y - worldPoints[count].y) * speed;
            spawn.velocity.z = (worldPoints[i].z - worldPoints[count].z) * speed;
            spawn.gravity = (random_fraction() * 880.0f + 13.0f) * 0.001f;
            spawn.alpha = random_u32() % 176U + 80;
            result = sprite_effect_create_with_ground(&spawn, 1, 0, 4, eventKey, group);
            if (result != NULL) {
                memcpy(result + 0xA8, &extra, 4);
            }
            remaining--;
            i++;
        } while (remaining > 0);
    }
}
