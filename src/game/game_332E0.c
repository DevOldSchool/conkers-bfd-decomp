#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_332E0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_330E0_33460.md
 */

typedef struct Game332E0State {
    u8 pad0[0x1B4];
    s16 distancePreset;
    u8 pad1B6[0x2A];
    s16 allowedPresets;
} Game332E0State;

void camera_apply_distance_preset(void *);

void level_volcano_race_camera_init(Game332E0State *arg0) {
    if (gLevel == LEVEL_W1_VOLCANO_RACE) {
        arg0->distancePreset = 2;
        arg0->allowedPresets = 4;
        camera_apply_distance_preset(arg0);
    }
}
