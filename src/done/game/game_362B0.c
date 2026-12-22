#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_362B0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_next_compact_units.md
 */

void *func_10003C40(s32, s32, s32, s32);

void func_15008E00(void) {
    D_800DDE50 = 0;
}
void func_15008E10(s32 preset) {
    s32 i;

    D_800DDE54[(u8)D_800DDE50] = preset;
    D_800DDE60[(u8)D_800DDE50] = func_10003C40(40 * sizeof(WaveSurfaceSample), 1, 0, 0);
    for (i = 0; i < 40; i++) {
        D_800DDE60[(u8)D_800DDE50][i].acceleration = 0.0f;
        D_800DDE60[(u8)D_800DDE50][i].height =
            D_800DDE60[(u8)D_800DDE50][i].velocity =
                D_800DDE60[(u8)D_800DDE50][i].acceleration;
    }
    D_800DDE60[(u8)D_800DDE50][39].height =
        (f32)D_8008D050[preset].edgeHeight;
    D_8008D050[preset].timer = 0;
    D_800DDE50 = (u8)D_800DDE50 + 1;
}
