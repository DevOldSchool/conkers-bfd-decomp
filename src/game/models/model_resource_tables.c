#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/models/model_resource_tables.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */

void bzero(void *, s32);

void model_reset_resource_tables(void) {
    bzero(gModelVertices, 0x2EC);
    bzero(gModelDescriptors, 0x2EC);
    bzero(gModelVertexReferences, 0xBB);
    bzero(gModelReleaseTimers, 0xBB);
    bzero(gModelAnimationRoutes, 0x2EC);
    bzero(gModelAnimationRouteCounts, 0x176);
    bzero(gModelVertexBatches, 0x2EC);
    bzero(gModelTriangleOffsets, 0x2EC);
    bzero(gModelSavedTextureCoords, 0x2EC);
}
