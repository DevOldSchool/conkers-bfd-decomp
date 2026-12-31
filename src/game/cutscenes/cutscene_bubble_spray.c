#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/cutscenes/cutscene_bubble_spray.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

void *memcpy(void *, const void *, u32);
void *blood_spray_create(void *, s32);

typedef struct {
    u8 actorKey;
    u8 unk_1[3];
    void *actor;
    s8 joint;
    u8 unk_9[3];
    f32 startX;
    f32 startY;
    f32 startZ;
    f32 endX;
    f32 endY;
    f32 endZ;
    s8 cycleFlags;
    u8 unk_25;
    s16 onTime;
    s16 offTime;
    s16 timer;
    u8 unk_2C[2];
    s8 cycleCallback;
    s8 shapeCallback;
    s8 scaleCallback;
    u8 unk_31[3];
    f32 rate;
    s8 callbackSet;
    s8 updateCallback;
} BubbleSprayParams;

s32 cutscene_create_bubble_spray(Actor *actor, s16 duration, s32 arg2, s32 arg3) {
    BubbleSprayParams descriptor;
    s32 spray;
    u8 oscillator[0x10];

    descriptor.actorKey = actor->unique_id;
    descriptor.startX = -9.0f;
    descriptor.actor = actor;
    descriptor.joint = 8;
    descriptor.startY = -14.0f;
    descriptor.endY = -14.0f;
    descriptor.cycleFlags = 2;
    descriptor.onTime = 0x3C;
    descriptor.offTime = 0x3C;
    descriptor.timer = duration;
    descriptor.cycleCallback = 2;
    descriptor.shapeCallback = 2;
    descriptor.scaleCallback = 2;
    descriptor.callbackSet = 3;
    descriptor.updateCallback = -1;
    *(s32 *) (oscillator + 0x0) = 0;
    *(s32 *) (oscillator + 0x4) = 0x11111;
    descriptor.startZ = 27.0f;
    descriptor.endX = -21.0f;
    descriptor.endZ = 41.0f;
    descriptor.rate = 0.5f;
    *(f32 *) (oscillator + 0x8) = 0.2f;
    *(f32 *) (oscillator + 0xC) = 0.060000002f;
    spray = (s32) blood_spray_create(&descriptor, 0x10);
    if (spray != 0) {
        memcpy((void *) (spray + 0x80), oscillator, 0x10U);
    }
    return spray;
}
s32 blood_spray_restart_phase(BloodSprayEffect *spray) {
    *(s32 *)(spray + 1) = 0;
    return 1;
}
typedef struct {
    f32 size;
    u8 sizePhasesAndSteps[4];
    f32 amountsSpeedDamping[4];
    u8 offsetPhasesAndSteps[4];
    f32 offsetAmounts[2];
    u8 unk_24[4];
} SprayBubbleMotion;

void *sprite_effect_create_default(SpriteEffectParams *, u8, s32);
f32 random_fraction(void);

typedef struct BubbleSprayPower { u8 unk_0[0x74]; f32 power; } BubbleSprayPower;
void blood_spray_emit_bubble(Vec3f *start, Vec3f *end,
                   s32 startVelocity, s32 endVelocity, f32 age, BubbleSprayPower *spray) {
    SpriteEffectParams particle;
    SpriteEffect *result;
    SprayBubbleMotion extra;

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
    particle.resizeTime = 0;
    particle.resizeRate = 0.0f;
    particle.flags = 0x1207;
    particle.primMode = 5;
    particle.envMode = 5;
    particle.updateCallback = 4;
    particle.expiredCallback = -1;
    particle.offset.x = 0.0f;
    particle.offset.y = 0.0f;
    particle.offset.z = 0.0f;
    particle.fadeTime = 0x14;
    particle.fadeRate = 0xC;
    extra.sizePhasesAndSteps[0] = 0;
    extra.sizePhasesAndSteps[1] = 0;
    extra.offsetPhasesAndSteps[0] = 0;
    extra.offsetPhasesAndSteps[1] = 0;
    extra.amountsSpeedDamping[2] = 3.5f;
    extra.amountsSpeedDamping[3] = 0.2857143f;
    particle.velocity.x = (end->x - start->x) * spray->power;
    particle.velocity.y = (end->y - start->y) * spray->power;
    particle.velocity.z = (end->z - start->z) * spray->power;
    particle.position = *start;
    particle.position.x += particle.velocity.x * age;
    particle.position.y += particle.velocity.y * age;
    particle.position.z += particle.velocity.z * age;
    if (random_u32() & 1) particle.flags |= 0x40;
    if (random_u32() & 1) particle.flags |= 0x80;
    particle.timer = (random_u32() % 51U) + 0x32;
    particle.alpha = (random_u32() % 101U) + 0x64;
    extra.size = particle.halfWidth = particle.halfHeight = random_fraction() * 39.0f + 31.0f;
    extra.sizePhasesAndSteps[2] = (random_u32() % 5U) + 4;
    extra.sizePhasesAndSteps[3] = (random_u32() % 5U) + 4;
    extra.amountsSpeedDamping[0] = (random_fraction() * 0.25f + 0.15f) * extra.size;
    extra.amountsSpeedDamping[1] = (random_fraction() * 0.25f + 0.15f) * extra.size;
    extra.offsetPhasesAndSteps[2] = (random_u32() % 5U) + 4;
    extra.offsetPhasesAndSteps[3] = (random_u32() % 5U) + 4;
    extra.offsetAmounts[0] = (random_fraction() * 0.1f + 0.08f) * extra.size;
    extra.offsetAmounts[1] = (random_fraction() * 0.1f + 0.08f) * extra.size;
    particle.gravity = (random_fraction() * 70.0f + 73.0f) * 0.001f;
    result = sprite_effect_create_default(&particle, 2U, 0x28);
    if (result != 0) {
        memcpy(result + 1, &extra, 0x28U);
    }
}
