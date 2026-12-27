#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_43880.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

s32 asset_load_path(ZoneSet **, s32, ...);

void func_150163D0(s32 level) {
    s32 count;
    s32 i;

    if (asset_load_path(&D_800D18B0, 3, 0xC, level, 9) > 0) {
        count = 1;
        i = 0;
        while (D_800D18B0[i].pillars != NULL) {
            count++;
            i++;
        }
        for (i = 0; i < count - 1; i++) {
            D_800D18B0[i].pillars = (ZonePillar *)((s32)D_800D18B0[i].pillars + (s32)D_800D18B0);
        }
    } else {
        D_800D18B0 = 0;
    }
}
