#include "types.h"
#include "PR/gbi.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_3E5A0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_units_3D6F0_3FC30.md
 */

void func_15195AA8(Gfx *, s32, s32, s32, s32, s32, s32, s32);
extern Gfx *D_800B0E00[4];

void func_150110F0(void) {
    func_15195AA8(D_800B0E00[0], D_80090318, 0, -1, 0, 0, 0, 8);
    func_15195AA8(D_800B0E00[0], D_8009031C, 0, -1, 0, 0, 8, 0);
}
