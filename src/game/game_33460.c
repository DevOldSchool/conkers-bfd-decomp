#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_33460.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_330E0_33460.md
 */

void camera_apply_distance_preset(void *arg0);

void level_wmp_raptor_camera_init(Camera *arg0) {
    arg0->movementMode = 8;
    arg0->availableModes |= 0x300000;
    arg0->availableModes &= ~4;
    arg0->distancePreset = 1;
    arg0->allowedPresets = 3;
    camera_apply_distance_preset(arg0);
    arg0->angleOffsetPreset = 0;
}
