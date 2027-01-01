#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/effects/ground/bugger_lugs_ground_decal.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 */

s32 collision_find_ground(f32 *, u16, f32, void *);
void collision_get_actor_ground(void *, void *);

s32 bugger_lugs_get_ground_effect_point(f32 *out, Actor *actor, CollisionSurfaceHit *ground, u8 eventParam) {
    f32 position[3];
    s32 joint;

    switch (eventParam) {
    case 4:
        joint = 0x17;
        break;
    case 5:
        joint = 0x14;
        break;
    case 6:
        joint = 0xC;
        break;
    case 7:
    default:
        joint = 0x10;
        break;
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
s32 bugger_lugs_select_ground_effect(s32 effectKind, s32 actor) {
    if ((effectKind == 0) || (effectKind == 1)) {
        return 0x11;
    }
    return -1;
}
s32 bugger_lugs_get_ground_effect_point(f32 *, Actor *, CollisionSurfaceHit *, u8);
void ground_decal_create(u8, void *, f32, s32, f32 *, u8);

void bugger_lugs_ground_decal(Actor *actor, s32 eventParam, s32 timer) {
    f32 position[3];
    CollisionSurfaceHit hit;

    if (actor->jointMatrices == 0) {
        return;
    }
    if (bugger_lugs_get_ground_effect_point(position, actor, &hit, (u8)eventParam) != 0) {
        ground_decal_create(0xB, &hit,
                      (f32)timer * 0.011764706f * 3.177f,
                      (u32)(actor->yaw * 0.7111111f) & 0xFF,
                      position, (u8)eventParam);
        if (timer >= 0x4C) {
            ground_effect_emit_liquid_trails(2, position, hit.surfaceFlags, 3.232f, 2.436f);
        }
    }
}
