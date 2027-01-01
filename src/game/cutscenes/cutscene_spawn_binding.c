#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/cutscenes/cutscene_spawn_binding.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

Actor *actor_find_by_spawn_index(void *);

void cutscene_bind_spawn_to_track_five(s32 level, s32 sceneIndex, s32 owner, void *spawnIndex) {
    Actor *actor;

    if ((level == 0xB) && (sceneIndex == 2)) {
        actor = actor_find_by_spawn_index(spawnIndex);
        if (actor != 0) {
            gCutsceneTrackChannels[owner][5].index = actor->unique_id;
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
void (*gCutsceneSetupHandlers[1])(s32, s32, s32, void *) = { cutscene_bind_spawn_to_track_five };
