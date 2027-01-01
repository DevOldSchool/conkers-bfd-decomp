#include "types.h"

/*
 * Reviewed source unit: src/game/rendering/view_frustum_test.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 view_point_outside_frustum(f32 *matrix, f32 x, f32 y, f32 z, f32 nearPlane,
                   f32 farPlane, f32 scaleX, f32 scaleY, f32 *marginX, f32 *marginY) {
    f32 vertical;
    f32 horizontal;
    f32 depth;

    depth = -((matrix[2] * x) + (matrix[6] * y) + (matrix[10] * z) + matrix[14]);
    if (depth < nearPlane) {
        return 1;
    }
    if (farPlane < depth) {
        return 1;
    }
    horizontal = (matrix[0] * x) + (matrix[4] * y) + (matrix[8] * z) + matrix[12];
    horizontal = fabsf(horizontal) * scaleX;
    if (depth < horizontal) {
        return 1;
    }
    vertical = (matrix[1] * x) + (matrix[5] * y) + (matrix[9] * z) + matrix[13];
    vertical = fabsf(vertical) * scaleY;
    if (depth < vertical) {
        return 1;
    }
    if (marginX != 0) {
        *marginX = 1.0f - (horizontal / depth);
    }
    if (marginY != 0) {
        *marginY = 1.0f - (vertical / depth);
    }
    return 0;
}
