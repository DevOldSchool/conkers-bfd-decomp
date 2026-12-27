#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_33210.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_330E0_33460.md
 */

typedef struct Game33210State {
    u8 pad0[0x84];
    s32 flags84;
    u8 pad88[0xAC];
    s32 angleOffsetPreset;
    u8 pad138[0x7C];
    s16 distancePreset;
    u8 pad1B6[0x2A];
    s16 allowedPresets;
} Game33210State;

void camera_apply_distance_preset(void *);

void level_w1_poo_cabin_camera_init(Game33210State *arg0) {
    arg0->distancePreset = 2;
    arg0->allowedPresets = 5;
    camera_apply_distance_preset(arg0);
    arg0->angleOffsetPreset = 0;
    arg0->flags84 |= 0x4000;
}
void level_w2_warboss_camera_init(s32 arg0) {

}
