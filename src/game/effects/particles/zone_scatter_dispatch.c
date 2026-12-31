#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/particles/zone_scatter_dispatch.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

typedef struct ScatterZone {
    u8 unk_0[0x16];
    u8 flags;
    u8 unk_17;
    s32 callbackIndex;
} ScatterZone;

s32 zone_dispatch_scatter(ScatterZone *zone) {
    s32 index;
    ZoneScatterCallback callback;

    index = zone->callbackIndex;
    zone->flags |= 4;
    if ((index < 0) || (index >= 8)) {
        return 1;
    }
    callback = gZoneScatterCallbacks[index];
    if (callback != 0) {
        callback(zone, index);
    }
    return 1;
}
