#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_50D20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

Actor *actor_find_by_spawn_index(void *);

void func_15023870(s32 arg0, s32 arg1, s32 arg2, void *arg3) {
    Actor *temp_v0;

    if ((arg0 == 0xB) && (arg1 == 2)) {
        temp_v0 = actor_find_by_spawn_index(arg3);
        if (temp_v0 != 0) {
            gCutsceneTrackChannels[arg2][5].index = temp_v0->unique_id;
        }
    }
}

/*
 * This unit's .data: the calls cutscene_start makes for a non-zero fourth
 * argument, which counts from 1. That it is this unit's is strong, not proven:
 * the word fills a 16-byte block of its own, and this unit links between the two
 * neighbours and defines the function.
 * Evidence: docs/evidence/data-layout/game_unread_data.md
 */
void (*D_80084100[1])(s32, s32, s32, void *) = { func_15023870 };
