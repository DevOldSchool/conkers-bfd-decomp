#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_43820.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */

void func_15016370(void) {
    s32 i;

    for (i = 0; i < D_8008FD8C; i++) {
        D_800CC2D0[i].extension->unk114 = 0xB4;
        D_800CC2D0[i].extension->unk116 = 0x3C;
        D_800CC2D0[i].extension->unk118 = 0x3C;
    }
}
