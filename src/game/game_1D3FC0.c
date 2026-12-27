#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1D3FC0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 */

void func_151A6AB8(void *arg0);

typedef struct Game1D3FC0Node {
    EffectLink link;
    u8 padC[7];
    u8 unk_13;
    u8 pad14[0x14];
    s32 unk_28;
    u8 pad2C[0xC];
    Actor *field_38;
} Game1D3FC0Node;

s32 actor_take_hit(void *, s32, u16, s32);
Game1D3FC0Node *func_151A6BD8(s32);

void func_151A6B10(void *arg0) {
    func_151A6AB8(arg0);
    beam_effect_free_later(arg0);
}
void func_151A6B3C(void *arg0) {
    func_151A6AB8(arg0);
    beam_effect_free(arg0);
}
void func_151A6B68(Actor *arg0, s32 arg1) {
    Game1D3FC0Node *node;
    Actor *actor = 0;
    s32 actor_index;

    node = func_151A6BD8(arg1);
    if (node != 0) {
        actor = node->field_38;
    }
    if (actor != 0) {
        actor_index = actor - gActors;
    } else {
        actor_index = -1;
    }
    actor_take_hit(arg0, 0x60034, arg0->facingAngle, actor_index);
}

Game1D3FC0Node *func_151A6BD8(s32 arg0) {
    s32 outer;
    s32 inner;
    Game1D3FC0Node *node;

    outer = 0; outer_loop: inner = 0;
inner_loop:
    node = (Game1D3FC0Node *)gEffectLists[inner][gTimedEffectTypes[outer]];
    if (node != 0) {
node_loop:
        if ((node->unk_13 == 0x2C) &&
            (node->unk_28 == arg0)) {
            return node;
        }
        node = (Game1D3FC0Node *)node->link.next;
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
