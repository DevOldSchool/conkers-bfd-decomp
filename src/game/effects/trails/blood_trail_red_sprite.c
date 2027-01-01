#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/trails/blood_trail_red_sprite.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

void math_spherical_to_vector(s16, s16, f32, void *);
s32 particle_stream_create_sprite(f32 *, f32 *, f32 *, f32, f32, f32, s32, s32, s32,
                    s32, s32, s32, s32, s32, s32, s32, s32);
f32 random_fraction(void);

void blood_trail_emit_red_sprite(f32 x, f32 y, f32 z, f32 deltaX, f32 deltaY,
                   f32 deltaZ, BloodTrailEffect *trail) {
    f32 position[3];
    f32 velocity[3];
    f32 zero[3];
    f32 velocityScale;
    f32 randomScale1;
    u32 random1;
    u32 random0;
    f32 randomScale0;

    position[0] = x;
    position[1] = y;
    position[2] = z;
    random0 = random_u32();
    random1 = random_u32();
    randomScale0 = random_fraction();
    math_spherical_to_vector((s16)(random0 & 0xFF), (s16)((random1 % 65U) - 0x20),
                   randomScale0 * 1680.0f * 0.01f, velocity);
    velocityScale = ((random_fraction() * 202.0f) + 208.0f) * 0.001f;
    zero[0] = 0.0f;
    zero[1] = 0.0f;
    zero[2] = 0.0f;
    velocity[0] += -deltaX * gFrameTimeStepInverse * velocityScale;
    velocity[1] += -deltaY * gFrameTimeStepInverse * velocityScale;
    velocity[2] += -deltaZ * gFrameTimeStepInverse * velocityScale;
    randomScale0 = random_fraction();
    randomScale1 = random_fraction();
    random0 = random_u32();
    random1 = random_u32();
    particle_stream_create_sprite(position, zero, velocity, 1.0f,
                   ((randomScale0 * 1049.0f) + -1022.0f) * 0.001f,
                   (randomScale1 * 124.0f) + 202.0f,
                   (random0 & 0xF) + 0x14, (random1 % 201U) + 0x37,
                   0xF, 0xF, 0, -1, 0xCB, 0, 0,
                   trail->eventKey, trail->link.group);
}
