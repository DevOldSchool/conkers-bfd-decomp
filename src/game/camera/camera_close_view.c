#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/camera_close_view.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

f32 sinf(f32);
f32 cosf(f32);

void camera_update_close_view(Camera *state) {
    s16 angle;
    Actor *player;
    s32 playerIndex;

    playerIndex = 0;
    if (state->viewIndex == 3) {
        playerIndex = 1;
    }
    player = &gActors[playerIndex];
    state->lookAt.x = player->x_position;
    state->lookAt.y = player->y_position + 150.0f;
    state->lookAt.z = player->z_position;
    angle = -player->unk2E4.h[0];
    angle += player->yaw * 10.0f;
    state->position.x = state->lookAt.x - sinf(((f32)angle * 3.1415927f) / 1800.0f) * 60.0f;
    state->position.y = state->lookAt.y;
    state->position.z = state->lookAt.z - (cosf(((f32)angle * 3.1415927f) / 1800.0f) * 60.0f);
}
