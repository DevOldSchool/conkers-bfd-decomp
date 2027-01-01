#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/ground/buga_ground_init.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_multi_function_units.md
 */

void buga_ground_mark_queue_init(void);

void buga_ground_effects_init(void) {
    buga_ground_mark_queue_init();
}

void buga_ground_mark_queue_init(void) {
    gBugaGroundMarkQueue = effect_queue_create(0xC, 0x3E8, 1);
}

void level_before_ground_effects_noop(void) {
}
