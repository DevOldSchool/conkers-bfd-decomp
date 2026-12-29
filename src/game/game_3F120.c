#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_3F120.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_multi_function_units.md
 */

void func_15103800(void);

void func_15011C70(void) {
    gEvent27Zones[0] = 0;
    gEvent27Zones[1] = 0;
    gEvent27Zones[2] = 0;
    func_15103800();
}
void level_wmp_beach_init(void) {
    func_15103800();
}
void texture_scroll_add(Gfx *, s32, s32, s32, s32, s32, s32, s32);

void level_wmp_volcano_race_init(void) {
    texture_scroll_add(gLevelDisplayLists[0], gSharedTextureIds[19], 0, -1, 0, 0, 0, 4);
    texture_scroll_add(gLevelSecondaryDisplayList, gSharedTextureIds[19], 0, -1, 0, 1, 0, 4);
}
