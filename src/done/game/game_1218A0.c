#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1218A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

s32 func_1509BE40(s32, s32, s32, ...);
s32 func_1509BFB0(s32, s32, s32, ...);
void func_15124B18(void *);

void level_w3_horror_intro_camera_update(struct108 *arg0) {
    if (arg0->actorContext == 0x3B) {
        func_1509BFB0(0, 0x405C, 1);
        if (arg0->movementMode != 0x100 && arg0->zoneCommandApplied == 0) {
            if (func_15123934(arg0, 8, 0, 0, CAMERA_SLOT_NORMAL) != 0) {
                arg0->availableModes |= 0x300000;
                arg0->availableModes &= ~4;
                arg0->distancePreset = 1;
                arg0->allowedPresets = 3;
                func_15124B18(arg0);
            }
            arg0->angleOffsetPreset = 0;
            arg0->targetHeight = 125.0f;
            arg0->defaultHeight = 125.0f;
            arg0->targetDistance = 220.0f;
            arg0->targetVerticalOffset = 30.0f;
        } else {
            arg0->targetVerticalOffset = 0.0f;
        }
    } else if (arg0->movementMode == 8 && arg0->zoneCommandApplied == 0) {
        func_151239CC(arg0, CAMERA_SLOT_NORMAL);
        func_1509BFB0(0, 0x405C, 0);
    }
    if (func_1509BE40(1, 0x4054, 6, 0x9000) != 0 &&
        func_1509BE40(1, 0x405E, 6, 0x9000) == 0) {
        arg0->availableModes |= 0x80000000;
        return;
    }
    arg0->availableModes &= 0x7FFFFFFF;
}
