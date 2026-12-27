#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_129E80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

void func_150FC974(void *arg0);

void func_150FC9D0(void *arg0) {
    func_150FC974(arg0);
    timed_effect_free(arg0);
}
