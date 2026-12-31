#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/actors/detached_parts_and_actor_matrices.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_multi_function_units.md
 */

void detached_parts_reset(void) {
    s32 i;

    for (i = 0; i < 25; i++) {
        gDetachedParts[i].parts = NULL;
        gDetachedParts[i].mask[0] = 0;
        gDetachedParts[i].mask[1] = 0;
        gDetachedParts[i].state = 0;
    }
}
/* Call context: memory_alloc: unique active project prototype */
void * memory_alloc(s32, s32, s32, s32);

void actor_matrices_alloc(void) {
    gActorMatrices[0] = memory_alloc((gActorMatrixCount = gSceneHeader->matrixCount) << 6, 1, 3, 0);
    gActorMatrixBuffer1 = memory_alloc(gActorMatrixCount << 6, 1, 3, 0);
}
