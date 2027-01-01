#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/ui/lives_display_events.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

void lives_display_free(void *effect) {
    lives_display_destroy_parts(effect);
    timed_effect_free(effect);
}

void lives_display_event(void *effect, s32 payload, u8 eventId) {
    if (eventId == 0x57) {
        effect_destroy(effect);
    }
}
