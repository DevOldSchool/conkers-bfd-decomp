#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/players/player_size_reset.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */

void players_reset_size(void) {
    s32 i;

    for (i = 0; i < gPlayerCountWithBots; i++) {
        gActors[i].extension->height = 0xB4;
        gActors[i].extension->width = 0x3C;
        gActors[i].extension->depth = 0x3C;
    }
}
