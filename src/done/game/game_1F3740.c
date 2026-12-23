#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1F3740.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

s32 func_151C6290(struct127 *arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;

    temp_v0 = arg0->id;
    if ((temp_v0 == 0x5A) || (temp_v0 == 0x74) || (temp_v0 == 0x7A)) {
        return 0;
    }
    return 1;
}
