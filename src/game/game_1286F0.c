#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1286F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_helper_pairs.md
 */

void func_150FB240(u8 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    if ((arg2 - arg3) < arg1) {
        *arg0 = (arg2 - arg1) * arg4;
        return;
    }
    *arg0 = 0xFF;
}
s32 func_150FB29C(AnimatedModelEffect *arg0) {
    func_150FB240(&arg0->alpha, arg0->timer, *(s16 *)(arg0 + 1), arg0->fadeTime, (s16)(s32)arg0->fadeRate);
    return 1;
}
