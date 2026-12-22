#include "types.h"
#include "PR/gbi.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_3C6C0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */

void func_15195AA8(Gfx *, s32, s32, s32, s32, s32, s32, s32);

extern Gfx *D_800B0E00[4];
extern Gfx *D_800B0E04;

void func_1500F210(void) {
    func_15195AA8(D_800B0E00[0], D_800902B8, 1, -1, 0, 0, 0, -8);
    func_15195AA8(D_800B0E04, D_800902B8, 1, -1, 0, 1, 0, -8);
}
