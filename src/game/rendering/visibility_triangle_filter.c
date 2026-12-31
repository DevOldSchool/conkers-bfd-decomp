#include "types.h"

/*
 * Reviewed source unit: src/game/rendering/visibility_triangle_filter.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_entry_families.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/rendering/visibility_triangle_filter.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

extern void func_150A5174(void);

#pragma GLOBAL_ASM("asm/nonmatchings/rendering/visibility_triangle_filter/visibility_filter_tri1_commands.s")
#pragma GLOBAL_ASM("asm/nonmatchings/rendering/visibility_triangle_filter/visibility_copy_side_tested_triangles.s")
#pragma GLOBAL_ASM("asm/nonmatchings/rendering/visibility_triangle_filter/visibility_filter_level_list.s")
#pragma GLOBAL_ASM("asm/nonmatchings/rendering/visibility_triangle_filter/visibility_copy_marked_triangles.s")
#pragma GLOBAL_ASM("asm/nonmatchings/rendering/visibility_triangle_filter/visibility_point_outcode.s")

/*
 * This unit's .rodata section, 0x8009F690-0x8009F694 plus end-of-object
 * padding to 0x8009F6A0: the constant the handwritten code loads with lwc1.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 * A constant stands in .rodata only as an array, so each is an array of one.
 *
 * The linked section is defined in src/game/rendering/visibility_triangle_filter.s. The definition below
 * is the same bytes; it is kept for the report's C-only data comparison.
 */
const f32 gVisibilityUnusedCopyPassValue[1] = { 0.1f };
