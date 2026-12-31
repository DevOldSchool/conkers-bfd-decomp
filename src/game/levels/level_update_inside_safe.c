#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_update_inside_safe.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

void zone_set_position(s32, s16, s16, s16);
f32 math_cos(f32);
f32 math_sin(f32);
void level_texture_advance_frame(s32, s32);

void level_w1_inside_safe_update(s32 arg0) {
    PlacedObject *source;
    f32 temp_fa0;
    f32 temp_fa0_2;
    f32 temp_fv0;
    f32 temp_fv1;
    f32 originX;
    f32 originZ;
    s16 screen_x;
    f32 trig;
    f32 z;

    source = placed_object_find_by_id(4);
    temp_fa0 = source->angleZ * 0.017453292f;
    trig = math_sin(temp_fa0);
    temp_fv0 = math_cos(temp_fa0);
    originX = -1.0f;
    originZ = 44.0f;
    temp_fv1 = 76.0f;
    temp_fa0_2 = 241.0f;
    z = -1805.0f;
    temp_fv1 -= originX;
    temp_fa0_2 -= originZ;
    screen_x = (s16)(s32)(((temp_fv1 * temp_fv0) - (temp_fa0_2 * trig)) + originX);
    zone_set_position(2,
                  screen_x,
                  (s16)(s32)((temp_fv1 * trig) + (temp_fa0_2 * temp_fv0) + originZ),
                  (s16)(s32)z);
    level_texture_advance_frame(5, 3);
}
