#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_D5650.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_entry_families.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/game_D5650.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 *
 * The object also holds the sine table and format strings at 0xA9C40:0xAA470
 * (D_150A9C40), after the last routine; they are defined only in the .s.
 * Ruling: docs/evidence/boundaries/game/mapping/game_reconciled_text_data_tail_aa470.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/game_D5650/func_150A81A0.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_D5650/animation_build_matrices.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_D5650/func_150A94DC.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_D5650/matrix_array_to_fixed.s")
f32 math_cos(f32);
f32 math_sin(f32);

#pragma GLOBAL_ASM("asm/nonmatchings/game_D5650/func_150A9B0C.s")

typedef struct GameD5650Handler {
    void (*handler)(void);
    s32 enabled;
} GameD5650Handler;

/*
 * This unit's .data from 0x80088540 (partial), 0x80088540-0x800885AC plus
 * end-of-object padding to 0x800885B0, in address order: seventeen state
 * words the handwritten functions load and store with lw/sw, then a handler
 * table. game_58F80 also reads D_80088554, D_80088558 and D_8008857C.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 * A constant stands in .rodata only as an array, so each is an array of one.
 *
 * The linked section is defined in src/game/game_D5650.s. The definitions below are
 * the same bytes; they are kept for the report's C-only data comparison.
 */
s32 D_80088540 = 0;
s64 **D_80088544 = NULL;
s32 D_80088548 = 0;
s32 D_8008854C = 0;
s32 D_80088550 = 0;
s32 D_80088554 = 0;
s32 D_80088558 = 0;
s32 D_8008855C = 0;
s32 D_80088560 = 0;
s32 D_80088564 = 0;
s32 D_80088568 = 0;
s32 D_8008856C = 0;
s32 D_80088570 = 0;
s32 D_80088574 = 0;
s32 D_80088578 = 0;
s32 D_8008857C = 0;
s32 D_80088580 = 0;
/* Unreferenced by native code: five game_64120 handlers, each enabled. */
GameD5650Handler D_80088584[] = {
    { actor_joint_look_at_target, 1 },
    { actor_joint_look_at_actor, 1 },
    { actor_joint_set_matrix_1_translation, 1 },
    { actor_joint_scale_model_22, 1 },
    { actor_joint_look_then_scale, 1 },
};

/*
 * This unit's .rodata section, 0x8009F6D0-0x8009F6D4 plus end-of-object
 * padding to 0x8009F6E0: the constant the handwritten code loads with lwc1.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 * A constant stands in .rodata only as an array, so each is an array of one.
 *
 * The linked section is defined in src/game/game_D5650.s. The definition below
 * is the same bytes; it is kept for the report's C-only data comparison.
 */
const f32 D_8009F6D0[1] = { 0.017453292f };
