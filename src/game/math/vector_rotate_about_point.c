#include "types.h"

/*
 * Reviewed source unit: src/game/math/vector_rotate_about_point.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */

f32 cosf(f32 arg0);
f32 sinf(f32 arg0);


void vector_rotate_about_point(f32 *point, f32 *center, f32 degrees, f32 *out) {
    f32 dx;
    f32 dz;
    f32 pad0;
    f32 pad1;
    f32 pad2;
    f32 outX;
    f32 rotationFactor;
    f32 radians;
    f32 scaledZ;
    f32 outZ;

    dx = point[0] - center[0];
    dz = point[2] - center[2];
    radians = degrees * 0.017453292f;
    rotationFactor = cosf(radians);
    outX = center[0] + ((sinf(radians) * dz) + (rotationFactor * dx));
    rotationFactor = sinf(radians);
    scaledZ = cosf(radians) * dz;
    outZ = scaledZ;
    outZ += (-rotationFactor * dx);
    outZ += center[2];
    out[0] = outX;
    out[2] = outZ;
}
