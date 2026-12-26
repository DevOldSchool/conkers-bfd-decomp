#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_3E810.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_units_3D6F0_3FC30.md
 */

void func_15008E00(void);
void func_15008E10(s32);

void level_w5_bank_entrance_init(void) {
    func_15008E00();
    func_15008E10(2);
    func_15008E10(3);
    if (gTaskDoneBits[TASK_HARBOUR_RETURN >> 3] & (1 << (TASK_HARBOUR_RETURN & 7))) {
        gSceneHeader->color[0] = 0x30;
        gSceneHeader->color[1] = 0x38;
        gSceneHeader->color[2] = 0x5F;
    }
}
