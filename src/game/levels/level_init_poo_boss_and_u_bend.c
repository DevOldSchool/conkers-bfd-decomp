#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_init_poo_boss_and_u_bend.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_next_compact_units.md
 */

void texture_scroll_add(Gfx *, s32, s32, s32, s32, s32, s32, s32);

void level_w1_poo_boss_init(void) {
    texture_scroll_add(gLevelDisplayLists[0], gSharedTextureIds[20], 0, -1, 0, 0, 0, -6);
    texture_scroll_add(gLevelSecondaryDisplayList, gSharedTextureIds[20], 0, -1, 0, 1, 0, -6);
    texture_scroll_add(gLevelDisplayLists[0], gSharedTextureIds[21], 0, -1, 0, 0, 0, -3);
    texture_scroll_add(gLevelSecondaryDisplayList, gSharedTextureIds[21], 0, -1, 0, 1, 0, -3);
    timer_callback_object_create(0x12C, -1, 0x3B, -1, 0, 0, 0, 0xFF, 1);
}
/* Call context: vertex_effect_create: unique active project prototype */
void vertex_effect_create(u8, u8, s16, s16, s16, f32, u16, f32, s8, s8, u8, u8, u8, u8, u8, u8);

void level_w1_u_bend_init(void) {
    vertex_effect_create(0, 0xFF, -0xD95, -0x3C3, 0x2AC, 0.0f, 0x3A98, 15.0f, -0x6A, 0x1E, 0x7F, 0x7F, 0x7F, 0x7F,
                         0x7F, 0x7F);
    vertex_effect_create(4, 0xFE, 0x964, -0x3E0, 0x30B, 0.0f, 0x7D0, 15.0f, -0x6A, 0x1E, 0x7F, 0x7F, 0x7F, 0x7F,
                         0x7F, 0x7F);
}
