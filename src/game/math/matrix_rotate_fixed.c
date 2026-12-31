#include "types.h"

/*
 * Reviewed source unit: src/game/math/matrix_rotate_fixed.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/math/matrix_rotate_fixed.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/math/matrix_rotate_fixed/matrix_rotate_fixed.s")

/*
 * This unit's .rodata section, 0x8009F6B0-0x8009F6B4 plus end-of-object
 * padding to 0x8009F6C0: the constant the handwritten code loads with lwc1.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 * A constant stands in .rodata only as an array, so each is an array of one.
 *
 * The linked section is defined in src/game/math/matrix_rotate_fixed.s. The definition below
 * is the same bytes; it is kept for the report's C-only data comparison.
 */
const f32 gMatrixFixedRotationRadiansPerDegree[1] = { 0.017453292f };
