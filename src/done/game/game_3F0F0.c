#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_3F0F0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_units_3D6F0_3FC30.md
 */

void func_100226F0(void *arg0, s32 arg1);

void level_wmp_heist_init(void) {
    func_100226F0(D_800BE500, 5);
}
