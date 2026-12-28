#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_33320.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_330E0_33460.md
 */

typedef struct Game33320State {
    u8 pad0[0x134];
    s32 angleOffsetPreset;
    u8 pad138[0x7C];
    s16 distancePreset;
    u8 pad1B6[0x2A];
    s16 allowedPresets;
    u8 pad1E2[0x5A];
    s8 snapUpdates;
} Game33320State;

void camera_apply_distance_preset(Game33320State *arg0);

void level_w1_training_camera_init(Game33320State *arg0) {
    arg0->distancePreset = 2;
    camera_apply_distance_preset(arg0);
    arg0->snapUpdates = 1;
}
void camera_reset_distance_preset(Game33320State *camera) {
    camera->distancePreset = 1;
    camera->allowedPresets = 0xF;
    camera_apply_distance_preset(camera);
    camera->angleOffsetPreset = 1;
}
