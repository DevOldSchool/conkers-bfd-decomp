#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_3FBD0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_units_3D6F0_3FC30.md
 */

s32 func_15012720(void) {
    switch (D_800BE9F0) {
        case D_BACKGROUNDS_W1_BULL_PADDOCK:
        case D_BACKGROUNDS_W1_POO_CABIN:
        case D_BACKGROUNDS_W1_U_BEND:
            return 2;
        case D_BACKGROUNDS_W2_TANKTUNNEL:
            return 6;
        default:
            return 5;
    }
}
