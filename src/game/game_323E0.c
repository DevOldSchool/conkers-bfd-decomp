#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_323E0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */

void bzero(void *, s32);

void func_15004F30(void) {
    bzero(gModelVertices, 0x2EC);
    bzero(gModelDescriptors, 0x2EC);
    bzero(D_800D1F80, 0xBB);
    bzero(gModelReleaseTimers, 0xBB);
    bzero(gModelAnimationRoutes, 0x2EC);
    bzero(D_800C5A90, 0x176);
    bzero(gModelVertexBatches, 0x2EC);
    bzero(D_800C6070, 0x2EC);
    bzero(D_800C6360, 0x2EC);
}
