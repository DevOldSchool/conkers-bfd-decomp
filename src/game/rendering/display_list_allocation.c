#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/rendering/display_list_allocation.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

void *memory_alloc(s32, s32, s32, s32);

void display_list_alloc(void) {
    if (gSceneHeader->commandCount == 0) {
        gSceneHeader->commandCount = 0x1F40;
    }
    gSceneHeader->commandCount += 0x190;
    gDisplayLists[0] = memory_alloc(gSceneHeader->commandCount * sizeof(Gfx), 0xFF, 2, 0);
    gDisplayLists[1] = memory_alloc(gSceneHeader->commandCount * sizeof(Gfx), 0xFF, 2, 0);
    gDisplayListLimit = (gDisplayLists[1] - gDisplayLists[0]) - 0x190;
}
