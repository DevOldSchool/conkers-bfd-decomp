#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_13ABD0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

void flat_asset_update_nonzero_state(s32, s32);

void func_1510D720(s32 resourceIndex) {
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
                flat_asset_update_nonzero_state((s32) resourceIndex, 2);
            }
        }
    }
}
void memory_free(s32);

void func_1510D7AC(s32 arg0) {
    s8 value;

    value = gFlatAssetUsers[arg0];
    if (value != 0 && D_800D9F68[arg0] != 0) {
        if (--D_800D9F68[arg0] == 0) {
            if (value & 0x40) {
                memory_free(*(s32 *)gFlatAssetData[arg0]);
            }
            memory_free(gFlatAssetData[arg0]);
            gFlatAssetData[arg0] = -1;
            gFlatAssetUsers[arg0] = 0;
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
} Game13ABD0Binding;

extern Game13ABD0Binding D_800D9ED8[];

/* Semantic role: placed_object_reset_texture_binding_count.
 * Clear only the binding count; stored records and texture payloads remain.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
void placed_object_reset_texture_binding_count(void) {
    D_800D9ED0 = 0;
}
void func_1510D874(s32 arg0, s32 pixelBase, s32 paletteBase, s32 pixelSegment, s32 paletteSegment) {
    if (D_800D9ED0 < 8) {
        D_800D9ED8[D_800D9ED0].object = arg0;
        D_800D9ED8[D_800D9ED0].pixelBase = pixelBase;
        D_800D9ED8[D_800D9ED0].paletteBase = paletteBase;
        D_800D9ED8[D_800D9ED0].pixelSegment = pixelSegment;
        D_800D9ED8[D_800D9ED0++].paletteSegment = paletteSegment;
    }
}
Gfx *func_1510D8C0(Gfx *gdl, s32 object) {
    s32 i;

    for (i = 0; i < D_800D9ED0; i++) {
        if (D_800D9ED8[i].object == object) {
            Game13ABD0Binding *binding = &D_800D9ED8[i];

            gSPSegment(gdl++, binding->pixelSegment, binding->pixelBase);
            if (binding->paletteBase != 0) {
                gSPSegment(gdl++, binding->paletteSegment, binding->paletteBase);
            }
        }
    }
    return gdl;
}
