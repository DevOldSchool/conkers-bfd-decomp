#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_D5500.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/game_D5500.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

f32 func_150AD780(f32);
f32 func_150AD78C(f32);

#pragma GLOBAL_ASM("asm/nonmatchings/game_D5500/func_150A8050.s")

/*
 * This unit's .rodata section, 0x8009F6C0-0x8009F6C4 plus end-of-object
 * padding to 0x8009F6D0: the constant the handwritten code loads with lwc1.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 * A constant stands in .rodata only as an array, so each is an array of one.
 *
 * The linked section is defined in src/game/game_D5500.s. The definition below
 * is the same bytes; it is kept for the report's C-only data comparison.
 */
const f32 D_8009F6C0[1] = { 0.017453292f };
