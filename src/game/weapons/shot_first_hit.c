#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/weapons/shot_first_hit.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

void matrix_look_at_view(f32 *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
s32 matrix_depth_in_bounds(f32 *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
s32 area_attack_apply(f32, f32, s32, s32, s32, u16, s32, s32);
f32 sqrtf(f32);
__pragma(1, sqrtf);

s32 shot_hit_first_actor(Actor *arg0, f32 arg1, f32 arg2, f32 arg3,
                  f32 arg4, f32 arg5, f32 arg6, s32 arg7, s32 arg8) {
    f32 matrix[16];
    Actor *actor;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 length;
    s32 result;
    s32 distance;
    s32 index;
    s32 best;
    s32 bestDistance;
    s32 ownerIndex;

    bestDistance = 0;
    result = 0;
    matrix_look_at_view(matrix, arg1, arg2, arg3, arg4, arg5, arg6, 0.0f, 1.0f, 0.0f);
    dx = arg1 - arg4;
    dy = arg2 - arg5;
    dz = arg3 - arg6;
    length = sqrtf(dx * dx + dy * dy + dz * dz);
    ownerIndex = arg0 != 0 ? arg0->owner - 1 : -1;
    best = -1;
    actor = gActors;
    for (index = 0; index != 25; index++, actor++) {
        if (actor->interaction_state != 0 && index != arg7 && actor->health != 0 &&
            actor->immune == 0 && index != ownerIndex) {
            distance = matrix_depth_in_bounds(matrix, actor->x_position, actor->y_position + (f32)actor->hitCenterY,
                                    actor->z_position, (f32)actor->hitRadius,
                                    (f32)actor->hitHalfHeight, 0.0f, length, 10.0f, 10.0f);
            if (distance != 0 && (best == -1 || distance < bestDistance)) {
                best = index;
                bestDistance = distance;
            }
        }
    }
    if (best != -1) {
        actor = &gActors[best];
        result = area_attack_apply(actor->x_position, (f32)actor->hitCenterY + actor->y_position,
                              *(s32 *)&actor->z_position, arg8, gDebugActorIndex, 0, 0, 0);
        actor->moveAngle = arg0->moveAngle;
    }
    return result;
}
