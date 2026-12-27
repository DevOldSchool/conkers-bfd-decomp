#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_13AAE0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 */

typedef struct Game13AAE0ValueList {
    s16 count;
    s16 values[1];
} Game13AAE0ValueList;

void memory_free(s32);
void flat_asset_release(s32);

void display_list_release_textures(Game13AAE0ValueList *arg0) {
    s16 *current;
    s16 *end;
    s16 count;

    count = arg0->count;
    current = arg0->values;
    if (count > 0) {
        end = count + arg0->values;
        do {
            flat_asset_release(*current);
            current++;
        } while (end != current);
    }
    memory_free((s32)arg0);
}
void flat_asset_update_nonzero_state(s32, s32);

void flat_asset_release(s32 resourceIndex) {
    u8 *temp_v0;

    temp_v0 = &D_800D9F68[resourceIndex];
    if (gFlatAssetUsers[resourceIndex] != 0) {
        if (*temp_v0 != 0) {
            *temp_v0 -= 1;
            if (*temp_v0 == 0) {
                if (resourceIndex < D_800D9F58) {
                    D_800D9F58 = (s32) resourceIndex;
                }
                if (D_800D9F5C < resourceIndex) {
                    D_800D9F5C = (s32) resourceIndex;
                }
                flat_asset_update_nonzero_state((s32) resourceIndex, 3);
            }
        }
    }
}
