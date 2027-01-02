#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/placed_objects/texture_bindings_and_release.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

void flat_asset_update_nonzero_state(s32, s32);

void flat_asset_release_delayed(s32 resourceIndex) {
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
                flat_asset_update_nonzero_state((s32) resourceIndex, 2);
            }
        }
    }
}
void memory_free(s32);

void flat_asset_release_immediate(s32 resourceIndex) {
    s8 state;

    state = gFlatAssetUsers[resourceIndex];
    if (state != 0 && D_800D9F68[resourceIndex] != 0) {
        if (--D_800D9F68[resourceIndex] == 0) {
            if (state & 0x40) {
                memory_free(*(s32 *)gFlatAssetData[resourceIndex]);
            }
            memory_free(gFlatAssetData[resourceIndex]);
            gFlatAssetData[resourceIndex] = -1;
            gFlatAssetUsers[resourceIndex] = 0;
        }
    }
}
typedef struct {
    s32 object;
    s32 pixelBase;
    s32 paletteBase;
    u8 pixelSegment;
    u8 paletteSegment;
    u8 pad[2];
} PlacedObjectTextureBinding;

extern PlacedObjectTextureBinding gPlacedObjectTextureBindings[];

/* Semantic role: placed_object_reset_texture_binding_count.
 * Clear only the binding count; stored records and texture payloads remain.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
void placed_object_reset_texture_binding_count(void) {
    gPlacedObjectTextureBindingCount = 0;
}
void placed_object_add_texture_binding(s32 object, s32 pixelBase, s32 paletteBase, s32 pixelSegment,
                                       s32 paletteSegment) {
    if (gPlacedObjectTextureBindingCount < 8) {
        gPlacedObjectTextureBindings[gPlacedObjectTextureBindingCount].object = object;
        gPlacedObjectTextureBindings[gPlacedObjectTextureBindingCount].pixelBase = pixelBase;
        gPlacedObjectTextureBindings[gPlacedObjectTextureBindingCount].paletteBase = paletteBase;
        gPlacedObjectTextureBindings[gPlacedObjectTextureBindingCount].pixelSegment = pixelSegment;
        gPlacedObjectTextureBindings[gPlacedObjectTextureBindingCount++].paletteSegment = paletteSegment;
    }
}
Gfx *placed_object_emit_texture_segments(Gfx *gdl, s32 object) {
    s32 i;

    for (i = 0; i < gPlacedObjectTextureBindingCount; i++) {
        if (gPlacedObjectTextureBindings[i].object == object) {
            PlacedObjectTextureBinding *binding = &gPlacedObjectTextureBindings[i];

            gSPSegment(gdl++, binding->pixelSegment, binding->pixelBase);
            if (binding->paletteBase != 0) {
                gSPSegment(gdl++, binding->paletteSegment, binding->paletteBase);
            }
        }
    }
    return gdl;
}
