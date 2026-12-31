#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/math/math_sin_cos.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_entry_families.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/math/math_sin_cos.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/math/math_sin_cos/math_cos.s")

#pragma GLOBAL_ASM("asm/nonmatchings/math/math_sin_cos/math_sin.s")

/*
 * This unit's .rodata section, 0x8009F710-0x8009F740: the
 * constants the handwritten code loads with lwc1.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 * A constant stands in .rodata only as an array, so each is an array of one.
 *
 * The linked section is defined in src/game/math/math_sin_cos.s. The definitions below
 * are the same bytes; they are kept for the report's C-only data comparison.
 */
const f32 gCosinePhaseShift[1] = { 1.5707964f };
const f32 gSineDirectCoeff9[1] = { 2.6057805e-06f };
const f32 gSineDirectCoeff7[1] = { -0.00019809602f };
const f32 gSineDirectCoeff5[1] = { 0.0083330665f };
const f32 gSineDirectCoeff3[1] = { -0.1666666f };
const f32 gSineReciprocalPi[1] = { 0.31830987f };
const f32 gSineReductionPi[1] = { 3.1415927f };
const f32 gSineReductionTail[1] = { 3.178651e-08f };
const f32 gSineReducedCoeff9[1] = { 2.6057805e-06f };
const f32 gSineReducedCoeff7[1] = { -0.00019809602f };
const f32 gSineReducedCoeff5[1] = { 0.0083330665f };
const f32 gSineReducedCoeff3[1] = { -0.1666666f };
