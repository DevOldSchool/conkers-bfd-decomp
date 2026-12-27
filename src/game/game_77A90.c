#include "types.h"

/*
 * Reviewed source unit: src/game/game_77A90.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_units_up_to_64_bytes.md
 */

f32 cosf(f32 arg0);
f32 sinf(f32 arg0);

f32 func_1504A5E0(f32 arg0) {
    f32 result;

    result = sinf(arg0);
    return result / cosf(arg0);
}
