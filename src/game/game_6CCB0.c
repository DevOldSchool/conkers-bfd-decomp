#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_6CCB0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_helper_groups.md
 */

void collision_select_layer(s32);

s32 visibility_cull_point_xz(void *arg0, s16 x, s16 z, s32 view, s32 arg4) {
    SpatialNode *node;
    s32 offset;
    s32 value;

    collision_select_layer(0);
    node = gSpatialTree;
    while (node != NULL) {
        if ((node->x + node->size) >= x && x >= (node->x - node->size) &&
            (node->z + node->size) >= z && z >= (node->z - node->size)) {
            if (!(node->flags & (1 << view))) {
                return 1;
            }
            value = node->childOffset;
            if (value != 0) {
                offset = value;
            } else {
                return 0;
            }
        } else {
            offset = node->siblingOffset;
        }
        if (offset != 0) {
            node = (SpatialNode *)((u8 *)node + offset);
        } else {
            node = NULL;
        }
    }
    return 1;
}
extern s32 visibility_cull_point_xz(void *, s16, s16, s32, s32);

s32 visibility_cull_actor(Actor *actor, s32 view, s32 arg2) {
    return visibility_cull_point_xz(actor->pad320, (s16)actor->x_position,
                         (s16)actor->z_position, view, 1);
}

void func_1503F964(void) {
    s32 var_a0;
    s32 temp_v0;

    if (D_800C67F0 != 0) {
        temp_v0 = D_800C67F1;
        var_a0 = D_800C67F1 + 1;
        if (var_a0 >= 0x19) {
            var_a0 = 0;
        }
        if (var_a0 != temp_v0) {
            do {
                if ((gActors[var_a0].noShoveFlags & 0x800000) != 0) {
                    D_800C67F1 = (u8)var_a0;
                    return;
                }
                var_a0 += 1;
                if (var_a0 >= 0x19) {
                    var_a0 = 0;
                }
            } while (var_a0 != temp_v0);
        }
    }
}
