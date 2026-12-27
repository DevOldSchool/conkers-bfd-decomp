#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_15B960.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

f32 sinf(f32);
f32 cosf(f32);

void camera_update_close_view(Camera *state) {
    s16 angle;
    Actor *temp_v0;
    s32 var_a1;

    var_a1 = 0;
    if (state->viewIndex == 3) {
        var_a1 = 1;
    }
    temp_v0 = &gActors[var_a1];
    state->lookAt.x = temp_v0->x_position;
    state->lookAt.y = temp_v0->y_position + 150.0f;
    state->lookAt.z = temp_v0->z_position;
    angle = -temp_v0->unk2E4.h[0];
    angle += temp_v0->yaw * 10.0f;
    state->position.x = state->lookAt.x - sinf(((f32)angle * 3.1415927f) / 1800.0f) * 60.0f;
    state->position.y = state->lookAt.y;
    state->position.z = state->lookAt.z - (cosf(((f32)angle * 3.1415927f) / 1800.0f) * 60.0f);
}
