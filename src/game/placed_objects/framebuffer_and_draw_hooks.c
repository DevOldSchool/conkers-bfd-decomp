#include "types.h"

/*
 * Reviewed source unit: src/game/placed_objects/framebuffer_and_draw_hooks.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_multi_function_units.md
 */

void frame_buffer_index_noop(s32 frameBufferIndex) {

}
s32 placed_object_draw_effect_with_param_noop(s32 gdl, f32 x, f32 y, f32 z, f32 param, s32 view) {
    return gdl;
}
s32 placed_object_draw_effect_noop(s32 gdl, f32 x, f32 y, f32 z, s32 view) {
    return gdl;
}
