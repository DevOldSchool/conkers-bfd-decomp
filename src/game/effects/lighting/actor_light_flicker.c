#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/lighting/actor_light_flicker.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

void light_flicker_range(LightEffect *, LightFlicker *);
s32 light_move_to_actor(LightEffect *, LightOwner *);

/* Payload: a LightOwner, then a LightFlicker. */
s32 light_effect_flicker_on_actor(LightEffect *light) {
    light_flicker_range(light, (LightFlicker *)((LightOwner *)(light + 1) + 1));
    return light_move_to_actor(light, (LightOwner *)(light + 1));
}
