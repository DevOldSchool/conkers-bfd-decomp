#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1F3740.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

s32 shot_filter_exclude_tediz_set(Actor *actor, s32 arg1, s32 arg2) {
    u8 model;

    model = actor->id;
    if ((model == 0x5A) || (model == 0x74) || (model == 0x7A)) {
        return 0;
    }
    return 1;
}
