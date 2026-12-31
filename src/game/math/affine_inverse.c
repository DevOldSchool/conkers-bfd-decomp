#include "types.h"

/*
 * Reviewed source unit: src/game/math/affine_inverse.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

void matrix_invert_affine(f32 input[4][4], f32 output[4][4]) {
    f32 det;

    // Accumulating from 0.0f is needed: starting det with the first product scores 75.
    det = 0.0f;
    det += input[0][0] * input[1][1] * input[2][2];
    det += input[0][1] * input[1][2] * input[2][0];
    det += input[0][2] * input[1][0] * input[2][1];
    det -= input[0][2] * input[1][1] * input[2][0];
    det -= input[0][1] * input[1][0] * input[2][2];
    det -= input[0][0] * input[1][2] * input[2][1];
    det = 1.0f / det;

    output[0][0] = ((input[1][1] * input[2][2]) - (input[1][2] * input[2][1])) * det;
    output[1][0] = ((input[1][2] * input[2][0]) - (input[1][0] * input[2][2])) * det;
    output[2][0] = ((input[1][0] * input[2][1]) - (input[1][1] * input[2][0])) * det;
    output[0][1] = ((input[0][2] * input[2][1]) - (input[0][1] * input[2][2])) * det;
    output[1][1] = ((input[0][0] * input[2][2]) - (input[0][2] * input[2][0])) * det;
    output[2][1] = ((input[0][1] * input[2][0]) - (input[0][0] * input[2][1])) * det;
    output[0][2] = ((input[0][1] * input[1][2]) - (input[0][2] * input[1][1])) * det;
    output[1][2] = ((input[0][2] * input[1][0]) - (input[0][0] * input[1][2])) * det;
    output[2][2] = ((input[0][0] * input[1][1]) - (input[0][1] * input[1][0])) * det;
    output[3][0] = -(input[3][0] * output[0][0] + input[3][1] * output[1][0] + input[3][2] * output[2][0]);
    output[3][1] = -(input[3][0] * output[0][1] + input[3][1] * output[1][1] + input[3][2] * output[2][1]);
    output[3][2] = -(input[3][0] * output[0][2] + input[3][1] * output[1][2] + input[3][2] * output[2][2]);
    output[3][3] = 1.0f;
    output[0][3] = 0.0f;
    output[1][3] = 0.0f;
    output[2][3] = 0.0f;
}
