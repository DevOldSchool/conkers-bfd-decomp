#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/weapons/actor_gunfire_free.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

void actor_gunfire_destroy_child(void *arg0);

void actor_gunfire_free(void *effect) {
    actor_gunfire_destroy_child(effect);
    timed_effect_free(effect);
}
