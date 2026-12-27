#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1ED080.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

void lives_display_free(void *arg0) {
    lives_display_destroy_parts(arg0);
    timed_effect_free(arg0);
}

void lives_display_event(void *arg0, s32 arg1, u8 arg2) {
    if (arg2 == 0x57) {
        effect_destroy(arg0);
    }
}
