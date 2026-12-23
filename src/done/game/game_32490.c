#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_32490.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

void func_10004074(s32);
void *func_10003C40(s32, s32, s32, s32);
s32 func_1502B7F0(s32 *, s32, ...);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 r;
    f32 unk10;
    f32 unk14;
} Game32490In;

s32 func_15004FE0(s32 arg0) {
    Game32490In *source;
    s32 count;
    s32 i;

    source = NULL;
    i = 0;
    count = func_1502B7F0((s32 *)&source, 3, 0xC, arg0, 3) / 24U;
    D_800C6650 = func_10003C40(count * sizeof(TargetPoint), 1, 1, 0);
    D_800C6654 = count;
    while (count > 0) {
        D_800C6650[i].x = source[i].x;
        D_800C6650[i].y = source[i].y;
        D_800C6650[i].z = source[i].z;
        D_800C6650[i].flags = 0;
        D_800C6650[i].radiusSquared = source[i].r * source[i].r;
        D_800C6650[i].unk_0C = source[i].unk10;
        D_800C6650[i].maxX = source[i].x + source[i].r;
        D_800C6650[i].minX = source[i].x - source[i].r;
        D_800C6650[i].unk_12 = source[i].unk14;
        count--;
        i++;
    }
    if (source != NULL) {
        func_10004074((s32)source);
    }
    return i;
}
