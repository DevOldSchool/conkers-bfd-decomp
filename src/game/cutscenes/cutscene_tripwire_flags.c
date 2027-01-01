#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/cutscenes/cutscene_tripwire_flags.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

typedef struct TripwireZoneIndices {
    s32 values[17];
} TripwireZoneIndices;

/* Zone indices for the cutscene tripwire command.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const TripwireZoneIndices gCutsceneTripwireZoneIndices = { { 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20,
    21, 22 } };

void tripwire_beam_send_command(s32, void *);

void cutscene_clear_tripwire_zone_flags(void) {
    u8 i;
    TripwireZoneIndices indices;

    i = 0;
    indices = gCutsceneTripwireZoneIndices;
    for (i = 0; i < 0x11; i++) {
        tripwire_beam_send_command(1, &gZones[indices.values[i]]);
    }
    point_light_set_group_disabled(9, 1);
}
