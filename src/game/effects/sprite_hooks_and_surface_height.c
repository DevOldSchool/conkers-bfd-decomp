#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/sprite_hooks_and_surface_height.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

void actor_draw_type_3_entry_noop(s32 actor, s32 arg1, s32 arg2) {
}
s32 sprite_effect_update_keep_alive(s32 sprite, s32 previousPosition) {
    return 1;
}
void actor_shot_part_hit_noop(f32 x, f32 y, f32 z, s32 owner) {
}
s32 sprite_effect_allow_draw(s32 sprite, s32 viewIndex) {
    return 1;
}
s32 collision_find_level_surfaces(s32, s32);
void collision_select_layer(s32);

s32 collision_find_nearest_upward_height(f32 queryX, f32 queryZ, f32 referenceY, f32 *heightOut) {
    s32 count;
    s32 selectedCount;
    s32 i;
    s32 j;
    s32 k;
    s32 best;
    /* Frame evidence: the reference keeps &selected at sp+0x78 in a 0xE0 frame and only [20] scores 0,
     * although collision_find_level_surfaces caps the surface count at 40. */
    s32 selected[20];
    f32 x[3];
    f32 z[3];
    s16 *(*tri)[3];
    u8 *base;
    s16 *vertex;
    f32 dx;
    f32 dz;
    f32 d;
    f32 side;
    f32 distance;
    f32 nearest;

    collision_select_layer(0);
    count = collision_find_level_surfaces(queryX, queryZ);
    if (count == 0) {
        return 0;
    }
    selectedCount = 0;
    for (i = 0; i < count; i++) {
        tri = gSurfaceCandidates[i].tri;
        base = gSurfaceCandidates[i].base;
        for (j = 0; j < 3; j++) {
            vertex = (s16 *)((u32)base + (u32)(*tri)[j]);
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
    nearest = 10000.0f;
    for (k = 0; k < selectedCount; k++) {
        i = selected[k];
        distance = gSurfaceCandidates[i].height * 0.00390625f - referenceY;
        if (distance < 0.0f) {
            distance = -distance;
        }
        if (distance < nearest || best == -1) {
            nearest = distance;
            best = i;
        }
    }
    *heightOut = gSurfaceCandidates[best].height * 0.00390625f;
    return 1;
}
