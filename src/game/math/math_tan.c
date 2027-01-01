#include "types.h"

/*
 * Reviewed source unit: src/game/math/math_tan.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_units_up_to_64_bytes.md
 */

f32 cosf(f32 arg0);
f32 sinf(f32 arg0);

f32 math_tan(f32 angle) {
    f32 result;

    result = sinf(angle);
    return result / cosf(angle);
}
