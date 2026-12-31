#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/weapons/bullet_sweep.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

typedef struct Game1F1CD0Emission {
    f32 x, y;
    f32 amplitudeX, amplitudeY;
    f32 phaseX, phaseY;
    f32 speedX, speedY;
    f32 time, rate;
    f32 remaining;
    Vec3f position;
    f32 scaleX, scaleY, parameter;
} Game1F1CD0Emission;
typedef struct Game1F1CD0Actor {
    u8 pad0;
    u8 kind;
    u8 pad2[0xA];
    u8 owner;
    u8 padD[0x1B];
    Game1F1CD0Emission emission;
} Game1F1CD0Actor;

f32 sinf(f32);
f32 random_fraction(void);
f32 math_wrap_two_pi(f32);
void *bullet_create(Vec3f *, Vec3f *, s32, Vec3f *, u8, void *, f32, f32, f32, f32, f32, u8, u8 *, u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);

void bullet_sweep_update(Game1F1CD0Actor *arg0) {
    Game1F1CD0Emission *emission;
    f32 inverse;
    f32 time;
    f32 timeStep;
    f32 speedX;
    f32 speedY;
    f32 phaseX;
    f32 phaseY;
    f32 phaseStepX;
    f32 phaseStepY;
    Vec3f direction;

    emission = &arg0->emission;
    arg0->emission.remaining += arg0->emission.rate * gFrameTimeStep;
    if (1.0f < arg0->emission.remaining) {
        inverse = 1.0f / emission->remaining;
        time = emission->time + gFrameTimeStep;
        timeStep = time * inverse;
        speedX = emission->speedX * gFrameTimeStep;
        speedY = emission->speedY * gFrameTimeStep;
        phaseX = emission->phaseX;
        phaseY = emission->phaseY;
        phaseStepX = speedX * inverse;
        phaseStepY = speedY * inverse;
        do {
            f32 sineX;
            f32 sineY;
            f32 x;
            f32 y;
            f32 randomX;
            f32 randomY;

            sineX = sinf(phaseX);
            sineY = sinf(phaseY);
            x = emission->x + sineX * emission->amplitudeX;
            y = emission->y + sineY * emission->amplitudeY;
            vector_from_yaw_pitch(x, y, 5.0f, &direction.x);
            randomX = random_fraction();
            randomY = random_fraction();
            bullet_create(&emission->position, &direction, 0, 0, 0, 0,
                          emission->scaleX, emission->scaleY, randomX * 40.0f + 55.0f,
                          randomY * 300.0f + 250.0f, emission->parameter,
                          random_u32() % 56U + 0xC8, 0, 0, 0, 0, 0, 0, 0,
                          -1, 0, time, 0xFF, -1, 0, arg0->owner, arg0->kind);
            phaseX += phaseStepX;
            phaseY += phaseStepY;
            time -= timeStep;
            emission->remaining -= 1.0f;
        } while (1.0f < emission->remaining);
        emission->phaseX = math_wrap_two_pi(phaseX);
        emission->phaseY = math_wrap_two_pi(phaseY);
        emission->time = time;
    }
}
