# Actor poses, look targets and model lifetime

[Names and their evidence](README.md) · [Model attachments](model_attachment_names.md) · [Cutscenes](cutscene_text_names.md)

These US names await review. The [draw preparation](../../../src/game/actors/actor_draw_and_pose.c)
orders actors by parent depth before updating riders and saving the
matrices they use next frame. The [look routines](../../../src/game/actors/actor_look_targets.c)
work on those joint transforms before fixed-point conversion.

## How to follow a look target

1. The three per-actor slots start with yaw and pitch set to −99999.
   The first joint can receive a cutscene look. The normal target
   search considers the camera, mode, nearby actors and scene targets.
   Mode 3 stops the search without supplying a point. So can mode 2
   when a draw-type 4 actor is over 250 units from the scripted point
   in the horizontal plane.
2. The candidate test measures yaw in a joint basis. The limits and
   margins are in degrees. Outside the yaw margin the clamp restores
   both prior angles. Outside just the pitch margin it restores pitch.
   The default row also checks the actor’s camera. The turn-rate rows
   determine how quickly the angles approach the target.
3. The group table uses one-based numbers and reserves zero for no
   group. The list names below use the zero-based array index. For type
   `0x34`, group 13 compares only ten of eleven stored values. The last
   value, 2, lies outside the loop. The arrays retain their full extents.
4. A match sets mask `0x04` at actor offset `0x2FB`. The joint update
   checks the mask when no cutscene look was found. The tile update
   reads it separately. Other checks, including health, can set the
   same mask. An animation match alone cannot predict the final pose.

## Look targets and joint motion

