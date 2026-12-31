#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/effects/ground/haybot_ground_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

s32 haybot_select_ground_effect(s32 effectKind, s32 actor) {
    return 0xA;
}
void arc_run_point_callback(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, s32, u8);

void haybot_ground_effect(Actor *actor, s32 eventParam, s32 timer) {
    f32 position[3];

    position[0] = actor->x_position;
    position[1] = actor->groundY;
    position[2] = actor->z_position;
    arc_run_point_callback(position[0], position[1], position[2], 135.0f,
                  0, 0xFF, (random_u32() % 15U) + 0x1B,
                  7, 0, 0.0f, 0, 0xFF);
    explosion_rumble_create(position, 1502.0f, 3000.0f, 0.00033333333f,
                  0xC, 0xF, 0xFF, 0);
    explosion_light_create(position, 0xFF, 0);
}
void color_palette_random(u8, u8 *, u8 *, u8 *);
void *line_effect_create(s32, u8, s32, u8, s32);
f32 random_fraction(void);

typedef struct HaybotSparkLine {
    f32 position[3];
    f32 direction[3];
    f32 startSpeed, endSpeed;
    u8 startColor[4], endColor[4];
    u8 flags;
    u8 unk_29;
    s16 lifetime;
    s16 modes;
    u8 unk_2E[2];
    f32 width;
    u8 alpha;
    u8 unk_35;
    s16 fadeStart, fadeRate;
} HaybotSparkLine;

s32 arc_point_haybot_spark(s32 arcMode, s32 pointIndex, f32 positionX, f32 positionY, f32 positionZ,
                  s32 originXBits, s32 originYBits, s32 originZBits, s32 yaw, s32 baseAngle,
                  s32 radiusBits, s32 userParam, s32 userValueBits, s32 userData, u8 eventKey) {
    f32 horizontalSpeed;
    HaybotSparkLine particle;
    s16 pitch;
    f32 yawSine;
    f32 yawCosine;
    f32 pitchSine;

    yawSine = effect_cos_byte((u8)(yaw - 0x40));
    yawCosine = effect_cos_byte((u8)yaw);
    pitch = (random_u32() % 21U) - 0x1E;
    pitchSine = effect_cos_byte((u8)(pitch - 0x40));
    horizontalSpeed = effect_cos_byte((u8)pitch);
    horizontalSpeed = 10.0f * horizontalSpeed;
    particle.position[0] = positionX;
    particle.position[1] = positionY;
    particle.position[2] = positionZ;
    particle.direction[0] = horizontalSpeed * yawSine;
    particle.direction[1] = -10.0f * pitchSine;
    particle.direction[2] = horizontalSpeed * yawCosine;
    particle.startSpeed = random_fraction() * 0.859f + 3.6080003f;
    particle.endSpeed = random_fraction() * 0.30900002f + 2.371f;
    color_palette_random(8, &particle.startColor[0], &particle.startColor[1], &particle.startColor[2]);
    color_palette_random(8, &particle.endColor[0], &particle.endColor[1], &particle.endColor[2]);
    particle.startColor[3] = 0xFF;
    particle.endColor[3] = 0xFF;
    particle.flags = 9;
    particle.lifetime = random_u32() % 7U + 0x12;
    particle.width = random_fraction() * 1.39f + 3.21f;
    particle.modes = 0x1601;
    particle.alpha = 0xFF;
    particle.fadeStart = 8;
    particle.fadeRate = 0x1F;
    line_effect_create((s32)&particle, 1, 0, eventKey, 1);
    return 1;
}
