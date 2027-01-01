#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/rendering/visibility_row_index.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/rendering/visibility_row_index.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

void *memory_alloc(s32, s32, s32, s32);
void visibility_build_decode_tree(void);

#pragma GLOBAL_ASM("asm/nonmatchings/rendering/visibility_row_index/visibility_index_rows.s")
#pragma GLOBAL_ASM("asm/nonmatchings/rendering/visibility_row_index/visibility_build_decode_tree.s")