The [actor definition](../../../include/types.h) identifies the look state
at offset `0x324` and the camera at `0x318`. Camera access via
`gActorCameraField` has actor stride `0x32C`. The
[reviewed global](../../../config/game/us-defined-globals.json) for the
three target coordinates keeps its unit, size and address.
The [loader](../../../src/game/levels/target_points.c) allocates the level points
from 24-byte records. [Removing a point](../../../src/game/levels/target_point_removal.c)
can leave a hole in the array. Only removed entries at the end reduce
the count.
The five joint callbacks in the [dispatch table](../../../src/game/animation/animation_joint_matrices.c)
keep their address names. Only the callees and data they use are named
here.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15036C70` | `actor_init_look_state` | Allocates and zeroes the actor’s block at offset 0x324. Marks all three yaw and pitch pairs unset with −99999. |
| `func_15037698` | `actor_look_accept_target` | Transforms the direction to a candidate into the selected joint basis. Writes the point if yaw is strictly inside the range. A bypass flag copies it directly. |
| `func_15037880` | `actor_look_apply_override` | Reads the low three mode bits. Modes 1 and 2 select the camera and script point. Mode 3 consumes the search without writing a point. |
| `func_150379DC` | `actor_look_select_target` | Tries a camera lock, mode override and specific targets, then considers actors, level points and effects for the current owner. |
| `func_150380C0` | `actor_look_find_candidate` | Scans other actors by squared distance and joint angle. A preferred model type can override the distance comparison. On failure writes the unset point. |
| `func_15038468` | `actor_look_direction_angles` | Four axis choices feed math_atan2. Returns yaw and pitch in degrees and folds angles over 180 back by 360. |
| `func_15038620` | `actor_look_update_joint` | Reads the cutscene look if present, otherwise turns toward the selected point. Uses per-slot angles, speed and rate limits to update the joint matrices. |
| `func_15039A54` | `actor_look_get_limits` | Returns the row at the second argument. The actor index is unused. |
| `func_15039A78` | `actor_look_clamp_default` | Applies row 0. The camera pointer and movement mode determine whether to use the margins as well as the limits. |
| `func_15039CC8` | `actor_look_check_suppression` | Sets mask 0x04 at offset 0x2FB for an animation in the selected list or for certain actor states. The joint and tile updates test that bit. |
| `func_15039ED0` | `actor_look_clamp_angles` | Routes row 0 through the camera check. Other rows compare the margins before clamping yaw and pitch. |
| `func_1503A08C` | `actor_update_model_box_points` | Transforms the model’s box dimensions using its selected joint. Without matrices it estimates points from the actor position and height. The target search reads the resulting coordinates. |
| `func_1503A830` | `actor_update_look_tile_offsets` | Converts look or cutscene angles into two sets of tile offsets. Also applies motion offsets when the actor has tile motion enabled. |
| `func_1503B708` | `actor_look_select_actor_target` | Resets both points to the sentinel. If the mode supplies no override, runs the actor candidate search directly. |
| `func_1503DDD0` | `target_point_remove` | Marks an entry with flag 2 and shrinks the count only while the trailing points carry that flag. |
| `D_800C6654` | `gTargetPointCount` | Set by target_points_load. The look selector wraps the starting index against this count and skips flagged points. |
| `D_800C3FD0` | `gActorLookForwardPoint` | Set to the joint position plus 100 times the computed direction. Used as the starting point for the tile update. |
| `D_800C3FDC` | `gActorLookAnglesReady` | Signals that the tile update can read the saved angles directly. Cleared by that update when consumed. |
| `D_800C3FE0` | `gActorLookYaw` | Saved yaw passed from the joint update to the tile offset calculation. |
| `D_800C3FE4` | `gActorLookPitch` | Saved pitch passed with yaw. |
| `D_800C3FE8` | `gActorLookTarget` | Three coordinates written by the target selectors and read by the joint and tile updates. The unit defines this 12-byte block. |
| `D_800C3FF4` | `gActorLookScriptPoint` | Command 0x77 in event_actor.c writes three halfwords. Look mode 2 converts each to a float. |
| `D_800C3FFA` | `gActorLookSlot` | Reset before building actor matrices, advanced by joint callbacks and used to index the motion joint table. |
| `D_800CC5E8` | `gActorCameraField` | Existing alias at gActors plus 0x318. The default clamp advances 0x32C bytes per actor to read its camera. |
| `D_80084404` | `gActorLookMotionJoints` | The motion callback adds the selected byte to the actor’s joint matrix pointer. |

## Animation lists and turn limits

The [table extents](../data-layout/game_rodata_tables.md) and
[pointer order](../data-layout/game_unit_data.md) agree with the loads
in `actor_look_check_suppression`. Model types are given numerically.
The table does not identify a character or explain each exclusion.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80097E7C` | `gActorLookGroupsByType` | 187 entries indexed by model type. Zero skips the check. Other values select the group after subtracting one. |
| `D_80084380` | `gActorLookAnimationLists` | Pointers to the 24 lists of animation IDs. The group index selects both the pointer and the number of comparisons. |
| `D_80098050` | `gActorLookAnimationCounts` | The 24 loop bounds used by the suppression check. |
| `D_80098068` | `gActorLookLimits` | Thirteen rows with maximum and minimum yaw and pitch, then one margin for each angle. |
| `D_800981A0` | `gActorLookTurnRates` | Eleven rows of blend factors and step limits, with separate values for yaw and pitch. |
| `D_80097F8C` | `gActorLookAnimationsGroup0` | Group 0 scans 6 IDs. Selected by `0x0C`. |
| `D_80097F98` | `gActorLookAnimationsGroup1` | Group 1 scans 3 IDs. Selected by `0x0B`, `0x22`, `0xB2`. |
| `D_80097FA0` | `gActorLookAnimationsGroup2` | Group 2 scans 4 IDs. Selected by `0x16`. |
| `D_80097FA8` | `gActorLookAnimationsGroup3` | Group 3 scans 6 IDs. Selected by `0x36`. |
| `D_80097FB4` | `gActorLookAnimationsGroup4` | Group 4 scans 24 IDs. Selected by `0x53`, `0xA5`. |
| `D_80097FE4` | `gActorLookAnimationsGroup5` | Group 5 scans 4 IDs. Selected by `0x20`, `0x8C`, `0x93`. |
| `D_80097FEC` | `gActorLookAnimationsGroup6` | Group 6 scans one ID. Selected by `0x3A`. |
| `D_80097FF0` | `gActorLookAnimationsGroup7` | Group 7 scans 6 IDs. Selected by `0x44`. |
| `D_80097FFC` | `gActorLookAnimationsGroup8` | Group 8 scans one ID. Selected by `0x4B`. |
| `D_80098000` | `gActorLookAnimationsGroup9` | Group 9 scans 6 IDs. Selected by `0x50`, `0x9A`, `0x9B`. |
| `D_8009800C` | `gActorLookAnimationsGroup10` | Group 10 scans one ID. Selected by `0x54`. |
| `D_80097D90` | `gActorLookAnimationsGroup11` | Group 11 scans 117 IDs. Selected by `0x00`, `0x01`, `0x02`, `0x03`, `0x04`, `0x3B`, `0x75`, `0x80`, `0x88`, `0x90`, `0x96`, `0x9C`, `0x9D`, `0x9F`, `0xA0`, `0xAF`, `0xB0`, `0xB1`, `0xB3`. |
| `D_80098010` | `gActorLookAnimationsGroup12` | Group 12 scans 18 IDs. Selected by `0x29`. |
| `D_80097F74` | `gActorLookAnimationsGroup13` | Group 13 scans 10 of 11 stored IDs. Selected by `0x34`. |
| `D_80097F64` | `gActorLookAnimationsGroup14` | Group 14 scans 7 IDs. Selected by `0x6C`. |
| `D_80098034` | `gActorLookAnimationsGroup15` | Group 15 scans one ID. Selected by `0x5A`, `0x5F`, `0x74`, `0x7A`, `0x8D`. |
| `D_80098038` | `gActorLookAnimationsGroup16` | Group 16 scans 2 IDs. Selected by `0x5B`. |
| `D_80097F38` | `gActorLookAnimationsGroup17` | Group 17 scans 7 IDs. Selected by `0x21`. |
| `D_80097F48` | `gActorLookAnimationsGroup18` | Group 18 scans 5 IDs. Selected by `0x79`. |
| `D_80097F54` | `gActorLookAnimationsGroup19` | Group 19 scans one ID. Selected by `0x8B`. |
| `D_80097F58` | `gActorLookAnimationsGroup20` | Group 20 scans 6 IDs. Selected by `0x31`. |
| `D_80098040` | `gActorLookAnimationsGroup21` | Group 21 scans 4 IDs. Selected by `0x5E`. |
| `D_8009803C` | `gActorLookAnimationsGroup22` | Group 22 scans 2 IDs. Selected by `0x58`. |
| `D_80098048` | `gActorLookAnimationsGroup23` | Group 23 scans 4 IDs. Selected by `0x97`. |

