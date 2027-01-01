#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_default_liquid.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_units_3D6F0_3FC30.md
 */

s32 level_default_liquid_kind(void) {
    switch (gLevel) {
        case LEVEL_W1_BULL_PADDOCK:
        case LEVEL_W1_POO_CABIN:
        case LEVEL_W1_U_BEND:
            return 2;
        case LEVEL_W2_TANKTUNNEL:
            return 6;
        default:
            return 5;
    }
}
