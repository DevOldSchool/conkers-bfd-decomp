#include "types.h"

/*
 * Reviewed source unit: src/game/math/matrix_identity.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is recorded as original assembly, likely rather than proven.
 * The integrated GAME image and the objdiff candidate assemble the maintained src/game/math/matrix_identity.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/math/matrix_identity/matrix_identity.s")
