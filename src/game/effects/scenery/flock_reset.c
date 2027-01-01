#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/scenery/flock_reset.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */

void bzero(void *, s32);

void creature_flock_reset(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        gCreatureFlockActive[i] = gCreatureFlockSoundTimers[i] = 0;
    }
    for (i = 0; i < 11; i++) {
        gCreatureFlockModelStates[i] = -2;
    }
    bzero(gCreatureFlockModels, 0xDC);
    for (i = 0; i < 11; i++) {
        gCreatureFlockSetupLists[i] = 0;
    }
}
