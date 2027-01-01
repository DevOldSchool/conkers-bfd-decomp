#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/camera/camera_update_raptor.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

s32 player_get_stat(s16, s16);
s32 event_script_query(s32, s32, s32, ...);

void level_wmp_raptor_camera_update(Camera *arg0) {
    Camera *state;

    state = arg0;
    if (player_get_stat(state->actor->playerIndex, 1) == 9) {
        camera_restore_mode(arg0, CAMERA_SLOT_ZONES);
        if (camera_save_mode(arg0, 8, 0, state->angleOffsetPreset, CAMERA_SLOT_TRANSPORT) != 0) {
            state->aiming = 0;
            state->availableModes |= 0x1300000;
            state->availableModes = state->availableModes & ~4;
            camera_update_relative_yaw(arg0);
        }
        state->targetHeight = 150.0f;
        state->defaultHeight = 150.0f;
        state->targetDistance = 340.0f;
        state->targetVerticalOffset = -6.0f;
        state->specialFlags |= 0x800;
    } else {
        state->specialFlags &= ~0x800;
    }
    if ((event_script_query(1, 0x401A, 6, 0x9000) != 0) ||
        (event_script_query(1, 0x401B, 6, 0x9000) != 0)) {
        state->availableModes |= 0x10000;
    } else {
        state->availableModes &= 0xFFFEFFFF;
    }
}
