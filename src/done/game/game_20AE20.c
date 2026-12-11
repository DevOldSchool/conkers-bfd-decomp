#include "types.h"

/*
 * Reviewed source unit: src/game/game_20AE20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

extern s8 D_8008FE54[23];
extern s8 D_8008FE6C[23];
extern s8 D_8008FE84[23];
s8 D_800E0BE0[23];

void func_151DD970(void) {
    s32 i;

    for (i = 0; i < 23; i++) {
        D_800E0BE0[i] = D_8008FE54[i];
    }
}

void func_151DD9E4(void) {
    s32 i;

    for (i = 0; i < 23; i++) {
        if (D_800E0BE0[i] < D_8008FE6C[i] || D_8008FE84[i] < D_800E0BE0[i]) {
            D_800E0BE0[i] = D_8008FE54[i];
        }
    }
}
s32 func_151DDB94(s32 arg0) {
    return ~arg0;
}
