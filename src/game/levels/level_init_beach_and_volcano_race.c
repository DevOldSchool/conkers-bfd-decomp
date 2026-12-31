#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_init_beach_and_volcano_race.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_multi_function_units.md
 */

void event_sound_reset_actor_cooldowns(void);

void level_reset_event_zones_and_sound_cooldowns(void) {
    gEvent27Zones[0] = 0;
    gEvent27Zones[1] = 0;
    gEvent27Zones[2] = 0;
    event_sound_reset_actor_cooldowns();
}
void level_wmp_beach_init(void) {
    event_sound_reset_actor_cooldowns();
}
void texture_scroll_add(Gfx *, s32, s32, s32, s32, s32, s32, s32);

void level_wmp_volcano_race_init(void) {
    texture_scroll_add(gLevelDisplayLists[0], gSharedTextureIds[19], 0, -1, 0, 0, 0, 4);
    texture_scroll_add(gLevelSecondaryDisplayList, gSharedTextureIds[19], 0, -1, 0, 1, 0, 4);
}
