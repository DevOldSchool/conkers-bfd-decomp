#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/effects/ground/hay_covered_haybot_ground.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_helper_pairs.md
 */

s32 collision_find_ground(f32 *, u16, f32, void *);
void collision_get_actor_ground(void *, void *);

s32 haybot_get_ground_effect_point(f32 *out, Actor *actor, CollisionSurfaceHit *ground, s32 eventParam) {
    f32 position[3];
    f32 groundY;

    out[0] = actor->x_position;
    if (-9500.0f < (groundY = actor->groundY)) {
        out[1] = groundY;
    } else {
        out[1] = actor->y_position;
    }
    out[2] = actor->z_position;
    if (ground == 0) {
        return 1;
    }
    position[0] = out[0];
    position[1] = out[1] + 100.0f;
    position[2] = out[2];
    collision_get_actor_ground(ground, actor);
    return collision_find_ground(position, 0, out[1] - 100.0f, ground);
}
s32 hay_covered_haybot_select_ground_effect(s32 effectKind, s32 actor) {
    return 9;
}

s32 haybot_get_ground_effect_point(f32 *, Actor *, CollisionSurfaceHit *, s32);
u8 camera_shake_unless_in_zone(s32, s32);
void arc_run_point_callback(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, s32, u8);
/* The raw caller supplies two additional words beyond the consumed prefix. */
f32 random_fraction();

void hay_covered_haybot_ground_effect(Actor *actor, u8 eventParam, s32 timer) {
    f32 position[3];
    CollisionSurfaceHit hit;
    s32 angle;
    u8 found;

    if (actor->jointMatrices == 0) {
        return;
    }
    found = haybot_get_ground_effect_point(position, actor, &hit, eventParam);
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
