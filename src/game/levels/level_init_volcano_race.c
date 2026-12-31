#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_init_volcano_race.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_units_3D6F0_3FC30.md
 */

void texture_scroll_add(Gfx *, s32, s32, s32, s32, s32, s32, s32);

void level_w1_volcano_race_init(void) {
    texture_scroll_add(gLevelDisplayLists[0], gSharedTextureIds[19], 0, -1, 0, 0, 0, 4);
    texture_scroll_add(gLevelSecondaryDisplayList, gSharedTextureIds[19], 0, -1, 0, 1, 0, 4);
}
