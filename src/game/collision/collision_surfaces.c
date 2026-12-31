#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/collision/collision_surfaces.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_entry_families.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/collision/collision_surfaces.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/collision/collision_surfaces/collision_find_level_surfaces.s")
#pragma GLOBAL_ASM("asm/nonmatchings/collision/collision_surfaces/collision_triangle_height.s")
#pragma GLOBAL_ASM("asm/nonmatchings/collision/collision_surfaces/collision_find_placed_object_surfaces.s")
#pragma GLOBAL_ASM("asm/nonmatchings/collision/collision_surfaces/placed_object_build_vertices.s")
#pragma GLOBAL_ASM("asm/nonmatchings/collision/collision_surfaces/actor_build_vertices.s")
s32 collision_check_triangle_bounds(u8 *, u8 *);

#pragma GLOBAL_ASM("asm/nonmatchings/collision/collision_surfaces/collision_find_actor_surfaces.s")

/*
 * This unit's .rodata section, 0x8009F680-0x8009F684 plus end-of-object
 * padding to 0x8009F690: the constant the handwritten code loads with lwc1.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 * A constant stands in .rodata only as an array, so each is an array of one.
 *
 * The linked section is defined in src/game/collision/collision_surfaces.s. The definition below
 * is the same bytes; it is kept for the report's C-only data comparison.
 */
const f32 gPlacedObjectRadiansPerDegree[1] = { 0.017453292f };
