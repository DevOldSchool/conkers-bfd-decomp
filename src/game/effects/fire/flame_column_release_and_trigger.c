#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/fire/flame_column_release_and_trigger.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 */

void flame_column_cleanup(void *arg0);

typedef struct FlameColumnTriggerNode {
    EffectLink link;
    u8 unk_C[7];
    u8 callbackSet;
    u8 unk_14[0x14];
    s32 zone;
    u8 unk_2C[0xC];
    Actor *sourceActor;
} FlameColumnTriggerNode;

s32 actor_take_hit(void *, s32, u16, s32);
FlameColumnTriggerNode *flame_column_find_trigger(s32);

void flame_column_free_later(void *column) {
    flame_column_cleanup(column);
    beam_effect_free_later(column);
}
void flame_column_free(void *column) {
    flame_column_cleanup(column);
    beam_effect_free(column);
}
void zone_apply_hit_60034(Actor *target, s32 zone) {
    FlameColumnTriggerNode *node;
    Actor *actor = 0;
    s32 sourceIndex;

    node = flame_column_find_trigger(zone);
    if (node != 0) {
        actor = node->sourceActor;
    }
    if (actor != 0) {
        sourceIndex = actor - gActors;
    } else {
        sourceIndex = -1;
    }
    actor_take_hit(target, 0x60034, target->facingAngle, sourceIndex);
}

FlameColumnTriggerNode *flame_column_find_trigger(s32 zone) {
    s32 outer;
    s32 inner;
    FlameColumnTriggerNode *node;

    outer = 0; outer_loop: inner = 0;
inner_loop:
    node = (FlameColumnTriggerNode *)gEffectLists[inner][gTimedEffectTypes[outer]];
    if (node != 0) {
node_loop:
        if ((node->callbackSet == 0x2C) &&
            (node->zone == zone)) {
            return node;
        }
        node = (FlameColumnTriggerNode *)node->link.next;
        if (node == 0) goto next_inner;
        goto node_loop;
    }
next_inner:
    inner = (inner + 1) & 0xFF;
    if (inner >= 2) {
        outer = (outer + 1) & 0xFF;
        if (outer >= 2) return 0;
        goto outer_loop;
    }
    goto inner_loop;
}
