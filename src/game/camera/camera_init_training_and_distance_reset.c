#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/camera/camera_init_training_and_distance_reset.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_330E0_33460.md
 */

typedef struct TrainingCameraSetup {
    u8 unk_0[0x134];
    s32 angleOffsetPreset;
    u8 unk_138[0x7C];
    s16 distancePreset;
    u8 unk_1B6[0x2A];
    s16 allowedPresets;
    u8 unk_1E2[0x5A];
    s8 snapUpdates;
} TrainingCameraSetup;

void camera_apply_distance_preset(TrainingCameraSetup *arg0);

void level_w1_training_camera_init(TrainingCameraSetup *camera) {
    camera->distancePreset = 2;
    camera_apply_distance_preset(camera);
    camera->snapUpdates = 1;
}
void camera_reset_distance_preset(TrainingCameraSetup *camera) {
    camera->distancePreset = 1;
    camera->allowedPresets = 0xF;
    camera_apply_distance_preset(camera);
    camera->angleOffsetPreset = 1;
}
