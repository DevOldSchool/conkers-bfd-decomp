#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/screen/grayscale_from_green.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/effects/screen/grayscale_from_green.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/effects/screen/grayscale_from_green/colour_copy_green_to_rgb.s")

/*
 * This unit's .rodata section, 0x8009F8D0-0x8009F8E0: the
 * constants the handwritten code loads with ld.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 * A constant stands in .rodata only as an array, so each is an array of one.
 *
 * The linked section is defined in src/game/effects/screen/grayscale_from_green.s. The definitions below
 * are the same bytes; they are kept for the report's C-only data comparison.
 */
const u64 gColourGreenMask[1] = { 0x07C007C007C007C0ULL };
const u64 gColourGreenAlphaMask[1] = { 0x07C107C107C107C1ULL };
