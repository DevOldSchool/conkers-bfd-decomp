#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_FDB00.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

s32 func_1509BE40(s32, s32, s32, ...);
void func_151254F4(void *, s32);

void level_w1_training_camera_update(struct108 *arg0) {
    if (!(*gTaskDoneBits & 0x80)) {
        if (func_1509BE40(0, 0x2000, 0xBB) != -1) {
            if (func_15123934(arg0, arg0->movementMode, 0,
                               arg0->angleOffsetPreset, CAMERA_SLOT_PICKED_UP) != 0) {
                arg0->availableModes |= 0x01000000;
                func_151254F4(arg0, D_800CC335 - 1);
                arg0->targetVerticalOffset = 100.0f;
            }
        } else if (func_151239CC(arg0, CAMERA_SLOT_PICKED_UP) != 0) {
            func_151254F4(arg0, 0);
            arg0->targetVerticalOffset = 0.0f;
        }
    }
}
