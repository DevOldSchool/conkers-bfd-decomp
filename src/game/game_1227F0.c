#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1227F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

typedef struct Game1227F0Indices {
    s32 values[17];
} Game1227F0Indices;

/* Indices into gZones of the 17 objects func_150F5340 starts an effect for.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Game1227F0Indices D_800A1AB0 = { { 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22 } };

void tripwire_beam_send_command(s32, void *);

void func_150F5340(void) {
    u8 var_s0;
    Game1227F0Indices indices;

    var_s0 = 0;
    indices = D_800A1AB0;
    for (var_s0 = 0; var_s0 < 0x11; var_s0++) {
        tripwire_beam_send_command(1, &gZones[indices.values[var_s0]]);
    }
    point_light_set_group_disabled(9, 1);
}
