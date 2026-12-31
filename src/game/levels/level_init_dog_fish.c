#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/levels/level_init_dog_fish.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_scene_setup_emission_controller.md
 */

void *quad_effect_create_flat(QuadEffectParams *, void *, u8, u8, f32, f32, f32, f32, f32, u8, u8, s32, u8, s32);
s32 guRandom(void);

void *dog_fish_create_animated_quad(f32 x, f32 y, f32 z) {
    QuadEffectParams packet;
    s32 rand;

    packet.texture = 0x38;
    packet.frame = 0;
    rand = guRandom();
    packet.frameSpeed = (rand % 4096) + 0x4000;
    packet.flags = 0x20014;
    packet.timer = 1;
    packet.alpha = 0xFF;
    packet.intensity = 0xFF;
    packet.red = 0;
    packet.green = 0;
    packet.blue = 0;
    packet.colorAlpha = 0xFF;
    packet.unk_18 = 0x30001;
    return quad_effect_create_flat(&packet, 0, 0, 0, x, y, z, 110.0f, 110.0f, 0, 0, 0, 0xFF, 0);
}
typedef struct {
    u8 unk_0[0x28];
    s16 x;
    s16 y;
    s16 z;
    s16 height;
    s8 makeRipple;
} DogFishDripEmitter;


void dog_fish_drip_emitter_create(s32 x, s32 y, s32 z, s32 height) {
    DogFishDripEmitter *emitter;

    emitter = timer_callback_object_create_without_draw_callback((s16)((random_u32() & 0x7F) + 0xA), 1, -1, 1, 0,
        0xA, 0xFF, 0);
    if (emitter != 0) {
        emitter->x = (s16)x;
        emitter->y = (s16)y;
        emitter->z = (s16)z;
        emitter->height = (s16)height;
        emitter->makeRipple = 1;
    }
}
typedef struct DogFishSprayParams {
    s16 yaw, yawSpread, pitch, pitchRange;
    f32 x, y, z;
    f32 deltaX, deltaY, deltaZ;
    f32 speedBase, speedRange, rateBase, rateRange, widthBase, widthRange;
    s16 alphaBase, alphaRange;
    f32 gravityBase, gravityRange;
    s16 timerBase, timerRange;
    s32 capacityBase, capacityRange;
} DogFishSprayParams;

f32 math_atan2(f32, f32);
void spray_emitter_create(void *, u8);

