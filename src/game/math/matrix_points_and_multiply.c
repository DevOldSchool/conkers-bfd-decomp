#include "types.h"

/*
 * Reviewed source unit: src/game/math/matrix_points_and_multiply.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_entry_families.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/math/matrix_points_and_multiply.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/math/matrix_points_and_multiply/matrix_transform_point.s")
#pragma GLOBAL_ASM("asm/nonmatchings/math/matrix_points_and_multiply/matrix_transform_point_w.s")
#pragma GLOBAL_ASM("asm/nonmatchings/math/matrix_points_and_multiply/matrix_transform_point_finish_w.s")
#pragma GLOBAL_ASM("asm/nonmatchings/math/matrix_points_and_multiply/matrix_multiply.s")
