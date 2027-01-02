# Animation pose arrays and matrix helpers

[Names and their evidence](README.md)

These US names await review.

The [animation assembly](../../../src/game/animation/animation_joint_matrices.s) unpacks the pose
and builds the matrices in one call. Several entries share registers or a
stack frame. The names reflect paths within this call, including its
branch for a model without animation.

The state starts at `0x80088540`. The separate declarations in
[animation_joint_matrices.c](../../../src/game/animation/animation_joint_matrices.c) mirror the assembly
definitions for data comparisons. The names preserve those declarations
and the maintained assembly keeps its original labels. The
[actor update](../../../src/game/actors/actor_draw_and_pose.c) reads three of the words
after the call.

Each handler record has a callback followed by a word that selects
how to enter it. A nonzero value saves registers around the C call.
The zero path jumps straight to the callback. All five records in this
table use the saving path. There is no separate load of the table start
because the index is one-based.

Tests of the scaled rotation entry on 68 sets of inputs reproduced
row-vector X, Z and Y rotations with independent row scales within
0.000003. The last row and column retained their original contents.
The 513 consecutive floats beginning at `0x150A9C3C` agree with
`sin(i * π / 1024)` within 0.000001.

The zero word lies inside the 308-byte span of the last rotation
routine. Both sample addresses are interior labels in the complete
assembly unit. Neither starts a new function. This keeps both the
retained span and the unit's full 8,912 bytes in the native report.

## Building the joint matrices

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150A81A0` | `animation_copy_parent_matrix` | With no animation state, animation_build_matrices branches here before allocating a frame. Eight doubleword copies transfer the parent matrix and the caller's pointer advances 64 bytes. |
| `func_150A94DC` | `animation_finish_joint_matrices` | The main path enters this span after composing the root matrix. The joint loop composes the other matrices, invokes selected handlers and releases the caller's frame. |
| `D_80088540` | `gAnimationFirstMatrix` | The entry reads the caller's cursor and keeps the initial matrix address here. The joint loop indexes the output from that base. |
| `D_80088544` | `gAnimationMatrixCursorAddress` | The entry stores the address of the caller's cursor. Even the one-matrix copy writes its advanced destination through this pointer. |
| `D_80088548` | `gAnimationJointTable` | The fourth argument saved here identifies the joint records used when composing matrices. The actor passes gModelJoints indexed by model. |
| `D_80088584` | `gAnimationJointHandlers` | The joint loop indexes from 0x8008857C with eight times a one-based handler number. Entries 1 through 5 contain the five [joint callbacks](../../../src/game/actors/actor_look_targets.c) and a word selecting the register-saving call convention. |

## Unpacking and blending poses

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008854C` | `gAnimationUnpackedTranslations` | The pose reader saves the translation array for the pose just read or zero when there is no translation mask. |
| `D_80088550` | `gAnimationClipOffset` | The reader switches between current and previous animation fields by adding zero or four to the field address. |
| `D_80088554` | `gAnimationRootTravel1024` | The accumulated root displacement has ten extra fractional bits. The actor update divides it by 32768 when the clip travel is nonzero. The value can persist across calls. |
| `D_80088558` | `gAnimationClipTravel` | The total root displacement from the clip supplies the loop adjustment and speed calculation. The actor code scales this word by 1/32. |
| `D_8008855C` | `gAnimationFirstPoseTravel` | The two-pose path saves the first pose's accumulated travel here before reading the next one. |
| `D_80088560` | `gAnimationWrapTravel` | The interpolation path uses a full clip's travel at the wrap to stored frame zero and zero otherwise. |
| `D_80088564` | `gAnimationBlendStoredFrames` | The flag selects the path that unpacks two stored frames and interpolates them. |
| `D_80088568` | `gAnimationTranslationEnd` | Each unpacked translation advances the pointer by three halfwords. The next translation set starts where this one ends. |
| `D_8008856C` | `gAnimationUnpackedScales` | The reader saves the destination of the scale channels for the pose being unpacked. |
| `D_80088570` | `gAnimationPoseAngles` | The matrix pass uses the resulting three halfword angles per slot to index the quarter-turn sine table. |
| `D_80088574` | `gAnimationPoseScales` | The matrix pass reads the three scale values per slot. Zero and 0x4000 both represent a unit scale. |
| `D_80088578` | `gAnimationPoseTranslations` | The corresponding array supplies signed XYZ translations in sixteenths. |
| `D_8008857C` | `gAnimationFirstSlotYaw` | The last descriptor's flag 0x20 controls the first slot's Y angle. The actor stores the low half in modAngle. This same address anchors the one-based handler lookup. The no-animation branch skips the write. |
| `D_80088580` | `gAnimationStoredFrameWeight` | The reader writes the fraction in 1024ths between stored frames with flag 0x10. The interpolator uses this as the second pose's weight. |

## Angles, scales and transformed points

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150A9B0C` | `matrix_set_scaled_rotation` | [The transform helper](../../../src/game/math/matrix_transforms.c) supplies three angles followed by three scales. This entry rotates in X, Z, Y order and scales the three rows. It writes only the upper left three by three elements. |
| `D_8009F6D0` | `gMatrixScaledRotationRadiansPerDegree` | The scaled rotation multiplies each angle by this float before the sine and cosine calls. |
| `D_8009F6B0` | `gMatrixFixedRotationRadiansPerDegree` | The [fixed-point rotation](../../../src/game/math/matrix_rotate_fixed.s) loads its own copy of π/180. |
| `D_8009F6C0` | `gMatrixRotationRadiansPerDegree` | The [float rotation](../../../src/game/math/matrix_rotate.s) multiplies its degree inputs by the copy at this address. |
| `func_150A7A14` | `matrix_transform_point_finish_w` | [The four-component transform](../../../src/game/math/matrix_points_and_multiply.s) puts this address in $ra before entering matrix_transform_point. This continuation stores the fourth component and returns through $t9. |
| `func_150A7C10` | `matrix_scale_fixed` | The [scaling routine](../../../src/game/math/matrix_scale_fixed.s) writes the three scales and a final one on the diagonal. The signed integer halves and fractional halves occupy separate 32-byte blocks. |
| `D_150A9C3C` | `gAnimationSineZero` | The last word inside the scaled rotation span is zero. Both pose paths index the 513-entry table from this address. The first nonzero entry follows at the [code and data boundary](../boundaries/game/mapping/game_reconciled_text_data_tail_aa470.md). |
| `D_150A9C40` | `gAnimationSineTail` | The next 512 four-byte floats supply entries 1 through 512. The assembly indexes them from the preceding zero, with no separate instruction referring to the tail. The following format strings stay outside the array. |
