#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_323B0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_multi_function_units.md
 */

void actor_attachments_reset(void) {
    gActorAttachments = 0;
}
void func_15004F10(void) {
    D_800C4000 = 0xF;
}
