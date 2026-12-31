#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/ground/shc_soldier_ground_decal.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

typedef struct Game118400Record Game118400Record;

s32 actor_in_molehole_ground_effect_zone();

s32 collision_find_ground(f32 *, u16, f32, void *);
void collision_get_actor_ground(void *, void *);

s32 ground_effect_get_joint_33_or_29(f32 *out, Actor *actor, CollisionSurfaceHit *ground, u8 eventParam) {
    f32 position[3];
    s32 joint;

    if ((eventParam != 1) && (eventParam != 2)) {
        return 0;
    }
    if (eventParam == 1) {
        joint = 0x21;
    } else {
        joint = 0x1D;
    }
    matrix_get_position(actor->jointMatrices, joint, out);
    if (ground == 0) {
        return 1;
    }
    position[0] = out[0];
    position[1] = out[1] + 10.0f;
    position[2] = out[2];
    collision_get_actor_ground(ground, actor);
    return collision_find_ground(position, 0, out[1] - 50.0f, ground);
}

s32 shc_soldier_select_ground_effect(s32 effectKind, Game118400Record *actor) {
    if (effectKind == 1) {
        if (gLevel == LEVEL_W2_OUTSIDE_MOLEHOLE) {
            if (actor_in_molehole_ground_effect_zone(actor) != 0) {
                return 6;
            }
            return 3;
        }
        return -1;
    }
    return -1;
}

void ground_decal_create(u8, void *, f32, s32, f32 *, u8);

void ground_decal_at_joint_33_or_29(Actor *actor, s32 eventParam, s32 timer) {
    f32 position[3];
    CollisionSurfaceHit hit;

    if (actor->jointMatrices == 0) {
        return;
    }
    if (ground_effect_get_joint_33_or_29(position, actor, &hit, (u8)eventParam) != 0) {
        ground_decal_create(0xA, &hit, (f32)timer * 0.011764706f,
                      (u32)(actor->yaw * 0.7111111f) & 0xFF,
                      position, (u8)eventParam);
    }
}
