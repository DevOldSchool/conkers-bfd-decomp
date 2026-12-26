#include "types.h"

/*
 * Reviewed source unit: src/game/game_10CCD0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

void func_15124B18(void *arg0);

void level_w2_harbour_camera_update(struct108 *arg0) {
    arg0->availableModes &= ~0x4000;
    arg0->availableModes |= 4;
    arg0->availableModes &= ~0x1010;
    if (arg0->actor->in_water != 0) {
        arg0->availableModes |= 0x1010;
        arg0->availableModes &= ~4;
        arg0->targetDistance = 750.0f;
        return;
    }
    if (750.0f == arg0->targetDistance) {
        arg0->distancePreset = 3;
        func_15124B18(arg0);
    }
}
