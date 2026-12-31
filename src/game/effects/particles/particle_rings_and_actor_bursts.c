#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/effects/particles/particle_rings_and_actor_bursts.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

void particle_sprite_create(s16, s16, s16, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8,
                            u8, u8, s16, s16, u8, s16, s32, s32, u8, s32);

typedef struct ParticleRingColor {
    u8 red, green, blue;
} ParticleRingColor;

void particle_sprite_emit_horizontal_ring(f32 centerX, f32 y, f32 centerZ, f32 radius, s32 baseSize,
                   f32 sizeStep, s32 colorIndex, s32 count, u8 eventKey, s32 group) {
    f32 sine;
    f32 cosine;
    f32 z;
    f32 scale;
    s32 dx;
    s32 dz;
    s32 dxHi;
    s32 dxLo;
    s32 dzHi;
    s32 dzLo;
    s32 size;
    s32 angle;
    s32 i;
    s32 step;
    s32 angleByte;
    s32 x;
    s32 life;
    u32 r;
    /* Initializer: this unit's .data at 0x8008CC20 (docs/evidence/data-layout/game_unit_data.md). */
    ParticleRingColor colors[] = { { 0x45, 0x53, 0x68 } };

    if (count != 0) {
        angle = 0;
        i = 0;
        if (count > 0) {
            step = 0xFFFF / count;
            do {
                angleByte = (angle >> 8) & 0xFF;
                sine = math_sin_byte(angleByte);
                cosine = math_cos_byte(angleByte);
                z = radius * cosine + centerZ;
                dz = (s32)(200.0f * cosine);
                dzHi = (dz >> 8) & 0xFF;
                dzLo = dz & 0xFF;
                r = random_u32() & 0xFFFF;
                scale = (f32)r * 0.000015258789f + 100.0f;
                size = (s32)((f32)(random_u32() & 0xFFFF) * sizeStep + baseSize);
                dx = (s32)(200.0f * sine);
                dxHi = (dx >> 8) & 0xFF;
                dxLo = dx & 0xFF;
                x = (s32)(radius * sine + centerX);
                life = (random_u32() & 0xF) + 0xA;
                particle_sprite_create((s16)x, (s16)(s32)y,
                    (s16)(s32)z, 0xD, 0, colors[colorIndex].red, colors[colorIndex].green, colors[colorIndex].blue,
                    0, 0, 0, 0, 2, dxHi, dxLo,
                    dzHi, dzLo, 0, 0, 5, 0, 0, 0, (s16)size, (s16)size,
                    life, (s32)scale,
                    0, 0, eventKey, group);
                i++;
                angle += step;
            } while (i != count);
        }
    }
}
extern void actor_create_trail_ring_burst(u8 *arg0, u8 arg1);
extern void sound_play_at_actor_channel2(s32 arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4);
extern void actor_emit_edge_trails(u8 *arg0, u8 arg1, s32 arg2);
extern void buga_emit_ground_burst(u8 *arg0, u8 arg1, s32 arg2);

void cutscene_emit_actor_burst(u8 *actor, u8 sceneIndex) {
    switch (actor[4]) {
    case 0x13:
    case 0x23:
        actor_create_trail_ring_burst(actor, sceneIndex);
        sound_play_at_actor_channel2(0x69, actor, 0x7D00, 0xC8, 0x7D0);
        break;
    case 0x1E:
        actor_emit_edge_trails(actor, sceneIndex, 1);
        break;
    case 0x54:
        buga_emit_ground_burst(actor, sceneIndex, 1);
        break;
    }
}
