#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_3E460.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

void *memory_alloc(s32, s32, s32, s32);
void collision_select_layer(s32);
s32 spatial_tree_find_leaf(s32, s32);
s32 texture_scroll_add(Gfx *, s32, s32, s32, s32, s32, s32, s32);

void level_w3_haunted_house_init(void) {
    D_800BE4F0 = memory_alloc(0x10, 1, 0, 0);
    D_800BE4F0[0] = (void *)texture_scroll_add(gLevelSecondaryDisplayList, D_80090310, 1, -1, 0, 1, 0, 0);
    D_800BE4F0[1] = (void *)texture_scroll_add(gLevelDisplayLists[0], D_80090314, 0, -1, 0, 0, 0, 0);
    D_800BE4F0[2] = texture_scroll_add_to_object(placed_object_find_by_id(0xFA), D_80090310, 1, -1, 0, 0, 0);
    D_800BE4F0[3] = texture_scroll_add_to_object(placed_object_find_by_id(0xF9), D_80090310, 1, -1, 0, 0, 0);
    collision_select_layer(0);
    D_800D9A40 = (s16 *)spatial_tree_find_leaf(0x1500, 0x700);
}
