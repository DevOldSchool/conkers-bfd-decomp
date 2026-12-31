#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/zones/zone_pillars.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

s32 asset_load_path(ZoneSet **, s32, ...);

void zones_load_pillars(s32 level) {
    s32 count;
    s32 i;

    if (asset_load_path(&gZoneSets, 3, 0xC, level, 9) > 0) {
        count = 1;
        i = 0;
        while (gZoneSets[i].pillars != NULL) {
            count++;
            i++;
        }
        for (i = 0; i < count - 1; i++) {
            gZoneSets[i].pillars = (ZonePillar *)((s32)gZoneSets[i].pillars + (s32)gZoneSets);
        }
    } else {
        gZoneSets = 0;
    }
}
