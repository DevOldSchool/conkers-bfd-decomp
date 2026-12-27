#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_32FC0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_32F10_33080.md
 */

typedef struct Game32FC0State {
    u8 pad0[0x84];
    s32 flags84;
    u8 pad88[0x12C];
    s16 distancePreset;
    u8 pad1B6[0x2A];
    s16 allowedPresets;
} Game32FC0State;

void camera_apply_distance_preset(void *);

void level_w2_tank_factory_camera_init(Game32FC0State *arg0) {
    arg0->allowedPresets = 8;
    arg0->distancePreset = 3;
    arg0->flags84 &= ~4;
    camera_apply_distance_preset(arg0);
}
