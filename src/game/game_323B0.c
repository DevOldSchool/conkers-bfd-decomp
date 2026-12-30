#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_323B0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_multi_function_units.md
 */

void actor_attachments_reset(void) {
    gActorAttachments = 0;
}
void actor_reset_joint_chains(void) {
    gJointChainResetMask = 0xF;
}
