#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/camera/camera_init_presets_0_and_2.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_units_up_to_64_bytes.md
 */

typedef struct Presets0And2Camera {
    u8 unk_0[0x84];
    s32 availableModes;
    u8 unk_88[0x12C];
    s16 distancePreset;
    u8 unk_1B6[0x2A];
    s16 allowedPresets;
} Presets0And2Camera;

void camera_apply_distance_preset(void *);

void camera_init_presets_0_and_2(Presets0And2Camera *camera) {
    camera->allowedPresets = 5;
    camera->distancePreset = 2;
    camera_apply_distance_preset(camera);
    camera->availableModes |= 0x4000;
}
