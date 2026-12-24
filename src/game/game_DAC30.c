#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_DAC30.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_entry_families.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/game_DAC30.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/game_DAC30/func_150AD780.s")

#pragma GLOBAL_ASM("asm/nonmatchings/game_DAC30/func_150AD78C.s")

/*
 * This unit's .rodata section, 0x8009F710-0x8009F740: the
 * constants the handwritten code loads with lwc1.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 * A constant stands in .rodata only as an array, so each is an array of one.
 *
 * The linked section is defined in src/game/game_DAC30.s. The definitions below
 * are the same bytes; they are kept for the report's C-only data comparison.
 */
const f32 D_8009F710[1] = { 1.5707964f };
const f32 D_8009F714[1] = { 2.6057805e-06f };
const f32 D_8009F718[1] = { -0.00019809602f };
const f32 D_8009F71C[1] = { 0.0083330665f };
const f32 D_8009F720[1] = { -0.1666666f };
const f32 D_8009F724[1] = { 0.31830987f };
const f32 D_8009F728[1] = { 3.1415927f };
const f32 D_8009F72C[1] = { 3.178651e-08f };
const f32 D_8009F730[1] = { 2.6057805e-06f };
const f32 D_8009F734[1] = { -0.00019809602f };
const f32 D_8009F738[1] = { 0.0083330665f };
const f32 D_8009F73C[1] = { -0.1666666f };
