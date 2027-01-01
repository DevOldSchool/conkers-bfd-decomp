#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_init_haunted_outhouse.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_units_3D6F0_3FC30.md
 */

void texture_scroll_add(Gfx *, s32, s32, s32, s32, s32, s32, s32);

void level_w3_haunted_outhouse_init(void) {
    texture_scroll_add(gLevelDisplayLists[0], gHauntedOuthouseVerticalTexture, 0, -1, 0, 0, 0, 8);
    texture_scroll_add(gLevelDisplayLists[0], gHauntedOuthouseHorizontalTexture, 0, -1, 0, 0, 8, 0);
}
