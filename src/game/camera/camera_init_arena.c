#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/camera/camera_init_arena.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_330E0_33460.md
 */

typedef struct ArenaCameraSetup {
    u8 unk_0[0x84];
    s32 availableModes;
    u8 unk_88[0xAC];
    s32 angleOffsetPreset;
    u8 unk_138[0x210];
    f32 targetHeight;
    f32 defaultHeight;
    u8 unk_350[0x24];
    f32 targetDistance;
    u8 unk_378[0x3C4];
    s16 aiming;
} ArenaCameraSetup;

void level_wmp_arena_camera_init(ArenaCameraSetup *camera) {
    camera_save_mode(camera, 8, 0, camera->angleOffsetPreset, CAMERA_SLOT_TRANSPORT);
    camera->aiming = 0;
    camera->availableModes |= 0x01000000;
    camera->availableModes &= ~4;
    camera->targetHeight = 500.0f;
    camera->defaultHeight = 500.0f;
    camera->targetDistance = 800.0f;
}
