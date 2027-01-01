#include "types.h"

/*
 * Reviewed source unit: src/game/collision/collision_raycast.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_entry_families.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/collision/collision_raycast.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/collision/collision_raycast/collision_cast_ray.s")
#pragma GLOBAL_ASM("asm/nonmatchings/collision/collision_raycast/collision_ray_test_triangle.s")
