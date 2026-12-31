#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/camera/camera_init_poo_cabin_and_warboss.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_330E0_33460.md
 */

typedef struct PooCabinCamera {
    u8 unk_0[0x84];
    s32 availableModes;
    u8 unk_88[0xAC];
    s32 angleOffsetPreset;
    u8 unk_138[0x7C];
    s16 distancePreset;
    u8 unk_1B6[0x2A];
    s16 allowedPresets;
} PooCabinCamera;

void camera_apply_distance_preset(void *);

void level_w1_poo_cabin_camera_init(PooCabinCamera *camera) {
    camera->distancePreset = 2;
    camera->allowedPresets = 5;
    camera_apply_distance_preset(camera);
    camera->angleOffsetPreset = 0;
    camera->availableModes |= 0x4000;
}
void level_w2_warboss_camera_init(s32 arg0) {

}
