#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/weapons/slingshot_band_init.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */

void *memory_alloc(s32, s32, s32, s32);
void bcopy(void *, void *, s32);

void slingshot_init_band_vertices(void) {
    Vtx **nextSet;
    void *vertices;
    s32 view;

    gSlingshotBandVertexSets[0] = gSlingshotBandVertices;
    view = 1;
    if (gViewLastIndex > 0) {
        nextSet = &gSlingshotBandVertexSets[1];
        do {
            vertices = memory_alloc(0x50, 1, 2, 0);
            *nextSet = vertices;
            bcopy(gSlingshotBandVertexSets[0], vertices, 0x50);
            view += 1;
            nextSet += 1;
        } while (gViewLastIndex >= view);
    }
}
