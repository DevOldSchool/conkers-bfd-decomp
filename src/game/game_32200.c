#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_32200.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */

void *memory_alloc(s32, s32, s32, s32);
void bcopy(void *, void *, s32);

void func_15004D50(void) {
    Vtx **var_s1;
    void *temp_v0;
    s32 var_s0;

    D_800C3FC0[0] = D_80084300;
    var_s0 = 1;
    if (gViewLastIndex > 0) {
        var_s1 = &D_800C3FC0[1];
        do {
            temp_v0 = memory_alloc(0x50, 1, 2, 0);
            *var_s1 = temp_v0;
            bcopy(D_800C3FC0[0], temp_v0, 0x50);
            var_s0 += 1;
            var_s1 += 1;
        } while (gViewLastIndex >= var_s0);
    }
}
