#include "types.h"

/*
 * Reviewed source unit: src/game/game_D5160.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */

typedef struct {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    u32 field_38;
    f32 field_3C;
} GameD5160Matrix;

// RULE-EXCEPTION: R17, invented tail. The bytes match only with a second, unreachable exit after `return;`, and the ROM
// shows no branch, test or second return. The one trace is at 0x150A7CF0-0x150A7CF8: swc1 to 0x3C, jr $ra, then the
// store to 0x38 in the delay slot. At -g3 that needs a block that ends between the two stores and an unreachable final
// return; `while (1)` and `goto` tails give the same bytes, so the wording is a guess. Without a tail the score is 60.
// The callers declare arg1-arg3 as f32; this definition needs s32 to store $a1-$a3 raw. The function may be assembly:
// 384 plain C forms (f32 or s32 parameters and fields, store order, -O1 or -O2 without -g3) do not give the ROM's tail.
void func_150A7CB0(GameD5160Matrix *arg0, s32 arg1, s32 arg2, s32 arg3) {
    {
        f32 one = 1.0f;

        arg0->field_0 = arg1;
        arg0->field_4 = 0;
        arg0->field_8 = 0;
        arg0->field_C = 0;
        arg0->field_10 = 0;
        arg0->field_14 = arg2;
        arg0->field_18 = 0;
        arg0->field_1C = 0;
        arg0->field_20 = 0;
        arg0->field_24 = 0;
        arg0->field_28 = arg3;
        arg0->field_2C = 0;
        arg0->field_30 = 0;
        arg0->field_34 = 0;
        arg0->field_3C = one;
    }
    arg0->field_38 = 0;
    return;
    if (arg1) {
    }
}
