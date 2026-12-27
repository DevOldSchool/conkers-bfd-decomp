#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_EBE60.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 */

s32 collision_find_ground(f32 *, u16, f32, void *);
void collision_get_actor_ground(void *, void *);

s32 func_150BE9B0(f32 *arg0, Actor *arg1, Game71820Hit *arg2, u8 arg3) {
    f32 position[3];
    s32 var_a1;

    switch (arg3) {
    case 4:
        var_a1 = 0x17;
        break;
    case 5:
        var_a1 = 0x14;
        break;
    case 6:
        var_a1 = 0xC;
        break;
    case 7:
    default:
        var_a1 = 0x10;
        break;
    }
    matrix_get_position(arg1->jointMatrices, var_a1, arg0);
    if (arg2 == 0) {
        return 1;
    }
    position[0] = arg0[0];
    position[1] = arg0[1] + 10.0f;
    position[2] = arg0[2];
    collision_get_actor_ground(arg2, arg1);
    return collision_find_ground(position, 0, arg0[1] - 50.0f, arg2);
}
s32 func_150BEAA8(s32 arg0, s32 arg1) {
    if ((arg0 == 0) || (arg0 == 1)) {
        return 0x11;
    }
    return -1;
}
s32 func_150BE9B0(f32 *, Actor *, Game71820Hit *, u8);
void ground_decal_create(u8, void *, f32, s32, f32 *, u8);

void func_150BEACC(Actor *arg0, s32 arg1, s32 arg2) {
    f32 position[3];
    Game71820Hit hit;

    if (arg0->jointMatrices == 0) {
        return;
    }
    if (func_150BE9B0(position, arg0, &hit, (u8)arg1) != 0) {
        ground_decal_create(0xB, &hit,
                      (f32)arg2 * 0.011764706f * 3.177f,
                      (u32)(arg0->yaw * 0.7111111f) & 0xFF,
                      position, (u8)arg1);
        if (arg2 >= 0x4C) {
            func_15142180(2, position, hit.object, 3.232f, 2.436f);
        }
    }
}
