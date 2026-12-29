#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_E7DE0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_helper_pairs.md
 */

s32 collision_find_ground(f32 *, u16, f32, void *);
void collision_get_actor_ground(void *, void *);

s32 func_150BA930(f32 *arg0, Actor *arg1, Game71820Hit *arg2, s32 arg3) {
    f32 position[3];
    f32 groundY;

    arg0[0] = arg1->x_position;
    if (-9500.0f < (groundY = arg1->groundY)) {
        arg0[1] = groundY;
    } else {
        arg0[1] = arg1->y_position;
    }
    arg0[2] = arg1->z_position;
    if (arg2 == 0) {
        return 1;
    }
    position[0] = arg0[0];
    position[1] = arg0[1] + 100.0f;
    position[2] = arg0[2];
    collision_get_actor_ground(arg2, arg1);
    return collision_find_ground(position, 0, arg0[1] - 100.0f, arg2);
}
s32 func_150BAA00(s32 arg0, s32 arg1) {
    return 9;
}

s32 func_150BA930(f32 *, Actor *, Game71820Hit *, s32);
u8 camera_shake_unless_in_zone(s32, s32);
void arc_run_point_callback(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, s32, u8);
/* The raw caller supplies two additional words beyond the consumed prefix. */
f32 random_fraction();

void func_150BAA14(Actor *arg0, u8 arg1, s32 arg2) {
    f32 position[3];
    Game71820Hit hit;
    s32 angle;
    u8 found;

    if (arg0->jointMatrices == 0) {
        return;
    }
    found = func_150BA930(position, arg0, &hit, arg1);
    explosion_rumble_create(position, 1307.0f, 2000.0f, 0.0005f, 0xC, 0xF, 0xFF, 0);
    camera_shake_unless_in_zone(5, 0x4022);
    if (found == 0) {
        return;
    }
    angle = (s32)(gCameras[gViewCurrent].viewYaw * 0.7111111f);
    expanding_quad_create(-1, (s32)position[0], (s32)(position[1] + 6.0f),
                 (s32)position[2], 0x19, 0x12, 0, 0xFF, 1);
    arc_run_point_callback(position[0], position[1], position[2], random_fraction() * 50.0f + 40.0f,
                 (s32)((u32)angle + 0x3CU), (s32)((u32)angle - 0x3CU), (random_u32() % 11U) + 0x1E,
                 5, 0, 0.0f, 0, 0xFF);
}
