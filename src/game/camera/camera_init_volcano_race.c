#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/camera_init_volcano_race.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_330E0_33460.md
 */

typedef struct VolcanoRaceCamera {
    u8 unk_0[0x1B4];
    s16 distancePreset;
    u8 unk_1B6[0x2A];
    s16 allowedPresets;
} VolcanoRaceCamera;

void camera_apply_distance_preset(void *);

void level_volcano_race_camera_init(VolcanoRaceCamera *camera) {
    if (gLevel == LEVEL_W1_VOLCANO_RACE) {
        camera->distancePreset = 2;
        camera->allowedPresets = 4;
        camera_apply_distance_preset(camera);
    }
}
