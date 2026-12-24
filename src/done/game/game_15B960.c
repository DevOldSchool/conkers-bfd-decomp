#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_15B960.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

f32 func_15047D60(f32);
f32 func_15047C00(f32);

void func_1512E4B0(struct108 *state) {
    s16 angle;
    struct127 *temp_v0;
    s32 var_a1;

    var_a1 = 0;
    if (state->viewIndex == 3) {
        var_a1 = 1;
    }
    temp_v0 = &D_800CC2D0[var_a1];
    state->lookAt.x = temp_v0->x_position;
    state->lookAt.y = temp_v0->y_position + 150.0f;
    state->lookAt.z = temp_v0->z_position;
    angle = -temp_v0->unk2E4.h[0];
    angle += temp_v0->yaw * 10.0f;
    state->position.x = state->lookAt.x - func_15047D60(((f32)angle * 3.1415927f) / 1800.0f) * 60.0f;
    state->position.y = state->lookAt.y;
    state->position.z = state->lookAt.z - (func_15047C00(((f32)angle * 3.1415927f) / 1800.0f) * 60.0f);
}
