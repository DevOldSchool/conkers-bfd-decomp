#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_10C090.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 */

extern void func_150DEC28(u8 arg0, s32 arg1);

void func_150DEBE0(s32 arg0) {
    u8 i;

    for (i = 0; i < 4; i++) {
        func_150DEC28(i, 1);
    }
}
void func_151417C4(u8, u8);

void func_150DEC28(u8 arg0, s32 arg1) {
    s32 index = arg0;

    func_151616D0(D_800A0D08[index], 0x22, 0);
    func_151417C4(D_800A0D28[index], 0x22);
}
