#include "types.h"

/*
 * Reviewed source unit: src/game/math/matrix_depth_test.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

s32 matrix_depth_in_bounds(f32 *matrix, f32 x, f32 y, f32 z, f32 xExtent, f32 yExtent, f32 nearBound,
                           f32 farBound, f32 xBound, f32 yBound) {
    f32 depth;
    f32 projectedX;
    f32 projectedY;

    depth = -((matrix[2] * x) + (matrix[6] * y) + (matrix[10] * z) + matrix[14]);
    if (depth < nearBound) {
        return 0;
    }
    if (farBound < depth) {
        return 0;
    }
    projectedX = (matrix[0] * x) + (matrix[4] * y) + (matrix[8] * z) + matrix[12];
    if (xBound < (projectedX - xExtent)) {
        return 0;
    }
    if ((projectedX + xExtent) < -xBound) {
        return 0;
    }
    projectedY = (matrix[1] * x) + (matrix[5] * y) + (matrix[9] * z) + matrix[13];
    if (yBound < (projectedY - yExtent)) {
        return 0;
    }
    if ((projectedY + yExtent) < -yBound) {
        return 0;
    }
    return (s32)depth;
}
