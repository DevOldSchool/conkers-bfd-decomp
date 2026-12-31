#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/actor_state_effect_create.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */

s32 actor_state_effect_select_profile(void *, s8 *);

u8 *actor_state_effect_create(Actor *actor, u8 enableCallbacks, s32 payloadSize) {
    ActorStateEffect *effect;

    if (actor == 0) {
        return 0;
    }
    effect = effect_create(0x2E, 0, payloadSize + 0x58, 1, 0xFF, 1);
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
    if (enableCallbacks != 0) {
        effect->flags |= 1;
    }
    effect->unk_10 = 1;
    effect->unk_14 = 0;
    if (actor_state_effect_select_profile(actor, (s8 *)&effect->id) == 0) {
        effect_free_now(effect);
        return 0;
    }
    effect->ground.flags = 0;
    return (u8 *)effect;
}
/* Call context: actor_detach_effect: unique active project prototype */
/* Call context: effect_free_later: unique active project prototype */

void actor_state_effect_free_later(ActorStateEffect *effect) {
    actor_detach_effect(effect, effect->actor);
    effect_free_later(effect);
}