## Actor render preparation

The [actor field](../../../include/types.h) at offset `0x1D8` is now
`savedJointMatrices`. The rider calculation reads that copy and
`jointMatrices` before the draw pass saves the current pose.
The [draw path](../../../src/game/actors/actor_draw_and_pose.c) distinguishes a root-only
matrix from a full animated pose. The [attachment path](../../../src/game/models/attached_models.c)
also calls the frame reader. The assembly comment on the matrix builder
uses the stable ID `func_1502DB84`. The color roles follow the
[primitive and environment calls](../../../src/game/effects/trails/tether_lines.c).

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1502BD84` | `actor_prepare_for_draw` | Routes sprites and root-only actors separately. For normal models it updates visibility, pose, box points, tile offsets, detached parts, blinks, tint and vertices as needed. |
| `func_1502BEE4` | `actor_prepare_all_for_draw` | Processes active actors without parents first, then their children in order of nesting depth. Updates riders before saving platform matrices. |
| `func_1502C1A4` | `actor_update_ground_shadows` | Creates a groundShadow effect if an eligible actor is visible. Destroys the existing effect when it is no longer needed. |
| `func_1502C3BC` | `actor_get_sprite_texture` | Reads the byte at actor offset 0x136 and substitutes 0x0B for an index of 0x46 or more. The sprite update uses it as the texture index. |
| `func_1502C608` | `actor_advance_sprite_frame` | Adds the 8.8 step and wraps at the selected texture’s frame count in either direction. Skips paused or fully transparent sprites. |
| `func_1502CC34` | `actor_get_draw_colors` | Copies the viewport primitive and environment colors and supplies fog channels for actor_draw_model. An active tint changes the fog values. |
| `func_1502D54C` | `actor_get_draw_rgb` | In draw mode 4 of mask 0x0C, returns the complement of the average of the two RGB triplets at 0x1DD and 0x1E0. Otherwise returns white. |
| `func_1502D630` | `actor_set_fog_alpha` | Projects the actor position with the current view matrix. Maps reciprocal W between the two distance thresholds into the fourth color component. |
| `func_1502D824` | `animation_read_frame_data` | Computes frame offsets from time, stride and width and reads the data from ROM. Used for an actor and for an attached model. |
| `func_1502DB84` | `actor_build_joint_matrices` | Loads model resources and checks matrix space. Sets the actor matrix pointer, reads animation frames and calls animation_build_matrices with the model’s joints. |
| `func_1502DF38` | `actor_build_pose` | Determines the root matrix from the actor or its parent. Can store only that matrix or build the full pose. |
| `func_1502EE8C` | `actor_get_blink_step` | Reads the eye channel’s control byte. Values 0 and 2 select step 0, values 1 and 3 select step 1 and larger values select step 2. |
| `func_1502EEF4` | `actor_update_blink_codes` | Updates both blink codes according to their step. Leaves codes of 10 or more alone, then updates the Lady Cog eye parts. |
| `func_1502F01C` | `actor_set_texture_segments` | Selects the two eye textures from blink or expression data and writes segment bases 6, 7, 10 and 11 for the model. |
| `func_1502F264` | `actor_follow_parent` | Copies position from the parent or parent joint. Flags govern following its movement, angles and opacity. |
| `func_1502F3C8` | `actor_update_platform_riders` | Finds active actors with a platform, updates their positions using the ground triangle and adjusts ground height. |
| `func_1502F490` | `actor_apply_platform_motion` | Transforms a platform triangle with the saved and current matrices and adds the position change to the rider’s coordinates. |
| `func_1502F948` | `actor_save_platform_matrices` | Copies the current joint matrices if hit vertices and the platform flag are present. The next platform update reads this copy. |
| `func_1502F9FC` | `actor_emit_tile_sizes` | Uses the actor’s tile offsets and dimensions from the model textures. Emits G_SETTILESIZE words with opcode 0xF2. |
| `D_800C3E74` | `gActorPlatformMask` | A bit per actor referenced as a platform. The pose builder checks this mask before visibility culling. |
| `D_800C3E8C` | `gActorMatrixBufferStart` | Set by actor_matrices_begin_frame. The joint builders subtract this address to compare the required bytes with the buffer capacity. |
| `D_800C666F` | `gDetachedPartsState` | State byte 0x0F of the first detached-part slot. The draw preparation checks successive bytes at a stride of 0x10. |
| `D_800CC33A` | `gActorBlinkControl` | Alias of the first actor’s two blinkControl bytes at offset 0x6A. The step helper advances by 0x32C per actor. |
| `D_800CC406` | `gActorSpriteTextureIndex` | Sprite-only view of the first actor’s byte at offset 0x136, with the same actor stride. Other actor kinds use the byte differently. |
| `D_800D9B68` | `gViewPrimitiveColors` | Four RGB triplets. Passed to render_set_prim_color in tether_lines.c. |
| `D_800D9B78` | `gViewEnvironmentColors` | Four RGB triplets. Passed to render_set_env_color in the same draw path. |

## Tint modes

The setters write the mode. The separate update and getter in
[actor_draw_and_pose.c](../../../src/game/actors/actor_draw_and_pose.c) determine what changes
over time and what color and alpha are returned. The names describe
those values without inferring screen visibility from alpha.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1502EA0C` | `actor_start_pulsing_tint` | Packs the four color bytes, resets the phase and selects mode 4. The tint getter uses a cosine of the phase for alpha. |
| `func_1502EA50` | `actor_end_pulsing_tint` | Selects mode 5. The tint update reduces the remaining weight and eventually clears the mode. |
| `func_1502EA60` | `actor_start_decreasing_black_tint` | Sets the weight to 255 and selects mode 2. The getter returns black and the decreasing weight as alpha. |
| `func_1502EA7C` | `actor_start_increasing_black_tint` | Also starts at 255. Mode 3 subtracts the weight from 255 for the returned alpha. |

## Model resources

The [model loader](../../../src/game/models/model_resources.c) establishes the
header fields. The [release loop](../../../src/game/actors/actor_spawning_and_shots.c)
checks the countdown and vertex batches before freeing memory. A timer
reaching one does not guarantee a release.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1502FD70` | `model_refresh_release_timer` | Updates the countdown for the actor’s model. Usually preserves 0xFF or uses the configured duration times 30. The front end has a special case without expanded memory. |
| `func_15084A18` | `model_update_release_timers` | Skips zero and 0xFF. At one tick, eligible models have their actor references cleared, textures released and vertex storage freed. |
| `D_800C4BE0` | `gModelJoints` | Receives the model header’s joints in model_resources.c and supplies the joint data for animation_build_matrices. |
| `D_800C5338` | `gModelTextures` | Each model has an array of ModelTexture entries. The render path reads addresses from this table and the release path reads texture IDs. |
| `D_800C5628` | `gModelTextureCounts` | Set to textureSize divided by sizeof(ModelTexture) in model_resources.c. Bounds the release loop. |
| `D_800D2040` | `gModelReleaseTimers` | One byte per model. Touched by actor_build_joint_matrices through model_refresh_release_timer, then counted down by model_update_release_timers. |
