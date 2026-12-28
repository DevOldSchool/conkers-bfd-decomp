#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_117490.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

void *memcpy(void *, const void *, u32);
void *blood_spray_create(void *, s32);

typedef struct {
    u8 type;
    u8 pad01[3];
    void *object;
    s8 count;
    u8 pad09[3];
    f32 value0C;
    f32 value10;
    f32 value14;
    f32 value18;
    f32 value1C;
    f32 value20;
    s8 mode;
    u8 pad25;
    s16 size0;
    s16 size1;
    s16 argument;
    u8 pad2C[2];
    s8 flag0;
    s8 flag1;
    s8 flag2;
    u8 pad31[3];
    f32 scale;
    s8 kind;
    s8 end;
} Game117490Descriptor;

s32 func_150E9FE0(Actor *arg0, s16 arg1, s32 arg2, s32 arg3) {
    Game117490Descriptor descriptor;
    s32 result;
    u8 copy[0x10];

    descriptor.type = arg0->unique_id;
    descriptor.value0C = -9.0f;
    descriptor.object = arg0;
    descriptor.count = 8;
    descriptor.value10 = -14.0f;
    descriptor.value1C = -14.0f;
    descriptor.mode = 2;
    descriptor.size0 = 0x3C;
    descriptor.size1 = 0x3C;
    descriptor.argument = arg1;
    descriptor.flag0 = 2;
    descriptor.flag1 = 2;
    descriptor.flag2 = 2;
    descriptor.kind = 3;
    descriptor.end = -1;
    *(s32 *) (copy + 0x0) = 0;
    *(s32 *) (copy + 0x4) = 0x11111;
    descriptor.value14 = 27.0f;
    descriptor.value18 = -21.0f;
    descriptor.value20 = 41.0f;
    descriptor.scale = 0.5f;
    *(f32 *) (copy + 0x8) = 0.2f;
    *(f32 *) (copy + 0xC) = 0.060000002f;
    result = (s32) blood_spray_create(&descriptor, 0x10);
    if (result != 0) {
        memcpy((void *) (result + 0x80), copy, 0x10U);
    }
    return result;
}
s32 func_150EA10C(BloodSprayEffect *arg0) {
    *(s32 *)(arg0 + 1) = 0;
    return 1;
}
typedef struct {
    f32 scale;
    u8 modes0[4];
    f32 values0[4];
    u8 modes1[4];
    f32 values1[2];
    u8 pad24[4];
} Game117490Extra;

void *sprite_effect_create_default(SpriteEffectParams *, u8, s32);
f32 random_fraction(void);

typedef struct Game117490Owner { u8 pad[0x74]; f32 scale; } Game117490Owner;
void func_150EA11C(Vec3f *arg0, Vec3f *arg1,
                   s32 arg2, s32 arg3, f32 arg4, Game117490Owner *arg5) {
    SpriteEffectParams particle;
    SpriteEffect *result;
    Game117490Extra extra;

    particle.texture = 0x2F;
    particle.modes = 0xC01;
    particle.geometrySet = 0x200005;
    particle.geometryClear = 0;
    particle.blue2 = 0;
    particle.green2 = 0;
    particle.red2 = 0;
    particle.colorAlpha = 0;
    particle.blue = 0;
    particle.green = 0;
    particle.red = 0;
    particle.frameSpeed = 0;
    particle.frame = 0;
    particle.intensity = 0xFF;
    particle.unk_22 = 0;
    particle.unk_24 = 0.0f;
    particle.flags = 0x1207;
    particle.unk_60 = 5;
    particle.unk_61 = 5;
    particle.updateCallback = 4;
    particle.expiredCallback = -1;
    particle.offset.x = 0.0f;
    particle.offset.y = 0.0f;
    particle.offset.z = 0.0f;
    particle.fadeTime = 0x14;
    particle.fadeRate = 0xC;
    extra.modes0[0] = 0;
    extra.modes0[1] = 0;
    extra.modes1[0] = 0;
    extra.modes1[1] = 0;
    extra.values0[2] = 3.5f;
    extra.values0[3] = 0.2857143f;
    particle.velocity.x = (arg1->x - arg0->x) * arg5->scale;
    particle.velocity.y = (arg1->y - arg0->y) * arg5->scale;
    particle.velocity.z = (arg1->z - arg0->z) * arg5->scale;
    particle.position = *arg0;
    particle.position.x += particle.velocity.x * arg4;
    particle.position.y += particle.velocity.y * arg4;
    particle.position.z += particle.velocity.z * arg4;
    if (random_u32() & 1) particle.flags |= 0x40;
    if (random_u32() & 1) particle.flags |= 0x80;
    particle.timer = (random_u32() % 51U) + 0x32;
    particle.alpha = (random_u32() % 101U) + 0x64;
    extra.scale = particle.halfWidth = particle.halfHeight = random_fraction() * 39.0f + 31.0f;
    extra.modes0[2] = (random_u32() % 5U) + 4;
    extra.modes0[3] = (random_u32() % 5U) + 4;
    extra.values0[0] = (random_fraction() * 0.25f + 0.15f) * extra.scale;
    extra.values0[1] = (random_fraction() * 0.25f + 0.15f) * extra.scale;
    extra.modes1[2] = (random_u32() % 5U) + 4;
    extra.modes1[3] = (random_u32() % 5U) + 4;
    extra.values1[0] = (random_fraction() * 0.1f + 0.08f) * extra.scale;
    extra.values1[1] = (random_fraction() * 0.1f + 0.08f) * extra.scale;
    particle.gravity = (random_fraction() * 70.0f + 73.0f) * 0.001f;
    result = sprite_effect_create_default(&particle, 2U, 0x28);
    if (result != 0) {
        memcpy(result + 1, &extra, 0x28U);
    }
}
