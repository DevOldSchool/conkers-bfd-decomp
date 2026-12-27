#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1A7260.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

f32 sinf(f32);

void func_15179DB0(u8 arg0) {
    static const u8 sIndices[] = { 4, 9, 13, 14, 15, 17, 19 };
    s16 height;
    s32 i;
    s32 j;
    Vtx *buffers[2];
    f32 *phases[2];
    f32 *velocities[2];

    buffers[1] = gCreatureFlockModels[arg0].upVertices;
    buffers[0] = gCreatureFlockModels[arg0].downVertices;
    phases[0] = &D_8008D0B0[arg0].unk_20;
    phases[1] = &D_8008D0B0[arg0].unk_24;
    velocities[0] = &D_8008D0B0[arg0].unk_18;
    velocities[1] = &D_8008D0B0[arg0].unk_1C;
    for (i = 0; i < 2; i++) {
        height = D_8008D0B0[arg0].amplitude * sinf(*phases[i] * 0.017453292f);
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
