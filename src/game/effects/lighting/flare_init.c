#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/lighting/flare_init.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */

FlareNode *flare_create(s32, s32);

void flares_init(s32 level) {
    gFlares = NULL;
    gFlareInitResetByte = 0;
    gWhiteOverlayAlpha = 0;
    if ((gLevelFlareEnabled != 0) && (gLevelFlarePositions[gSceneHeader->flarePosition] != 0)) {
        flare_create(0, 0xFF)->flags = 3;
    }
}
