#include "types.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_FD110.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

f32 fabsf(f32);
#pragma intrinsic(fabsf)
s32 func_150CFC60(ScreenEffect *arg0) {
    f32 temp_fa0;
    f32 temp_fv0;
    f32 temp_fv1;
    GameFC9E0Motion *state;

    arg0->x += ((GameFC9E0Motion *)(arg0 + 1))->x * gFrameTimeStep;
    temp_fv1 = ((GameFC9E0Motion *)(arg0 + 1))->y;
    arg0->y +=
        temp_fv1 * gFrameTimeStep +
        0.5f * (temp_fa0 = ((GameFC9E0Motion *)(arg0 + 1))->z) * gFrameTimeStep * gFrameTimeStep;
    state = (GameFC9E0Motion *)(arg0 + 1);
    state->y = (f32)temp_fv1 + temp_fa0 * gFrameTimeStep;
    if (((GameFC9E0Motion *)(arg0 + 1))->height < arg0->y) {
        arg0->y = state->height;
        temp_fv0 = fabsf(state->y);
        state->x *= 0.3f;
        state->y = temp_fv0 * -0.15f;
    }
    return 1;
}
