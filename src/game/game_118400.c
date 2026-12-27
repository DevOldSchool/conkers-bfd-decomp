#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_118400.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

typedef struct Game118400Record Game118400Record;

s32 func_151420F8();

s32 collision_find_ground(f32 *, u16, f32, void *);
void collision_get_actor_ground(void *, void *);

s32 func_150EAF50(f32 *arg0, Actor *arg1, Game71820Hit *arg2, u8 arg3) {
    f32 position[3];
    s32 var_a1;

    if ((arg3 != 1) && (arg3 != 2)) {
        return 0;
    }
    if (arg3 == 1) {
        var_a1 = 0x21;
    } else {
        var_a1 = 0x1D;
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

s32 func_150EB030(s32 arg0, Game118400Record *arg1) {
    if (arg0 == 1) {
        if (gLevel == LEVEL_W2_OUTSIDE_MOLEHOLE) {
            if (func_151420F8(arg1) != 0) {
                return 6;
            }
            return 3;
        }
        return -1;
    }
    return -1;
}

void ground_decal_create(u8, void *, f32, s32, f32 *, u8);

void func_150EB090(Actor *arg0, s32 arg1, s32 arg2) {
    f32 position[3];
    Game71820Hit hit;

    if (arg0->jointMatrices == 0) {
        return;
    }
    if (func_150EAF50(position, arg0, &hit, (u8)arg1) != 0) {
        ground_decal_create(0xA, &hit, (f32)arg2 * 0.011764706f,
                      (u32)(arg0->yaw * 0.7111111f) & 0xFF,
                      position, (u8)arg1);
    }
}
