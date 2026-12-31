#include "types.h"

/*
 * Reviewed source unit: src/game/collision/collision_box_and_triangle_tests.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_entry_families.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/collision/collision_box_and_triangle_tests.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/collision/collision_box_and_triangle_tests/collision_box_edge_outcode.s")
#pragma GLOBAL_ASM("asm/nonmatchings/collision/collision_box_and_triangle_tests/collision_box_corner_outcode.s")
#pragma GLOBAL_ASM("asm/nonmatchings/collision/collision_box_and_triangle_tests/collision_box_segment_outcode.s")
#pragma GLOBAL_ASM("asm/nonmatchings/collision/collision_box_and_triangle_tests/collision_triangle_rejects_point.s")
/* Semantic placeholder only; this registered range is embedded data, not a callable function. */
#pragma GLOBAL_ASM("asm/nonmatchings/collision/collision_box_and_triangle_tests/collision_store_triangle_plane.s")
#pragma GLOBAL_ASM("asm/nonmatchings/collision/collision_box_and_triangle_tests/collision_box_rejects_loaded_triangle.s")
#pragma GLOBAL_ASM("asm/nonmatchings/collision/collision_box_and_triangle_tests/collision_box_rejects_triangle_by_value.s")

/*
 * This unit's .rodata section, 0x8009F6E0-0x8009F6E4 plus end-of-object
 * padding to 0x8009F6F0: the constant the handwritten code loads with lwc1.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 * A constant stands in .rodata only as an array, so each is an array of one.
 *
 * The linked section is defined in src/game/collision/collision_box_and_triangle_tests.s. The definition below
 * is the same bytes; it is kept for the report's C-only data comparison.
 */
const f32 gCollisionTriangleBoundsMargin[1] = { 0.005f };
