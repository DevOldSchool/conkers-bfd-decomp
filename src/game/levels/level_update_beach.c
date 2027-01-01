#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_update_beach.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

void event_sound_tick_actor_cooldowns(void);
void tank_scroll_tracks(void *, s32, s32);

void level_wmp_beach_update(s32 arg0) {
    Actor *var_s0;

    event_sound_tick_actor_cooldowns();
    if (gCutsceneState[0] == 1) {
        var_s0 = gActors;
        do {
            if (var_s0->id == 0x28) {
                tank_scroll_tracks(var_s0, 0x14, 0x14);
            }
            var_s0++;
        } while (var_s0 != &gAreaAttackActor);
    }
}
