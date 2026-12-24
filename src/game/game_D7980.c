#include "types.h"

/*
 * Reviewed source unit: src/game/game_D7980.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_entry_families.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/game_D7980.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/game_D7980/func_150AA4D0.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_D7980/func_150AA5A8.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_D7980/func_150AA644.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_D7980/func_150AA814.s")
/* Semantic placeholder only; this registered range is embedded data, not a callable function. */
#pragma GLOBAL_ASM("asm/nonmatchings/game_D7980/func_150AA9A0.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_D7980/func_150AAA20.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_D7980/func_150AAD98.s")

/*
 * This unit's .rodata section, 0x8009F6E0-0x8009F6E4 plus end-of-object
 * padding to 0x8009F6F0: the constant the handwritten code loads with lwc1.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 * A constant stands in .rodata only as an array, so each is an array of one.
 *
 * The linked section is defined in src/game/game_D7980.s. The definition below
 * is the same bytes; it is kept for the report's C-only data comparison.
 */
const f32 D_8009F6E0[1] = { 0.005f };
