#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_D4450.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_entry_families.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/game_D4450.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/game_D4450/func_150A6FA0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/game_D4450/func_150A70C0.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_D4450/func_150A71C8.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_D4450/func_150A7360.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_D4450/func_150A751C.s")
/* Semantic candidate only; the raw entry consumes live registers and tail-jumps. */
#pragma GLOBAL_ASM("asm/nonmatchings/game_D4450/func_150A76F0.s")
