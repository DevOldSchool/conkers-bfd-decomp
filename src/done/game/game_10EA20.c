#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_10EA20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

void func_15047390(f32 *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
s32 func_15049440(f32 *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
s32 func_1505D1C4(f32, f32, s32, s32, s32, u16, s32, s32);
f32 sqrtf(f32);
__pragma(1, sqrtf);
extern struct127 D_800CC2D0[26];

s32 func_150E1570(struct127 *arg0, f32 arg1, f32 arg2, f32 arg3,
                  f32 arg4, f32 arg5, f32 arg6, s32 arg7, s32 arg8) {
    f32 matrix[16];
    struct127 *actor;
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
    func_15047390(matrix, arg1, arg2, arg3, arg4, arg5, arg6, 0.0f, 1.0f, 0.0f);
    dx = arg1 - arg4;
    dy = arg2 - arg5;
    dz = arg3 - arg6;
    length = sqrtf(dx * dx + dy * dy + dz * dz);
    ownerIndex = arg0 != 0 ? arg0->unk124 - 1 : -1;
    best = -1;
    actor = D_800CC2D0;
    for (index = 0; index != 25; index++, actor++) {
        if (actor->interaction_state != 0 && index != arg7 && actor->health != 0 &&
            actor->immune == 0 && index != ownerIndex) {
            distance = func_15049440(matrix, actor->x_position, actor->y_position + (f32)actor->unkD6,
                                    actor->z_position, (f32)actor->unkD2,
                                    (f32)actor->unkD4, 0.0f, length, 10.0f, 10.0f);
            if (distance != 0 && (best == -1 || distance < bestDistance)) {
                best = index;
                bestDistance = distance;
            }
        }
    }
    if (best != -1) {
        actor = &D_800CC2D0[best];
        result = func_1505D1C4(actor->x_position, (f32)actor->unkD6 + actor->y_position,
                              *(s32 *)&actor->z_position, arg8, D_800C3E78, 0, 0, 0);
        actor->unk76 = arg0->unk76;
    }
    return result;
}
