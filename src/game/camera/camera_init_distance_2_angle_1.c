#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/camera/camera_init_distance_2_angle_1.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_330E0_33460.md
 */

typedef struct Distance2Angle1Camera {
    u8 unk_0[0x134];
    s32 angleOffsetPreset;
    u8 unk_138[0x7C];
    s16 distancePreset;
    u8 unk_1B6[0x2A];
    s16 allowedPresets;
} Distance2Angle1Camera;

void camera_apply_distance_preset(void *);

void camera_init_distance_2_angle_1(Distance2Angle1Camera *camera) {
    camera->distancePreset = 2;
    camera->allowedPresets = 0xF;
    camera_apply_distance_preset(camera);
    camera->angleOffsetPreset = 1;
}
