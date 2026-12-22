#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_322B0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_multi_function_units.md
 */

extern DetachedPartSlot D_800C6660[];

void func_15004E00(void) {
    s32 i;

    for (i = 0; i < 25; i++) {
        D_800C6660[i].parts = NULL;
        D_800C6660[i].mask[0] = 0;
        D_800C6660[i].mask[1] = 0;
        D_800C6660[i].state = 0;
    }
}
/* Call context: func_10003C40: unique active project prototype */
void * func_10003C40(s32, s32, s32, s32);
extern SceneHeader *D_800B0DF0;

void func_15004E80(void) {
    D_800C3E80[0] = func_10003C40((D_800C3E7C = D_800B0DF0->matrixCount) << 6, 1, 3, 0);
    D_800C3E84 = func_10003C40(D_800C3E7C << 6, 1, 3, 0);
}
