#include "types.h"

/*
 * Reviewed source unit: src/game/collision/actor_triangle_push_and_ledge.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_entry_families.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/collision/actor_triangle_push_and_ledge.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/collision/actor_triangle_push_and_ledge/actor_push_out_of_triangles.s")
#pragma GLOBAL_ASM("asm/nonmatchings/collision/actor_triangle_push_and_ledge/actor_find_ledge.s")
s32 ledge_restore_search_frame(void);

#pragma GLOBAL_ASM("asm/nonmatchings/collision/actor_triangle_push_and_ledge/actor_finish_ledge_search.s")

/*
 * This unit's .rodata section, 0x8009F6F0-0x8009F704 plus end-of-object
 * padding to 0x8009F710: the constants the handwritten code loads with lwc1.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 * A constant stands in .rodata only as an array, so each is an array of one.
 *
 * The linked section is defined in src/game/collision/actor_triangle_push_and_ledge.s. The definitions below
 * are the same bytes; they are kept for the report's C-only data comparison.
 */
const f32 gLedgeAngleAndNormalLimits[2] = { 0.017453292f, 0.9f };
const f32 gLedgeVerticalSlope[1] = { 90000.0f };
const f32 gLedgeHangDistanceSquared[1] = { 441.0f };
const f32 gLedgeRadiansToDegrees[1] = { 57.29578f };
