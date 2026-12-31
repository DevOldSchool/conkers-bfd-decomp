#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/math/random_and_approximate_length.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_final_compact_units.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/math/random_and_approximate_length.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/math/random_and_approximate_length/math_approximate_length.s")
#pragma GLOBAL_ASM("asm/nonmatchings/math/random_and_approximate_length/random_u32.s")

#pragma GLOBAL_ASM("asm/nonmatchings/math/random_and_approximate_length/random_fraction.s")

#pragma GLOBAL_ASM("asm/nonmatchings/math/random_and_approximate_length/random_set_seed.s")

/*
 * This unit's .data section, 0x800885B0-0x800885B8 plus end-of-object padding
 * to 0x800885C0: the 64-bit random seed math_approximate_length-random_set_seed load and
 * store with ld/sd.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 * A constant stands in .rodata only as an array, so each is an array of one.
 *
 * The linked section is defined in src/game/math/random_and_approximate_length.s. The definitions below are
 * the same bytes; they are kept for the report's C-only data comparison.
 */
s64 gRandomState = 0xAB8D9F7781280783LL;

/*
 * This unit's .rodata section, 0x8009F740-0x8009F744 plus end-of-object
 * padding to 0x8009F750: the constant the handwritten code loads with lwc1.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 * A constant stands in .rodata only as an array, so each is an array of one.
 *
 * The linked section is defined in src/game/math/random_and_approximate_length.s. The definition below
 * is the same bytes; it is kept for the report's C-only data comparison.
 */
const f32 gRandomFractionScale[1] = { 1.5259022e-05f };
