#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_6B280.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

void func_1503DDD0(s32 arg0) {
    if (arg0 >= 0 && (u32)arg0 < D_800C6654) {
        gTargetPoints[arg0].flags = 2;
        // RULE-EXCEPTION: reuse, arg0 becomes the scan index at 0x1503DE18 (addiu $a0,$v0,-1); a separate local scores 35
        arg0 = D_800C6654 - 1;
        while (D_800C6654 != 0 && (gTargetPoints[arg0].flags & 2)) {
            D_800C6654--;
            arg0--;
        }
    }
}
