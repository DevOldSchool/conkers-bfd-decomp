#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_43330.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

void *memory_alloc(s32, s32, s32, s32);

void func_15015E80(void) {
    if (D_800B0DF0->commandCount == 0) {
        D_800B0DF0->commandCount = 0x1F40;
    }
    D_800B0DF0->commandCount += 0x190;
    D_800BE9C8[0] = memory_alloc(D_800B0DF0->commandCount * sizeof(Gfx), 0xFF, 2, 0);
    D_800BE9C8[1] = memory_alloc(D_800B0DF0->commandCount * sizeof(Gfx), 0xFF, 2, 0);
    D_800BEBA4 = (D_800BE9C8[1] - D_800BE9C8[0]) - 0x190;
}
