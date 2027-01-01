#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/camera_update_training.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

s32 event_script_query(s32, s32, s32, ...);
void camera_enter_aim(void *, s32);

void level_w1_training_camera_update(Camera *arg0) {
    if (!(*gTaskDoneBits & 0x80)) {
        if (event_script_query(0, 0x2000, 0xBB) != -1) {
            if (camera_save_mode(arg0, arg0->movementMode, 0,
                               arg0->angleOffsetPreset, CAMERA_SLOT_PICKED_UP) != 0) {
                arg0->availableModes |= 0x01000000;
                camera_enter_aim(arg0, gFirstActorParentIndexPlusOne - 1);
                arg0->targetVerticalOffset = 100.0f;
            }
        } else if (camera_restore_mode(arg0, CAMERA_SLOT_PICKED_UP) != 0) {
            camera_enter_aim(arg0, 0);
            arg0->targetVerticalOffset = 0.0f;
        }
    }
}
