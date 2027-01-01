#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/trails/trail_sparks_and_debris_expiry.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

f32 random_fraction(void);
s32 particle_stream_create_sprite(f32 *, f32 *, f32 *, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                                  s32, s32);

void blood_trail_emit_sprite(f32 x, f32 y, f32 z, f32 deltaX, f32 deltaY, f32 deltaZ, BloodTrailEffect *trail) {
    f32 position[3];
    f32 velocity[3];
    f32 zero[3];
    f32 factor;
    f32 radius;
    f32 gravity;
    u32 random3;
    u32 random2;
    f32 random1;
    f32 random0;

    radius = *(f32 *)(trail + 1);
    position[0] = x;
    position[1] = y;
    position[2] = z;
    factor = random_fraction();
    zero[0] = 0.0f;
    zero[1] = 0.0f;
    zero[2] = 0.0f;
    factor = (factor * 166.0f + 160.0f) * 0.001f;
    velocity[0] = -deltaX * gFrameTimeStepInverse * factor;
    velocity[1] = -deltaY * gFrameTimeStepInverse * factor;
    velocity[2] = -deltaZ * gFrameTimeStepInverse * factor;
    random0 = random_fraction();
    random1 = random_fraction();
    random2 = random_u32();
    random3 = random_u32();
    gravity = ((random0 * 591.0f) + -600.0f) * 0.001f;
    particle_stream_create_sprite(position, zero, velocity, 1.0f, gravity,
                  ((random1 * 500.0f + 400.0f) * radius),
                  (random2 % 21U) + 15, (random3 % 101U) + 100,
                  15, 20, 0, -1, 86, 39, 0, trail->eventKey, trail->link.group);
}

void moving_spark_begin_fade(u8 *spark) {
    u8 grey;
    SparkFadeLimits *fade = (SparkFadeLimits *)((MovingEffect *)spark + 1);

    if (((MovingEffect *)spark)->lifetime < fade->alphaLimit) {
        ((MovingEffect *)spark)->alpha = ((MovingEffect *)spark)->lifetime * fade->alphaRate;
    }
    if (((MovingEffect *)spark)->lifetime < fade->sizeLimit) {
        s16 sizeChange = fade->sizeRate * gFrameTicks;

        ((MovingEffect *)spark)->scaleX += sizeChange;
        ((MovingEffect *)spark)->scaleY += sizeChange;
    }
    if (((MovingEffect *)spark)->lifetime < fade->colorLimit) {
        ((MovingEffect *)spark)->callback = 0x15;
        ((MovingEffect *)spark)->flags |= 0x201;
        grey = ((MovingEffect *)spark)->lifetime * fade->colorRate;
        ((MovingEffect *)spark)->unk_14 = 0xC000F;
        ((MovingEffect *)spark)->env2 = grey;
        ((MovingEffect *)spark)->env1 = grey;
        ((MovingEffect *)spark)->env0 = grey;
    }
}

void moving_spark_continue_fade(u8 *spark) {
    u8 grey;
    SparkFadeLimits *fade = (SparkFadeLimits *)((MovingEffect *)spark + 1);

    if (((MovingEffect *)spark)->lifetime < fade->alphaLimit) {
        ((MovingEffect *)spark)->alpha = ((MovingEffect *)spark)->lifetime * fade->alphaRate;
    }
    if (((MovingEffect *)spark)->lifetime < fade->sizeLimit) {
        s16 sizeChange = fade->sizeRate * gFrameTicks;

        ((MovingEffect *)spark)->scaleX += sizeChange;
        ((MovingEffect *)spark)->scaleY += sizeChange;
    }
    grey = ((MovingEffect *)spark)->lifetime * fade->colorRate;
    ((MovingEffect *)spark)->env2 = grey;
    ((MovingEffect *)spark)->env1 = grey;
    ((MovingEffect *)spark)->env0 = grey;
}

void explosion_debris_expire(ModelEffect *model) {
    ExplosionDebrisState *state;

    state = (ExplosionDebrisState *)(model + 1);
    if (((ExplosionDebrisState *)(model + 1))->trail != 0) {
        effect_destroy(state->trail);
        state->trail = 0;
    }
}
