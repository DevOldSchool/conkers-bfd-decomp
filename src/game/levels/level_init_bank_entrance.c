#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_init_bank_entrance.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_units_3D6F0_3FC30.md
 */

void wave_surface_reset(void);
void wave_surface_add_bank(s32);

void level_w5_bank_entrance_init(void) {
    wave_surface_reset();
    wave_surface_add_bank(2);
    wave_surface_add_bank(3);
    if (gTaskDoneBits[TASK_HARBOUR_RETURN >> 3] & (1 << (TASK_HARBOUR_RETURN & 7))) {
        gSceneHeader->color[0] = 0x30;
        gSceneHeader->color[1] = 0x38;
        gSceneHeader->color[2] = 0x5F;
    }
}
