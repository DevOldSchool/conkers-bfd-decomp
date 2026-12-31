#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/scenery/wave_surface_banks.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_next_compact_units.md
 */

void *memory_alloc(s32, s32, s32, s32);

void wave_surface_reset(void) {
    gWaveSurfaceBankCount = 0;
}
void wave_surface_add_bank(s32 preset) {
    s32 i;

    gWaveSurfacePresetIndices[(u8)gWaveSurfaceBankCount] = preset;
    gWaveSurfaceSamples[(u8)gWaveSurfaceBankCount] = memory_alloc(40 * sizeof(WaveSurfaceSample), 1, 0, 0);
    for (i = 0; i < 40; i++) {
        gWaveSurfaceSamples[(u8)gWaveSurfaceBankCount][i].acceleration = 0.0f;
        gWaveSurfaceSamples[(u8)gWaveSurfaceBankCount][i].height =
            gWaveSurfaceSamples[(u8)gWaveSurfaceBankCount][i].velocity =
                gWaveSurfaceSamples[(u8)gWaveSurfaceBankCount][i].acceleration;
    }
    gWaveSurfaceSamples[(u8)gWaveSurfaceBankCount][39].height =
        (f32)gWaveSurfacePresets[preset].edgeHeight;
    gWaveSurfacePresets[preset].timer = 0;
    gWaveSurfaceBankCount = (u8)gWaveSurfaceBankCount + 1;
}
