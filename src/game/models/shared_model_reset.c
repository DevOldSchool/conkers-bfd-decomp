#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/models/shared_model_reset.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

void shared_model_reset(void) {
    s32 i;

    for (i = 0; i < 483; i++) {
        gSharedModelUsers[i] = 0;
    }
}
