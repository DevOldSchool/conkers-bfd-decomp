#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/actors/actor_cull_reset.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_units_up_to_64_bytes.md
 */

void actor_reset_cull_candidates(void) {
    gActorCullCandidateIndex = 0;
    gActorCullCandidateSeen = 0;
}
