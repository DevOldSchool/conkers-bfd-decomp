#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_init_tank_factory.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_units_3D6F0_3FC30.md
 */

s32 tank_factory_test_rocket_step(Vec3f *, Vec3f *, void *);

void level_w2_tank_factory_init(void) {
    gRocketStepCallback = tank_factory_test_rocket_step;
}
