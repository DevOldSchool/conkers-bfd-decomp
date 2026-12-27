#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_129E80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

void actor_gunfire_destroy_child(void *arg0);

void actor_gunfire_free(void *arg0) {
    actor_gunfire_destroy_child(arg0);
    timed_effect_free(arg0);
}
