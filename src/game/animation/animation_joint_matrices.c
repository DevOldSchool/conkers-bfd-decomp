#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/animation/animation_joint_matrices.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_entry_families.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/animation/animation_joint_matrices.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 *
 * The object also holds the sine table and format strings at 0xA9C40:0xAA470
 * (gAnimationSineTail), after the last routine; they are defined only in the .s.
 * Ruling: docs/evidence/boundaries/game/mapping/game_reconciled_text_data_tail_aa470.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/animation/animation_joint_matrices/animation_copy_parent_matrix.s")
#pragma GLOBAL_ASM("asm/nonmatchings/animation/animation_joint_matrices/animation_build_matrices.s")
#pragma GLOBAL_ASM("asm/nonmatchings/animation/animation_joint_matrices/animation_finish_joint_matrices.s")
#pragma GLOBAL_ASM("asm/nonmatchings/animation/animation_joint_matrices/matrix_array_to_fixed.s")
f32 math_cos(f32);
f32 math_sin(f32);

#pragma GLOBAL_ASM("asm/nonmatchings/animation/animation_joint_matrices/matrix_set_scaled_rotation.s")

typedef struct AnimationJointHandler {
    void (*handler)(void);
    s32 saveRegisters;
} AnimationJointHandler;

/*
 * This unit's .data from 0x80088540 (partial), 0x80088540-0x800885AC plus
 * end-of-object padding to 0x800885B0, in address order: seventeen state
 * words the handwritten functions load and store with lw/sw, then a handler
 * table. actor_draw_and_pose also reads gAnimationRootTravel1024, gAnimationClipTravel and gAnimationFirstSlotYaw.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 * A constant stands in .rodata only as an array, so each is an array of one.
 *
 * The linked section is defined in src/game/animation/animation_joint_matrices.s. The definitions below are
 * the same bytes; they are kept for the report's C-only data comparison.
 */
s32 gAnimationFirstMatrix = 0;
s64 **gAnimationMatrixCursorAddress = NULL;
s32 gAnimationJointTable = 0;
s32 gAnimationUnpackedTranslations = 0;
s32 gAnimationClipOffset = 0;
s32 gAnimationRootTravel1024 = 0;
s32 gAnimationClipTravel = 0;
s32 gAnimationFirstPoseTravel = 0;
s32 gAnimationWrapTravel = 0;
s32 gAnimationBlendStoredFrames = 0;
s32 gAnimationTranslationEnd = 0;
s32 gAnimationUnpackedScales = 0;
s32 gAnimationPoseAngles = 0;
s32 gAnimationPoseScales = 0;
s32 gAnimationPoseTranslations = 0;
s32 gAnimationFirstSlotYaw = 0;
s32 gAnimationStoredFrameWeight = 0;
/* The handler number indexes from gAnimationFirstSlotYaw. The joint loop saves registers for all five calls. */
AnimationJointHandler gAnimationJointHandlers[] = {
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
 * The linked section is defined in src/game/animation/animation_joint_matrices.s. The definition below
 * is the same bytes; it is kept for the report's C-only data comparison.
 */
const f32 gMatrixScaledRotationRadiansPerDegree[1] = { 0.017453292f };
