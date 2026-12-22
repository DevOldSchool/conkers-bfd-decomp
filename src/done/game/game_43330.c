#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_43330.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

void *func_10003C40(s32, s32, s32, s32);
extern SceneHeader *D_800B0DF0;

void func_15015E80(void) {
    if (D_800B0DF0->commandCount == 0) {
        D_800B0DF0->commandCount = 0x1F40;
    }
    D_800B0DF0->commandCount += 0x190;
    D_800BE9C8[0] = func_10003C40(D_800B0DF0->commandCount * sizeof(Gfx), 0xFF, 2, 0);
    D_800BE9C8[1] = func_10003C40(D_800B0DF0->commandCount * sizeof(Gfx), 0xFF, 2, 0);
    D_800BEBA4 = (D_800BE9C8[1] - D_800BE9C8[0]) - 0x190;
}
