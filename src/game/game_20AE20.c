#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_20AE20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

s8 D_800E0BE0[23];

void func_151DD970(void) {
    s32 i;

    for (i = 0; i < 23; i++) {
        D_800E0BE0[i] = gOptionDefaults[i];
    }
}

void options_reset_invalid(void) {
    s32 i;

    for (i = 0; i < 23; i++) {
        if (D_800E0BE0[i] < gOptionMinimums[i] || gOptionMaximums[i] < D_800E0BE0[i]) {
            D_800E0BE0[i] = gOptionDefaults[i];
        }
    }
}
s32 func_151DDB94(s32 arg0) {
    return ~arg0;
}
