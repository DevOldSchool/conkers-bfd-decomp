#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/ui/text_level_reset.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

void text_reset_level_state(void) {
    gTextLevelResetByte = 0;
}
