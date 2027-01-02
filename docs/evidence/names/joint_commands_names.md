# Actor joint commands and the chain at joints 24 through 27

[Names and their evidence](README.md)

These US names await review.

The [actor matrix builder](../../../src/game/actors/actor_draw_and_pose.c) creates
a local array of 21 commands and passes it to animation_build_matrices.
The US loop at 0x150A8EC0 stops at 0x1000. For codes below 0x800 it
adds the signed second halfword to the halfword at the given byte offset,
then advances four bytes. The writers here use six bytes per joint.
The [pose update](../../../src/game/animation/actor_joint_adjustments.c) also adjusts some
matrices after construction.

## Joint command writers

The [case table](../../../src/game/animation/actor_joint_commands.c) identifies the
individual models. The [model command helper](../../../src/game/animation/model_joint_offsets.c)
scales the two states separately. Offset 0x12, for example, is
the first component of joint 3.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15033FE0` | `actor_build_joint_commands` | Dispatches on player state or model ID, appends commands for two model-specified joints and writes 0x1000 at the returned cursor. A missing matrix array gets the terminator alone. |
| `func_150341BC` | `player_append_joint_commands` | Writes the scaled tilt, then pitch and negated yaw offsets if present. The yaw source is the extension at gDebugActorIndex. |
| `func_15034340` | `model_98_append_aim_pitch` | Case 0x98 appends opcode 6 with aimPitch times 200 unless pitch is zero. |
| `func_150343B0` | `model_append_aim_pitch` | The same operation for models 0x5A, 0x74, 0x7A and 0x8D. This is a separate function. |
| `func_15034420` | `model_8a_append_split_angle` | Case 0x8A splits one signed angle between offsets 0 and 0x18. The first part is the angle shifted right four. |
| `func_150344A0` | `model_append_paired_angles` | Models 0x28 and 0x77 supply two signed halfwords. Appends scaled angles at 0x12 and 0x0E with the second sign reversed. |
| `func_150D8590` | `model_2b_append_zero_angle` | Case 0x2B appends a zero at 0x42 and returns the next command. |
| `func_150B58F0` | `model_4b_append_facing_angle` | Case 0x4B copies the actor's facing angle to offset 0x1A except in cutscene state 1. |
| `func_150BE438` | `model_21_append_joint_angles` | Case 0x21 appends two values at offsets 0x68 and 0x0E from the actor fields at 0x2E8 and 0x2E4. |
| `func_15034860` | `actor_append_model_joint_angles` | Takes the first two model data bytes as joint indices. A value of 0xFF skips that part. Advances two independent angle states and returns the cursor. |
| `D_800C3EF0` | `gModelFirstJointAngle` | Saved first angle from the model command helper even when model 0x70 skips the first command pair. Used to shift two matrices for that model. |

## Matrix adjustments

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150345E4` | `actor_adjust_joint_matrices` | Runs after the matrix array exists. Selects the chain by actor state, then dispatches model-specific adjustments including 4, 0x60, 0x70 and 0x7B. |
| `func_15034EB4` | `actor_offset_joint_heights` | Subtracts a signed offset scaled by xz_scale from the Y translation of one or two joints. Model 0x70 selects 10 and 11. |
| `func_15036310` | `actor_face_joint_to_camera` | Rebuilds a joint basis from the direction to the camera and the up vector. The last argument can rotate the horizontal direction. Model 4 selects 9 and 4 in single player. |

## Pose suppression and chain state

[The actor update](../../../src/game/actors/actor_movement_combat_and_animation.c) runs the two
checks together. [Look suppression](actor_pose_names.md) owns
bit 2. The [chain code](../../../src/game/animation/actor_joint_chains.c) uses
the two lower bits. Its camera view agrees with movementMode,
position, pitch and offsets in [Camera](../../../include/types.h).

The US model switch leaves the actor index in a0 when it calls
the chain update. The C declaration at that call has no arguments.
The names preserve both existing signatures.
Animation 233 appears in both arrays. The three-entry search
comes first and returns immediately, so the pose check sets
mask 2 for that animation.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150627D4` | `actor_update_pose_flags` | Clears the byte at 0x2FB before checking both the joint chain and look suppression. |
| `D_800CC5CB` | `gFirstActorPoseFlags` | gActors plus 0x2FB. The chain test steps by the actor stride of 0x32C to reach each flag byte. |
| `func_1503B840` | `actor_check_chain_suppression` | For interaction state 1 checks the three immediate animations first, then the 90 blend candidates. Sets bit 1 or bit 0 respectively. |
| `func_1503B95C` | `actor_chain_is_enabled` | Bit 1 clears the remaining blend ticks and returns zero. Bit 0 alone returns zero without clearing the counter. |
| `D_80098830` | `gChainImmediateAnimations` | Three animation IDs that suppress chain motion immediately. |
| `D_8009877C` | `gChainBlendAnimations` | Ninety animation entries that allow the existing blend counter to run down. |
| `func_15004F10` | `actor_reset_joint_chains` | Sets the low four bits of the reset mask. |
| `D_800C4000` | `gJointChainResetMask` | A missing matrix array sets the corresponding actor bit. The next update with matrices clears it and resets the motion. |
| `func_1503453C` | `actor_update_chain_for_model` | Checks the model ID and calls the joint chain update for 0 through 4, 0x80 and 0xB0. |
| `func_1503B7C0` | `actor_alloc_joint_chain` | Allocates and clears 0x50 bytes. Stores the pointer at extension offset 0x11C and sets the phase step and initial delay. |
| `func_1503B9BC` | `actor_update_joint_chain` | Tracks five points from joint 24. Adjusts for speed, the camera, grounded motion and the reset flags, then updates four segments. |
| `func_1503CB98` | `actor_apply_joint_chain` | Builds the matrices for 24 through 27 from successive points. Mode 2 interpolates toward the original pose. Other modes restore the 30-tick blend counter. |

## Chain motion

The [control record](../../../src/game/cutscenes/cutscene_events.c) can change
the lift percentage. The walk branch can replace the scaled
amount and the shotgun camera test can zero it. The joint numbers
and transform dependencies identify the chain without assuming
which body part it represents for every model.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800C4008` | `gJointChainAnchor` | Starts with the translation of the first model matrix. Used as the predecessor of point zero, with an alternate position for certain animations. |
| `D_800986F0` | `gJointChainLengths` | Four segment lengths for the default branch. The code scales each X and Z displacement by xz_scale, Y by y_scale. |
| `D_80098700` | `gJointChainAltLengths` | Four different lengths selected for 0x80 and 0xB0. |
| `D_80098710` | `gJointChainXZResponse` | Scales the X and Z corrections for each segment when no reset is in progress. |
| `D_80098720` | `gJointChainYResponse` | The corresponding multipliers for the vertical corrections. |
| `D_80098730` | `gJointChainBendThresholds` | Four values of 45 degrees. Above the selected angle the solver makes an extra correction toward the goal. |
| `D_80098740` | `gJointChainGroundLift` | Default coefficients for the five Y offsets near the ground. |
| `D_80098754` | `gJointChainWalkLift` | Animations 0x1B and 0x18B clear the five existing vertical offsets and choose this table with amount 60 on the default models. |
| `D_80098768` | `gJointChainAltGroundLift` | Grounded models 0x80 and 0xB0 choose these five coefficients before the walking test. |
| `D_800C3C9D` | `gCutsceneChainLiftPercent` | Initialized to 100, capped at 100 by the control record and applied to the ground lift amount in cutscene state 1 before the table selection. |
