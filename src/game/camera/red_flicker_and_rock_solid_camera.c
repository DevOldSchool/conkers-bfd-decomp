#include "types.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/camera/red_flicker_and_rock_solid_camera.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

typedef struct GameFEFF0State {
    u8 pad0[0x84];
    s32 flags;
} GameFEFF0State;

s32 event_script_query(s32, s32, s32, ...);

void effect_update_flicker_value(f32 *, f32, f32 *, f32, f32, f32, f32, f32 *);
void light_set_ambient(s32, s32, s32, u8);

void ambient_bright_red_flicker_update(TimedEffect *arg0) {
    f32 *sp28;

    sp28 = (f32 *)(arg0 + 1);
    effect_update_flicker_value((f32 *)(arg0 + 1) + 2, 10.0f,
                  (f32 *)(arg0 + 1) + 1, 86.0f,
                  170.0f, 255.0f, 0.2489f, sp28);
    light_set_ambient((s32) *sp28, gAmbientLightColor[1], gAmbientLightColor[2], 0);
}

void level_w1_rock_solid_camera_update(GameFEFF0State *arg0) {
    if (event_script_query(1, 0x402C, 6, 0x2000) != 0) {
        arg0->flags |= 0x10;
    } else {
        arg0->flags &= ~0x10;
    }
}
