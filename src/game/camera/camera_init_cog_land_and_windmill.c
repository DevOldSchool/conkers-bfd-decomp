#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/camera/camera_init_cog_land_and_windmill.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_32F10_33080.md
 */

typedef struct CogLandCamera {
    u8 unk_0[0x84];
    s32 availableModes;
    u8 unk_88[0x12C];
    s16 distancePreset;
    u8 unk_1B6[0x2A];
    s16 allowedPresets;
    u8 unk_1E2[0x166];
    f32 targetHeight;
    f32 defaultHeight;
    u8 unk_350[0x24];
    f32 targetDistance;
} CogLandCamera;

void level_w1_cog_land_camera_init(CogLandCamera *camera) {
    camera->distancePreset = 1;
    camera->allowedPresets = 3;
    camera->targetHeight = 230.0f;
    camera->defaultHeight = 230.0f;
    camera->availableModes |= 0x4000;
    camera->targetDistance = 290.0f;
}
void level_the_windmill_camera_init(s32 arg0) {

}
