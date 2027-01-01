#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/target_point_removal.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

void target_point_remove(s32 pointIndex) {
    if (pointIndex >= 0 && (u32)pointIndex < gTargetPointCount) {
        gTargetPoints[pointIndex].flags = 2;
        // RULE-EXCEPTION: reuse, pointIndex becomes the scan index at 0x1503DE18 (addiu $a0,$v0,-1); a separate local scores 35
        pointIndex = gTargetPointCount - 1;
        while (gTargetPointCount != 0 && (gTargetPoints[pointIndex].flags & 2)) {
            gTargetPointCount--;
            pointIndex--;
        }
    }
}
