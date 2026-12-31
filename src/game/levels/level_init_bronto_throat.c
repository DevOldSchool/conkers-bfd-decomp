#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_init_bronto_throat.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */

void texture_scroll_add(Gfx *, s32, s32, s32, s32, s32, s32, s32);

void level_w1_bronto_throat_init(void) {
    texture_scroll_add(gLevelDisplayLists[0], gSharedTextureIds[8], 1, -1, 0, 0, 0, -8);
    texture_scroll_add(gLevelSecondaryDisplayList, gSharedTextureIds[8], 1, -1, 0, 1, 0, -8);
}
