#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_D0F20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_entry_families.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/game_D0F20.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/game_D0F20/func_150A3A70.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_D0F20/func_150A3FC4.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_D0F20/func_150A43E0.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_D0F20/func_150A44F0.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_D0F20/func_150A4B04.s")
s32 func_150A3BAC(u8 *, u8 *);

#pragma GLOBAL_ASM("asm/nonmatchings/game_D0F20/func_150A4FA0.s")

/*
 * This unit's .rodata section, 0x8009F680-0x8009F684 plus end-of-object
 * padding to 0x8009F690: the constant the handwritten code loads with lwc1.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 * A constant stands in .rodata only as an array, so each is an array of one.
 *
 * The linked section is defined in src/game/game_D0F20.s. The definition below
 * is the same bytes; it is kept for the report's C-only data comparison.
 */
const f32 D_8009F680[1] = { 0.017453292f };
