#include "types.h"

/*
 * Reviewed source unit: src/game/math/matrix_scale.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */

typedef struct {
    s32 m00;
    s32 m01;
    s32 m02;
    s32 m03;
    s32 m10;
    s32 m11;
    s32 m12;
    s32 m13;
    s32 m20;
    s32 m21;
    s32 m22;
    s32 m23;
    s32 m30;
    s32 m31;
    u32 m32;
    f32 m33;
} ScaleMatrix;

// RULE-EXCEPTION: R17, invented tail. The bytes match only with a second, unreachable exit after `return;`, and the ROM
// shows no branch, test or second return. The one trace is at 0x150A7CF0-0x150A7CF8: swc1 to 0x3C, jr $ra, then the
// store to 0x38 in the delay slot. At -g3 that needs a block that ends between the two stores and an unreachable final
// return; `while (1)` and `goto` tails give the same bytes, so the wording is a guess. Without a tail the score is 60.
// The callers declare the scales as f32; this definition needs s32 to store $a1-$a3 raw. The function may be assembly:
// 384 plain C forms (f32 or s32 parameters and fields, store order, -O1 or -O2 without -g3) do not give the ROM's tail.
void matrix_scale(ScaleMatrix *matrix, s32 scaleX, s32 scaleY, s32 scaleZ) {
    {
        f32 one = 1.0f;

        matrix->m00 = scaleX;
        matrix->m01 = 0;
        matrix->m02 = 0;
        matrix->m03 = 0;
        matrix->m10 = 0;
        matrix->m11 = scaleY;
        matrix->m12 = 0;
        matrix->m13 = 0;
        matrix->m20 = 0;
        matrix->m21 = 0;
        matrix->m22 = scaleZ;
        matrix->m23 = 0;
        matrix->m30 = 0;
        matrix->m31 = 0;
        matrix->m33 = one;
    }
    matrix->m32 = 0;
    return;
    if (scaleX) {
    }
}
