#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/scenery/creature_flock_sway.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

f32 sinf(f32);

void creature_flock_sway_vertices(u8 slot) {
    static const u8 sIndices[] = { 4, 9, 13, 14, 15, 17, 19 };
    s16 height;
    s32 i;
    s32 j;
    Vtx *buffers[2];
    f32 *phases[2];
    f32 *velocities[2];

    buffers[1] = gCreatureFlockModels[slot].upVertices;
    buffers[0] = gCreatureFlockModels[slot].downVertices;
    phases[0] = &gCreatureFlockPresets[slot].unk_20;
    phases[1] = &gCreatureFlockPresets[slot].unk_24;
    velocities[0] = &gCreatureFlockPresets[slot].unk_18;
    velocities[1] = &gCreatureFlockPresets[slot].unk_1C;
    for (i = 0; i < 2; i++) {
        height = gCreatureFlockPresets[slot].amplitude * sinf(*phases[i] * 0.017453292f);
        buffers[i][2].v.ob[0] = height;
        buffers[i][3].v.ob[0] = height;
        height = -(height >> 1);
        for (j = 0; j < 7; j++) {
            buffers[i][sIndices[j]].v.ob[0] = height;
        }
        buffers[i][6].v.ob[0] = height + 0x12;
        buffers[i][8].v.ob[0] = height - 0x12;
        *phases[i] += *velocities[i];
        if (*phases[i] >= 360.0f) {
            *phases[i] -= 360.0f;
        }
    }
}
