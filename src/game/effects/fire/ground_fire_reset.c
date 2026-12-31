#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/fire/ground_fire_reset.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_units_up_to_64_bytes.md
 */

void bzero(void *arg0, s32 arg1);

void ground_fire_sweeps_reset(void) {
    bzero(gGroundFireSweeps, 0x20);
}
