#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_50D20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

struct127 *func_1505EEF4(void *);

void func_15023870(s32 arg0, s32 arg1, s32 arg2, void *arg3) {
    struct127 *temp_v0;

    if ((arg0 == 0xB) && (arg1 == 2)) {
        temp_v0 = func_1505EEF4(arg3);
        if (temp_v0 != 0) {
            D_800C35F0[arg2][5].index = temp_v0->unique_id;
        }
    }
}
