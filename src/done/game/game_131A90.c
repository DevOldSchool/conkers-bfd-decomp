#include "types.h"

/*
 * Reviewed source unit: src/game/game_131A90.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

void func_151045E0(s32 arg0, s32 arg1, s32 arg2) {
}
s32 func_151045F4(s32 arg0, s32 arg1) {
    return 1;
}
void func_15104608(f32 arg0, f32 arg1, f32 arg2, s32 arg3) {
}
s32 func_15104620(s32 arg0, s32 arg1) {
    return 1;
}
typedef struct Game131A90Surface {
    s32 height;
    s32 *vertexOffsets;
    u8 *vertices;
    s32 owner;
} Game131A90Surface;

s32 func_150A3A70(s32, s32);
void func_1510F800(s32);
extern f32 D_800A2370;
extern Game131A90Surface D_800D3300[];

s32 func_15104634(f32 arg0, f32 arg1, f32 arg2, f32 *arg3) {
    s32 count;
    s32 selectedCount;
    s32 i;
    s32 j;
    s32 k;
    s32 best;
    /* Frame evidence: the reference keeps &selected at sp+0x78 in a 0xE0 frame and only [20] scores 0,
     * although func_150A3A70 caps the surface count at 40. */
    s32 selected[20];
    f32 x[3];
    f32 z[3];
    s32 *offsets;
    u8 *vertices;
    s16 *vertex;
    f32 dx;
    f32 dz;
    f32 d;
    f32 side;
    f32 distance;
    f32 nearest;

    func_1510F800(0);
    count = func_150A3A70(arg0, arg1);
    if (count == 0) {
        return 0;
    }
    selectedCount = 0;
    for (i = 0; i < count; i++) {
        offsets = D_800D3300[i].vertexOffsets;
        vertices = D_800D3300[i].vertices;
        for (j = 0; j < 3; j++) {
            vertex = (s16 *)(vertices + offsets[j]);
            x[j] = vertex[0];
            z[j] = vertex[2];
        }
        dz = z[1] - z[0];
        dx = x[0] - x[1];
        d = -(dz * x[0] + dx * z[0]);
        side = dz * x[2] + dx * z[2] + d;
        if (side > 0.0f) {
            selected[selectedCount++] = i;
        }
    }
    best = -1;
    if (selectedCount == 0) {
        return 0;
    }
    nearest = D_800A2370;
    for (k = 0; k < selectedCount; k++) {
        i = selected[k];
        distance = D_800D3300[i].height * 0.00390625f - arg2;
        if (distance < 0.0f) {
            distance = -distance;
        }
        if (distance < nearest || best == -1) {
            nearest = distance;
            best = i;
        }
    }
    *arg3 = D_800D3300[best].height * 0.00390625f;
    return 1;
}
