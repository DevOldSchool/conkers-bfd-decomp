#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_12B1C0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

void func_15103828(void);
void func_150ED638(void *, s32, s32);
extern u8 D_800C35EA[2];
extern struct127 D_800CC2D0[26];
extern struct127 D_800D121C;

void func_150FDD10(s32 arg0) {
    struct127 *var_s0;

    func_15103828();
    if (D_800C35EA[0] == 1) {
        var_s0 = D_800CC2D0;
        do {
            if (var_s0->id == 0x28) {
                func_150ED638(var_s0, 0x14, 0x14);
            }
            var_s0++;
        } while (var_s0 != &D_800D121C);
    }
}
