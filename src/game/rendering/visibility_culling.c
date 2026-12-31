#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/rendering/visibility_culling.c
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

void actor_advance_cull_candidate(void) {
    s32 index;
    s32 previous;

    if (gActorCullCandidateSeen != 0) {
        previous = gActorCullCandidateIndex;
        index = gActorCullCandidateIndex + 1;
        if (index >= 0x19) {
            index = 0;
        }
        if (index != previous) {
            do {
                if ((gActors[index].noShoveFlags & 0x800000) != 0) {
                    gActorCullCandidateIndex = (u8)index;
                    return;
                }
                index += 1;
                if (index >= 0x19) {
                    index = 0;
                }
            } while (index != previous);
        }
    }
}
