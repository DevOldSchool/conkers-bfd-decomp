#include "types.h"

/*
 * Reviewed source unit: src/game/events/event_angle_offset.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

extern f32 math_atan2(f32 arg0, f32 arg1);

f32 event_offset_angle_degrees(s32 x, s32 z) {
    x += 1;
    z -= 0x2C;
    return math_atan2((f32) x, (f32) z) * 57.295776f;
}
