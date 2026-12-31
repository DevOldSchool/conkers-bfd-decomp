#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/camera/camera_init_tank_and_canyon.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_330E0_33460.md
 */

typedef struct TankCameraSetup {
    u8 unk_0[0x2C];
    s32 movementMode;
    u8 unk_30[0x54];
    u32 availableModes;
    u8 unk_88[0xAC];
    s32 angleOffsetPreset;
    u8 unk_138[0x54];
    f32 verticalOffset;
    f32 targetVerticalOffset;
    u8 unk_194[0x20];
    s16 distancePreset;
    u8 unk_1B6[0x2A];
    s16 allowedPresets;
    u8 unk_1E2[0x5A];
    u8 snapUpdates;
    u8 unk_23D[0x10B];
    f32 targetHeight;
    f32 defaultHeight;
    u8 unk_350[0x24];
    f32 targetDistance;
    u8 unk_378[0x278];
    u32 specialFlags;
} TankCameraSetup;

void level_wmp_tank_camera_init(TankCameraSetup *camera) {
    camera->movementMode = 8;
    camera->availableModes |= 0x01300000;
    camera->distancePreset = 1;
    camera->allowedPresets = 2;
    camera->targetHeight = 117.0f;
    camera->defaultHeight = 117.0f;
    camera->targetVerticalOffset = 0.0f;
    camera->verticalOffset = 0.0f;
    camera->angleOffsetPreset = 0;
    camera->specialFlags |= 0x10;
    camera->snapUpdates = 1;
    camera->targetDistance = 370.0f;
}
void level_w2_canyon_camera_init(s32 arg0) {

}
