#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/effects/liquids/impact_drip_trail.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_emission_trio.md
 */

f32 random_fraction(void);
void *liquid_drop_create(f32 *, f32 *, u8, f32, s16, u8, f32, s32, f32,
                   f32, u8, s32, u8, u8, s32, s32);
void impact_drip_create_drop(f32 *, f32, f32, f32, s32, s32);
void impact_drip_create_trail(f32 *, s32, u8);

void blood_drip_emit_impact_liquid(f32 x, f32 y, f32 z, f32 deltaX, f32 deltaY,
                   f32 deltaZ, u8 *drip) {
    f32 position[3];
    s32 trailMode;
    f32 roll;
    s32 dropMode;

    position[0] = x;
    position[1] = y;
    position[2] = z;
    roll = random_fraction();
    if (!(roll < 0.15f)) {
        if (roll < 0.25f) {
            roll = random_fraction();
            trailMode = (0.0f < roll) ? 1 : 0;
            impact_drip_create_trail(position, trailMode, drip[0xC]);
            return;
        }
        roll = random_fraction();
        dropMode = (0.80500007f < roll) ? 1 : 0;
        impact_drip_create_drop(position, deltaX, deltaY, deltaZ, dropMode, drip[0xC]);
    }
}
void impact_drip_create_drop(f32 *position, f32 deltaX, f32 deltaY, f32 deltaZ, s32 dropMode,
                   s32 eventKey) {
    f32 scale;
    f32 velocity[3];
    f32 halfHeight;
    u32 alphaRoll;
    u32 lifeRoll;
    f32 gravityRoll;

    scale = 0.10300001f;
    velocity[0] = -deltaX * scale;
    velocity[1] = -deltaY * scale;
    velocity[2] = -deltaZ * scale;
    gravityRoll = random_fraction();
    lifeRoll = random_u32();
    alphaRoll = random_u32();
    halfHeight = (random_fraction() * 219.0f) + 77.0f;
    liquid_drop_create(position, velocity, 0, (gravityRoll * 0.60200006f) + -1.0450001f,
                  (lifeRoll % 31U) + 0x3C, (alphaRoll % 101U) + 0x9B,
                  halfHeight, (u8)dropMode,
                  1.0f, 1.0f, 0, 0, 1, 0, (u8)eventKey, 1);
}
void *liquid_trail_create(f32 *, f32 *, f32, s16, u8, f32, s32, s32,
                   f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);

void impact_drip_create_trail(f32 *position, s32 trailMode, u8 eventKey) {
    u32 phase;
    f32 velocity[3];
    u8 yaw;
    u8 pitch;
    f32 horizontal;
    f32 cosYaw;
    f32 sinYaw;
    f32 cosPitch;
    f32 sinPitch;
    f32 speed;

    yaw = random_u32() & 0xFF;
    pitch = (random_u32() & 0x7F) - 0x3F;
    cosYaw = effect_cos_byte(yaw);
    phase = yaw - 0x40;
    sinYaw = effect_cos_byte(phase);
    cosPitch = effect_cos_byte(pitch);
    sinPitch = effect_cos_byte(pitch - 0x40);
    speed = ((random_fraction() * 80.0f) + 20.0f) * 0.1f;
    horizontal = speed * cosPitch;
    velocity[0] = horizontal * sinYaw;
    velocity[1] = -speed * sinPitch;
    velocity[2] = horizontal * cosYaw;
    {
        f32 widthRoll;
        u32 alphaRoll;
        u32 lifeRoll;
        f32 gravityRoll;

        gravityRoll = random_fraction();
        lifeRoll = random_u32();
        alphaRoll = random_u32();
        widthRoll = random_fraction();
        liquid_trail_create(position, velocity, gravityRoll * 0.40600002f + 0.21000001f,
                      (s16)(lifeRoll % 41U + 0x3C), alphaRoll % 101U + 0x9B,
                      widthRoll * 4.0f + 3.1000001f, random_u32() % 5U + 3,
                      (u8)trailMode, 1.0f, 1.0f, 0, 0, 0, 0x10, 0xF, 0, eventKey, 1);
    }
}
