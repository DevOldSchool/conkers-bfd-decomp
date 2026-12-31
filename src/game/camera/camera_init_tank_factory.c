#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/camera/camera_init_tank_factory.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_32F10_33080.md
 */

typedef struct TankFactoryCamera {
    u8 unk_0[0x84];
    s32 availableModes;
    u8 unk_88[0x12C];
    s16 distancePreset;
    u8 unk_1B6[0x2A];
    s16 allowedPresets;
} TankFactoryCamera;

void camera_apply_distance_preset(void *);

void level_w2_tank_factory_camera_init(TankFactoryCamera *camera) {
    camera->allowedPresets = 8;
    camera->distancePreset = 3;
    camera->availableModes &= ~4;
    camera_apply_distance_preset(camera);
}
