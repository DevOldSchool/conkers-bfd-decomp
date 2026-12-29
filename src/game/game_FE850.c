#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_FE850.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

typedef struct GameFE850State {
    u8 pad0[0x3C];
    f32 xzVelocity;
    u8 pad40[0x78];
    f32 pitch;
    f32 field_BC;
    u8 padC0[4];
    f32 roll;
    u8 padC8[0x80];
    f32 field_148;
} GameFE850State;

void actor_move(GameFE850State *);
void effect_update_flicker_value(f32 *, f32, f32 *, f32, f32, f32, f32, f32 *);
void light_set_ambient(s32, s32, s32, u8);

void func_150D13A0(GameFE850State *arg0) {
    f32 velocity_x;
    f32 velocity_y;

    velocity_x = arg0->field_BC;
    arg0->pitch += velocity_x;
    arg0->field_BC = velocity_x * 0.99f;
    velocity_y = arg0->field_148;
    arg0->xzVelocity *= 0.97f;
    arg0->roll += velocity_y;
    arg0->field_148 = velocity_y * 0.95f;
    actor_move(arg0);
}
/* Call context: placed_object_find_by_id: unique active project prototype */

void level_w1_raptor_nest_actor_pre_update(s32 arg0) {
    PlacedObject *temp_v0;

    temp_v0 = placed_object_find_by_id(0xF9U);
    if (temp_v0 != 0) {
        if (((arg0 - (s32)gActors) / 0x32C) == 0) {
            temp_v0->disabled = 1;
            return;
        }
        temp_v0->disabled = 0;
    }
}

void level_w1_raptor_nest_actor_post_update(s32 arg0) {
    PlacedObject *temp_v0;

    temp_v0 = placed_object_find_by_id(0xF9U);
    if (temp_v0 != 0) {
        temp_v0->disabled = 1;
    }
}
void ambient_dim_red_flicker_update(TimedEffect *arg0) {
    f32 *sp28;

    sp28 = (f32 *)(arg0 + 1);
    effect_update_flicker_value((f32 *)(arg0 + 1) + 2, 10.0f,
                  (f32 *)(arg0 + 1) + 1, 50.0f,
                  100.0f, 123.0f, 0.2489f, sp28);
    light_set_ambient((s32)*sp28, gAmbientLightColor[1], gAmbientLightColor[2], 0);
}
