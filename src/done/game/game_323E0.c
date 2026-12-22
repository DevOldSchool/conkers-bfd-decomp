#include "types.h"
#include <PR/gbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_323E0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */

void func_100226F0(void *, s32);
extern Vtx *D_800D19A0[187];
extern u8 D_800D1C90[];
extern u8 D_800D2040[187];
extern struct Game83300AnimationEntry *D_800D1588[187];
extern u8 D_800C5C08[];
extern s32 (*D_800C6070[187])[3];
extern u8 D_800C6360[];

void func_15004F30(void) {
    func_100226F0(D_800D19A0, 0x2EC);
    func_100226F0(D_800D1C90, 0x2EC);
    func_100226F0(D_800D1F80, 0xBB);
    func_100226F0(D_800D2040, 0xBB);
    func_100226F0(D_800D1588, 0x2EC);
    func_100226F0(D_800C5A90, 0x176);
    func_100226F0(D_800C5C08, 0x2EC);
    func_100226F0(D_800C6070, 0x2EC);
    func_100226F0(D_800C6360, 0x2EC);
}
