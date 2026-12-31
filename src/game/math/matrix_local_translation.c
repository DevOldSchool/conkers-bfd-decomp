#include "types.h"

/*
 * Reviewed source unit: src/game/math/matrix_local_translation.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */

void matrix_translate_local(f32 matrix[4][4], f32 x, f32 y, f32 z) {
    matrix[3][0] += (x * matrix[0][0]) + (y * matrix[1][0]) + (z * matrix[2][0]);
    matrix[3][1] += (x * matrix[0][1]) + (y * matrix[1][1]) + (z * matrix[2][1]);
    matrix[3][2] += (x * matrix[0][2]) + (y * matrix[1][2]) + (z * matrix[2][2]);
}
