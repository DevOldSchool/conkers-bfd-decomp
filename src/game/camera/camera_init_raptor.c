#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/camera/camera_init_raptor.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_330E0_33460.md
 */

void camera_apply_distance_preset(void *arg0);

void level_wmp_raptor_camera_init(Camera *camera) {
    camera->movementMode = 8;
    camera->availableModes |= 0x300000;
    camera->availableModes &= ~4;
    camera->distancePreset = 1;
    camera->allowedPresets = 3;
    camera_apply_distance_preset(camera);
    camera->angleOffsetPreset = 0;
}
