#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_F2730.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_helper_pairs.md
 */

s32 func_150C5280(void) {
    if ((gCutsceneState[0] == 1) && ((gCutsceneIndex[0] == 0xB) || (gCutsceneIndex[0] == 0xC) || (gCutsceneIndex[0] == 0xD))) {
        return 1;
    }
    return 0;
}
s32 func_150C5280();                                /* extern */

s32 func_150C52CC(s32 arg0) {
    if (func_150C5280() != 0) {
        return 0;
    }
    return D_8008ADA8(arg0);
}
s32 func_150C5310(ModelEffect *arg0) {
    if (func_150C5280() != 0) {
        arg0->flags = (arg0->flags | 0x20000);
    } else {
        arg0->flags = (s32)(arg0->flags & 0xFFFDFFFF);
    }
    return 1;
}
