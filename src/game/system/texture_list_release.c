#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/system/texture_list_release.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 */

typedef struct TextureIdList {
    s16 count;
    s16 indices[1];
} TextureIdList;

void memory_free(s32);
void flat_asset_release(s32);

void display_list_release_textures(TextureIdList *ids) {
    s16 *current;
    s16 *end;
    s16 count;

    count = ids->count;
    current = ids->indices;
    if (count > 0) {
        end = count + ids->indices;
        do {
            flat_asset_release(*current);
            current++;
        } while (end != current);
    }
    memory_free((s32)ids);
}
void flat_asset_update_nonzero_state(s32, s32);

void flat_asset_release(s32 resourceIndex) {
    u8 *references;

    references = &D_800D9F68[resourceIndex];
    if (gFlatAssetUsers[resourceIndex] != 0) {
        if (*references != 0) {
            *references -= 1;
            if (*references == 0) {
                if (resourceIndex < gFlatAssetScanFirst) {
                    gFlatAssetScanFirst = (s32) resourceIndex;
                }
                if (gFlatAssetScanLast < resourceIndex) {
                    gFlatAssetScanLast = (s32) resourceIndex;
                }
                flat_asset_update_nonzero_state((s32) resourceIndex, 3);
            }
        }
    }
}
