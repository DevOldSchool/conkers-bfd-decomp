#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/target_points.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

void memory_free(s32);
void *memory_alloc(s32, s32, s32, s32);
s32 asset_load_path(s32 *, s32, ...);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 radius;
    f32 unk_10;
    f32 unk_14;
} TargetPointRecord;

s32 target_points_load(s32 level) {
    TargetPointRecord *source;
    s32 count;
    s32 i;

    source = NULL;
    i = 0;
    count = asset_load_path((s32 *)&source, 3, 0xC, level, 3) / 24U;
    gTargetPoints = memory_alloc(count * sizeof(TargetPoint), 1, 1, 0);
    gTargetPointCount = count;
    while (count > 0) {
        gTargetPoints[i].x = source[i].x;
        gTargetPoints[i].y = source[i].y;
        gTargetPoints[i].z = source[i].z;
        gTargetPoints[i].flags = 0;
        gTargetPoints[i].radiusSquared = source[i].radius * source[i].radius;
        gTargetPoints[i].unk_0C = source[i].unk_10;
        gTargetPoints[i].maxX = source[i].x + source[i].radius;
        gTargetPoints[i].minX = source[i].x - source[i].radius;
        gTargetPoints[i].unk_12 = source[i].unk_14;
        count--;
        i++;
    }
    if (source != NULL) {
        memory_free((s32)source);
    }
    return i;
}
