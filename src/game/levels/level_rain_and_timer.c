#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_rain_and_timer.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_units_up_to_64_bytes.md
 */

void rain_update(s32 arg0);

void level_update_rain_and_reset_timer(s32 arg0) {
    rain_update(0);
    gRainStateTimer = 0;
}
