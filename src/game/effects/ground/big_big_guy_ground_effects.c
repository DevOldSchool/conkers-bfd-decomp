#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/effects/ground/big_big_guy_ground_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 */

void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);

s32 big_big_guy_get_ground_effect_point(f32 *out, Actor *actor, u8 eventParam) {
    struct {
        f32 z;
        f32 y;
        f32 x;
        s32 joint;
    } local;

    switch (eventParam) {
    case 3:
        local.joint = 0x12;
        local.x = -7.0f;
        local.z = 30.0f;
        break;
    case 4:
        local.joint = 0x15;
        local.x = -4.0f;
        local.z = 35.0f;
        break;
    case 5:
        local.joint = 0xF;
        local.x = 5.0f;
        local.z = 20.0f;
        break;
    case 6:
        local.joint = 0x18;
        local.x = 5.0f;
        local.z = 31.0f;
        break;
    }
    local.y = 0.0f;
    matrix_transform_point(actor->jointMatrices[local.joint],
                   local.x, 0.0f, local.z, &local.x, &local.y, &local.z);
    out[0] = local.x;
    out[1] = local.y;
    out[2] = local.z;
    return 1;
}
s32 big_big_guy_select_ground_effect(s32 effectKind, s32 actor) {
    return 8;
}
void radial_spikes_create(f32, f32, f32, s32, s32, s32, f32, f32);

void big_big_guy_ground_effect(Actor *actor, s32 eventParam, s32 timer) {
    f32 position[3];

    if (actor->jointMatrices != 0) {
        big_big_guy_get_ground_effect_point(position, actor, eventParam);
        radial_spikes_create(position[0], position[1], position[2],
                      0x1E, 0xF, 7, 0.1f, 0.03f);
        expanding_quad_create(-1, (s32)position[0],
                      (s32)(actor->groundY + 4.0f),
                      (s32)position[2], 4, 0x32, 0, 0xFF, 0);
    }
}
