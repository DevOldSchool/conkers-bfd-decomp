#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/ui/options_and_menu_dma.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

s8 gOptions[23];

void options_reset(void) {
    s32 i;

    for (i = 0; i < 23; i++) {
        gOptions[i] = gOptionDefaults[i];
    }
}

void options_reset_invalid(void) {
    s32 i;

    for (i = 0; i < 23; i++) {
        if (gOptions[i] < gOptionMinimums[i] || gOptionMaximums[i] < gOptions[i]) {
            gOptions[i] = gOptionDefaults[i];
        }
    }
}
s32 menu_invert_dma_offset(s32 offset) {
    return ~offset;
}
