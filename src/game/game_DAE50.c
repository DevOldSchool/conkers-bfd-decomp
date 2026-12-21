#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_DAE50.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_final_compact_units.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150AD9A0
 * - func_150ADA20
 * - func_150ADA68
 * - func_150ADACC
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern s64 D_800885B0;

#pragma GLOBAL_ASM("asm/nonmatchings/game_DAE50/func_150AD9A0.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_DAE50/func_150ADA20.s")
extern f32 D_8009F740;

#pragma GLOBAL_ASM("asm/nonmatchings/game_DAE50/func_150ADA68.s")

#pragma GLOBAL_ASM("asm/nonmatchings/game_DAE50/func_150ADACC.s")

/*
 * This unit's .data section, 0x800885B0-0x800885B8 plus end-of-object padding
 * to 0x800885C0: the 64-bit random seed func_150AD9A0-func_150ADACC load and
 * store with ld/sd.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s64 D_800885B0 = 0xAB8D9F7781280783LL;
