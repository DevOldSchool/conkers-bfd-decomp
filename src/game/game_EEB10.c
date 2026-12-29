#include "types.h"

/*
 * Reviewed source unit: src/game/game_EEB10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

void arc_run_stepped_callback(f32, f32, f32, f32, u8, s8, s16, u8, s32, f32, s32, u8);

void func_150C1660(f32 arg0, f32 arg1, f32 arg2, u8 arg3) {
    arc_run_stepped_callback(arg0, arg1, arg2, 80.0f, 0, 3, 0x19, 2, 0, 0.0f, 0, arg3);
}
