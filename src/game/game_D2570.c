#include "types.h"

/*
 * Reviewed source unit: src/game/game_D2570.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_entry_families.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/game_D2570.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

extern void func_150A5174(void);

#pragma GLOBAL_ASM("asm/nonmatchings/game_D2570/func_150A50C0.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_D2570/func_150A515C.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_D2570/func_150A5378.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_D2570/func_150A5708.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_D2570/func_150A5AB8.s")

/*
 * This unit's .rodata section, 0x8009F690-0x8009F694 plus end-of-object
 * padding to 0x8009F6A0: the constant the handwritten code loads with lwc1.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 * A constant stands in .rodata only as an array, so each is an array of one.
 *
 * The linked section is defined in src/game/game_D2570.s. The definition below
 * is the same bytes; it is kept for the report's C-only data comparison.
 */
const f32 D_8009F690[1] = { 0.1f };
