#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_DF930.c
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

typedef struct GameDF930Particle {
    f32 position[3];
    f32 velocity[3];
    f32 start, end;
    u8 color0[4], color1[4];
    u8 mode;
    u8 pad29;
    s16 count;
    s16 flags;
    u8 pad2E[2];
    f32 size;
    u8 alpha;
    u8 pad35;
    s16 kind, type;
} GameDF930Particle;

s32 func_150B2570(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                  s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                  s32 arg10, s32 arg11, s32 arg12, s32 arg13, u8 arg14) {
    f32 scale;
    GameDF930Particle particle;
    s16 angle;
    f32 directionCos;
    f32 directionSin;
    f32 pitchCos;

    directionCos = effect_cos_byte((u8)(arg8 - 0x40));
    directionSin = effect_cos_byte((u8)arg8);
    angle = (random_u32() % 21U) - 0x1E;
    pitchCos = effect_cos_byte((u8)(angle - 0x40));
    scale = effect_cos_byte((u8)angle);
    scale = 10.0f * scale;
    particle.position[0] = arg2;
    particle.position[1] = arg3;
    particle.position[2] = arg4;
    particle.velocity[0] = scale * directionCos;
    particle.velocity[1] = -10.0f * pitchCos;
    particle.velocity[2] = scale * directionSin;
    particle.start = random_fraction() * 0.859f + 3.6080003f;
    particle.end = random_fraction() * 0.30900002f + 2.371f;
    color_palette_random(8, &particle.color0[0], &particle.color0[1], &particle.color0[2]);
    color_palette_random(8, &particle.color1[0], &particle.color1[1], &particle.color1[2]);
    particle.color0[3] = 0xFF;
    particle.color1[3] = 0xFF;
    particle.mode = 9;
    particle.count = random_u32() % 7U + 0x12;
    particle.size = random_fraction() * 1.39f + 3.21f;
    particle.flags = 0x1601;
    particle.alpha = 0xFF;
    particle.kind = 8;
    particle.type = 0x1F;
    line_effect_create((s32)&particle, 1, 0, arg14, 1);
    return 1;
}
