#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_init_heist.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_units_3D6F0_3FC30.md
 */

void bzero(void *arg0, s32 arg1);

void level_wmp_heist_init(void) {
    bzero(gHeistLightStates, 5);
}
