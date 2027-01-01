#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/camera/camera_init_tunnels.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_330E0_33460.md
 */

typedef struct TunnelsCamera {
    u8 unk_0[0x84];
    s32 availableModes;
    u8 unk_88[0x12C];
    s16 distancePreset;
    u8 unk_1B6[0x2A];
    s16 allowedPresets;
} TunnelsCamera;

void camera_apply_distance_preset(void *arg0);

void level_w2_tunnels_camera_init(TunnelsCamera *camera) {
    camera->availableModes |= 0x100000;
    camera->availableModes &= ~4;
    camera->distancePreset = 2;
    camera->allowedPresets = 5;
    camera_apply_distance_preset(camera);
}
