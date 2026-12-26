#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_3DB60.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_units_3D6F0_3FC30.md
 */

s32 func_150EB430(Vec3f *, Vec3f *, void *);

void level_w2_tank_factory_init(void) {
    D_800E0930 = func_150EB430;
}
