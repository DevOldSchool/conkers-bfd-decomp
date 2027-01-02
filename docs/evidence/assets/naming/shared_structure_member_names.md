# Members of shared structures: names and evidence

This records 590 member renames in `include/types.h`, `include/game_objects.h`
and `include/game_render_view.h`, made under the [naming ruling](../../../code-rules.md#naming).
Each name was proposed from the uses in the US code, then compared with the code
by a second reader before the commit. Where that reader corrected a name or
found a limit, the row says so after "Check:".

How to read the tables:

- "Old" is the placeholder (in a few rows an earlier name) that the member had
  at commit b5b22fa6. The evidence uses the old names too.
- Line numbers are those of the sources right after the renames. "raw" marks a
  use through an offset or a private view rather than through the member.
  The [GAME source file names](../../names/game_source_files.md) map current
  filenames back to the stems used at the time of the review.
- A member that has no row was left as a placeholder because its uses do not
  settle one meaning, or because nothing typed reads it.

Units of time, as the comments use them:

- 1/60 s: counted with `D_800BE9E4`, the ticks since the last update (after slow
  motion), or `D_800BEA08`, the same before slow motion.
- 1/30 s: counted with `D_800BE9A0`, half of the ticks as a whole number.
- Time step: `D_800D1550`, half of the ticks as a fraction (with an upper limit),
  times the actor's `timeScale`.
- Update or frame: once each time the code runs, however many ticks passed.

A name states what the code does with a member. It is not a claim about the
original source.

## struct127

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_1C8` | `representationIndex` | applied entry of representationModels | recorded earlier in [actor representation selection](actor_representation_selection_semantics.md) |
| `unk1C9` | `representationOverride` | 0 for automatic, else entry + 1; 0xFF asks for a reset | recorded earlier in [actor representation selection](actor_representation_selection_semantics.md) |
| `unk_2C4` | `representationModels` | model ids | recorded earlier in [actor representation selection](actor_representation_selection_semantics.md) |
| `unk_2C8` | `automaticRepresentationCount` | entries the distance to the view can select | recorded earlier in [actor representation selection](actor_representation_selection_semantics.md) |
| `unk2C9` | `representationCount` | all entries | recorded earlier in [actor representation selection](actor_representation_selection_semantics.md) |
| `unk6` | `animationModel` | bank 02 index of the model whose animations this actor uses | `func_1505E0C4` actor_movement_combat_and_animation.c:3525 passes it as the model index of the bank 02 lookup; actor_spawning_and_shots.c:981 stores `func_15084D00` (raw). Recorded: actor_animation_model_group_semantics.md |
| `unk7` | `opacity` | 0 to 255; at 0 the actor is not drawn | `func_1502C408` actor_draw_and_pose.c:301 sprite alpha; `func_15035808` actor_reflections.c:226 `opacity`; `func_1506196C` actor_movement_combat_and_animation.c:5066 multiplies it with the per-view opacity |
| `unk8` | `targetOpacity` | value opacity moves to | `func_150617BC` actor_movement_combat_and_animation.c:5004 moves +7 to +8 by +9; `func_1506160C` actor_movement_combat_and_animation.c:4945 sets it (raw) |
| `unk9` | `opacityStep` | change of opacity per update | same two functions |
| `unkA` | `fadeMode` | 0 when no fade runs; 5 and 6 remove the actor at the end; a lower request cannot replace a higher one | same two functions: tested for a running fade, compared with a new request, 5 and 6 call `func_15060F28` at the end |
| `unk10` | `drawDistance` | in a view farther away than this the actor fades out; 0 for no limit | `func_1502E4C4` actor_draw_and_pose.c:1146-1192: distance above it requests per-view fade 8, which `func_1506160C` turns into a target of 0; 0 skips the test |
| `unk28` | `heightAboveGround` | y_position less the ground height, 0 on the ground; some code sets a fixed value | `func_150235DC` cutscene_tracks.c:2511 and `func_150D7928` multiplayer_volcano_race.c:239: `y_position - unk180`; `func_1505A9AC` actor_movement_combat_and_animation.c:2019-2357: y less the floor |
| `unk38` | `removeBelowY` | an actor at or below this height is removed; a player goes to func_1507D4F8 instead; -10000 by default | `func_1504A730` actor_and_player_updates.c:76: `y_position <= unk38` calls `func_15060F28`; set to y - 500 (actor_spawning_and_shots.c:682), -10000 (actor_movement_combat_and_animation.c:4003, raw). Check: actor_and_player_updates.c:76-84: func_15060F28 only if unk127 == 0xFF; func_1507D4F8 only if D_800BE616 == 0 |
| `unk3A` | `hopVelocity` | y_velocity given while the actor is on the ground, 0 for none; if bit 0 or 1 is set, only on updates whose count has the set bits clear | `func_15056B08` actor_movement_combat_and_animation.c:826-828: on the ground, `y_velocity = unk3A`. Check: actor_movement_combat_and_animation.c:826: !(unk3A & 3 & D_800D1548), a filter on the update counter, not a delay |
| `unk40` | `yaw` | degrees about y, for the model matrix; usually facingAngle plus a quarter turn, for thrown objects moveAngle plus a quarter turn | matrix calls actor_draw_and_pose.c:1050 and actor_joint_chains.c:465; written as `(unk7A + 0x4000) * 0.005493164` in 20 or more places. Check: actor_death_and_projectiles.c:425,841 use unk76; multiplayer_volcano_race.c:250 has no quarter turn; actor_death_and_projectiles.c:685 sets a constant 90 |
| `unk48` | `timeScale` | factor on the actor's time step and animation speed, 1.0 by default | `func_1504A730` actor_and_player_updates.c:141: `D_800D1550 = unk48 * speed`; `func_1507C22C` animation_step.c:169 hands it to the animation step; 1.0 at start (actor_movement_combat_and_animation.c:4018) |
| `unk5C` | `parentJoint` | joint matrix of the parent that this actor follows | `func_1502DF38` actor_draw_and_pose.c:1018 and 1081, `func_1502F264` actor_draw_and_pose.c:1486: index into the joint matrices (unk1D4) of the actor in unk65 |
| `unk60` | `spriteFrame` | texture frame of a sprite actor, 8.8 fixed point | `func_1502C608` actor_draw_and_pose.c:339-349 wraps it at `frames << 8`; `func_15095060` sprite_drawing.c:62 uses `>> 8` as the frame index |
| `unk_62` | `spriteFrameStep` | added to spriteFrame each update | `func_1502C608` actor_draw_and_pose.c:340 adds it to unk60 |
| `unk64` | `animationLoopTicks` | in 1/30 s; an animation event takes the time of the update off it and, while it is not negative, jumps back in the animation | `func_150739C0` actor_animation_events.c:3792: less the tick count; while it is not negative the event returns a new animation time (D_800D1878, actor_animation_events.c:81; animation_step.c, `func_1507BDB0`). Check: actor_animation_events.c:3791-3797: only one update of D_800BE9A0 is taken off per pass of the event, so it is not elapsed time if the loop spans several updates. Unit: actor_animation_events.c:3792 takes off D_800BE9A0 |
| `unk65` | `parentIndexPlusOne` | index + 1 of the actor this one is attached to, 0 if none | `func_1502F264` actor_draw_and_pose.c:1477-1499 copies position and angles from actor unk65 - 1; `func_1502DF38` draws with its joint; writers store index + 1 (actor_spawning_and_shots.c:1081, actor_script_commands.c:1932) |
| `unk_68` | `textureIndex` | entries of the model's texture table bound to segments 10 and 11 | `func_1502F01C` actor_draw_and_pose.c:1463-1464: index into D_800C5338[id], segments 10 and 11; from the expression record in `func_1507E5C8` (actor_expressions.c) |
| `unk_6C` | `blinkCode` | per eye channel: below 10 a blink step, else a texture index + 10 | recorded: character_expression_semantics.md (`blinkCode0`, `blinkCode1`); `func_1502EEF4` actor_draw_and_pose.c:1397-1410, `func_1502F01C` actor_draw_and_pose.c:1435 |
| `unk6E` | `blinkTimer` | in 1/60 s, counted down; the blink controls change at 0 | `func_1507E2B0` actor_expressions.c (private view): counts down, then toggles the blink controls and picks a new random time; random start value (actor_movement_combat_and_animation.c:4019). Unit: actor_expressions.c:31-34 takes off D_800BE9E4 |
| `unk_6F` | `expression` | index of the current expression record | the private view in actor_expressions.c calls it `expression`; `func_1507E908` indexes the expression records with it; actor_draw_and_pose.c:1442 |
| `unk_70` | `defaultExpression` | expression restored when the timer of the current one ends | recorded: character_expression_semantics.md ("Default expression index"); player_aim_and_actions.c:2734 compares it with the current one |
| `unk74` | `hiddenViews` | bits 0 to 3: not drawn in that view; bit 7 is set while the actor's detached parts are in use | `func_1502E4C4` actor_draw_and_pose.c:1120-1226 sets one bit per view; `func_1502C974` actor_draw_and_pose.c:451 draws nothing if the view's bit is set; `& 0xF == 0xF` means hidden everywhere |
| `unk76` | `moveAngle` | direction of xz_velocity, 65536 per turn: 0 is +x, 0x4000 is -z | `func_15059C84` (see Angles); set from velocity in actor_movement_combat_and_animation.c:863; `func_15116888` placed_object_spinner.c:181 projects xz_velocity on it |
| `unk78` | `targetAngle` | angle that moveAngle and facingAngle turn towards, same units | `func_15059B54` actor_movement_combat_and_animation.c:1605 turns unk76 to it; `func_15056B08` actor_movement_combat_and_animation.c:820-824 turns unk7A to it; set to the bearing of the target point (actor_movement_combat_and_animation.c:742) |
| `unk7A` | `facingAngle` | direction the model faces, same units as moveAngle | see Angles; the source of unk40; aim and view cone tests in `func_15056B08` actor_movement_combat_and_animation.c:620 and 681 |
| `unk7F` | `groundedUpdates` | updates spent on the ground; for a player up to 250, 0 again above 20 units, and some landings set 10; a thrown object is removed at 31 | `func_1505A9AC` actor_movement_combat_and_animation.c:2344 counts up on the ground and clears it above 20 units; `func_150538CC` and `func_1505528C` (actor_death_and_projectiles.c:427, 804) count updates on the ground. Check: actor_movement_combat_and_animation.c:2209,2358,2366 are only in func_1505A9AC, whose one caller is func_1504CB98 (player_movement_and_slopes.c:1419); actor_death_and_projectiles.c:60,427-434,804,853 never reset it and end at 31 |
| `unk82` | `homingHalfAngle` | a homing actor turns only while its target is within this angle of moveAngle, 256 per turn | `func_150538CC` actor_death_and_projectiles.c:239-259: the actor turns to its target only if `unk78 - unk76` is within +-unk82 |
| `unk84` | `animationId` | index in the animation table of the model; 0xFFFF for none, or to force a restart | `func_1505E0C4` actor_movement_combat_and_animation.c:3535 stores the animation it starts; player_aim_and_actions.c:2284 starts id + 1; recorded use in us_partial_animation_clips.md. Check: actor_movement_combat_and_animation.c:4011 (reset) and 3484 (nothing loaded) store 0xFFFF, actor_draw_and_pose.c:751 tests it as none; actor_movement_combat_and_animation.c:2631 and actor_animation_events.c:1721 store it to restart; actor_movement_combat_and_animation.c:827 and 2396 force a restart with 0xFF |
| `unk94` | `hiddenParts` | one bit per primary part of the model | recorded meaning: actor_model_display_list_semantics.md (a set bit suppresses that part); `hiddenParts` is the spelling of the same mask in game_objects.h; detached_parts.c:128 |
| `unk9C` | `hiddenJoints` | one bit per joint; the 3x3 part of its matrix is set to 0 | `func_15034728` actor_joint_adjustments.c:82-96 zeroes the 3x3 part of the matrix of each joint whose bit is set |
| `unkAA` | `speedPercent` | percent applied to the wanted speed, 0 leaves it alone | `func_1504CB98` player_movement_and_slopes.c:714-715 `speed *= unkAA * 0.01f`, cleared at 1626; writers store 40 to 150 |
| `unkB0` | `floatWeight` | percent; below 50 the actor floats, 1.2 lower in the water per point, from 50 it sinks; 0 for no floating | `func_15059140` actor_movement_combat_and_animation.c:1333-1335 passes it, scaled, to `func_15058F24` (1246), which works against waterY and sets gravity from it. Check: the name is upside down: actor_movement_combat_and_animation.c:1335 passes unkB0 * 0.01 (D_800994A8 decoded from the ROM: 0.01); 1262-1318 lift is gravity = (0.5 - f) * -6, rest height waterY + 19 - 120 * f, so a larger value floats lower and 50 or more sinks |
| `unk_B4` | `animationTime` | copy of the time of the actor's animation state | `func_1507BDB0` animation_step.c:151 copies `arg0->time`; 0 at a new animation, actor_movement_combat_and_animation.c:3540 |
| `unkB8` | `pitch` | degrees about the model's X axis, positive tips the front down | second argument of `func_150A9B0C`, actor_draw_and_pose.c:1050; [the joint matrix routine](../../../../src/game/animation/animation_joint_matrices.s#L2149) turns X by it first |
| `unkC4` | `roll` | degrees about the model's Z axis | fourth argument of the same call, turned about Z |
| `unk_C8` | `modelOffsetY` | the model is drawn this far above y_position, before y_scale | `func_1502DF38` actor_draw_and_pose.c:1068 `y_position + y_scale * unk_C8`; first value from the model descriptor, cutscene_events.c:1132 |
| `unkCC` | `rootOffsetY` | added to the drawn height of the animated root | `func_1502DF38` actor_draw_and_pose.c:1072, also 934 and 1165; camera_camera.c:799-809 (raw) |
| `unkCE` | `targetRootOffsetY` | rootOffsetY moves to this by a twelfth of the difference plus 1 per player update | `func_1505250C` player_lift_and_actor_motion.c:138-157. Check: player_lift_and_actor_motion.c:146,151 add or take 1 more; the only caller is player_movement_and_slopes.c:1600 |
| `unkD0` | `attackMoveIndexPlusOne` | current entry of the table from func_1505C1A4 (hits on other actors), 0 for none | `func_1505C7D8` actor_movement_combat_and_animation.c:2891-2900 and 3078; 0 ends the move (2628, 2801). Check: clash: moveAngle and moveTurnStep use "move" for walking; this one selects the record tested against other actors' hit volumes, actor_movement_combat_and_animation.c:2899-3064 |
| `unkD2` | `hitRadius` | radius of the volume that hits are tested against | `func_1505C7D8` actor_movement_combat_and_animation.c:2911-3066; `func_15062BDC` 5572 descriptor unk_20 * xz_scale |
| `unkD4` | `hitHalfHeight` | half height of the hit volume | same test, 2999 and 3019; descriptor unk_22 * y_scale |
| `unkD6` | `hitCenterY` | centre of the hit volume above y_position | 2994 and 3017 `y - (y_position + unkD6)`; shot_first_hit.c:43 and 54; actor_spawning_and_shots.c:197 |
| `unkD8` | `hitSideOffset` | centre of the hit volume to the actor's right | `func_1505D34C(unk40, unkDA, unkD8)` actor_movement_combat_and_animation.c:2953, 3014, body at 3188; set in actor_script_commands.c:2047 |
| `unkDA` | `hitForwardOffset` | centre of the hit volume in front of the actor | same calls: at a facing of +x it adds to x |
| `unkDC` | `hitRadiusOverHeight` | hitRadius / hitHalfHeight, 0 if either was 0 in func_15062B84; some actors store 1.0 | `func_15062B84` actor_movement_combat_and_animation.c:5478-5513; `func_15081C20` actor_spawning_and_shots.c:203. Check: stored as 1.0 without a new size, actor_animation_events.c:908, 3369, 3683 |
| `unkE0` | `hitHeightOverRadius` | hitHalfHeight / hitRadius, 0 if either was 0 in func_15062B84; some actors store 1.0 | same functions. Check: actor_animation_events.c:909, 3370, 3684 |
| `unkE4` | `collisionRadius` | 0 turns collision with other actors off; the other actor needs 2 or more | `func_1505D6F0` actor_movement_combat_and_animation.c:3280-3360; descriptor unk_1A * xz_scale. Check: func_1505D6F0 actor_movement_combat_and_animation.c:3303 and 3339 is an actor against actor test only |
| `unkE6` | `collisionHalfHeight` | half height of the collision volume | same test; `func_1507C3E0` actor_size.c:109, 202 use `* 2.0f` as the height |
| `unkE8` | `collisionCenterY` | centre of the collision volume above y_position | `func_1505D6F0` actor_movement_combat_and_animation.c:3313, 3347; characterflamethrower.c:1684, 1764 |
| `unkEC` | `collisionRadiusOverHeight` | collisionRadius / collisionHalfHeight, 0 if either was 0 in func_15062AC4; some actors store 1.0 | `func_15062AC4` actor_movement_combat_and_animation.c:5475 (raw); 3326 and 3348 scale the height difference by it. Check: actor_animation_events.c:3349-3352 stores radius 0 and ratio 1.0; multiplayer_volcano_race.c:161 clears the radius and leaves the ratio |
| `unkF0` | `collisionHeightOverRadius` | collisionHalfHeight / collisionRadius, 0 if either was 0 in func_15062AC4; some actors store 1.0 | `func_15062AC4`; `func_15107A20` electric_arcs.c:836. Check: actor_animation_events.c:3349-3353 |
| `unk105` | `actionPhase` | next phase of the action record to play, 0 to 2; 3 when none is left or to cut the action short | `func_1505E874` actor_movement_combat_and_animation.c:3766-3883 indexes `phases[]` and counts up; 3 at 3885, player_movement_and_slopes.c:298, 985. Check: "reaction" is not shown: the same records run when an actor is picked up (actor_movement_combat_and_animation.c:1505), thrown (actor_animation_events.c:1719) or falls (actor_movement_combat_and_animation.c:2380). Recorded word is "action": docs/evidence/data-layout/us_animation_programs.md:73. "3 when it has ended" is false: a phase of 0 ends it at 1 or 2 (3896-3910) |
| `unk106` | `actionIndex` | record in the model's action table, from func_1505E7CC; 0 also if none fits | `func_1505B9C4` actor_movement_combat_and_animation.c:2630 writes, `func_1505E874` 3775 reads; actor_animation_events.c:1720. Check: docs/evidence/data-layout/us_animation_control_reconstruction.md:27; actor_movement_combat_and_animation.c:3703-3735 returns 0 on failure |
| `unk_108` | `lastHitActor` | index of the actor this one hit last, plus 0x80 | `func_1505B9C4` actor_movement_combat_and_animation.c:2620, `func_1505C1E4` 2795; 3082 indexes D_800CC2D0 less 128 entries; actor_death_and_projectiles.c:383 masks it |
| `unk_10A` | `lastHitBy` | index of the actor that hit this one last, plus 0x80; the owner's index if that actor has one; below 0x80 for none | `func_1505B9C4` actor_movement_combat_and_animation.c:2616-2618; `func_15099C14` event_actor.c:1246 masks 0x80 and indexes D_800CC2D0. Check: event_actor.c:1246-1250 treats a clear 0x80 as none; a script can store any value, 572 |
| `unk_112` | `slideHeading` | downhill direction, 65536 per turn | `func_15051558` player_movement_and_slopes.c:1900 angle of the ground normal; 1946 copies it to unk76 |
| `unk114` | `attackMoveTimeLeft` | in time steps (D_800D1550); the attack move ends below 0; 254 or more does not run out | `func_1505C7D8` actor_movement_combat_and_animation.c:2889-2894 counts it down by D_800D1550. Check: moveTimeLeft beside moveAngle/moveTurnStep reads as time left to walk; it only ends unkD0, actor_movement_combat_and_animation.c:2889-2894. Unit: actor_movement_combat_and_animation.c:2890 takes off D_800D1550 |
| `unk118` | `waterY` | height of the water here, or of the ground if that has material type 8; 10000 below a surface of type 8; -10000 if none | arg4 of `func_1510E950` ground_queries_and_spatial_tree.c; in_water starts at `y_position < unk118 - 60`, player_movement_and_slopes.c:1272-1314; swimming actor_and_player_updates.c:321-474; floating actor_movement_combat_and_animation.c:1250. Check: ground_queries_and_spatial_tree.c:370-375. Type 8 is water: the step sound is forced to 8 below waterY, actor_animation_events.c:560-562. No use contradicts water |
| `unk11C` | `previousWaterY` | waterY of the update before | `func_1504CB98` player_movement_and_slopes.c:633, 637 |
| `unk120` | `minWaterY` | waterY is raised to at least this, set by a zone; -10000 if none | player_movement_and_slopes.c:1277, 1313; `func_150A11C4` zone_triggers.c:254, 352 |
| `unk122` | `spriteSize` | size of a sprite actor | `func_1502C408` actor_draw_and_pose.c:302-326: width and height come from it, and the sprite is raised by half of it |
| `unk_126` | `homingTarget` | index of the actor that a homing actor steers to | `func_150538CC` actor_death_and_projectiles.c:241-246: angle, height and distance to D_800CC2D0[unk_126]; actor_animation_events.c:895 writes |
| `unk127` | `playerIndex` | 0xFF if not a player | `func_15082A44` actor_spawning_and_shots.c:590-735: the index if below D_8008FD8C, else 0xFF; cleared at actor_movement_combat_and_animation.c:4010 |
| `unk_128` | `team` | 0xFF if none | `func_15082A44` actor_spawning_and_shots.c: `func_151E5F64(unk127)` |
| `unk13C` | `carriedActor` | index + 100 of the actor this one carries or of its rider, 0 if none | `func_15062800` actor_movement_combat_and_animation.c writes the pair; `func_150562FC` 194; tests `>= 100` everywhere. Check: actor_catch_and_launch.c:50 (vehicle stores its rider, whose carrierActor stays 0). rideable_actor.c:50 fits: D_800BE648 is D_800BE710 less 100 u16. event_actor.c:1730 leaves out the - 100, against 1127 and 960 of the same file: looks like a slip of the game |
| `unk13D` | `carrierActor` | index + 100 of the actor that carries this one, 0 if none or if it rides; scripts can store values below 100 | `func_150562FC` actor_movement_combat_and_animation.c:201 `unk13D - 100`; 5515. Check: event_actor.c:376; several tests ask for >= 100, not != 0 (actor_movement_combat_and_animation.c:50, 3318, 3342). actor_movement_combat_and_animation.c:3024 compares index + 1, so it never excludes a carrier stored as index + 100 |
| `unk13E` | `yawFromCarrier` | facingAngle less the carrier's, 256 per turn | `func_1505959C`, `func_150562FC`, `func_15062800` in actor_movement_combat_and_animation.c; `func_1506EA98`; actor_catch_and_launch.c:50. Check: carriedActor belongs to the carrier, but this member belongs to the carried actor: carriedYawOffset reads as the offset of carriedActor. actor_movement_combat_and_animation.c:282, 1527-1534 |
| `unk13F` | `spawnIndex` | index of its record in D_800D20FC and of its path in D_800D2104, 0xFF if none; equals the index in D_800CC2D0 only for players | `func_15082A44` actor_spawning_and_shots.c:595-622; `func_1505693C` actor_movement_combat_and_animation.c:347; actor_special_movement.c:107 (raw). Check: actor_movement_combat_and_animation.c:4012 default 0xFF; 5472, 5476 |
| `unk144` | `spawnRecord` | | `func_15082A44` actor_spawning_and_shots.c:590-735 stores the record it is given |
| `unk154` | `targetXzScale` | xz_scale moves to this by scaleStep | `func_15053750` actor_death_and_projectiles.c:33-55 |
| `unk158` | `targetYScale` | y_scale moves to this by scaleStep | same function |
| `unk15C` | `scaleStep` | largest change of either scale per update | same function, 39 and 48 |
| `unk164` | `extraVelocityX` | added to the movement (xz_velocity counts half); eased to a push down the slope, 0 on flat ground | `func_15059C84` actor_movement_combat_and_animation.c:1662-1739: x += (unk164 + unk16C) * D_800D1550. Check: actor_movement_combat_and_animation.c:1714-1738 (func_1505A184 halves the speed, this is not halved); target is not always 0: player_movement_and_slopes.c:1775, 1934 |
| `unk168` | `extraVelocityZ` | as extraVelocityX | same function, z |
| `unk16C` | `extraVelocity2X` | second push, added like extraVelocityX; loses 15% per player update, no slope part | same function. Check: a difference is visible: stick steering in the air (player_movement_and_slopes.c:1055) and a push from a fixed point (player_aim_and_actions.c:647); only player_movement_and_slopes.c:1935 lowers it. The names are vague but not wrong |
| `unk170` | `extraVelocity2Z` | as extraVelocity2X | same function |
| `unk_17C` | `ceilingY` | lowest downward-facing surface above the actor, 20000 if none | `func_1510E950` ground_queries_and_spatial_tree.c:413 `= ceiling`; placed_object_mesh_and_sway.c:1469. Check: ground_queries_and_spatial_tree.c:339 skips triangles that face up |
| `unk180` | `groundY` | height of the ground below the actor, -10000 if none | arg3 of `func_1510E950`; heightAboveGround = y_position - unk180 (cutscene_tracks.c:2511) |
| `unk184` | `groundMaterial` | material word of the ground triangle; the low five bits are the type | arg5 of `func_1510E950`, from D_800DBE5C or D_800DBEF4[].materials; tested `& 0x1F` |
| `unk_188` | `groundTriangle` | collision triangle below the actor; NULL when its corners were copied to unk18C, as func_1510E950 always does for actors | arg0 of `func_1510E950`. Check: ground_queries_and_spatial_tree.c:377-389 clears it after the copy; all actor callers pass unk18C |
| `unk_19E` | `groundTriangleIndex` | index of the ground triangle in the level's list, or in the list of the model stood on for layer 3 | `func_1510E950` ground_queries_and_spatial_tree.c:291, 294; actor_draw_and_pose.c:1528. Check: groundTriangle itself is NULL; ground_queries_and_spatial_tree.c:291, 294 |
| `unk_1A2` | `groundLayer` | collision layer the ground was found on, 0 to 3 | arg6 of `func_1510E950` |
| `unk1CC` | `fallStartY` | height that falls are measured from; 70000 or 1000000 forces a long fall, -100000 prevents one | limits of 450 and 600 on `unk1CC - y_position`; reset to y_position on the ground and when carried (actor_movement_combat_and_animation.c:208). Check: actor_death_and_projectiles.c:943, actor_animation_events.c:1722, player_aim_and_actions.c:1488; the player's fatal fall test skips 90000 or more, actor_movement_combat_and_animation.c:2131 |
| `unk1D1` | `aimPitch` | 200/65536 turn per unit, positive is down | `func_150E1D14` shot_tracer.c:243, `func_15072F10` actor_animation_events.c:3584: pitch for `func_1505A184`; pose actor_joint_commands.c:95; turned by `func_1504C9E4` actor_and_player_updates.c:901 |
| `unk1D4` | `jointMatrices` | one 4x4 matrix per joint, NULL while not drawn | recorded: docs/evidence/assets/models/us_bank09_effect_models.md:58, 0x40 bytes each; actor_draw_and_pose.c:871-1077 writes |
| `unk_1DD` | `ambientColor` | red, green, blue; ambient light of the last draw, smoothed over time | `func_1515D914` lights_and_zone_actions.c:153, parameter history: blended 3 to 1 with the new ambient and stored back |
| `unk1E4` | `zoneSetId` | id of the ZoneSet in D_800D18B0 whose pillars limit x and z, 0 for none | `func_15055E50` actor_movement_combat_and_animation.c:32-95. Check: "zone" is also the name for the boxes of D_800D3098 (zone_triggers.c:340, 362, and the zone that sets minWaterY); those are other objects. ZoneSet is the declared type, include/game_objects.h:518 |
| `unk1E5` | `moveTurnStep` | largest turn of moveAngle per time step (D_800D1550), 256 per turn | `func_15056B08` actor_movement_combat_and_animation.c:478: `(unk1E5 << 8) + unk1E7`, the limit for `func_15059B54`. Unit: actor_movement_combat_and_animation.c:478 multiplies it with D_800CC264 / 100, which is D_800D1550 |
| `unk1E7` | `moveTurnStepLow` | low byte of moveTurnStep | same line |
| `unk1E6` | `faceTurnStep` | largest turn of facingAngle per time step (D_800D1550), 256 per turn | `func_150599C8` actor_movement_combat_and_animation.c:1567 turns unk7A; called at 836 and 881; `func_1507ADE0` actor_script_commands.c:2030. Unit: func_150599C8 (actor_movement_combat_and_animation.c:1567) multiplies it with D_800CC264 / 100, which is D_800D1550 |
| `unk1E8` | `faceTurnStepLow` | low byte of faceTurnStep; func_150599C8 adds it to any step it is given | `func_150599C8` actor_movement_combat_and_animation.c:1567 (field1E8). Check: actor_movement_combat_and_animation.c:1567; callers also pass 6, 8, 16 (player_movement_and_slopes.c:1053, flying_carrier.c:169, actor_movement_combat_and_animation.c:282) |
| `unk1EA` | `maxTurnStepChange` | how far a turn step may differ from the last one, per time step (D_800D1550), 65536 per turn; 0 for no limit | `func_15059B54` actor_movement_combat_and_animation.c:1610-1618, `func_150599C8` 1642. Unit: actor_movement_combat_and_animation.c:1570, 1684: also times D_800CC264 / 100 |
| `unk1EC` | `lastTurnStep` | last signed turn of moveAngle, 65536 per turn | `func_15059B54` actor_movement_combat_and_animation.c:1612-1634 |
| `unk1FC` | `motionFlags` | 1 animation travel valid, 2 animation restarted, 4 animation looped, 8 skip the next move | func_1502DB84 actor_draw_and_pose.c:925-934 sets 1, clears 2; func_15059C84 actor_movement_combat_and_animation.c:1666-1702 tests 8 and 1; actor_movement_combat_and_animation.c:805 sets 8; actor_movement_combat_and_animation.c:3622 sets 2; actor_animation_events.c:4268 and animation_step.c:68-122 set 4 |
| `unk1FD` | `animationEndTurn` | heading change when the animation ends, 1/256 turn | actor_movement_combat_and_animation.c:3631-3635 copies it from the animation record; animation_step.c:96-99 adds it to the heading at the end; actor_animation_events.c:197 |
| `unk_20B` | `visibleWithIds` | unique ids of actors; this actor counts as visible when one of them is | func_150619A8 actor_movement_combat_and_animation.c:5102-5117 looks each up with func_15083E90 and copies bit 0 of unk2FA; set in event_actor.c:804 |
| `unk20F` | `pathNode` | node the actor walks to next or stands at, index in D_800D2350; 0xFF if none | path search in B3020 and func_15077508 actor_script_commands.c:790-865 index D_800D2350 with it; reset to 0xFF in A9D90; path_racing_and_bots.c:1699. Check: actor_script_commands.c:858-884 makes the next node pathNode before the actor has reached it and copies its position to path point 0 |
| `unk_210` | `previousPathNode` | the node before pathNode, 0xFF if none | func_15077508 (A28B0) copies pathNode here before it moves on, and excludes it from the next search |
| `unk211` | `goalPathNode` | last node of the walk, index in D_800D2350; 0xFF if none | target argument of func_15086098 / func_15086364 (B3020); A28B0 func_15077508; event_actor.c:1330 block. Check: "node the actor walks to" fits pathNode just as well (actor_script_commands.c:858-867) |
| `unk_216` | `goalPathDistance` | path length from pathNode to goalPathNode; no meaning while goalPathNode is 0xFF | actor_script_commands.c:865 stores gPathSearchDistance, the total the search returns (path_node_search.c:391); event_actor.c:1330 adds it to the straight distance. Check: actor_script_commands.c:865 stores gPathSearchDistance also without a goal, when it is the distance from the actor to the nearest node (path_node_search.c:130) or an old value |
| `unk218` | `scriptCommand` | next command of the actor's script; NULL starts the script of scriptKey | interpreter func_1507BC14 (actor_script_commands.c:2383) reads it and steps it by one; every other write is NULL or func_1507BB28(...); raw writes actor_movement_combat_and_animation.c:381, actor_animation_events.c:1123, actor_impact_effects.c:436, actor_catch_and_launch.c:130 |
| `unk21E` | `pathPointIndex` | point the actor goes to: entry + 1 of D_800D2104[spawnIndex] | func_15056B08 actor_movement_combat_and_animation.c:799-820; actor_special_movement.c:127,141; A28B0 path commands. Check: unk13F is renamed spawnIndex in p4 |
| `unk21F` | `pathPointLimit` | one past the last point; 0 for the whole path | actor_movement_combat_and_animation.c:799-817: divisor when the index wraps; A28B0 func_15075650 |
| `unk220` | `firstPathPoint` | lowest value of pathPointIndex | actor_movement_combat_and_animation.c:817-820: the index is raised to it after a wrap; A28B0 func_15075650, func_150778F0, func_1507ACB0 |
| `unk228` | `inputBlockTime` | time left without player input, counted down by D_800BE9A0 (1/30 s) | player_movement_and_slopes.c:334 clears stick and buttons while it is not 0; set to 10 or 30 in actor_movement_combat_and_animation.c:2175-2177; counted down by D_800BE9A0 in func_1504BC38 (actor_and_player_updates.c:618, view field228). Check: not updates: actor_and_player_updates.c:608-612 subtracts D_800BE9A0, which is half the frame ticks (game_main_loop.c:663). Unit: actor_and_player_updates.c:609-612 takes off D_800BE9A0 |
| `unk229` | `sightHeight` | units of 8; 0 any height, 0xFF same as sightRange | actor_movement_combat_and_animation.c:656-662: limit on the height difference of the sight check |
| `unk_22A` | `nearBlockedHeight` | units of 8; no near check while the height to actor 0 is less than this; 0 unused | actor_movement_combat_and_animation.c:575-578; set in actor_script_commands.c:1657 |
| `unk22E` | `sightDelay` | time until the sight and near checks run again, counted down by D_800BE9A0 (1/30 s); stands still in unk223 modes 1, 2, 3 and most of 6 | actor_movement_combat_and_animation.c:558, 607-617 counts it down by D_800BE9A0; 644, 654 test it; setters actor_script_commands.c:416, actor_animation_events.c:3600, event_actor.c:1019, player_aim_and_actions.c:1589. Check: actor_movement_combat_and_animation.c:547 clears canAct in those modes and the countdown at 606-617 is inside if (canAct); the near check is off meanwhile (570). Unit: actor_movement_combat_and_animation.c:605 takes off D_800BE9A0 |
| `unk231` | `interceptSpeed` | speed assumed when leading the target (unk223 0x10) | actor_movement_combat_and_animation.c:518-523: target speed * (distance / value) is added to the target position; actor_script_commands.c:247. Check: movementMode is not a member of struct127; p6 gives that name to struct108.unk2C, so the comment points to the camera |
| `unk232` | `scriptKey` | key of the script that starts when scriptCommand is NULL, see func_1507BB28; the running script can be another one | func_1507BC14 passes it to func_1507BB28 when scriptCommand is NULL; set from SpawnRecord.unk_D (actor_spawning_and_shots.c:651); us_animation_programs.md calls the argument the key. Check: sight, near, wide sight, found, sharp turn and drop start scripts through scriptCommand and leave this alone (actor_movement_combat_and_animation.c:502, 598, 640, 708, 802, 1218); wall, landing and hit scripts are written here (1162, 2236, 3084) |
| `unk233` | `sightScriptKey` | script started when actor 0 is seen; 0 off. With unk25C bit 0 also when actor unk_25B is inside the circle of path entry 0 | actor_movement_combat_and_animation.c:644, 710 and 514; actor_script_commands.c:230. Check: actor_movement_combat_and_animation.c:500-506: second trigger without any sight test (func_1505693C only tests the circle of path entry 0) and without the test for 0 |
| `unk234` | `nearScriptKey` | script started when the target is within nearRange and nearAngle; 0 off | actor_movement_combat_and_animation.c:570-587; actor_script_commands.c:297-299, 381, 1654; event_actor.c:699-701, 1196 |
| `unk235` | `wideSightScriptKey` | used instead of sightScriptKey, with a cone three times as wide; 0 off | actor_movement_combat_and_animation.c:596, 655, 693-708; actor_script_commands.c:286 |
| `unk236` | `nearRange` | units of 8; 0 uses defaultNearRange, 0xFF any distance | actor_movement_combat_and_animation.c:560-570. Check: actor_movement_combat_and_animation.c:564: D_8009945C is 3000000.0 |
| `unk237` | `nearAngle` | full width of the near check, 1/256 turn; 0 turns the near check off | actor_movement_combat_and_animation.c:582-585: compared with unk76 minus the direction to the target. Check: actor_movement_combat_and_animation.c:583 |
| `unk239` | `hitRuleSet` | low 7 bits: row of D_80086AA0 and D_8009A6A0, 0 none | func_1505C1E4 actor_movement_combat_and_animation.c:2719-2731 replaces the action of a hit by these rules; actor_animation_events.c:4286 tests 5 |
| `unk23B` | `hitActionOverride` | action that picks this actor's reaction when it is hit, in place of that of the hit; 0 off | func_1505B9C4 actor_movement_combat_and_animation.c:2625-2632; actor_script_commands.c:1689. Check: actor_movement_combat_and_animation.c:2625-2630: it belongs to the actor that is hit, and only func_1505E7CC gets it; the hit handler (2587) and func_151E5FF4 (2597) keep the original action |
| `unk_23C` | `defaultNearRange` | units of 8; used when nearRange is 0 | actor_movement_combat_and_animation.c:560-561; set from the spawn data actor_spawning_and_shots.c:669 |
| `unk23D` | `sightRange` | units of 8; 0xFF no own limit, sight then ends at 10000 units | actor_movement_combat_and_animation.c:486-490; actor_look_targets.c:856; actor_script_commands.c:967, 1126, 1654; actor_spawning_and_shots.c:670; event_actor.c:1010. Check: actor_movement_combat_and_animation.c:486-490, 666: D_80099454 is 1e9 and D_80099464 is 1e8, both squared. effects_sight.c:1839 and 1983 read a camera: use ((struct108 *)arg0)->unk23D there |
| `unk23E` | `arrivalDistance` | units of 8; the path point counts as reached inside it | actor_movement_combat_and_animation.c:773, 810; actor_spawning_and_shots.c:695; actor_script_commands.c:1095; event_actor.c:970 |
| `unk23F` | `soughtRange` | units of 8; range of the search for soughtId | actor_movement_combat_and_animation.c:610 |
| `unk240` | `soughtId` | model id of the actors looked for | actor_movement_combat_and_animation.c:612 compares it with id; actor_script_commands.c:1071-1074 |
| `unk241` | `foundScriptKey` | script started when an actor with soughtId is seen; 0 off | actor_movement_combat_and_animation.c:608, 641 |
| `unk242` | `foundActorScriptKey` | script the found actor starts; 0 none | actor_movement_combat_and_animation.c:634-637 |
| `unk244` | `wantedAnimation` | animation id func_1505841C plays | actor_movement_combat_and_animation.c:385, 939; actor_script_commands.c:58, 1650; actor_animation_events.c:217, 369, 3120, 3865; tank_controls_and_immune_states.c:305 |
| `unk246` | `animationRateControl` | low 5 bits: bits 8 to 12 of a value; 0x80 value / 2560 is the rate, else xz_velocity is divided by the value; 0x20, 0x40 flags; 0xFF stopped | actor_movement_combat_and_animation.c:905-929; actor_script_commands.c:732-752; actor_draw_and_pose.c:936. Check: actor_movement_combat_and_animation.c:906-919: without 0x80 a higher value plays slower, and that is the default (actor_spawning_and_shots.c:696 sets 1), so the value is a rate only with 0x80 |
| `unk247` | `acceleration` | tenths, added to xz_velocity per time step (D_800D1550); value / 10 is also the animation rate while standing | actor_movement_combat_and_animation.c:747 divides it by 10 and actor_movement_combat_and_animation.c:866 passes it to func_1505A3A8 (actor_movement_combat_and_animation.c:1807), which raises xz_velocity (+0x3C) by it. Check: actor_movement_combat_and_animation.c:1813 scales by D_800D1550; 884 and 922-923 pass it on as the animation rate when xz_velocity is 1 or less |
| `unk248` | `deceleration` | tenths, taken from xz_velocity per time step (D_800D1550) | actor_movement_combat_and_animation.c:825, the same for the way down (last argument of func_1505A3A8). Check: actor_movement_combat_and_animation.c:1814 |
| `unk249` | `animationRateControlLow` | bits 0 to 7 of the value in animationRateControl | actor_movement_combat_and_animation.c:905-929; actor_script_commands.c:732-752; event_actor.c:673; actor_spawning_and_shots.c:696 |
| `unk24A` | `sharpTurnScriptKey` | script started when a fast actor must turn more than maxTurn; 0 off | actor_movement_combat_and_animation.c:787-791; actor_script_commands.c:436 |
| `unk24C` | `landedOnScriptKey` | script started when a player's slam (unkA9 2) lands on this actor; 0 off. An ordinary landing does not start it | actor_movement_combat_and_animation.c:2217-2222; actor_script_commands.c:936. Check: actor_movement_combat_and_animation.c:2211-2222 is inside case 2 of unkA9; the only writer of 2 is player_aim_and_actions.c:1485 (button 0x4000 in the air, animation 0x4A) |
| `unk24E` | `wallScriptKey` | script started when the collision check moves the actor in x or z; 0 off; cleared then and whenever an animation starts | actor_movement_combat_and_animation.c:1144-1152; cleared when an animation starts (actor_movement_combat_and_animation.c:3621); actor_animation_events.c:1810. Check: actor_movement_combat_and_animation.c:1141-1152, 3636 |
| `unk24F` | `turnAnimationSet` | row + 1 of D_80099A3C, 0 none | actor_movement_combat_and_animation.c:776-779: row used to pick an animation for a large turn; actor_script_commands.c:1022-1045; actor_animation_events.c:4167 |
| `unk250` | `turnAnimationRate` | low 7 bits: rate of the turn animation | actor_movement_combat_and_animation.c:922; actor_script_commands.c:1022-1045 |
| `unk252` | `fallAction` | action that picks the reaction once the actor is more than fallActionHeight below fallStartY; 0 none | func_1505B5F8 actor_movement_combat_and_animation.c:2376-2382 passes it to func_1505E7CC; actor_script_commands.c:1565. Check: actor_movement_combat_and_animation.c:2376-2382 tests it while the actor is still falling, before the landing test at 2402 |
| `unk253` | `fallActionHeight` | units of 8 | actor_movement_combat_and_animation.c:2376; actor_script_commands.c:1566 |
| `unk254` | `hitPlayerScriptKey` | script started when its attack hits an actor with interaction_state 1; 0 off | actor_movement_combat_and_animation.c:3067-3072; actor_script_commands.c:1016 |
| `unk255` | `dropScriptKey` | script started when the ground falls away by dropHeight; 0 off | actor_movement_combat_and_animation.c:1202-1208; actor_script_commands.c:1992 |
| `unk256` | `dropHeight` | units of 8 | actor_movement_combat_and_animation.c:1202-1208; actor_script_commands.c:1993 |
| `unk257` | `orbitStep` | 1/256 turn added to the orbit angle per update | actor_movement_combat_and_animation.c:720-730 adds it to unk86; actor_script_commands.c:932 |
| `unk258` | `orbitRadius` | units of 16 | actor_movement_combat_and_animation.c:720-730; actor_script_commands.c:931 |
| `unk_260` | `morphBlend` | blend between two vertex sets of the model: amount, rate and the two set numbers, 12 bytes; NULL for most models | [`func_1517AD00`](../../../../src/game/models/model_morph_vertices.c#L54) (model_morph_vertices.c:60-200 at review): old set, new set, amount and rate; vertices are interpolated by it; allocated in actor_spawning_and_shots.c:762. Check: actor_spawning_and_shots.c:750-768, model_morph_vertices.c:89-140; nothing there shows a face or a body part |
| `unk_270` | `scaledRadius` | model radius times xz_scale | writes actor_draw_and_pose.c:1145 and actor_spawning_and_shots.c:1110; read squared as a distance limit in handwritten func_150A4B04 |
| `unk274` | `platformIndexPlusOne` | actor this one stands on, 0 if none | ground_queries_and_spatial_tree.c:399-404; actor_and_player_updates.c:72; actor_draw_and_pose.c:150, 1545-1549; player_movement_and_slopes.c:1841; actor_death_and_projectiles.c:481 compares it with index + 1; actor_movement_combat_and_animation.c:2217; actor_animation_events.c:168, 3166 |
| `unk_275` | `touchedIndexPlusOne` | last actor whose triangles the collision check met, 0 if none | cleared in func_15044380 collision_queries_and_triggers.c:39; func_150AB1F0 ([touched actor store](../../../../src/game/collision/actor_triangle_push_and_ledge.s#L898), 150ABAA4) stores its loop index + 1; event_actor.c:1597-1602 uses value - 1 as an actor index |
| `unk276` | `tileMotion` | what drives tileOffsets while unk282 is not 0: 0 circles, 1 scrolls, 2 aims at attached model 0x2B, 3 centres, 4 swings, 5 set angles, 6 fixed | func_1503A830 actor_look_targets.c:1836-1965 branches on it; setters cutscene_events.c:2450, player_aim_and_actions.c:2709, actor_animation_events.c:1813, 1837. Check: actor_look_targets.c:1835 sets aim to FALSE and mode 3 (1900-1911) never sets it again, so its joint is not used and the offsets go to 0; with unk282 0 the offsets follow the look target whatever the mode |
| `unk27A` | `tileOffsets` | [0] and [1] s, [2] and [3] t of texture tiles 5 and 4, quarter texels | func_1502F9FC actor_draw_and_pose.c:1679-1688 puts them in G_SETTILESIZE; all other uses move them (actor_look_targets.c:1844-2064) |
| `unk288` | `soundTableIndex` | index in D_800BE5A8 | actor_animation_events.c:1557; set from the model in actor_spawning_and_shots.c:728 |
| `unk2CA` | `lookYaw` | 1/256 turn, yaw of the first joint turned to the look target; added to the facing angle in the sight checks | func_15038620 actor_look_targets.c:1040-1643 stores the head joint's turn; added to the facing angle in actor_movement_combat_and_animation.c:687 and actor_script_commands.c:526; event_actor.c:1259. Check: not the head: written only while D_800C3FFA is 0 (actor_look_targets.c:1039, 1146, 1281), and in func_15036CE8 that is joint 7 (125-126), the second pass is joint 0xC (138-139), which is the joint with the eyes (func_1503A830 1802-1810); model 0x05 also uses joint 1 first, then 0x10 (481-488) |
| `unk2CB` | `bounceFactor` | percent of the fall speed kept on landing | func_1505B5F8 actor_movement_combat_and_animation.c:2416, 2446: new y_velocity = -y_velocity * value * constant; default 0x32 (actor_movement_combat_and_animation.c:4017); actor_spawning_and_shots.c:1039. Check: actor_movement_combat_and_animation.c:2416, 2446: D_8009950C and D_80099510 are 0.01; default 50 (4032) |
| `unk2CC` | `impactSound` | sound event for landing and wall hits, 0 none | actor_movement_combat_and_animation.c:2415-2420 passes it to func_1506E5FC; actor_spawning_and_shots.c:1040 |
| `unk2D0` | `animation` | playback state (time, speed, length), 0x3E0 bytes | allocated by func_150838EC actor_spawning_and_shots.c:1002; time +8, speed +0x10, length +0x18; passed to func_150A81D0 actor_draw_and_pose.c:917 |
| `unk_2D4` | `groundShadow` | effect 0x4B: textured square laid on the ground below the actor, smaller and fainter with height (model 0x4D: fades in to full instead) | made by func_1510D970 actor_draw_and_pose.c:235-251; func_1510DA84 ground_shadows.c:114-252 draws a textured square at ground height, smaller and fainter with height. Check: name backed by docs/evidence/data-layout/game_13ae20_float_constants.md; not flat, it follows the ground slope (ground_shadows.c:228-235); actor_draw_and_pose.c:237-245 passes flag 1 for model 0x4D, which selects ground_shadows.c:201-209 |
| `unk_2F4` | `attachedEffects` | list head: func_1514EC1C adds, func_1514ECE0 finds, func_1514ED8C removes | list functions in 179F30; actor_movement_combat_and_animation.c:3035 reads the first node as a position |
| `unk2FA` | `visibleFlags` | the actor is updated only while this is not 0: 1 a view may show it or a player is near path entry 0 (always for players), 0x80 kept on by a script | func_150619A8 actor_movement_combat_and_animation.c:5098-5117 sets bit 0 from func_150623F4 (views, zones, range); event_actor.c:429-431 sets 0x80; the others test for 0 and skip the actor. Check: actor_and_player_updates.c:86 skips the update; func_150623F4 (actor_movement_combat_and_animation.c:5329-5343) returns 1 without any view test when a player is within unk_6 units of path entry 0; also always 1 without a cull radius (5310) |
| `unk_2FC` | `forcedHiddenViews` | one bit per view, added to hiddenViews when the actor is drawn | actor_draw_and_pose.c:1225-1226; bits are 1 << view in camera_camera.c:1535, 1913, tank_controls_and_immune_states.c:134, actor_aim_mount.c:59. Check: unk74 is renamed hiddenViews in p4; actor_draw_and_pose.c:1134-1139 return before 1246 for actors with opacity 0 or a parent, so not every frame |
| `unk_2FD` | `snapUpdates` | updates left in which fades and lights jump to their goal; 2 for a new actor | set actor_movement_combat_and_animation.c:4002; counted down actor_movement_combat_and_animation.c:5094; actor_movement_combat_and_animation.c:4970, actor_attachments.c:713, actor_joint_chains.c:170 and path_racing_and_bots.c:1697 skip the smoothing while it is not 0 |
| `unk2FF` | `hasUpdated` | 0 until the first update; while it is 0 animations start without a blend | actor_and_player_updates.c:162; actor_movement_combat_and_animation.c:3692; raw cutscene_tracks.c:2552. Check: "then" reads as after the update; actor_movement_combat_and_animation.c:3692 |
| `unk300` | `moved` | 1 if the last update changed the position | actor_and_player_updates.c:73, 171-174; placed_object_mesh_and_sway.c:1450 skips actors that did not move |
| `unk301` | `lightCounts` | [0] most lights the buffers hold, [1] lights of the last draw without the ambient one (bit 7: the shared D_800DCD40 is one of them) | maxLights and countOut of func_1515D914 (lights_and_zone_actions.c:154); func_1515E544 (lights_and_zone_actions.c:413) masks 0x7F; actor_spawning_and_shots.c:793, 1121. Check: lights_and_zone_actions.c func_1515D914 stores count + extra + 1, and func_1515E544 (413-435) takes the shared light out of that count; it is not one more |
| `unk_304` | `viewLights` | light buffers, one per view, 0x60 bytes per light | allocated by func_1515D480, index is the view (actor_spawning_and_shots.c:790, actor_attachments.c:706-717, slingshot_bands.c:109); func_1515D914 fills them |
| `unk_314` | `ambientLight` | ambient light, 8 bytes per frame buffer | ambient argument of func_1515D914; index D_800BE9C0 * 8 (actor_attachments.c:715-717, slingshot_bands.c:111); allocated by func_1515D440 |
| `unk31C` | `extension` | extra 0x1C0-byte state; NULL for most actors | allocated and cleared by func_15082A44 actor_spawning_and_shots.c:622 (player slots, models 0x98 and 0x28), func_1506C460 actor_animation_events.c:916 (argument 10), func_151E7F60 menu_and_match_flow.c:4103; many NULL tests; struct108.unk3D4 is a copy and is described with this word |
| `unk_324` | `lookJoints` | up to three joints that turn to a look target: yaw, pitch and speeds of each, 0x48 bytes; NULL if the model has none | allocated by func_15036C70 actor_look_targets.c:57; func_15036CE8 and func_15038620 turn joints 7 and 0xC with it. Check: the block holds arrays [3] indexed by the joint pass D_800C3FFA (actor_look_targets.c:12-24, 1032-1290); "turn" names one motion and reads like the turn steps |

## struct126

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk12` | `aimYawOffset` | the actor aims along facingAngle minus this; 65536 per turn, limited to +-0x2328 | `func_15063A38` player_aim_and_actions.c:291-317 adds the stick to it, limits it to +-0x2328 and turns the actor by the rest; actor_joint_commands.c:97-100 turns a joint by minus it; a thrown object gets `unk7A - unk12` (player_aim_and_actions.c:2976, actor_animation_events.c:4038) |
| `unk28` | `pullX` | x position the actor is moved towards while pullTicks runs | `func_1504CB98` player_movement_and_slopes.c:1148-1151: position += (value - position) * 0.2 while unk30 > 0. Writers: climb zone x and z (:1128), another actor or its joint (actor_catch_and_launch.c:133-139), D_800D3098 points (player_aim_and_actions.c:1520-1525), landing point (player_movement_and_slopes.c:1006) |
| `unk2C` | `pullZ` | z position the actor is moved towards while pullTicks runs | `func_1504CB98` player_movement_and_slopes.c:1148-1151: position += (value - position) * 0.2 while unk30 > 0. Writers: climb zone x and z (:1128), another actor or its joint (actor_catch_and_launch.c:133-139), D_800D3098 points (player_aim_and_actions.c:1520-1525), landing point (player_movement_and_slopes.c:1006) |
| `unk30` | `pullTicks` | while above 0 the actor covers a fifth of the way to pullX, pullZ each update; in 1/30 s, not while unk6B is set | same lines: reduced by D_800BE9A0, tested > 0; set to 0x46, 0x12, 0xD, 0xA, 2 next to pullX and pullZ, cleared at actor_catch_and_launch.c:57 and actor_movement_combat_and_animation.c:4331. Check: counted down by D_800BE9A0, half of the 1/60 s ticks (game_main_loop.c:661-663; use player_movement_and_slopes.c:1148-1151); neighbours deathStageTicks, grenadeFuse and attackDelay count 1/60 s |
| `unk31` | `jumpStage` | 0 when no hover can start, 1 after a jump, 2 after a running jump, 3 to 62 the time of the hover from a second A press, in 1/30 s | `func_1505F298` actor_movement_combat_and_animation.c:4099-4445: 1 for a jump from slow speed, 2 from a run, a second A press in the air sets 3, then ticks are added until 19 to 62; 0 on landing (:2079), in water, on a climb. Check: 0 is not "no jump" (also actions 7 and 8, actor_movement_combat_and_animation.c:4098); the second press is a hover, not a jump: y_velocity 0, then 8 below 13, then held at -8 or more, ended from 19 when A is released and at 62 (actor_movement_combat_and_animation.c:4408-4453); counted by D_800BE9A0 |
| `unk4C` | `wantedHeading` | direction the actor is asked to move in (stick, C buttons or computer), facingAngle without input; 65536 per turn | `func_1504CB98` player_movement_and_slopes.c:657-679: stick heading + camera angle, or unk7A when speed is 0; a jump copies it to the facing (actor_movement_combat_and_animation.c:4101, 4252, 4380). Check: not only the stick: C buttons player_movement_and_slopes.c:601, computer player_movement_and_slopes.c:656-662, snapped to unk_34 or its opposite :663-668, facingAngle :673 |
| `unk52` | `strafeUpdates` | set to 2 while C buttons are held, halved each update | player_movement_and_slopes.c:583-617: 2 when a C button moves the actor, else the actor is stopped; actor_and_player_updates.c:630 halves it each update. Check: not ticks: actor_and_player_updates.c:630 does >>= 1 once per update; set at player_movement_and_slopes.c:589 before the angle test, so also when the held C buttons cancel out and the actor stops (:608) |
| `unk54` | `noCollisionTicks` | while above 0 the map collision check func_15044380 is skipped; in 1/30 s | player_movement_and_slopes.c:1286-1299: `func_15044380` (tests the path against the map) runs only at <= 0; counted down actor_and_player_updates.c:628; set to 8, 0xA, 0xC while climbing or getting up a ledge. Check: counted down by D_800BE9A0 (actor_and_player_updates.c:628), half of the 1/60 s ticks |
| `unk55` | `jumpGraceUpdates` | set to 4 on the ground, 1 less each update; a jump can still start until it reaches 0 | actor_movement_combat_and_animation.c:2075 sets 4 on the ground; :4201 allows a jump at height <= 0 or while it is not 0; cleared by the jump, a ledge, water; counted down actor_and_player_updates.c:629. Check: not ticks: actor_and_player_updates.c:629 takes off 1 per update whatever the tick count (same case as groundedUpdates); set actor_movement_combat_and_animation.c:2075, read :4201 |
| `unk75` | `availableAction` | action the actor can start: number in the low 7 bits; with 0x80 zones neither replace nor clear it | `func_15080500` context_action_dialogue.c:30-36 stores the value of the zone; context_action_dialogue.c:60-72 clears it each update unless bit 0x80 is set; `func_1506045C` actor_movement_combat_and_animation.c:4496 uses the low 7 bits as the wanted action. Check: not only offered by a place: func_15080620 gives one with 0x80 (context_action_dialogue.c:43-52); func_15080500 (:30-36) does not replace it and func_150806A8 (:60-72) does not clear it |
| `unk78` | `currentAction` | number of the action in progress, 0 for none; numbered as availableAction without 0x80, already 0 while the end animation plays | `func_15065A5C` player_aim_and_actions.c: `= desired` when an action starts, 0 when it ends; compared with `desired` throughout; camera/camera_camera.c:1457-1465 and camera_commands.c:69 use it as the action number of the view. Check: cleared together with actionStage = 3 (player_aim_and_actions.c:1362-1365, 2893-2894), so 0 does not mean the action is over; no write with 0x80 seen (actor_movement_combat_and_animation.c:4533 masks it) |
| `unk84` | `computerControlled` | 1 when the game writes the stick and button values instead of reading a controller | player_movement_and_slopes.c:261-280: when set, stick and buttons come from unk85, unk86, unk8A, unk8C, otherwise from the controller; set at actor_spawning_and_shots.c:653 and path_racing_and_bots.c:597 |
| `unk88` | `previousButtons` | buttons held in the last update | player_movement_and_slopes.c:1673 stores the held buttons at the end of the update; read as "was held" next to `!(button & 0x2000)` (player_aim_and_actions.c:1704, 1800, 2164, 2393, 2492, 2567, 2617) |
| `unk8A` | `heldButtons` | | player_movement_and_slopes.c:268, 277, 639: exchanged with `D_800CC284->button`; bit 0x2000 tested actor_attachments.c:2508, 2518, actor_death_and_projectiles.c:628 |
| `unk8C` | `pressedButtons` | buttons newly pressed | player_movement_and_slopes.c:269, 640: exchanged with D_800CC288, which is taken from the new presses D_800BE710 (:278) |
| `unk8E` | `heldButtonsTicks` | when this runs out, heldButtons is cleared; for stored input only; in 1/30 s | `func_1504C854` actor_and_player_updates.c:849-870: each is counted down, at 0 unk8A or unk8C is cleared. Check: counted down by D_800BE9A0 (func_1504C854, actor_and_player_updates.c:859) |
| `unk8F` | `pressedButtonsTicks` | when this runs out, pressedButtons is cleared; for stored input only; in 1/30 s | `func_1504C854` actor_and_player_updates.c:849-870: each is counted down, at 0 unk8A or unk8C is cleared. Check: counted down by D_800BE9A0 (func_1504C854, actor_and_player_updates.c:866) |
| `unk95` | `climbZone` | 0 for none, else index + 1 in D_800D3098; 0x80 when the climb stops at the top | zone_triggers.c:366-380 stores i + 1 of a D_800D3098 entry of kind 1, mode 5, with 0x80 when its unk_18 is set; player_movement_and_slopes.c:1119, 1433 index D_800D3098 with it; :1467-1480 without 0x80 the actor goes over the top |
| `unk97` | `climbFromTop` | 1 while the actor gets onto climbZone from its top end | zone_triggers.c:360-373: 1 when the actor stands near the top of the zone, turned round; player_movement_and_slopes.c:1140, 1441 then no climbing and animation 0x31A; cleared by its event (actor_animation_events.c:1235) |
| `unk114` | `height` | world units, from func_1507C3E0 | respawn_points_and_stats.c:216 passes them to `func_1507C3E0(actor, heightOut, widthOut, depthOut)` (actor_size.c:68); defaults 180, 60, 60 (player_size_reset.c:13); eye height is 0.75 of unk114 (camera/camera_camera.c:1486) |
| `unk116` | `width` | world units, from func_1507C3E0 | respawn_points_and_stats.c:216 passes them to `func_1507C3E0(actor, heightOut, widthOut, depthOut)` (actor_size.c:68); defaults 180, 60, 60 (player_size_reset.c:13); eye height is 0.75 of unk114 (camera/camera_camera.c:1486) |
| `unk118` | `depth` | world units, from func_1507C3E0 | respawn_points_and_stats.c:216 passes them to `func_1507C3E0(actor, heightOut, widthOut, depthOut)` (actor_size.c:68); defaults 180, 60, 60 (player_size_reset.c:13); eye height is 0.75 of unk114 (camera/camera_camera.c:1486) |
| `unk11A` | `actionStage` | 0 none, 1 starting, 2 ready, 3 ending (currentAction is then already 0); not every action uses it | `func_150642AC` player_aim_and_actions.c:558-580 and `func_15065A5C`: 1 with the start animation, 2 while the action can be used, 3 with the end animation, 0 none; jumps and turns are blocked at 1 and 3 (actor_movement_combat_and_animation.c:4205, player_movement_and_slopes.c:855). Check: "of currentAction" is wrong for 3: player_aim_and_actions.c:1362-1365 and 2893-2894 set 3 and clear currentAction together; player_aim_and_actions.c:558-580 sets stages too; several actions stay at 0 |
| `unk120` | `deathStage` | 0 alive, 1 to 9 the steps from death to respawn, 10 no respawn, 11 and 12 a shorter way to the respawn | `func_1507CD64` player_death_and_respawn.c:166-298 leaves 0, `func_1507C8FC` :33-125 and `func_151814FC` fades_flashes_and_wipes.c:567-608 step it, `func_1507D1D8` (respawn) :371 sets 0 again. Check: 10 is an end, not a step: player_death_and_respawn.c:427 and 452 (match over, no lives left); 11 and 12 are entered on their own path (player_death_and_respawn.c:64-72, 298) |
| `unk122` | `respawnRequested` | lets deathStage go from 5 to 6 | player_death_and_respawn.c:90-101: set by the A button or when no choice is needed, and lets stage 5 go to 6 |
| `unk124` | `deathStageTicks` | time left in deathStage 2 or 7; in 1/60 s | player_death_and_respawn.c:62-112, fades_flashes_and_wipes.c:601: counted down by D_800BE9E4 in stages 2 and 7, which end at 0. Unit: player_death_and_respawn.c:77, 83, 110 take off D_800BE9E4 |
| `unk129` | `targetIndex` | actor index, -1 for none | path_racing_and_bots.c:2809 stores `targets[arg0]`; tank_controls_and_immune_states.c:375, 389 indexes D_800CC2D0 with it |
| `unk12A` | `aimError` | 0 or 1, chosen at random; 1 makes the computer aim 10 degrees and 400 units off | path_racing_and_bots.c:2834-2838: 0, or 1 by a random test against a skill table; tank_controls_and_immune_states.c:404-406 adds 10 degrees and 400 units with it |
| `unk_130` | `viewDirection` | unit vector from viewOrigin to viewTarget | camera/camera_camera.c:1623-1639 and 1866-1877: unit vector from the two angles, camera position, position + vector; camera_view_animation.c:216-218 stores direction, eye, at; gunfire_and_explosion_effects.c:861-880 follows the line |
| `unk_13C` | `viewOrigin` | eye position of the aiming view | camera/camera_camera.c:1623-1639 and 1866-1877: unit vector from the two angles, camera position, position + vector; camera_view_animation.c:216-218 stores direction, eye, at; gunfire_and_explosion_effects.c:861-880 follows the line |
| `unk_148` | `viewTarget` | point the aiming view looks at | camera/camera_camera.c:1623-1639 and 1866-1877: unit vector from the two angles, camera position, position + vector; camera_view_animation.c:216-218 stores direction, eye, at; gunfire_and_explosion_effects.c:861-880 follows the line |
| `unk_16C` | `viewYaw` | degrees, follows viewYawTarget; 0 is +x, 90 is -z | camera/camera_camera.c:1587-1588, 1641-1645: moved to unk_174, unk_178 by `func_15049688` and turned into the direction; player_movement_and_slopes.c:436, 549 gives the yaw to the actor |
| `unk_170` | `viewPitch` | degrees, follows viewPitchTarget; positive looks down | camera/camera_camera.c:1587-1588, 1641-1645: moved to unk_174, unk_178 by `func_15049688` and turned into the direction; player_movement_and_slopes.c:436, 549 gives the yaw to the actor |
| `unk_174` | `viewYawTarget` | degrees, moved by the stick; the computer may set it directly | same function: the stick changes them (:1591-1592, 1854-1855), the pitch is limited to -80..80 and similar. Check: path_racing_and_bots.c:2702 writes it (GameB4080CameraLink previous[0] = 0x174) with no stick involved |
| `unk_178` | `viewPitchTarget` | degrees, moved by the stick; the computer may set it directly | same function: the stick changes them (:1591-1592, 1854-1855), the pitch is limited to -80..80 and similar. Check: path_racing_and_bots.c:2703 writes it (GameB4080CameraLink previous[1] = 0x178) with no stick involved |
| `unk_17C` | `viewYawSpeed` | speed state of the smoothing of viewYaw | third argument of `func_15049688` (math_springs.c:43-69): value += speed * time |
| `unk_180` | `viewPitchSpeed` | speed state of the smoothing of viewPitch | third argument of `func_15049688` (math_springs.c:43-69): value += speed * time |
| `unk_184` | `viewZoomX` | zoom kept from the last use of the first person view; 0 is none, more negative is closer | camera/camera_camera.c:1503-1520, 1638-1639: copied to the zoom of the camera (unk19C to unk1A8) on entry and back each update; local names min_zoom and zoom_step |
| `unk_188` | `viewZoomY` | viewZoomX times the view's height divided by its width | camera/camera_camera.c:1503-1520, 1638-1639: copied to the zoom of the camera (unk19C to unk1A8) on entry and back each update; local names min_zoom and zoom_step. Check: "aspect ratio" normally reads as width over height; camera/camera_camera.c:1440 is scale_y / scale_x, used at :1516 |
| `unk_190` | `viewZoomAction` | the action that viewZoomX was chosen for | camera/camera_camera.c:1491-1505: a new action number chooses a new zoom |
| `unk_194` | `resetViewAngles` | 1 makes the next first person view start from the actor's yaw | camera/camera_camera.c:1450, 1489, 1521 set 1, :1507-1514 restarts both angles from the actor and clears it |
| `unk197` | `firstPersonView` | 0 off, 2 on | camera/camera_camera.c:1479 set to 2 on entry, :1538-1640 camera placed at the actor's eye, `func_15127EB8` :1876 clears it; the stick then turns viewYawTarget and viewPitchTarget |
| `unk19B` | `grenadeThrowStage` | 0 none, 1 to 4 one kind of throw, 5 to 7 the other | player_movement_and_slopes.c:311-321 starts 1 or 5 when grenade_count is not 0; `func_15065A5C` player_aim_and_actions.c:2839-2955 steps 1-4 and 5-7 |
| `unk_19C` | `grenadeFuse` | 1/60 s left on the grenade in the hand, from 240; the thrown grenade takes it over | player_aim_and_actions.c:2862-2875: 240, counted down while held, at 0 the throw is ended; actor_animation_events.c:3999-4006 gives the rest to the thrown one; actor_attachments.c:2618 faster sound below 120. Unit: player_aim_and_actions.c:2869 takes off D_800BE9E4 |
| `unk19E` | `attackDelay` | 1/60 s until the next attack is allowed | player_aim_and_actions.c:1905-2811: set to 30-180 with each attack, which needs it to be 0; counted down actor_and_player_updates.c:631-634. Unit: actor_and_player_updates.c:631-633 takes off D_800BE9E4 |
| `unk_1A6` | `extraHeight` | added to the actor's height by func_1507C3E0; one attachment type adds 0xAA | `func_1507C3E0` actor_size.c:153 `height += field_1A6`; attachment type 0x5A adds 0xAA when attached and takes it off again (actor_attachments.c:838, 902) |
| `unk1AA` | `attackCount` | attacks counted for the accuracy percentage: shots, grenade throws, starts of action 0x15, about one per second of flame, and amounts added by scripts; hits are divided by it, and it breaks score ties (fewer is better); kept across a respawn | read as the divisor of the hits in menu_and_hud_draw.c:695-701 and as a tie breaker in menu_and_match_flow.c:3185-3187. + 1 each: gunfire_and_explosion_effects.c:845, grenades player_aim_and_actions.c:2863, 2971, action 0x15 player_aim_and_actions.c:2112, actor_spawning_and_shots.c:279, rideable_actor.c:69, flame effects/characterflamethrower.c:2679 (once per 61 ticks), actor_gunfire.c:431; a script adds an amount in actor_animation_events.c:4163 |
| `unk_1B3` | `strafing` | 1 when the C buttons moved the actor in this update | player_movement_and_slopes.c:260 cleared at the start of the update, :606 set when a C button gives a direction; camera/camera_camera.c:1318 then takes the C buttons away from the camera |
| `unk_1B8` | `turretPitch` | degrees relative to the vehicle, -20 to 80, positive is up | `func_150ED748` tank_controls_and_immune_states.c:374-607: turned to a target, or set from the view minus the vehicle's own angles (:528-552); limited to -20..80 and 0..360; sent on as 1/50 degree |
| `unk_1BC` | `turretYaw` | degrees relative to the vehicle, 0 to 360 | `func_150ED748` tank_controls_and_immune_states.c:374-607: turned to a target, or set from the view minus the vehicle's own angles (:528-552); limited to -20..80 and 0..360; sent on as 1/50 degree |

## struct178

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk0` | `x` | | `func_150A1DA0` zone_triggers.c:488-590 tests a point against the volume; copied to positions elsewhere |
| `unk_2` | `y` | base of a cylinder, box or plane; centre of a sphere | `func_150A1DA0` zone_triggers.c:488-590 tests a point against the volume; copied to positions elsewhere |
| `unk4` | `z` | | `func_150A1DA0` zone_triggers.c:488-590 tests a point against the volume; copied to positions elsewhere |
| `unk_6` | `halfWidth` | along x before the yaw; the radius of a cylinder or sphere | same function: x limit of box and plane, squared radius of cylinder and sphere; bounds task_and_zone_setup.c:140-268 |
| `unk_8` | `height` | not used by a sphere | same functions: y from base to base + height; z limit of the box |
| `unk_A` | `halfDepth` | along z before the pitch and yaw, box only | same functions: y from base to base + height; z limit of the box. Check: the test undoes the yaw and then the pitch before it compares z (zone_triggers.c:534-549); x, for halfWidth, is not changed by the pitch |
| `unk_C` | `pitch` | degrees | `func_150A0D14` zone_triggers.c:87-96 takes sine and cosine of value * pi / 180; yaw * 182.04445 gives an actor angle (player_movement_and_slopes.c:1137) |
| `unk_10` | `yaw` | degrees | `func_150A0D14` zone_triggers.c:87-96 takes sine and cosine of value * pi / 180; yaw * 182.04445 gives an actor angle (player_movement_and_slopes.c:1137) |
| `unk_14` | `disabled` | 1 when the volume is skipped | recorded; volumes with it set are skipped |
| `unk_15` | `kindAndShape` | kind in bits 2-7; shape in bits 0-1: 0 cylinder, 1 sphere, 2 box, 3 plane | recorded as two fields: `>> 2` is the kind, `& 3` the shape |
| `unk_16` | `flags` | 1: actor must be within 5 units of the ground; 4: left out of the volume masks; 8: listed with the planes | recorded; only bits are tested |
| `unk_24` | `sinPitch` | | written by `func_150A0D14` zone_triggers.c:87-96, read by the containment test |
| `unk_28` | `cosPitch` | | written by `func_150A0D14` zone_triggers.c:87-96, read by the containment test |
| `unk_2C` | `sinYaw` | | written by `func_150A0D14` zone_triggers.c:87-96, read by the containment test |
| `unk_30` | `cosYaw` | | written by `func_150A0D14` zone_triggers.c:87-96, read by the containment test |

## struct197

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk4` | `animationId` | low 15 bits; 0x8000 stops on the last frame instead of looping | `func_1505E0C4` actor_movement_combat_and_animation.c:3500 stores the number; bit 0x8000 stops at the end in `func_1507BDB0` animation_step.c; masked actor_attachments.c:1035 |
| `unk8` | `animationTime` | in animation frames, 30 per second at speed 1; below duration when looping, up to duration - 1 when it stops at the end | `func_1507BDB0` adds speed * time step and wraps at the duration; recorded words "animation time" in docs/evidence/naming/actor_animation_model_group_semantics.md. Check: 1 when it stops at the end - not ticks: advances by animationSpeed * D_800BE9A4 and D_800BE9A4 is ticks * 0.5 (animation_step.c:45, 57, game_main_loop.c:659); when looping it wraps only at duration, back to a start time (animation_step.c:106) |
| `unkC` | `previousAnimationTime` | animationTime of the animation being blended out; does not advance | `func_1505E060` actor_movement_combat_and_animation.c copies unk8 here when a new animation starts. Check: func_1505E060 and func_1505E0C4 copy it (actor_movement_combat_and_animation.c:3486, 3578); func_1507BDB0 advances only animationTime |
| `unk10` | `animationSpeed` | 1 is 30 animation frames per second, or half a frame per game tick; negative plays backwards | `func_1507BDB0`, same value as struct127.animation_speed. Check: "per game tick" is off by two: animation_step.c:45, 57 use D_800BE9A4 = ticks * 0.5 (game_main_loop.c:659); cutscene_events.c:2718 needs 2.0f * duration / time for the same reason |
| `unk18` | `duration` | in animation frames, 30 per second at speed 1 | from descriptor byte +3 (same document); end of the time in `func_1507BDB0`. Check: not ticks, same proof as animationTime; byte 3 of the animation header (actor_movement_combat_and_animation.c:3606), used as a frame count in actor_draw_and_pose.c:775-788 |
| `unk_3A` | `blendStep` | taken from blendRemaining per game tick (1/60 s) | `func_1507BDB0` subtracts step * ticks from 0x3FF to 0; asm `func_150A81D0` uses unk_3C / 1024 as the share of the old animation; actor_death_and_projectiles.c:627 waits for <= 0. Check: right, but the times in this struct run at 30 per second while this one uses D_800BE9E4 (animation_step.c:145) |
| `unk_3C` | `blendRemaining` | share of the old animation in 1024ths, counted down from 0x3FF or less; above 0 while blending | `func_1507BDB0` subtracts step * ticks from 0x3FF to 0; asm `func_150A81D0` uses unk_3C / 1024 as the share of the old animation; actor_death_and_projectiles.c:627 waits for <= 0. Check: it does not always start at 0x3FF: going back to the animation being blended out starts at 0x3FF minus the rest (actor_movement_combat_and_animation.c:3552-3553), and from 600 up it is kept (:3555) |
| `unk_45` | `frameStride` | bytes per stored frame, 0 when the animation has no frames; a new attached model starts with 1 | byte +5 of the descriptors at 0x40 and 0x210, recorded as the frame stride; `func_1502D824` actor_draw_and_pose.c multiplies the frame number with it. Check: attached_models.c:70-71 set 1 before any animation is loaded |
| `unk_215` | `previousFrameStride` | the same for the animation being blended out | byte +5 of the descriptors at 0x40 and 0x210, recorded as the frame stride; `func_1502D824` actor_draw_and_pose.c multiplies the frame number with it |

## BotTable

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_18` | `seenInactiveMask` | one bit per actor without its unk_14 bit that had its last update; stays set when the actor gets the unk_14 bit back | func_1508A6FC :1658-1661, 1808; func_1508E89C :3344-3346. Check: there is no member activeMask; func_1508A6FC only sets bits (path_racing_and_bots.c:1658-1661), only func_1508E89C clears one (:3345); an actor never in unk_14 gets its bit too |
| `unk_9C` | `pathGroups` | node group for the height of the actor (func_15085DA8), -1 when not updated | func_1508A6FC :1696 func_15085DA8(y); that function returns the group of path nodes for a height; :1537, 3350 |
| `unk_11C` | `targetActors` | actor index, -1 for none | func_1508D850 :2806-2818 index of D_800CC2D0; func_1508A6FC :1709 -1 on death; :2047, 2361 |
| `unk_29C` | `fireTimers` | 1/60 s since the current firing interval began, negative while the first shot is delayed | func_1508A6FC :1673, 1758-1762, 1792: fires when it passes 0; func_1508D850 :2827-2833; func_1508CAD8 :2743. Check: not the time since the last shot: func_1508D850 sets it to 0 also when it does not fire for lack of sight (:2827-2831); mode 1 weapons fire for the whole time from 0 to D_800872D8 (:2739-2746); it is set back to -D_800872E0 whenever there is no aim target (:1791-1792). Unit: path_racing_and_bots.c:1673 adds D_800BE9E4 |
| `unk_31C` | `aimTargetPlusTwo` | actor index plus 2, 0 for none; func_1508CAD8 looks it up as spawnIndex, the same number for players | func_1508A6FC :1725-1770 `targets[i] - 2` is the actor index for func_1508CAD8 and actor unk222. Check: func_1508CAD8 passes value - 2 to func_1505EEF4 (:2535), which compares actor 0x13F (actor_movement_combat_and_animation.c:3957), while :1661 and :1677 use it as index of D_800CC2D0; equal for indexes below D_8008FD8C (actor_spawning_and_shots.c:599-614), not proven above |
| `unk_35C` | `deathHandled` | 1 once the death or the drop-out was handled, also set for a newly placed actor; 0 again while the actor has health | func_1508A6FC :1698-1722. Check: the test at :1697 is also true for unk_2FD != 0, which func_1505F188 sets to 2 (actor_movement_combat_and_animation.c:4002), so it can be 1 with health left |
| `unk_39C` | `health` | 0 when not updated | func_1508A6FC :1622 func_150859AC(i, 4) = PlayerRecord.unk_09; others test > 0; :3339 |
| `unk_3DC` | `lastAttacker` | actor index, plus 0x80 in the update after the hit; also 0 before the first hit | func_1508A6FC :1616 copy of D_800E0BB8, which func_151E5FF4 sets to attacker index. Check: D_800E0BB8 is cleared to 0 at the start (menu_and_match_flow.c:2127), and 0 is also actor 0; :1711-1713 then credits team of actor 0 |
| `unk_4DC` | `grenadeCounts` | | func_1508A6FC :1693 copy of grenade_count |
| `unk_55C` | `exitNodes` | id of a path node outside the BotPoint circle the actor is in, -1 for none | func_1508B3F8 :1923-1984 |
| `unk_5DC` | `enemyRanking` | 16 per actor: actor indexes from the lowest cost, -1 ends the row | func_1508A1BC :1568-1586 sorted insert; func_1508B9BC and func_1508BF14 scan a row to -1 |
| `unk_9DC` | `enemyCosts` | weighted distances in the order of enemyRanking | func_1508A1BC :1568-1577; :2189 |
| `unk_EA4` | `itemCount` | | loop limit over the item arrays :2851, 3115 |
| `unk_EA8` | `itemPlaceCount` | | func_1508DC24 :3136 random place below this count |
| `unk_EAC` | `itemReturnTime` | 1/60 s until a taken or left item appears again | func_1508DAEC :2877, func_1508DC24 :3169, 3176: start value of unk_1070 |
| `unk_EB0` | `heldItems` | item index per actor, -1 for none | func_1508DAEC :2867-2872, func_1508DC24 :3180, func_1508E89C :3359 |
| `unk_EF0` | `itemObjects` | objectId of the placed object | func_1508DC24 :3113 func_151149AC(id) returns the placed object |
| `unk_F70` | `itemOwners` | actor index, 0x2000 may be set, -1 for none and for a held item with flag 2 | func_1508DC24 :3176 target. Check: the pickup does not store an owner when itemFlags has 2 (:3172-3177) |
| `unk_FF0` | `forcedKinds` | per actor: item kind that replaces the one from heldItems, 0 for no replacement, 0x457 for empty hands | func_1508DC24 :2985-2998; func_1508A6FC :1716 cleared on death. Check: "0 for none" reads as no item, but 0 means heldItems counts (:2991-2998); unk31C->unk19B > 0 still overrides it (:2986-2990) |
| `unk_1070` | `itemTimers` | 1/60 s until the item appears, 0 when it can be taken, -1 while it is held (never -1 with flag 2) | func_1508DC24 :3123-3175, func_1508DAEC :2885. Check: with itemFlags 2 the pickup starts unk_EAC again although the actor holds the item (:3172-3173, 3183). Unit: path_racing_and_bots.c:3128 takes off D_800BE9E4 |
| `unk_10F0` | `itemPlaces` | place the item is at, -1 for none | func_1508DC24 :3143, 3152, 3180; :2877 |
| `unk_1170` | `defaultKind` | item kind of actors that hold no item | func_1508DC24 :2997 kind when no item is held |
| `unk_1174` | `itemKinds` | | func_1508DC24 :2995, 3167, 3194 |
| `unk_11F4` | `itemFlags` | 1 random place, 2 comes back while it is still held, 4 gets no new place when it comes back | func_1508DAEC :2875, func_1508DC24 :3136, 3137, 3175. Check: flag 2: the pickup still stores heldItems (:3183) but restarts the timer (:3175-3176), so "without being held" is wrong; flag 4 only skips the choice of a place (:3136), a dropped item is still moved to the place of death (:3132-3135) |
| `unk_1274` | `fixedItemPlaces` | place index per item, used when itemFlags has neither 1 nor 4 | func_1508DC24 :3150. Check: the read at :3150 is inside !(flags & 4) (:3136) |
| `unk_12F4` | `dropTimers` | 1/60 s a dropped item stays where its owner died, 0 when not dropped | func_1508DAEC :2881 300 on death, func_1508DC24 :3120-3132. Unit: path_racing_and_bots.c:3121 takes off D_800BE9E4 |
| `unk_1374` | `dropX` | where the owner died | func_1508DAEC :2882 actor x_position, func_1508DC24 :3133 |
| `unk_13F4` | `dropY` | 50 units above the owner | the same, y_position + 50. Check: actor y_position + 50 (:2883) |
| `unk_1474` | `dropZ` | | the same, z_position |
| `unk_14F4` | `itemPlaceNodes` | id of the path node of each place | func_1508DC24 :3153 func_15086D48(id) finds the node |
| `unk_15B4` | `enemyWeights` | 16 per actor, factor of the enemy cost in units of 1/255 | func_1508BC20 fills it; func_1508B9BC :2020, 2040 `* 0.00392` |
| `unk_16B4` | `frameTime` | D_800BE9E4 (1/60 s since the last update), but 1 instead of 0 | func_1508A6FC :1809-1813; func_1508CAD8 :2588 divides a movement by it |
| `unk_16B8` | `playerCostScale` | factor on the cost of local players, from the bot level | func_15089BC0 :1400, func_1508A1BC :1563-1564 only for i < D_8008FD90 |
| `unk_16BC` | `tableId` | id of the script whose data this table is (D_800D2E48), 0xB7 to 0xBE without 0xBC | func_15089BC0 :1399; all others compare it with 0xB7, 0xB8, 0xB9. Check: func_15089BC0 has no case 0xBC (:1367-1392); func_1509B570 takes the id of an EventScript (task_scripts.c:36), and D_800D2E48 is key & 0x3FF (:263-264) |
| `unk_16C0` | `sightMasks` | bit n: line of sight to actor n that crosses no link between type 1 path nodes; bit 16 + n: line of sight to actor n | func_1508C1A4 :2305-2324 (hit test, then func_15086D94), func_1508C5B8 clears pairs; :1448, 1540, 2717, 2829. Check: "open path" is more than the code shows: the low bit is the same ray test plus func_15086D94 (:2305-2324), and no C code reads the low half alone (:1448, 1540, 2717, 2829) |
| `unk_1700` | `sightActorA` | pair whose line of sight was tested last | func_1508C5B8 :2345, 2409 |
| `unk_1701` | `sightActorB` | | func_1508C5B8 :2346, 2410 |
| `unk_1702` | `actorCursor` | actor that func_1508C9CC looked at last | func_1508C9CC :2423, 2440 |
| `unk_1703` | `playerCursor` | local player that func_1508CA88 returned last | func_1508CA88 :2445-2449 |
| `unk_1704` | `rankingCursor` | actor whose row of enemyRanking was rebuilt last | func_1508A1BC :1507-1511 |
| `unk_1705` | `wantedAimSide` | -50, 0 or 50; aimSide moves towards it | func_1508A6FC :1768-1782 |
| `unk_1715` | `wantedAimDrop` | 0 or 50; aimDrop moves towards it | func_1508A6FC :1769-1787 |
| `unk_1725` | `aimSide` | units the aim passes beside the target | func_1508A6FC :1768 to arg4 of func_1508CAD8, moved at a right angle to the aim direction (:2625-2632) |
| `unk_1735` | `aimDrop` | units the aim is lowered | func_1508A6FC :1769 to arg5 of func_1508CAD8, subtracted from the height (:2651, 2653) |
| `unk_17A8` | `aimX` | point the actor aims at | func_1508CAD8 :2594-2611 moves to the target and gives the yaw; :1744, 1751 |
| `unk_17E8` | `aimY` | | func_1508CAD8 :2651-2660 gives the pitch; :1745 |
| `unk_1828` | `aimZ` | | as unk_17A8 for z; :1746, 1752 |
| `unk_1868` | `aimRate` | share of the way to the target the aim point moves per 1/60 s | func_1508CAD8 :2600 times D_800BE9E4, limited to 1; :1405, 1743. Unit: path_racing_and_bots.c:2600 multiplies it with D_800BE9E4 |

## struct108

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk0` | `movementModeIndex` | number of the bit set in movementMode | func_15125394 camera_camera.c:946-961 counts up to the set bit of unk2C |
| `unk2` | `savedMovementModeIndex` | one per save slot | func_15123934 camera_camera.c:387-394 stores, func_151239CC camera_camera.c:405-412 restores |
| `unk2C` | `movementMode` | one bit; selects the function that moves the camera | func_15128540 camera_camera.c:2079-2099 and func_151283B8 pick the mover from the bit; func_1512C490 camera_view_animation.c:186-193, 226-237 picks what is drawn |
| `unk30` | `savedMovementMode` | one per save slot | func_15123934 camera_camera.c:387-394 stores, func_151239CC camera_camera.c:405-412 restores |
| `unk134` | `angleOffsetPreset` | row of D_800894F0, the settings for pitchOffset and yawOffset | func_151287E0 camera_angle_offsets.c:64-77 (`setting`); camera_aim.c:512-513 |
| `unk138` | `savedAngleOffsetPreset` | one per save slot | func_15123934 camera_camera.c:387-394 stores, func_151239CC camera_camera.c:405-412 restores |
| `unk1B4` | `distancePreset` | row of D_800A34B0: targetDistance and defaultHeight; button 0x8 goes down to the next allowed one and from the lowest back to 3, but does nothing at 1 | func_15124B18 camera_camera.c:776-778; camera_camera.c:289-298; camera_obstacle_scan.c:501 (scan size per preset). Check: camera_camera.c:287-297: no change when it is 1; with allowedPresets 0xD (camera_setup.c:86) it only goes 3, 2, 3, so "steps through 3, 2, 1" is wrong |
| `unk1B6` | `savedDistancePreset` | one per save slot | func_15123934 camera_camera.c:387-394 stores, func_151239CC camera_camera.c:405-412 restores |
| `unk1E0` | `allowedPresets` | bit n set: distancePreset n can be chosen with the button | func_15123568 camera_camera.c:295, the only read; writes 0xD, 3 |
| `unk1E2` | `savedAllowedPresets` | one per save slot | func_15123934 camera_camera.c:387-394 stores, func_151239CC camera_camera.c:405-412 restores |
| `unk20C` | `savedSlotUsed` | 1 while the save slot holds a copy | camera_camera.c:387, 398 test and set; camera_camera.c:405, 414 test and clear; camera_camera.c:2122 clears all |
| `unk2BC` | `lookAt` | the point the camera looks at, world units | "at" argument of the look-at call func_15047B80, camera_view_animation.c:203-205, 224; pitch and yaw come from it, camera_camera.c:917-944 |
| `unk2C8` | `previousLookAt` | lookAt of the frame before | camera_camera.c:95; camera_commands.c:151; camera_follow_and_face.c:18-19 adds the difference |
| `unk2E0` | `savedLookAt` | lookAt before the view offsets are added; put back at the start of the next frame unless snapUpdates or movementMode bit 0x400000 is set; not a save slot | camera_view_animation.c:184 (stored), camera_camera.c:88 (restored). Check: camera_camera.c:76-90: with unk23C set it is overwritten from lookAt first; the other saved... members are the 21 slots |
| `unk2EC` | `savedPosition` | position before the view offsets are added; put back like savedLookAt; not a save slot | camera_view_animation.c:185 (stored), camera_camera.c:89 (restored). Check: camera_camera.c:76-90, same as unk2E0 |
| `unk304` | `previousPosition` | position of the frame before | camera_camera.c:93; zone_triggers.c:151-153 copies it to old_x_position and so on; camera_obstacle_scan.c:801 start of the collision move |
| `unk2A4` | `focus` | x and z ease to the actor, or to the middle of two actors, and are copied to lookAt; lookAt.y does not come from it; in scenes it is the point looked at | func_151247C0 camera_camera.c:690-729; camera_commands.c:204 and camera_view_animation.c:189 (scene target). Check: camera_camera.c:727-728 copies only x and z; lookAt.y is made from the y or groundY of the actor, never from focus.y (:835-902); scenes camera_commands.c:204-214, camera_view_animation.c:187-189 |
| `unk2B0` | `previousActorPosition` | position of the followed actor at the end of the last frame | func_151284C4 camera_camera.c:2048-2050; compared in camera_camera.c:1346-1349; camera_obstacle_scan.c:230 |
| `unk_3C0` | `positionVelocity` | units per second; velocity of position in movementMode 0x40, 0x80 and 0x800000 | camera_fixed_point.c:79-99; camera_line_motion.c:158-160. Check: also used by func_15122440 for mode 0x80 (camera_swim_and_follow.c:146-159, velocity at 0x3C0), not only by the fixed and line cameras (camera_fixed_point.c:79-99, camera_line_motion.c:158-160) |
| `unk_3FC` | `swingVelocity` | velocity of position while the camera swings round something that hides the view | camera_obstacle_scan.c:449-451 |
| `unk_2A0` | `lookAtVelocityY` | velocity of lookAt.y in the smoothing | func_15124C38 camera_camera.c:832, 886, 906 |
| `unk3D0` | `actor` | the actor the camera follows | func_151254F4 camera_camera.c:1042; camera_camera.c:2130; focus is read from it, camera_camera.c:690-711 |
| `unk244` | `secondActorIndex` | 0 when there is none | func_15124770 camera_camera.c:651-654; test camera_camera.c:690 |
| `unk248` | `secondActor` | focus is the middle of this and actor | camera_camera.c:652; camera_camera.c:693-700 |
| `unk23D` | `viewIndex` | index of this view in D_800DBFF0 and in the per-view tables | camera_setup.c:63; indexes D_800DBFF4, D_800BE628, D_800DC2B0 |
| `unk368` | `controllerIndex` | controller whose newly pressed buttons are read while unk23E is not 0; always the same as viewIndex | only read: index of D_800BE710, camera_camera.c:1289; writes camera_setup.c:104, camera_camera.c:2132. Check: both writes store viewIndex (camera_setup.c:101-104, camera_camera.c:2128-2132); the only read is camera_camera.c:1289; controller itself is picked by viewIndex (:91) |
| `unk36C` | `controller` | | D_800BE728[view], camera_camera.c:91; button and stick reads camera_camera.c:435-640, 1466, 1580 |
| `unk36A` | `pressedButtons` | buttons that went down this frame; some bits are masked or forced | D_800BE710, which controller_rumble_and_saves.c:103 makes as ~old & new; camera_camera.c:92, 1293; masks camera_camera.c:1276-1329 |
| `unk23C` | `snapUpdates` | while not 0 the camera jumps to its goals with no smoothing; 1 less each camera update, only 1 is ever set | camera_camera.c:2052 countdown; jumps camera_camera.c:96, 578, 685, 884, camera_fixed_point.c:75. Check: camera_camera.c:2052 takes off 1 per update whatever the tick count, while the other ...Frames members here lose D_800BE9E4 ticks; struct127 already has snapUpdates for the same thing (include/types.h:697) |
| `unk298` | `actorMoved` | 1 if the actor is not where it was last frame; always 0 in movementMode 0x100 | func_15126138 camera_camera.c:1346-1354; read camera_camera.c:465. Check: camera_camera.c:1346-1354 (mode & ~0x100) |
| `unk7B4` | `timeStep` | seconds since the last update; not slowed by D_800BEA0C | camera_camera.c:27; last argument of every func_150495B0 and func_15049688 call. Check: camera_camera.c:18, 27: D_800BEA08 * D_800A34D0, which is 1/60 in the ROM; D_800BEA08 is taken before the slowing (game_main_loop.c:634-657) |
| `unk37C` | `yaw` | degrees, direction from lookAt to the camera | func_15125330 camera_camera.c:940-945; position = lookAt + (sin, cos) * distance, camera_camera.c:635 |
| `unk39C` | `yawRadians` | yaw in radians | camera_camera.c:945; camera_commands.c:148, 234 |
| `unk380` | `viewYaw` | degrees, yaw less yawOffset; the one the drawing code uses | func_15125594 camera_camera.c:1052-1056; sky_render.c:78, ground_effects_and_render_helpers.c:1503 |
| `unk3A0` | `viewYawRadians` | viewYaw in radians | camera_camera.c:1058, 1040; camera_commands.c:235; camera_view_animation.c:200 |
| `unk388` | `pitch` | degrees, negative when the camera looks down; pitchOffset is already taken off, as in viewYaw, not as in yaw | func_1512523C camera_camera.c:926-932; sky_render.c:71. Check: camera_camera.c:926-933; yaw next to it does not have yawOffset taken off |
| `unk398` | `pitchRadians` | pitch in radians | camera_camera.c:933, 1041; rain.c:177 |
| `unk5E8` | `yawOffset` | degrees added to the yaw of the view matrix | camera_view_animation.c:323; func_151287E0 camera_angle_offsets.c:121-126 (`valueB`); camera_camera.c:1053 |
| `unk3A8` | `pitchOffset` | degrees added to the pitch of the view matrix | camera_view_animation.c:322; func_151287E0 camera_angle_offsets.c:104-107 (`valueA`); camera_camera.c:931, 2001 |
| `unk_660` | `yawOffsetVelocity` | | camera_angle_offsets.c:122-126 (`velocityB`); camera_camera.c:1936 |
| `unk_65C` | `pitchOffsetVelocity` | | camera_angle_offsets.c:105-107 (`velocityA`); camera_camera.c:1938 |
| `unk_5EC` | `roll` | degrees | z angle of the view matrix, camera_view_animation.c:324; sky_render.c:85; camera_commands.c:212, 227 |
| `unk_264` | `rollVelocity` | | camera_view_animation.c:312 |
| `unk_29C` | `swayPhase` | radians; its sine drives roll while the camera sways | func_151256BC camera_camera.c:1115-1119, 1139 |
| `unk390` | `relativeYaw` | degrees, 0 to 360, 0 when the camera is behind the actor; in zone sub-types 10 and 14 yaw less the direction from focus to the point of the zone | func_15123070 camera_camera.c:178-186; camera_obstacle_scan.c:849; camera_swim_and_follow.c:208; camera_angle_offsets.c:86, 109. Check: camera_camera.c:175-185; in the sub-type case the camera opposite the point gives 180, not 0, and the value can be negative; the point is unk618 |
| `unk_3A4` | `returnYaw` | degrees; yaw the camera takes when a scene ends without a blend; -1 at the start of a scene; D_800D2DB0 replaces it when not 999 | camera_commands.c:101-146; written camera_commands.c:176, camera_point_views.c:82, 290. Check: camera_commands.c:92, 100-105, 111-147; with a blend endYaw is used (camera_commands.c:165-170) |
| `unk7C8` | `yawVelocity` | degrees per second; only for the turn of yaw to behind the actor in movementMode 8 | func_15121C80 camera_behind_actor.c:89, 91, 116, 135. Check: only func_15121C80 uses it (camera_behind_actor.c:89-135); the other turns of yaw have velocities at 0x630, 0x758, 0x844, 0x8C0 and 0x8E0 |
| `unk384` | `controlYaw` | degrees; reference yaw for stick input; 999: use yaw | actor_and_player_updates.c:115-118 gives D_800CC280, which flying_carrier.c:99 adds to the stick angle; camera_obstacle_scan.c:861, 877-885 |
| `unk5CC` | `controlYawFraction` | 0 to 1, share of the way controlYaw moves to yaw per step; grows by 0.006 each step, at 1 controlYaw becomes 999 | func_1512C150 camera_obstacle_scan.c:874-890. Check: camera_obstacle_scan.c:871-889, D_800A3694 = 0.006; the step runs at least twice a frame (camera_camera.c:154 through camera_obstacle_scan.c:867, and camera_camera.c:166) |
| `unk_7E0` | `spinDirection` | 1 or -1, picked at random; way the camera turns while D_800BEA0C is not 0 | camera_camera.c:488-493 |
| `unk_370` | `distance` | horizontal distance from lookAt to position | camera_camera.c:502, 640; camera_aim.c:288; camera_obstacle_scan.c:859 |
| `unk374` | `targetDistance` | horizontal distance the camera moves to; in movementMode 0x80 the full distance | camera_camera.c:622-627; camera_camera.c:776; camera_swim_and_follow.c:117. Check: camera_swim_and_follow.c:114-124: there it is multiplied by the cosine and sine of the pitch |
| `unk_258` | `distanceVelocity` | | camera_camera.c:622-632 |
| `unk_344` | `height` | height of position above baseY; 5 while the camera is held 5 above the water | camera_height.c:130; camera_camera.c:1180. Check: camera_height.c:130-135: in the water case it is not position.y - baseY |
| `unk348` | `targetHeight` | height above baseY the camera moves to | camera_height.c:90, 126-129; camera_camera.c:777; camera_obstacle_scan.c:213-215 |
| `unk34C` | `defaultHeight` | in movementMode 1, 2, 8, 0x400 and 0x800 targetHeight is set to this each frame, unless the zone gives a height | camera_obstacle_scan.c:212-216; camera_camera.c:778. Check: camera_obstacle_scan.c:197-216; the copy is skipped for mode 0x80 (:201), and the movers of 0x40, 0x100, 0x2000 and 0x800000 do not call func_1512A390 |
| `unk_25C` | `heightVelocity` | | camera_height.c:112, 124-126 |
| `unk354` | `baseY` | level that the camera height is measured from; usually the floor or water under the camera, or focus.y if that is higher; lookAt.y in movementMode 0x100 | camera_height.c:89, 129; camera_setup.c:164; camera_obstacle_scan.c:220-246. Check: camera_obstacle_scan.c:167-195 raises it to focus.y; camera_aim.c:226, 318; the 50 above the water is only for an actor in water (camera_obstacle_scan.c:220-224) |
| `unk_360` | `waterY` | y of the water surface, or of the floor if that has material type 8; -10000 if none, 10000 below a surface of type 8; replaced by waterYOverride | 4th output of the floor query (ground_queries_and_spatial_tree.c:369-375), the slot of actor unk118, which cutscene_tracks.c:2489 tests to set in_water; camera_camera.c:336 sets the under water flag; camera_obstacle_scan.c:224. Check: ground_queries_and_spatial_tree.c:369-376; camera_obstacle_scan.c:139; same wording as struct127.waterY |
| `unk364` | `waterYOverride` | water level that replaces waterY, from a zone or view command 9; -10000 when there is none | camera_fixed_point.c:107; camera_obstacle_scan.c:139; zone_triggers.c:154, 165. Check: zone_triggers.c:154-165 and camera_commands.c:179 |
| `unk_644` | `floorTriangle` | collision triangle below the camera; always 0, as func_1510E950 clears it when the corners go to floorVertices | first output of func_1510E7A4, camera_setup.c:152 and camera_commands.c:268; ground_queries_and_spatial_tree.c:297. Check: ground_queries_and_spatial_tree.c:378-390: with both outputs given, as in every camera call, *arg0 = NULL; same finding as struct127.groundTriangle (include/types.h:528) |
| `unk_648` | `floorVertices` | the 3 corners of floorTriangle, 9 s16; this is the first word | second output of the same call, ground_queries_and_spatial_tree.c:382-384; tested against x, z in camera_fixed_point.c:103 |
| `unk7B8` | `distanceChangeTicks` | 1/60 s left of a change of distance; the preset button waits for 0 | camera_camera.c:277-298, 456; faster smoothing while set, camera_camera.c:594. Check: camera_camera.c:277-298 takes off D_800BE9E4 ticks, not frames; the names already given use Ticks for this and Updates for 1 per update |
| `unk_600` | `distanceBlocked` | 1 when a wall shortened targetDistance this frame | camera_camera.c:428, 569, 623; camera_aim.c:299, 369 |
| `unk_604` | `freeDistance` | distance to the wall less 12 or 16, at least 50; targetDistance when none is hit | camera_camera.c:429, 568; camera_aim.c:300. Check: camera_camera.c:429, 551-568 |
| `unk3E8` | `collisionFree` | 0 when the collision step hit something this frame; 1 when it did not or was skipped | func_1512BB10 camera_obstacle_scan.c:808, 806, 828; read camera_update_tank.c:21, camera_aim.c:412, camera_swim_and_follow.c:119. Check: camera_obstacle_scan.c:804-833: result of func_15044380 for the move of the camera; it says nothing about the view being hidden, which unobstructed next to the "unblocked" names suggests; noCollision would clash with struct126.noCollisionTicks |
| `unk_6F0` | `minHeight` | lowest targetHeight that a zone allows; used only when maxHeight is not 0 either | camera_height.c:105-106; written by zone sub-type 0xB, camera_zones.c:360-361. Check: camera_height.c:105-107 clamps targetHeight, not the present height; the camera can be outside while it moves |
| `unk_6F4` | `maxHeight` | highest targetHeight that a zone allows; used only when minHeight is not 0 either | camera_height.c:105-106; camera_zones.c:360-362. Check: camera_height.c:105-107, same |
| `unk_6F8` | `maxDistance` | limit of targetDistance from a zone, 0 for none | camera_camera.c:431-432; camera_zones.c:360-363 |
| `unk_3F0` | `closeUpTicks` | 1/60 s left with targetDistance 150 because the view is blocked on both sides; starts at 30 | camera_obstacle_scan.c:630, 637, 661-672. Check: camera_obstacle_scan.c:630, 661-665 takes off D_800BE9E4 ticks, not frames |
| `unk3F4` | `distanceBeforeCloseUp` | targetDistance kept while closeUpTicks runs, -1 when nothing is kept | camera_obstacle_scan.c:671-680; camera_setup.c:110. Check: camera_obstacle_scan.c:671-681; "unblocked" reads as the opposite of distanceBlocked, but that is about walls and its free value is freeDistance |
| `unk3F8` | `heightBeforeCloseUp` | targetHeight kept while closeUpTicks runs, -1 when nothing is kept | camera_obstacle_scan.c:673, 674, 676; camera_setup.c:111. Check: camera_obstacle_scan.c:671-682, same |
| `unk_3B4` | `followRate` | rate of the smoothing of distance and height; a quarter of it for focusFollowFraction | camera_camera.c:627; camera_height.c:126. Check: camera_camera.c:687 |
| `unk_3B8` | `followResponse` | response of the same smoothing; a quarter of it for focusFollowFraction | camera_camera.c:627; camera_height.c:126; camera_camera.c:688. Check: camera_camera.c:688 |
| `unk_964` | `easedFollowRate` | followRate while it changes slowly | camera_camera.c:605 (value), 610 (copied) |
| `unk_974` | `targetFollowRate` | value easedFollowRate moves to | camera_camera.c:580, 608; camera_fixed_point.c:110 |
| `unk_984` | `followRateVelocity` | | camera_camera.c:605 |
| `unk_968` | `easedFollowResponse` | followResponse while it changes slowly | camera_camera.c:606 (value), 611 (copied) |
| `unk_978` | `targetFollowResponse` | value easedFollowResponse moves to | camera_camera.c:582, 609; camera_fixed_point.c:114 |
| `unk_988` | `followResponseVelocity` | | camera_camera.c:606 |
| `unk_96C` | `yawFollowRate` | rate of the smoothing of yaw while D_800BE616 is not 0 | func_15121C80 camera_behind_actor.c:87, 89 (`speed`); camera_fixed_point.c:113 |
| `unk_97C` | `targetYawFollowRate` | value yawFollowRate moves to | camera_behind_actor.c:85 (`targetSpeed`); camera_fixed_point.c:112 |
| `unk_98C` | `yawFollowRateVelocity` | | camera_behind_actor.c:87 |
| `unk_970` | `yawFollowResponse` | response of the smoothing of yaw while D_800BE616 is not 0 | camera_behind_actor.c:88, 89 (`limit`); camera_fixed_point.c:117 |
| `unk_980` | `targetYawFollowResponse` | value yawFollowResponse moves to | camera_behind_actor.c:86, 88 (`targetLimit`); camera_fixed_point.c:116 |
| `unk_990` | `yawFollowResponseVelocity` | | camera_behind_actor.c:88 |
| `unk670` | `focusFollowFraction` | 0 to 1, share of the way focus moves to the actor per frame, x and z only | camera_camera.c:698-711 |
| `unk674` | `targetFocusFollowFraction` | value focusFollowFraction moves to | camera_camera.c:678-688; camera_update_bull_paddock.c:33; camera_update_barn_inside.c:107 |
| `unk_678` | `focusFollowFractionVelocity` | | camera_camera.c:684, 690; camera_commands.c:161 |
| `unk_8DC` | `yawTurnFraction` | share of the change of direction between camera and lookAt since the last frame that is added to yaw | func_15122980 camera_swim_and_follow.c:214-216. Check: camera_swim_and_follow.c:200-217: the two directions go to previousLookAt and lookAt, not to the actor |
| `unk_8D4` | `targetYawTurnFraction` | value yawTurnFraction moves to: 0, 0.5 or 0.75 | camera_swim_and_follow.c:206-214 |
| `unk_8D8` | `yawTurnFractionVelocity` | | camera_swim_and_follow.c:215 |
| `unk_8CC` | `baseYOffset` | added to baseY while bit 0x40 of unk5F0 is set: up when the actor falls, down when it rises | camera_obstacle_scan.c:242-243. Check: camera_obstacle_scan.c:226-243: a drop of more than 5 a frame adds 10 to the target, a rise takes off 10 |
| `unk_8C4` | `targetBaseYOffset` | value baseYOffset moves to, -300 to 300 | camera_obstacle_scan.c:233-242 |
| `unk_8C8` | `baseYOffsetVelocity` | | camera_obstacle_scan.c:242 |
| `unk194` | `sideOffset` | shift of position and lookAt to the left of the view, world units; negative to the right | camera_view_animation.c:196-206, 209-210. Check: camera_view_animation.c:200-206: along viewYaw - 90 degrees, and viewYaw points from lookAt to the camera |
| `unk198` | `targetSideOffset` | value sideOffset moves to | camera_view_animation.c:175-181; camera_aim.c:297, 305, 310 |
| `unk_7D0` | `sideOffsetVelocity` | | camera_view_animation.c:173-181; camera_aim.c:374 |
| `unk18C` | `verticalOffset` | upward shift of position and lookAt, world units | camera_view_animation.c:197-208; camera_obstacle_scan.c:772, 812 |
| `unk190` | `targetVerticalOffset` | value verticalOffset moves to | camera_view_animation.c:176-182; camera_aim.c:651-687 |
| `unk_7D4` | `verticalOffsetVelocity` | | camera_view_animation.c:174-182; camera_aim.c:375 |
| `unk_994` | `focusSideOffset` | shift of focus to the left of the view, world units; negative to the right | camera_camera.c:714-725. Check: camera_camera.c:722-725: along yaw - 90 degrees |
| `unk_99C` | `targetFocusSideOffset` | value focusSideOffset moves to | camera_camera.c:716-719; camera_aim.c:657-690 |
| `unk_998` | `focusSideOffsetVelocity` | | camera_camera.c:717, 722 |
| `unk_74C` | `offsetX` | shift of position and lookAt along x, world units | camera_view_animation.c:198, 202, 205; camera_camera.c:245; actor_joint_chains.c:240 adds it to position |
| `unk_754` | `offsetZ` | shift of position and lookAt along z, world units | camera_view_animation.c:199, 204, 207; camera_camera.c:247; actor_joint_chains.c:241 |
| `unk_79C` | `offsetVelocityX` | | camera_camera.c:245; camera_aim.c:562, 566 (`unk_5C`) |
| `unk_7A0` | `offsetVelocityZ` | | camera_camera.c:247; camera_aim.c:563, 567 (`unk_60`) |
| `unk19C` | `fovOffsetX` | degrees added to the field of view of GameRenderView.baseFovX; below 0 zooms in | camera_camera.c:111 to func_1510B128 view_projection.c:29-30, 38, which halves the sum for sin and cos |
| `unk1A0` | `fovOffsetY` | the same for GameRenderView.baseFovY | camera_camera.c:111; view_projection.c:31-32, 43 |
| `unk1A4` | `targetFovOffsetX` | value fovOffsetX moves to | camera_camera.c:97-103; camera_point_views.c:258; camera_camera.c:1519, 1611 |
| `unk1A8` | `targetFovOffsetY` | value fovOffsetY moves to | camera_camera.c:98-104; camera_point_views.c:259; path_racing_and_bots.c:2776 multiplies by the aspect |
| `unk_8E4` | `recenterHeldTicks` | button 0x4: 1 at the press, counts to 15 (1/60 s) while held; keeps its value while the turn goes on after a short press, 0 when no turn runs | camera_camera.c:443-473. Check: camera_camera.c:443-473. Unit: camera_camera.c:448 adds D_800BEA08 |
| `unk_8E8` | `recenterTicks` | 1/60 s left to turn behind the actor after button 0x4 is let go; not affected by slow motion | camera_camera.c:444, 469-471. Unit: camera_camera.c:466 takes off D_800BEA08 |
| `unk_8E0` | `recenterYawVelocity` | velocity of yaw while the camera turns behind the actor | camera_camera.c:445, 459, 464 |
| `unk_8EC` | `recenterDistanceSet` | 1 while the held button has replaced the distance preset by 300 and 150 | camera_camera.c:452-455, 479-481, 612 |
| `unk_8B8` | `depthRowValid` | 0 when lookAt is off the right or bottom edge; then no row is copied to rowDepths | camera_obstacle_scan.c:429-432; level_draw.c:146 |
| `unk_8BA` | `depthRow` | screen row of lookAt | camera_obstacle_scan.c:433; camera_depth_row.c:16 picks this row of the z-buffer |
| `unk8BC` | `rowDepths` | 16-bit depths of screen row depthRow, one per column | camera_depth_row.c:16-21 copies the row from D_800BE9C4; camera_obstacle_scan.c:510-527 decodes it as z; 541 clears it |
| `unk_3EC` | `swingAngle` | degrees to turn round lookAt to get past what hides it | camera_obstacle_scan.c:436-438, 627-655 |
| `unk_60C` | `depthScanRadius` | pixels to each side of lookAt that are scanned, smoothed | camera_obstacle_scan.c:504-525, 543 |
| `unk5FC` | `clearDepthFrames` | frames for which rowDepths is cleared and not scanned | camera_obstacle_scan.c:541-549; writes 480, camera_commands.c:74, camera_setup.c:98 |
| `unk5FE` | `blockedTicksLeft` | counts down from 60 (1 s) in 1/60 s while both sides are blocked; at 0 the camera is put on the actor | camera_obstacle_scan.c:623-625; camera_camera.c:2054-2056. Unit: camera_obstacle_scan.c:623 takes off D_800BE9E4 |
| `unk618` | `facedPoint` | world point the camera faces across the actor: yaw is kept on the far side of the actor from it (movementMode 0x400) | camera_zones.c:381-410 and type 3; camera_camera.c:177; camera_follow_and_face.c:51-60. Check: "behind the actor" reads as "at the actor's back"; camera_follow_and_face.c:57-90, camera_zones.c:381-410 |
| `unk_614` | `activeFacedPoint` | &facedPoint, or NULL when it is not used | camera_zones.c:381; camera_follow_and_face.c:51-54 |
| `unk272` | `cameraPointIndex` | entry of D_800DC020 used by the fixed camera, -1 for none | camera_zones.c:195, 330-332, 348-350 index the CameraPoint table; camera_setup.c:87 |
| `unk_288` | `fixedPosition` | position of the camera point in use | camera_zones.c:334-336; camera_fixed_point.c:60-62 |
| `unk_278` | `fixedMaxDistance` | the fixed camera stays put until lookAt is farther away than this | camera_zones.c:333; camera_fixed_point.c:68-73 |
| `unk_700` | `zoneIndex` | entry of D_800D3098 that gives the camera settings | camera_commands.c:53; camera_zones.c:173, 177 (`state->unk2`, `command->unk4`); zone_triggers.c:182 view |
| `unk70C` | `zoneX` | position of the zone | func_15128CB0 camera_commands.c:274-290 copies the zone (struct178):291; camera_line_motion.c:72 |
| `unk70E` | `zoneY` | | func_15128CB0 camera_commands.c:274-290 copies the zone (struct178):292; camera_line_motion.c:73 |
| `unk710` | `zoneZ` | | func_15128CB0 camera_commands.c:274-290 copies the zone (struct178):293; camera_line_motion.c:74 |
| `unk712` | `zoneRadius` | radius, half width of a box, or half length of the line of the line camera | func_15128CB0 camera_commands.c:274-290 copies the zone (struct178):294; struct178.unk_6; camera_line_motion.c:75-82 |
| `unk720` | `zoneCosPitch` | | camera_commands.c:286; the source is made in zone_triggers.c:92; camera_line_motion.c:77 |
| `unk724` | `zoneSinPitch` | | camera_commands.c:287; zone_triggers.c:91; camera_line_motion.c:78 |
| `unk728` | `zoneCosYaw` | | camera_commands.c:288; zone_triggers.c:95; camera_line_motion.c:81 |
| `unk72C` | `zoneSinYaw` | | camera_commands.c:289; zone_triggers.c:94; camera_line_motion.c:82 |
| `unk6FC` | `zoneSubtype` | unk_17 of the zone; selects what func_1512E8E0 does; set to 0xD when the settings of a zone are undone | camera_commands.c:276; camera_zones.c:194-366 (`command->type`); camera_camera.c:175, 283. Check: camera_zones.c:556-561 |
| `unk_6CC` | `zoneCommandReceived` | set each frame a zone command comes, else 0 | camera_commands.c:49, 290; 15BD90 `state.unk0`; text_boxes.c:226 |
| `unk6C8` | `zoneCommandApplied` | 1 while the settings of a zone are in force; sub-types 0xB, 0xD and 0xF do not set it | camera_zones.c:196, 246, 357; camera_obstacle_scan.c:212; camera_update_horror_intro.c:16. Check: set at camera_zones.c:196, 246, 357, 382, 437, 453, 475; the arms for 0xB (:360-365), 0xF (:417-424) and 0xD (:509-512) return without setting it; cleared at :559 |
| `unk_730` | `zoneCameraHeight` | used instead of defaultHeight when not 0 | camera_obstacle_scan.c:212-213; 15BD90 `command->unk34` |
| `unk_734` | `heldZone` | zone index + 0x4000 of a zone that stays in force while the camera of view 0 is inside it, even if the actor has left; 0 for none | camera_commands.c:50-55; camera_zones.c:316-317. Check: camera_commands.c:50-55 tests with query 6, 0x9000 = func_150A2D84(0, zone), which takes D_800DBFF0[0].position (zone_triggers.c:838-855); it does not simply "stay in force after it is left" |
| `unk_92C` | `pathActive` | 1 while the camera moves along the path nodes | camera_zones.c:175, 260; camera_camera.c:269, 506; camera_obstacle_scan.c:182 |
| `unk_920` | `pathFlags` | 0x8: y not on the path; 0x10: x, z not on the path; 0x40: faster; 0x4: also sets heldZone; 0x2: slower while buttons 0x7 are held; 1, 2, 4, 0x20 set camera flags | camera_zones.c:248-308; camera_camera.c:609; camera_height.c:86. Check: camera_zones.c:251-316; "others set camera flags" leaves out two effects |
| `unk_924` | `pathDistance` | targetDistance on the path | camera_zones.c:249, 312-314 |
| `unk_8F4` | `pathVelocityX` | | camera_zones.c:294, 299 |
| `unk_8FC` | `pathVelocityY` | | camera_zones.c:306-308 |
| `unk_904` | `pathVelocityZ` | | camera_zones.c:295, 300 |
| `unk_908` | `pathFollowRate` | rate of the smoothing of position on the path | camera_zones.c:285, 289, 299-308 |
| `unk_90C` | `pathFollowResponse` | response of the same smoothing | camera_zones.c:287, 290, 299-308 |
| `unk_910` | `targetPathFollowRate` | value pathFollowRate moves to | camera_zones.c:267-289 |
| `unk_914` | `targetPathFollowResponse` | value pathFollowResponse moves to | camera_zones.c:268-290 |
| `unk_918` | `pathFollowRateVelocity` | | camera_zones.c:284, 289 |
| `unk_91C` | `pathFollowResponseVelocity` | | camera_zones.c:286, 290 |
| `unk870` | `lineOffsetDirection` | side on which the camera keeps off the line: 0 and 1 to the sides, 2 forward, 3 back | camera_line_motion.c:95, 126-145 |
| `unk874` | `lineOriginX` | start of the line through the zone that the camera moves along | camera_line_motion.c:83, 122 |
| `unk878` | `lineOriginY` | | camera_line_motion.c:84, 123 |
| `unk87C` | `lineOriginZ` | | camera_line_motion.c:85, 124 |
| `unk_898` | `lineFollowRate` | rate of the smoothing of position in the line camera | camera_line_motion.c:152, 156-160 (`acceleration`); camera_aim.c:712 |
| `unk_89C` | `lineFollowResponse` | response of the same smoothing | camera_line_motion.c:153, 157-160 (`maximum`); camera_aim.c:713 |
| `unk_938` | `keepOutRadius` | | zone_triggers.c:74; func_1512C20C camera_obstacle_scan.c:932, 939 |
| `unk_93C` | `keepOutX` | axis of an upright cylinder the camera is pushed out of | zone_triggers.c:71; camera_obstacle_scan.c:930, 940 |
| `unk_940` | `keepOutY` | y of the same zone; no effect, the push works in x and z only | zone_triggers.c:72; camera_obstacle_scan.c:938. Check: camera_obstacle_scan.c:930-946 clears it before use |
| `unk_944` | `keepOutZ` | | zone_triggers.c:73; camera_obstacle_scan.c:930, 942 |
| `unk_948` | `keepOutActive` | set by a zone, cleared after each use | zone_triggers.c:76; camera_obstacle_scan.c:921, 969 (`pending`) |
| `unk7F4` | `blend` | | the CameraBlend that func_15128030 runs, camera_camera.c:1920 |
| `unk_838` | `blendEndHeight` | camera height at the end of the blend | camera_camera.c:1959, 1999 |
| `unk_83C` | `blendStartHeight` | camera height at the start of the blend | camera_camera.c:1939, 1999 |
| `unk_840` | `blendTicksLeft` | 1/60 s left of the blend | camera_camera.c:1943-1955, 2009-2011. Unit: camera_camera.c:1992 takes off D_800BE9E4 |
| `unk_84D` | `viewAnimationStage` | 0 none, 1 start, 2 playing; moves on only in the first-person view | camera_view_animation.c:240, 400-416. Check: camera_view_animation.c:239-261: func_1512D2F8 is called only when unk_197 of the extension is not 0, so a start can stay pending |
| `unk_84E` | `viewAnimationFrame` | | camera_view_animation.c:245, 409-415 |
| `unk_850` | `viewAnimation` | entry of D_800DC280 and D_800DC290 | camera_view_animation.c:244, 399, 415 |
| `unk_854` | `animationRoll` | degrees, sum of the animation frames; fades out when none plays | camera_view_animation.c:246, 271-272 |
| `unk_858` | `animationPitch` | degrees, the same | camera_view_animation.c:247, 272 |
| `unk_85C` | `animationYaw` | degrees, the same | camera_view_animation.c:248, 272 |
| `unk_7B0` | `stretchPhase` | radians, -pi to pi; the view is stretched by its sine and cosine (under water, in movementMode 0x80000, or with bit 0x8 of unk5F0) | func_1512D070 camera_view_animation.c:365-367, 379-381; camera_camera.c:347, 361. Check: camera_view_animation.c:355-371; under water is one of three conditions |
| `unk_7DC` | `stretchAmplitude` | | camera_view_animation.c:373-382 |
| `unk_7D8` | `stretchAmplitudeVelocity` | | camera_view_animation.c:375 |
| `unk86C` | `pitchOverride` | degrees, used in movementMode 0x80 instead of the pitch of the actor; 999 for none | func_15122440 camera_swim_and_follow.c:96-97; camera_setup.c:124. Check: clashes with fixedPosition and fixedMaxDistance, which belong to the fixed camera of movementMode 0x40; this one is read only in func_15122440 (camera_swim_and_follow.c:96-97), mode 0x80; same form as waterYOverride |
| `unk7CC` | `forcedButtonDelay` | frames until button 0x10 is forced down for the player (actor modes 3 and 0x1A); 2 in other modes, 1 while it is forced | func_15125C40 camera_camera.c:1247-1267. Check: camera_camera.c:1247-1267 |
| `unk7E4` | `placedViewActive` | 1 while func_15125A6C runs a scene camera in front of the actor, facing it (actor mode 0x2A) | func_15125A6C camera_camera.c:1206, 1235-1237. Check: camera_camera.c:1202-1234; "by hand" says nothing in the code; it marks that command 5 was sent and command 6 is owed |

## CameraBlend

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_0` | `stage` | 0 no blend, 1 to be set up, 2 running | camera_camera.c:1903, 1942-1962, 2005; camera_camera.c:163, 575 |
| `unk_4` | `startLookAt` | lookAt at the start, taken from focus | camera_camera.c:1904-1906, 1991-1993 |
| `unk_10` | `endLookAt` | lookAt at the end: x and z of the followed actor, y from func_15124C38 | camera_camera.c:1960-1962, 1991-1993. Check: camera_camera.c:1960-1962 |
| `unk_1C` | `startDistance` | | camera_camera.c:1934, 1998 |
| `unk_20` | `startYaw` | degrees | camera_camera.c:1941, 1995 |
| `unk_28` | `endDistance` | | camera_camera.c:1958, 1998 |
| `unk_2C` | `endYaw` | degrees, 999 when not set | camera_camera.c:1963, 1995, 2003; camera_commands.c:186-188 |
| `unk_34` | `endYawOffset` | degrees | camera_camera.c:1942, 2000 (yawOffset) |
| `unk_38` | `endPitchOffset` | degrees | camera_camera.c:1942, 2001 (pitchOffset) |
| `unk_3C` | `fraction` | 0 at the start, 1 at the end | camera_camera.c:1944-1955, 1991-2001 |
| `unk_40` | `duration` | 1/60 s | camera_camera.c:1943, 1972; camera_commands.c:184. Unit: loaded into the blend timer, which loses D_800BE9E4 (camera_camera.c:1943, 2009) |

## CameraPacket

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_8` | `fovOffset` | degrees added to both field of view angles | camera_commands.c:261 to D_800C3648; view_projection.c:30, 32; cutscene_tracks.c:1534-1546 |
| `unk_C` | `returnYaw` | commands 8 and 10: yaw of the camera after the scene; 999 in command 10: behind the actor | camera_commands.c:176 (struct108.returnYaw), 196-199 (endYaw); cutscene_tracks.c:853, 857; camera_setup.c:176 |
| `unk_10` | `blendDuration` | command 10: length of the blend back to the actor, in 1/60 s | camera_commands.c:184 (CameraBlend.duration); cutscene_tracks.c:858; path_racing_and_bots.c:1275. Unit: cutscene_events.c:1116 sets it to seconds * 60; copied to CameraBlend.duration (camera_commands.c:184) |

## GameRenderView

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_14` | `spriteScaleX` | size of 2D drawing in this view, 1 for the full screen layout | view_render_setup.c:195; screen_effects.c:120-122; text_layout_and_draw.c:165, 367; sprite_drawing.c:251 |
| `unk_18` | `spriteScaleY` | the same for y | view_render_setup.c:196; screen_effects.c:121-123; text_layout_and_draw.c:166, 369; sprite_drawing.c:252 |
| `unk_1C` | `zoomedSpriteScaleX` | spriteScaleX * tan(base field of view / 2) / tan(field of view / 2) * scale of the projection matrix; for sprites in the world, whose size is divided by w | view_projection.c:41-42; sprite_effects.c:299; sprite_drawing.c:248. Check: view_projection.c:38-42 also multiplies by arg3 (field84, down to 0.06 in the first-person zoom, camera_camera.c:1640-1642), so the member itself need not grow as the field of view shrinks; size / w does, as func_15047F00 scales w by the same factor |
| `unk_20` | `zoomedSpriteScaleY` | the same for y | view_projection.c:46-47; sprite_effects.c:300; sprite_drawing.c:249. Check: as unk_1C (view_projection.c:43-47); stays right with the new comment of unk_1C |
| `unk_7C` | `tangentPerPixelX` | tangent of half the base field of view / half the width | view_render_setup.c:199-201; view_projection.c:42 |
| `unk_80` | `tangentPerPixelY` | tangent of half the base field of view / half the height | view_render_setup.c:202-204; view_projection.c:47 |

## PlacedObject

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_4C` | `hasShadow` | 0 drops the shadow | func_15113C88 (placed_object_update_and_draw.c:519) makes unk_94 only when it is nonzero; loaded at placed_object_loading.c:184, 200, 264 |
| `unk_4D` | `shadowSize` | in units of 4, times scaleX | private view Game13AE20Object at 0x4D: func_1510DA84 (ground_shadows.c) `size = (size * 4) * scale`; written placed_object_loading.c:185, 201, 265 |
| `unk_4E` | `transformSource` | below 3 its own angles and position, 3 the matrix made at load, 0x65 to 0x7C the position (not the angles) of actor value - 0x64 | func_15113218 (placed_object_update_and_draw.c:345-356), func_15114A1C (:796), func_150045C4 (placed_object_loading.c:364), func_1504AF10 (actor_and_player_updates.c:265-272). Check: 0x64 - placed_object_update_and_draw.c:345-388: the test is >= 0x65 && < 0x7D, so 0x64 (actor 0) does not follow, and only the position is taken |
| `unk_92` | `contactForAllActors` | 0 calls contact only for actors with a player index | func_15114188 (placed_object_update_and_draw.c:649) `unk_92 != 0` or `unk127 != 0xFF`; copied at placed_object_loading.c:133, event_placed_object.c:111 |
| `unk_94` | `shadow` | effect made by func_1510D970, NULL for none | func_15113C88 (placed_object_update_and_draw.c:528-535), func_15114B94 (:824-826); func_1510DA84 puts the quad on the floor, func_1510E120 draws it black (0xFA000100) |

## SceneHeader

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_0` | `farPlane` | also the default draw distance of placed objects | to D_800D9B1C (level_music_and_views.c:198), far distance of the perspective matrix (view_projection.c func_1510B5F8), level_fog.c:39, 141, 146 |
| `unk_2` | `nearPlane` | | to D_800D9B20 (level_music_and_views.c:197), near distance of the same matrix; level_fog.c:38, 130, 135; camera_setup.c:90 |
| `unk_E` | `cameraInitCallback` | index into D_80082B40, 0 for none | func_15005A60 calls D_80082B40[n], from func_150054C4 when the camera of a view is set up (camera_setup.c:119) |
| `unk_F` | `cameraUpdateCallback` | index into D_80089670, 0 for none | func_15130230 calls D_80089670[n] on each camera update (camera/camera_camera.c:124) |
| `unk_10` | `flarePosition` | index into D_8008CFFC, 0 for none | flare_sprites.c:108, flare_init.c:15: position from D_8008CFFC goes into a FlareNode |
| `unk_18` | `maxGroundSprites` | entries func_1500BEC0 allocates, the last one is a spare | func_1500BEC0 (zone_lights_and_ground_sprites.c:659, 663), :879, :886: count of the GroundSprite array D_800DDD18 |
| `unk_29` | `viewTint` | index into D_800A2CD0: rate, amplitude and base of a pulsing tint, applied while bit 0 of the view's unk5F0 is set | func_15000940 (view_tint_reset.c:14) to func_1510CB10 (flat_asset_cache_and_tint.c). Check: flat_asset_cache_and_tint.c:22 tests the bit; view_tint_reset.c:18-20 reads the row |
| `unk_2B` | `microcode` | set of graphics microcode that func_1501CC3C loads from D_80084078 | func_1501CC3C: text to D_800C1060 (gSPLoadUcode, game_main_loop.c:148) and D_800BEBB0 (task ucode, cutscene_tracks.c:71) |
| `unk_3A` | `fogStart` | no fog nearer than this; 0 is the near plane, 1000 the far plane, even steps of 1/distance; presets also hold values over 1000 | to D_800DD2EC; func_1502D630 (actor_draw_and_pose.c:696-711): below it no fog. Check: actor_draw_and_pose.c:685-712 interpolates 1/near to 1/far times D_80096DF0 (0.001); level_fog.c:36,195 |
| `unk_42` | `fogColor` | red, green, blue; nothing reads the fourth byte | level_fog.c:30-33 to D_800DD2E4, used in gDPSetFogColor (actor_draw_and_pose.c:617, actor_attachments.c:724) |
| `unk_46` | `fogPreset` | entry of D_8008CC70 (fog color, fog range and both planes), -1 for the values of this header; fog is drawn only if fogEnd of the header is not 0 | level_fog.c:40, 42, 155, 171: row of D_8008CC70 replaces fog color, fog range and planes. Check: actor_draw_and_pose.c:467 and actor_attachments.c:683 test the header, not the preset |
| `unk_49` | `actorPreUpdateCallback` | index into D_80086004, 0 for none; called for each actor before its update | func_1504A730 (actor_and_player_updates.c:147-148) before the state update of each actor |
| `unk_4A` | `actorPostUpdateCallback` | index into D_8008600C, 0 for none; called for each actor after its update | func_1504A730 (actor_and_player_updates.c:176-177) after the state update of each actor |
| `fogMode` | `fogEnd` | same scale as fogStart, full fog from here on; 0 for no fog | actor_draw_and_pose.c:467 and actor_attachments.c:683 turn fog on when it is not 0. Check: level_fog.c:36 copies 0x3E to field8 and so to D_800DD2E8; actor_draw_and_pose.c:696,729: fog is full there |

## ModelDescriptor

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_00` | `boxHeight` | from the origin of matrix boxMatrix to the top along its second axis, times y_scale | func_1503A08C (actor_look_targets.c:1576, 1631): offset along v->b; actor height above the head point in the else branch. Check: actor_look_targets.c:1526-1645: measured from the matrix origin; "box" is only the word of the declaration, the code makes one flat face |
| `unk_02` | `shadowSize` | times xz_scale, 0 for no shadow | to actor+0x160 (actor_spawning_and_shots.c:1044), `size` in func_1510DA84; actor_draw_and_pose.c:221 makes the shadow only when nonzero |
| `unk_06` | `modelOffsetY` | the model is drawn this far above y_position, before y_scale | to actor unk_C8 (cutscene_events.c:1132, actor_spawning_and_shots.c:976); actor_draw_and_pose.c:1068 `y_position + y_scale * unk_C8`; same name as actorB |
| `unk_1A` | `collisionRadius` | times xz_scale | actor_movement_combat_and_animation.c:5533 to unkE4 (actorB: collisionRadius); projected_shadows.c:71; effects_sight.c:563 |
| `unk_1C` | `collisionHalfHeight` | times y_scale | actor_movement_combat_and_animation.c:5535 to unkE6 (actorB: collisionHalfHeight); projected_shadows.c:75 `half + centre` = top |
| `unk_1E` | `collisionCenterY` | above y_position, times y_scale | actor_movement_combat_and_animation.c:5537 to unkE8 (actorB: collisionCenterY); projected_shadows.c:75 |
| `unk_20` | `hitRadius` | radius of the volume that hits are tested against, times xz_scale | actor_movement_combat_and_animation.c:5527 to unkD2 (actorB: hitRadius); func_1505C7D8 (:2980-3005) |
| `unk_22` | `hitHalfHeight` | times y_scale | actor_movement_combat_and_animation.c:5529 to unkD4; func_1505C7D8 tests `-height < dy && dy < height` |
| `unk_24` | `hitCenterY` | above y_position, times y_scale | actor_movement_combat_and_animation.c:5531 to unkD6; func_1505C7D8 `y - (y_position + unkD6)` |
| `unk_26` | `boxMatrix` | index of the matrix whose origin and axes place the face made by func_1503A08C | func_1503A08C (actor_look_targets.c:1555) `v += unk_26`, v is an array of matrices. Check: actor_look_targets.c:1526-1645: only a top edge and one face are computed, not a box |
| `unk_29` | `jointTable` | 1-based index into D_80084230, a list of joint and value pairs; 0 for none | func_1502DB84 (actor_draw_and_pose.c:897-907) walks D_8008422C[n]; actor_spawning_and_shots.c:1051 |
| `unk_2A` | `drawDistance` | used when the spawn record gives 0; 0 for no limit | actor_spawning_and_shots.c:1026 to actor unk10 (actorA: drawDistance); func_1502E4C4 (actor_draw_and_pose.c:1146) |
| `unk_30` | `boxFront` | from the origin of matrix boxMatrix to the face along its third axis, may be negative, times y_scale | func_1503A08C (actor_look_targets.c:1597): offset along v->c. Check: actor_look_targets.c:1526-1645: it is the offset of one face, not a depth; ROM values run from -77 to 127 |
| `unk_33` | `bounceFactor` | percent of the fall speed kept on landing | to actor unk2CB (actorB: bounceFactor); actor_movement_combat_and_animation.c:2432 `(0 - vy) * unk2CB * D_80099510`. Check: actor_movement_combat_and_animation.c:2416,2446 multiply by D_8009950C / D_80099510 = 0.01; ROM values 10 to 70 |
| `unk_34` | `impactSound` | sound event for landing and wall hits, 0 for none | to actor unk2CC (actorB: impactSound); actor_movement_combat_and_animation.c:1184, 2429 |
| `unk_38` | `extraLinkedCount` | models listed after linkedCount, not picked by the view distance | actor_spawning_and_shots.c:1050, 1373: count picked by distance + this = representationCount |
| `unk_3A` | `boxHalfWidth` | half width of the face along the first axis of matrix boxMatrix, times y_scale | func_1503A08C (actor_look_targets.c:1556): the box corners are +a and -a of this length. Check: actor_look_targets.c:1526-1645: scaled by y_scale, not xz_scale |
| `unk_3B` | `texture0` | entry of the model's texture table bound to segment 10 | actor_expressions.c:152, actor_spawning_and_shots.c:1042 to actor unk_68[0] (actorA: textureIndex), segment 0xA (actor_draw_and_pose.c:1463); us_character_defaults.md |
| `unk_3C` | `texture1` | entry of the model's texture table bound to segment 11 | actor_expressions.c:159, actor_spawning_and_shots.c:1043 to actor unk_68[1], segment 0xB (actor_draw_and_pose.c:1464) |
| `unk_3E` | `minDrawDistance` | times xz_scale, not drawn in a closer view; 0 uses collisionRadius, 1 for no limit | func_1502E4C4 (actor_draw_and_pose.c:1154-1184) |

## SpawnRecord

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_D` | `scriptKey` | start value of the actor's scriptKey; some players get 1 instead | actor_spawning_and_shots.c:651 to actor unk232 (actorC: scriptKey); actor_script_commands.c:2343 func_1507BB28(0, unk232). Check: actor_spawning_and_shots.c:651-655 |
| `unk_E` | `healthAndFlags` | low four bits: health at the start, a player's health is then set from its PlayerRecord; 0x80: long falls take no health | actor_spawning_and_shots.c:665 `health = & 0xF`; spawn_data.c:207 `. Check: actor_spawning_and_shots.c:665,718; actor_movement_combat_and_animation.c:2403-2408 raw owner[0xE] & 0x80; no other bit is read |
| `unk_F` | `moveTurnStep` | largest turn of the move angle per time step, 256 per turn; also the first faceTurnStep | actor_spawning_and_shots.c:666 to actor unk1E5 (actorC: moveTurnStep), and the first unk1E6; actor_script_commands.c:385; actor_movement_combat_and_animation.c:478 |
| `unk_10` | `drawFlags` | bits 0-1 own vertex buffers, 2-3 lighting, 0x10 no plain shadow, 0x20 posed even when no view shows it, 0x80 no near limit | actor_spawning_and_shots.c:688 to actor unk_66; :1232 `& 3`; actor_draw_and_pose.c:220, 1003, 1205. Check: actor_draw_and_pose.c:982-1009: 0x20 skips the early return, it does not hide the actor (players have it, spawn_data.c:200-219); :241 and projected_shadows.c:806: 0x10 swaps the shadow for another one |
| `unk_11` | `zoneSetId` | id of the ZoneSet that limits the position, 0 for none | actor_spawning_and_shots.c:687 copies it to `zoneSetId` of the actor; func_15055E50 (actor_movement_combat_and_animation.c:50-54) compares it with ZoneSet.id |
| `unk_1C` | `defaultNearRange` | units of 8; distance that starts the near script when the script gives no range | to actor unk_23C (actorC: defaultNearRange); func_15056B08 (actor_movement_combat_and_animation.c:561) |
| `unk_1D` | `sightRange` | units of 8; 0xFF for no limit of its own | to actor unk23D (actorC: sightRange); actor_movement_combat_and_animation.c:486, actor_look_targets.c:856, actor_script_commands.c:1126. Check: actor_movement_combat_and_animation.c:486-490 (0xFF uses D_80099454 = 1e9), :654; actor_look_targets.c:855 and actor_script_commands.c:1126 still use 0xFF * 8 |
| `unk_29` | `attachmentSet` | entry of D_80086CC4 plus 1, the parts to attach; 0 for none | func_15083568 callers actor_spawning_and_shots.c:714-715, 888 |
| `unk_2A` | `updateRadius` | 0 always updates; else the actor rests while no view shows a sphere of this radius and no player is near its path; players always update | raw use func_150623F4 (actor_movement_combat_and_animation.c:5326) sets unk2FA bit 0, which func_1504A730 needs to update the actor. Check: actor_movement_combat_and_animation.c:5319-5343: a player near path entry 0 keeps it active, and an actor faded out in all views rests even if in view |
| `unk_2C` | `drawDistance` | 0 uses the model's, 1 for no limit | actor_spawning_and_shots.c:1023-1030 to actor unk10 (actorA: drawDistance) |
| `unk_2E` | `keepModels` | 0xFF keeps the actor's models loaded | actor_spawning_and_shots.c:740-746 sets D_800D2040[model] = 0xFF; the countdown at :1534-1563 skips 0xFF |
| `unk_2F` | `maxLights` | 0 for the default: 5 for player 0, 3 for others | raw use func_150832AC (actor_spawning_and_shots.c:783-794) to actor unk301[0] (most lights) |

## VertexEffect

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_04` | `inverseRadiusSq` | of radius / 100, used for vertexAmplitudes only (flags & 4); 0 when radius is 0, the wave is then flat | func_15177410 (vertex_effects.c:90, 92) 1 / (length * length); :146. Check: vertex_effects.c:88-93,141-147: with radius 0 every distance is outside, so all amplitudes are 0, not unlimited |
| `unk_08` | `amplitude` | of the wave, before the distance is applied | vertex_effects.c:83, 146; func_150A70C0 and func_150A71C8 (asm) multiply the sine by it and add to y |
| `unk_14` | `phase` | 12 bits | asm func_150A6FA0, func_150A70C0, func_150A7360, func_150A751C: lhu, `>> 4`, stored back `& 0xFFF` |
| `unk_16` | `phaseSpeed` | added to phase on each call | same asm: lb, added to unk_14 |
| `unk_17` | `phaseStep` | per 100 units of distance, 256 per turn, gives vertexPhases (phase itself has 4096 per turn) | vertex_effects.c:86, 140 `unk_24[i] = unk_17 * weight`. Check: vertex_effects.c:140; func_150A6FA0 shifts phase right by 4 before use, so the units differ by 16 |
| `unk_18` | `colorWave` | base and range of red, green and blue | vertex_effects.c:96-101; func_150A7360 (asm) r = [0] + sine * [1], g and b the same way |
| `unk_20` | `vertexAmplitudes` | one per vertex, height of its wave: multiplied by the sine and added to y; only with flags & 4 | vertex_effects.c:108, 144-146; func_150A7360 (asm) times the sine, added to y. Check: func_150A6FA0.s: mul.s of the sine and this value, then added to y |
| `unk_24` | `vertexPhases` | one per vertex, 256 per turn; phase / 16 is subtracted from it | vertex_effects.c:103, 140; subtracted from phase >> 4 in all five asm routines. Check: func_150A6FA0.s: sub $t4,$t4,$t3 is vertexPhase - (phase >> 4), the plan has it the wrong way round |
| `unk_28` | `vertexDirections` | one per vertex, 256 per turn; tilts the normal | vertex_effects.c:105, 151, 155 (radians * 40.74); func_150A751C (asm) sine and cosine of it go to normal x and z |

## PlayerRecord

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_00` | `appearance` | selects the actor kind, as in D_800AB57C | func_15085710 case 0, func_150859AC case 1; filled from D_80087270, which menu_and_match_flow.c:2079 takes from D_800AB57C[].appearance; actor_spawning_and_shots.c:721 passes it to func_15083384 like menu_and_match_flow.c:4110; spawn_data.c:106 picks the kind |
| `unk_08` | `lives` | adding stops at 100; with bit 0 of D_8008FDBC it is set to 6 and never taken from | cases 2-4: start value is MatchSettings lives (menu_and_match_flow.c:2034), one less per death (player_death_and_respawn.c:415), 0 ends the player; player_and_scene_setup.c:28. Check: respawn_points_and_stats.c:260-274: only adding is capped |
| `unk_09` | `health` | copy of the actor's health; adding stops at 99, taking away stops at 0 | cases 5-7: actor_and_player_updates.c:159 and func_15085ABC store actor->health, actor_spawning_and_shots.c:718 reads it back. Check: respawn_points_and_stats.c:275-285: a plain set is not capped |
| `unk_0C` | `score` | set from the start score of the scene; taking away stops at 0; in team matches records 0 and 1 hold the team scores | cases 9-11: us_chapter_scenes.md records the value of case 9 as start_score; save_slots_and_settings.c:112. Check: respawn_points_and_stats.c:289-303: add and set are not limited; menu_and_match_flow.c:3207,3370 |

## MatchSettings

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_01` | `lives` | at least 1; with a time limit every player gets 99 instead | func_151E22BC to D_800E0BE0[2] to D_80087260, start value of PlayerRecord.unk_08 (player_and_scene_setup.c:28). Check: menu_and_match_flow.c:1803-1805, 2035, 2040-2042 |
| `unk_02` | `timeLimit` | minutes; below 3 for none | D_800E0BE0[3]: menu_and_match_flow.c:2011 `* 3600` ticks, :3134 match over at 0, :1974 below 3 is 0 |
| `unk_03` | `botLevel` | 0 to 4, column of the bot tables from D_800872B0 | D_800E0BE0[0x10] to D_800E0BD0 (menu_and_match_flow.c:2016), index of nine bot tables in path_racing_and_bots.c |
| `unk_04` | `showRadar` | the round map of the actors near each player, func_15093B58 | D_800E0BE0[0x11]: menu_and_match_flow.c:2027 sets D_8008FDC0 bit 0x20, whose one reader (hud_gauges_timer_and_radar.c:1372) draws func_15093B58 |
| `unk_09` | `scoreLimit` | without teams, the match ends when one player has this many kills; 0 for none | D_800E0BE0[6]: func_151E565C (menu_and_match_flow.c:3141) `scores[i] >= limit` ends the match. Check: menu_and_match_flow.c:3137-3144 is inside if (D_8008FDC8 != 0); :3216-3244 team matches use other limits; :3363 counts kills |

## MenuState

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_2D` | `nearestStop` | stop nearest to the camera, before D_800AB570 turns it into page | func_151E6C1C (menu_and_match_flow.c:3947-3958): stop, plus 1 when turn > 0.5, then page = D_800AB570[page]; :3893 |
| `unk_3F` | `setupScreen` | screen of the match menu: 0 match list, 1 teams, 2 settings, 3 results after a match, 4 players joining, 5 number of added players | func_151DE8F0 (menu_and_match_flow.c:522) selects the function of each setup screen; all other uses write it. Check: menu_and_match_flow.c:522-541, 3042-3059; menu_and_hud_draw.c:1470: 3 draws the statistics, so it is not only setup |
| `unk_40` | `drawnSetupScreen` | setupScreen before this update, for drawing | menu_and_match_flow.c:480 copies unk_3F before the update; menu_and_hud_draw.c:1316, 1348 draw from it |

## MenuPlayerStats

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_00` | `hits` | hits on actors of another team | func_151E5FF4 (menu_and_match_flow.c:3354); menu_and_hud_draw.c:700 `hits * 100 / shots` as percentage |
| `unk_06` | `attackCount` | copy made at the end of the match, divides hits for the percentage | menu_and_match_flow.c:3046 copies struct126 unk1AA; menu_and_hud_draw.c:697 |
| `unk_08` | `hitsTaken` | hits by any actor, its own and its team's too; nothing reads it | func_151E5FF4 (menu_and_match_flow.c:3372), +1 for the victim of each call; no reader. Check: menu_and_match_flow.c:3372 is the only use |
| `unk_0A` | `teamKills` | kills on the own team, the own death by an own hit counts too | menu_and_match_flow.c:3359 health <= 0 and the same team; read :3387, :3412; reset func_1508B1D4. Check: menu_and_match_flow.c:3354-3360: a death by another player does not count here |

## ActorAttachment

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_05` | `matrixReady` | set by func_15030468, the node is not drawn before | actor_attachments.c:276, 492, 666 |
| `unk_17` | `animationSet` | entry of bank 0A with the animations of this model, -1 for a rigid model | actor_attachments.c:64, 70, 483: func_1503F62C stores it in AttachedModel.unk_3F5. Check: actor_movement_combat_and_animation.c:3520,3602: without an actor the bank is 10, not 2; the values 0 to 26 fit the 29 entries of bank 0A, the models are 131 to 157, and three models share 16 |
| `unk_22` | `angleZ` | 65536 per turn | actor_attachments.c:357-372 func_150A8050(m, 0, 0, unk_22 * 0.00549), z angle; :2326 turns it |

## RaceEntry

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_00` | `trackSide` | position across the track, 0 at the path node and 1 at its linked node; can lie outside that while state is 0 | func_15088F30 (path_racing_and_bots.c:1081) interpolates between a node and its type 4 neighbour; func_15087350 (:314-429). Check: path_racing_and_bots.c:1070-1086 (link of type 4), :403-425: computed from the actor's position with no clamp |
| `unk_04` | `targetTrackSide` | value trackSide moves towards | path_racing_and_bots.c:320 `(unk_04 - unk_00) * 0.125`; :582, 851, 1029 |

## PointLight

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_8` | `objectMask` | tested against the mask of the draw: bit 0 the level, bit 1 actors; a light with bit 0 lights actors only in views in visibleViews | lights_and_zone_actions.c:76, 230. Check: lights_and_zone_actions.c:230; level_draw.c:122 passes mask 1, actor_draw_and_pose.c:605 and actor_attachments.c:717 pass 2 |
| `unk_A` | `hiddenViews` | one bit per view that does not get the light | lights_and_zone_actions.c:79, 231. Check: lights_and_zone_actions.c:79 and :231 are the only uses |
| `unk_C` | `visibleViews` | one bit per view whose level drawing picked the light, cleared by func_1515D69C | lights_and_zone_actions.c:96, 230, 321. Check: lights_and_zone_actions.c:320-321: set only in calls with flag 0x20, that is level_draw.c:122 |

## TextDescriptor

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_20` | `anglePercent` | gives the box an angle from 55 to 125 degrees | func_1516CC58 (text_boxes.c:577-580) 70 * value + 55 degrees goes to `angle` |
| `unk_26` | `countdownStart` | units of 1/30 s; start of a countdown while a string is complete; nothing tests it, the box waits for a button or flag 0x100 | text_boxes.c:154 start value of the countdown in state 0x20, :174 counted down by D_800BE9A0; text_box_creation.c:68, 93. Check: text_boxes.c:154, 212-242: only advance (button, flag 0x100) leaves state 0x20; the countdown reaching 0 does nothing |

## AttachedModel

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_3F0` | `joints` | jointCount entries of 16 bytes | func_1502FE10 (actor_attachments.c:43-46): header[2], with header[3] >> 4 entries as jointCount; attached_models.c:41 to func_150A81D0 |
| `unk_3F5` | `animationSet` | entry of bank 0A with the animations of this model | attached_models.c:55: arg6 of func_1505E0C4, which actor_movement_combat_and_animation.c:3525 fills with actor unk6 (actorA: animationModel). Check: attached_models.c:55 to actor_movement_combat_and_animation.c:3520,3602: without an actor the bank is 10, not 2, and the entry is not a model index |
| `unk_3F6` | `matricesReady` | set once the matrices are filled in | attached_models.c:45, 75; actor_attachments.c:609, ground_effects_and_render_helpers.c:2276, actor_look_targets.c:695 skip the model at 0 |

## AttachmentPlacement

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_0C` | `angleX` | degrees | actor_attachments.c:330 first angle of func_150A9B0C; actor_attachments.c:2438 passes actor+0xB8 (pitch) there |
| `unk_10` | `angleY` | | second angle, actor+0x40 (yaw) at :2438 |
| `unk_14` | `angleZ` | | third angle, actor+0xC4 (roll) at :2438 |

## SpawnPoint

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_16` | `alternateSpawn` | another point to use instead, -1 or 0 for none | recorded: same files, `alternate_spawn` (byte 22); respawn_points_and_stats.c:117-118,131 |

## AnimationRoute

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_0` | `descriptor` | bank 02 segment of the animation; 999 ends the table, 0x7530 and up plays none | recorded: us_animation_control_reconstruction.md and scripts/animation_control_codec.py `descriptor`; model_resources.c:178, 202; actor_movement_combat_and_animation.c:3686-3695 |

## ModelResource

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_10` | `setupDisplayList` | func_15183BA4 calls it before the models are drawn | creature_flock_models.c:166 to D_800DDF78; func_15183BA4 (:189) calls it with gSPDisplayList as pre-callback of the drawer |
| `unk_14` | `setupDisplayListSize` | | size half of the pair, see the comment on the struct; func_1502B4A8 only through the raw header |

## ModelSlot

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_10` | `textureList` | textures used by setupDisplayList, freed by func_1510D630 | func_1510CE60 loads the textures of the list, func_1510D630 (texture_list_release.c:18) releases each; creature_flock_models.c:118, 148, 167, 196-198 |

## MotionTrail

| Old | New | Meaning | Evidence |
|---|---|---|---|
| `unk_14` | `hiddenParts` | replaces the actor's hiddenParts while the trail is drawn | motion_trails.c:443 stands in for actor unk94 (actorB: hiddenParts), tested per part at actor_draw_and_pose.c:609; :56, 496 |
