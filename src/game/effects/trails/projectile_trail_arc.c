#include "types.h"

/*
 * Reviewed source unit: src/game/effects/trails/projectile_trail_arc.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

void arc_run_stepped_callback(f32, f32, f32, f32, u8, s8, s16, u8, s32, f32, s32, u8);

void projectile_emit_trail_arc(f32 x, f32 y, f32 z, u8 eventKey) {
    arc_run_stepped_callback(x, y, z, 80.0f, 0, 3, 0x19, 2, 0, 0.0f, 0, eventKey);
}
