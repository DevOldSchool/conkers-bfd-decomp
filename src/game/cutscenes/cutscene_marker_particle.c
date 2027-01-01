#include "types.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/cutscenes/cutscene_marker_particle.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

f32 fabsf(f32);
#pragma intrinsic(fabsf)
s32 cutscene_marker_particle_update(ScreenEffect *particle) {
    f32 accelerationY;
    f32 speed;
    f32 velocityY;
    CutsceneMarkerParticleMotion *state;

    particle->x += ((CutsceneMarkerParticleMotion *)(particle + 1))->velocityX * gFrameTimeStep;
    velocityY = ((CutsceneMarkerParticleMotion *)(particle + 1))->velocityY;
    particle->y +=
        velocityY * gFrameTimeStep +
        0.5f * (accelerationY = ((CutsceneMarkerParticleMotion *)(particle + 1))->accelerationY) *
        gFrameTimeStep * gFrameTimeStep;
    state = (CutsceneMarkerParticleMotion *)(particle + 1);
    state->velocityY = (f32)velocityY + accelerationY * gFrameTimeStep;
    if (((CutsceneMarkerParticleMotion *)(particle + 1))->bounceY < particle->y) {
        particle->y = state->bounceY;
        speed = fabsf(state->velocityY);
        state->velocityX *= 0.3f;
        state->velocityY = speed * -0.15f;
    }
    return 1;
}
