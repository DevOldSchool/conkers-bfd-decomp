#include "types.h"

/*
 * Reviewed source unit: src/game/camera/camera_update_harbour.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

void camera_apply_distance_preset(void *arg0);

void level_w2_harbour_camera_update(Camera *arg0) {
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
        camera_apply_distance_preset(arg0);
    }
}
