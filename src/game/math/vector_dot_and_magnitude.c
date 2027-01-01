#include "types.h"

/*
 * Reviewed source unit: src/game/math/vector_dot_and_magnitude.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is recorded as original assembly, likely rather than proven.
 * The integrated GAME image and the objdiff candidate assemble the maintained src/game/math/vector_dot_and_magnitude.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/math/vector_dot_and_magnitude/vector_dot.s")
#pragma GLOBAL_ASM("asm/nonmatchings/math/vector_dot_and_magnitude/vector_magnitude.s")
