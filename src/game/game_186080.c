#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_186080.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */

s32 func_15159370(void *, s8 *);

u8 *actor_state_effect_create(Actor *actor, u8 arg1, s32 arg2) {
    ActorStateEffect *effect;

    if (actor == 0) {
        return 0;
    }
    effect = effect_create(0x2E, 0, arg2 + 0x58, 1, 0xFF, 1);
    if (effect == 0) {
        return 0;
    }
    effect->actor = actor;
    effect->actorKey = actor->unique_id;
    effect->state[0] = 2;
    effect->state[1] = 2;
    effect->state[2] = 2;
    effect->state[3] = 3;
    effect->state[4] = 0;
    effect->position.x = actor->x_position;
    effect->position.y = actor->y_position;
    effect->position.z = actor->z_position;
    effect->flags = 0;
    if (arg1 != 0) {
        effect->flags |= 1;
    }
    effect->unk_10 = 1;
    effect->unk_14 = 0;
    if (func_15159370(actor, (s8 *)&effect->id) == 0) {
        effect_free_now(effect);
        return 0;
    }
    effect->ground.flags = 0;
    return (u8 *)effect;
}
/* Call context: actor_detach_effect: unique active project prototype */
/* Call context: effect_free_later: unique active project prototype */

void actor_state_effect_free_later(ActorStateEffect *arg0) {
    actor_detach_effect(arg0, arg0->actor);
    effect_free_later(arg0);
}
