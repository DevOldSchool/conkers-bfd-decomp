#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/camera/camera_init_u_bend.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_330E0_33460.md
 */

typedef struct UBendCameraSetup {
    u8 unk_0[0x84];
    s32 availableModes;
    u8 unk_88[0x12C];
    s16 distancePreset;
} UBendCameraSetup;

void camera_apply_distance_preset(void *);

void level_w1_u_bend_camera_init(UBendCameraSetup *camera) {
    camera->distancePreset = 2;
    camera_apply_distance_preset(camera);
    camera->availableModes |= 0x4000;
}