void level_w1_dog_fish_init(void) {
    dog_fish_drip_emitter_create(0x1612, -0x553, -0x2DC, -0x69F);
    dog_fish_drip_emitter_create(0x1633, -0x553, -0x3C2, -0x69F);
    gDogFishAnimatedQuads[0] = dog_fish_create_animated_quad(4054.0f, -1692.0f, 0.0f);
    gDogFishAnimatedQuads[1] = dog_fish_create_animated_quad(3890.0f, -1692.0f, -78.0f);
    gDogFishAnimatedQuads[2] = dog_fish_create_animated_quad(4380.0f, -1692.0f, -664.0f);
    gDogFishAnimatedQuads[3] = dog_fish_create_animated_quad(4218.0f, -1692.0f, -740.0f);
    {
        DogFishSprayParams descriptor;

        descriptor.rateBase = 0.0f;
        descriptor.rateRange = 0.24000002f;
        descriptor.widthBase = 2.0f;
        descriptor.widthRange = 6.0f;
        descriptor.speedBase = 7.0f;
        descriptor.speedRange = 10.0f;
        descriptor.gravityBase = 0.497f;
        descriptor.gravityRange = 0.31500003f;
        descriptor.capacityBase = 3;
        descriptor.capacityRange = 2;
        descriptor.yawSpread = 0x12;
        descriptor.pitch = -0x15;
        descriptor.pitchRange = 0xF;
        descriptor.alphaBase = 0x9B;
        descriptor.alphaRange = 0x64;
        descriptor.timerBase = 0x29;
        descriptor.timerRange = 0x29;
        descriptor.x = 2686.0f;
        descriptor.y = -1667.0f;
        descriptor.z = 2063.0f;
        descriptor.deltaX = 2810.0f - descriptor.x;
        descriptor.deltaY = 0;
        descriptor.deltaZ = 1637.0f - descriptor.z;
        descriptor.yaw = (s16)(math_atan2(descriptor.deltaX, descriptor.deltaZ) * 40.743664f) - 64;
        spray_emitter_create(&descriptor, 1);
        descriptor.x = 2810.0f;
        descriptor.y = -1667.0f;
        descriptor.z = 1637.0f;
        descriptor.deltaX = 2667.0f - descriptor.x;
        descriptor.deltaY = -1668.0f - descriptor.y;
        descriptor.deltaZ = 1236.0f - descriptor.z;
        descriptor.yaw = (s16)(math_atan2(descriptor.deltaX, descriptor.deltaZ) * 40.743664f) - 64;
        spray_emitter_create(&descriptor, 1);
        descriptor.x = 2667.0f;
        descriptor.y = -1668.0f;
        descriptor.z = 1236.0f;
        descriptor.deltaX = 2220.0f - descriptor.x;
        descriptor.deltaY = -1676.0f - descriptor.y;
        descriptor.deltaZ = 1025.0f - descriptor.z;
        descriptor.yaw = (s16)(math_atan2(descriptor.deltaX, descriptor.deltaZ) * 40.743664f) - 64;
        spray_emitter_create(&descriptor, 1);
        descriptor.x = 1894.0f;
        descriptor.y = -1674.0f;
        descriptor.z = 788.0f;
        descriptor.deltaX = 1841.0f - descriptor.x;
        descriptor.deltaY = -1677.0f - descriptor.y;
        descriptor.deltaZ = 557.0f - descriptor.z;
        descriptor.yaw = (s16)(math_atan2(descriptor.deltaX, descriptor.deltaZ) * 40.743664f) - 64;
        spray_emitter_create(&descriptor, 1);
        descriptor.x = 1841.0f;
        descriptor.y = -1677.0f;
        descriptor.z = 557.0f;
        descriptor.deltaX = 1594.0f - descriptor.x;
        descriptor.deltaY = -1678.0f - descriptor.y;
        descriptor.deltaZ = 455.0f - descriptor.z;
        descriptor.yaw = (s16)(math_atan2(descriptor.deltaX, descriptor.deltaZ) * 40.743664f) - 64;
        spray_emitter_create(&descriptor, 1);
        descriptor.x = 1594.0f;
        descriptor.y = -1678.0f;
        descriptor.z = 455.0f;
        descriptor.deltaX = 1400.0f - descriptor.x;
        descriptor.deltaY = 0.0f;
        descriptor.deltaZ = 613.0f - descriptor.z;
        descriptor.yaw = (s16)(math_atan2(descriptor.deltaX, descriptor.deltaZ) * 40.743664f) - 64;
        spray_emitter_create(&descriptor, 1);
        descriptor.x = 1253.0f;
        descriptor.y = -1673.0f;
        descriptor.z = 668.0f;
        descriptor.deltaX = 1075.0f - descriptor.x;
        descriptor.deltaY = -1682.0f - descriptor.y;
        descriptor.deltaZ = 572.0f - descriptor.z;
        descriptor.yaw = (s16)(math_atan2(descriptor.deltaX, descriptor.deltaZ) * 40.743664f) - 64;
        spray_emitter_create(&descriptor, 1);
        descriptor.x = 1075.0f;
        descriptor.y = -1682.0f;
        descriptor.z = 572.0f;
        descriptor.deltaX = 872.0f - descriptor.x;
        descriptor.deltaY = -1680.0f - descriptor.y;
        descriptor.deltaZ = 687.0f - descriptor.z;
        descriptor.yaw = (s16)(math_atan2(descriptor.deltaX, descriptor.deltaZ) * 40.743664f) - 64;
        spray_emitter_create(&descriptor, 1);
        descriptor.x = 872.0f;
        descriptor.y = -1680.0f;
        descriptor.z = 687.0f;
        descriptor.deltaX = 772.0f - descriptor.x;
        descriptor.deltaY = -1676.0f - descriptor.y;
        descriptor.deltaZ = 931.0f - descriptor.z;
        descriptor.yaw = (s16)(math_atan2(descriptor.deltaX, descriptor.deltaZ) * 40.743664f) - 64;
        spray_emitter_create(&descriptor, 1);
    }
}
