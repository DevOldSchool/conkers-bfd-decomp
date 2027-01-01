#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_init_haunted_house.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

void *memory_alloc(s32, s32, s32, s32);
void collision_select_layer(s32);
s32 spatial_tree_find_leaf(s32, s32);
s32 texture_scroll_add(Gfx *, s32, s32, s32, s32, s32, s32, s32);

void level_w3_haunted_house_init(void) {
    gHauntedHouseScrollHandles = memory_alloc(0x10, 1, 0, 0);
    gHauntedHouseScrollHandles[0] = (void *)texture_scroll_add(gLevelSecondaryDisplayList,
                                     gHauntedHouseObjectScrollTexture, 1, -1, 0, 1, 0, 0);
    gHauntedHouseScrollHandles[1] = (void *)texture_scroll_add(gLevelDisplayLists[0],
                                     gHauntedHouseMainScrollTexture, 0, -1, 0, 0, 0, 0);
    gHauntedHouseScrollHandles[2] = texture_scroll_add_to_object(placed_object_find_by_id(0xFA),
        gHauntedHouseObjectScrollTexture, 1, -1, 0, 0, 0);
    gHauntedHouseScrollHandles[3] = texture_scroll_add_to_object(placed_object_find_by_id(0xF9),
        gHauntedHouseObjectScrollTexture, 1, -1, 0, 0, 0);
    collision_select_layer(0);
    gHauntedHouseLeafViewMask = (s16 *)spatial_tree_find_leaf(0x1500, 0x700);
}
