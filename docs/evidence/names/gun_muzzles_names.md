# Gun muzzles, smoke and carried weapons

[Names and their evidence](README.md)

These US names await review.

The [smoke position table](../../../src/game/weapons/gunfire_and_explosion_effects.c)
ties firing paths to their model points. Slots 0 and 1 are the
hands, 4 uses the shotgun joint and 6 follows attachment 0x82.
For slots 2, 3 and 5 the names use the table index, matching
the [existing actor callbacks](../../../src/game/animation/actor_animation_events.c).
These numbers identify the shared muzzle and imply no weapon
model or inventory ID.

## Aiming and shot starts

[Actor requests](../../../src/game/players/player_aim_and_actions.c) select the two
pairs by bits 4 and 8. In gun_project_view_aim the second cross
product supplies the plane normal. The ratio of dot products is
the distance parameter on the view ray. When projection is
unavailable, the two returned pointers are cleared.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151D5174` | `gun_project_view_aim` | Uses the view origin and direction for aim state 2 or computer control with joint matrices. Intersects the view ray with the plane at the supplied reference point or muzzle and returns pointers to both results. |
| `func_151D5A18` | `gun_get_muzzle_and_aim` | Gets the three aim axes and transforms the selected joint offset. Without matrices uses a lateral offset of 34 and a height of 49. |
| `func_151D57F8` | `gun_trace_muzzle_aim` | Builds a 9999 unit endpoint, then casts from the muzzle into the actor extension's shot record when the direction normalizes. |
| `D_8008FC8C` | `gGunAimOffsets` | Two local position pointers selected in parallel with the joint pointers. |
| `D_8008FC94` | `gGunAimJoints` | The first entry points to the shotgun joint. Requests 4 and 8 in the actor update use entries 0 and 1. |
| `D_800A19E0` | `gGunAimOffset1` | The second local position, (6, 0, 59). |
| `D_80088B10` | `gGunAimJoint1` | The second joint byte, 9. |

## Shotgun

[The shotgun path](../../../src/game/weapons/shotgun.c) separates
the three area hits from the ray cast. The two input flags select
them independently. The spark textures also appear in a different
table used by rocket_create_sprite.
The local ShotgunSparkPrefix ends at 0x68, where the full
SpriteEffectParams begins its size limits. The existing call casts
that shorter object to the full type. The
[sprite constructor](../../../src/game/effects/sprite_effects.c) copies 0x70
bytes, eight beyond the declared local. The flags here do not enable
the size clamps. That does not make the two C objects interchangeable.
The prefix and the cast are unchanged apart from names.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150FFB6C` | `shotgun_apply_area_hit` | Passes the actor index, facing, blast center and source to area_attack_apply. The shotgun tests three distances along its direction. |
| `func_150FFBDC` | `gun_smoke_get_shotgun_position` | Position callback 4 transforms the same joint and offset as shotgun_hit_from_muzzle. |
| `func_150FFC3C` | `shotgun_rumble` | Uses the shooter's view and a duration of 20 to 30 ticks with strength 7 or 8. |
| `func_150FFD84` | `shotgun_emit_muzzle_sparks` | The shotgun flash and the pending shot handler use this short burst of moving sprites oriented from the shot direction. |
| `func_150FFD2C` | `actor_impact_damage_part_4` | Actor impact callback. Checks actor IDs 0x9F and 0xA0 and hidden bit 0x80 before passing part 4 to actor_apply_shot_part_damage. |
| `D_80088BB0` | `gShotgunJoint` | Joint 9 used for the muzzle, smoke and casing transforms. |
| `D_800A2130` | `gShotgunMuzzleOffset` | The first aim offset, also passed to muzzle_flash_create and transformed for smoke. |
| `D_800A213C` | `gShotgunFlashEndOffset` | Second local position for the flash in shotgun_fire. |
| `D_800A2148` | `gShotgunCasingOffset` | First point passed to shell_casing_create_at_joint by the shotgun casing callback. |
| `D_800A2154` | `gShotgunCasingEndOffset` | Second point of the same ejection axis. |
| `D_800A2160` | `gShotgunSparkTextures` | Four source indices 96 through 99 copied to the local choice table. Each draw from the table sets a texture. |

## The two paired firing callbacks

The [slot 2](../../../src/game/weapons/gun_slot_2.c) and
[slot 3](../../../src/game/weapons/gun_slot_3.c) pairs each have a firing
entry and a blast entry. The firing path requests both positions.
The flash takes a separate local end point. Each use of an offset
can be checked independently in the blast, flash or smoke caller.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15070830` | `actor_callback_fire_gun_slot_2` | Fires a bullet for the current actor through the path sharing its muzzle with smoke slot 2. |
| `func_15070860` | `actor_callback_blast_gun_slot_2` | Runs the same path's blast with neither output point requested. |
| `func_150FE320` | `gun_slot_2_fire` | Gets the aim and blast points, then calls bullet_create with kind 0x23. |
| `func_150FE49C` | `gun_slot_2_blast` | Transforms the two points on joint 9 or falls back to actor Y plus 70. Tests the blast, lights the muzzle, draws a flash and starts rumble. |
| `func_150FE604` | `gun_slot_2_create_flash` | Uses the slot 2 muzzle and end offsets for a visible actor with matrices. |
| `func_150FE794` | `gun_smoke_get_position_2` | Smoke callback 2 passes the slot 2 joint and muzzle to the shared transform. |
| `func_150FE7D4` | `gun_slot_2_rumble` | The blast creates a rumble effect for the shooter's view. |
| `D_80088B90` | `gSmallCasingJoint` | Joint used by actor_callback_small_casing for the scale 0.7 casing. |
| `D_800A1FB0` | `gSmallCasingOffset` | First point in that joint transform. |
| `D_800A1FBC` | `gSmallCasingEndOffset` | Second point in that joint transform. |
| `D_80088B94` | `gGunSlot2Joint` | Joint 9 shared by the slot 2 blast, flash and smoke. |
| `D_800A1FC8` | `gGunSlot2MuzzleOffset` | Muzzle common to those three callers. |
| `D_800A1FD4` | `gGunSlot2ShotOffset` | Position of the second transformed point. The firing callback passes this point to bullet_create. |
| `D_800A1FE0` | `gGunSlot2FlashEndOffset` | Other end of the flash. |
| `func_150707C8` | `actor_callback_fire_gun_slot_3` | Fires a bullet through the path sharing its muzzle with smoke slot 3. |
| `func_150707F8` | `actor_callback_blast_gun_slot_3` | Calls the blast of the same path without requesting output positions. |
| `func_150FDDA0` | `gun_slot_3_fire` | Fires from the second transformed point. Selects kind 0x27 for the beach level and 0x1A otherwise. |
| `func_150FDF38` | `gun_slot_3_blast` | Uses an actor Y plus 56 fallback and changes blast kind on the beach. Both world points are optional outputs. |
| `func_150FE0B8` | `gun_slot_3_create_flash` | Passes the two flash endpoints and transformed muzzle to muzzle_flash_create. |
| `func_150FE248` | `gun_smoke_get_position_3` | Smoke callback 3 passes this joint and muzzle to the shared transform. |
| `func_150FE288` | `gun_slot_3_rumble` | The slot 3 blast calls this camera dependent rumble routine. |
| `D_80088B80` | `gGunSlot3Joint` | Joint 9 in all three slot 3 transforms. |
| `D_800A1F70` | `gGunSlot3MuzzleOffset` | Start of the flash. Its world point is used for the light and smoke. |
| `D_800A1F7C` | `gGunSlot3FlashEndOffset` | Second point given to the flash constructor. |
| `D_800A1F88` | `gGunSlot3ShotOffset` | Second point given to the blast transform. Its world result is the bullet start. |

## Casing ejection and scene commands

[Slot 5](../../../src/game/weapons/gun_slot_5.c) shares the flash helper
with [joint 14](../../../src/game/effects/screen/screen_fade_and_joint_fire.c).
[Scene dispatch](../../../src/game/cutscenes/cutscene_events.c) passes the tracked
actor and scene index for these effects. Commands 0x97 and 0x98
call the two [scene entries](../../../src/game/zones/damage_release_and_cutscene_gun.c)
with the same argument layout.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150712AC` | `actor_callback_fire_gun_slot_5` | Fires using the slot 5 path and requests rumble if the current actor has a camera. |
| `func_150FE860` | `gun_slot_5_fire` | Uses a round. Fires a bullet and, with visible matrices, creates the light, casing and optional flash. |
| `func_150FEBC8` | `gun_smoke_get_position_5` | Smoke callback 5 transforms the first position of the slot 5 firing path. |
| `func_150FEC28` | `gun_create_short_flash` | The slot 5 weapon and scene command 0x86 supply two local offsets and the transformed muzzle. The lifetime argument ranges from six through nine. |
| `D_80088BA0` | `gGunSlot5Joint` | Used for three transformed positions and as the casing joint. |
| `D_800A2000` | `gGunSlot5MuzzleOffset` | Bullet position and start of the flash. |
| `D_800A200C` | `gGunSlot5FlashEndOffset` | Local end of the flash. |
| `D_800A2018` | `gGunSlot5CasingOffset` | Transformed to the casing position. |
| `D_800A2024` | `gGunSlot5CasingEndOffset` | Subtracting the transformed casing position gives its ejection vector. |
| `func_150FB324` | `cutscene_fire_joint_14` | Scene command 0x86 transforms three points and creates a flash and casing on joint 14. |
| `D_800A1D30` | `gSceneJoint14MuzzleOffset` | First point transformed for command 0x86. |
| `D_800A1D3C` | `gSceneJoint14FlashEndOffset` | The other local flash endpoint. |
| `D_800A1D48` | `gSceneJoint14CasingOffset` | Second transformed point. The shell starts here. |
| `D_800A1D54` | `gSceneJoint14CasingEndOffset` | Third transformed point. Together with the second it gives the ejection direction. |
| `func_150F97EC` | `cutscene_create_joint_23_flash` | Scene command 0x97 selects this joint and pair of flash offsets. |
| `D_80088B50` | `gSceneFlashJoint` | The joint index is 23. |
| `D_800A1C48` | `gSceneFlashMuzzleOffset` | Local start transformed for the flash position. |
| `D_800A1C54` | `gSceneFlashEndOffset` | Local end of the same flash. |

## Carried gun

[The carried gun](../../../src/game/weapons/carried_gun.c) uses the
attachment's joint byte at +2 for the casing matrix. Both the
ordinary and slow bullet paths can still shoot when the transform
fails. Only a valid transform produces the light, casing and flash.
In the slow path the bullet begins at the muzzle.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150FF288` | `carried_gun_find_attachment` | Both bullet paths and scene command 0x98 look up attachment 0x82 on the actor. |
| `func_150FF2AC` | `carried_gun_get_aim` | Passes the three output vectors and 0.81100005 to actor_get_aim_vectors. |
| `func_150FF2D4` | `carried_gun_prepare_shot` | Uses the attachment points if available. Otherwise computes a fallback and copies it as the bullet start. Then resolves the view aim. |
| `func_150FF6E0` | `carried_gun_transform_points` | Transforms ten local points. Subtracts the two transformed casing points to get the ejection direction. |
| `func_150FF474` | `carried_gun_create_flash_rays` | Builds six short beams from the muzzle to the six transformed points of the chosen variant. |
| `func_150FEFD0` | `gun_smoke_get_carried_gun_position` | Smoke callback 6 transforms the first offset of the ten. A missing attachment uses the actor position. |
| `func_150F9950` | `cutscene_fire_carried_gun` | Scene command 0x98 uses the attachment transform, light, casing and flash rays without creating a bullet. |
| `D_800A2050` | `gCarriedGunMuzzleOffset` | First of the ten inputs. The output drives the light, flash and smoke. |
| `D_800A205C` | `gCarriedGunShotOffset` | Fourth input. Provides the reference point for the view ray and the start of the ordinary bullet. |
| `D_800A2068` | `gCarriedGunCasingOffset` | Second input. The casing starts at this position. |
| `D_800A2074` | `gCarriedGunCasingEndOffset` | Third input. Its transformed point minus the second gives the casing vector. |
| `D_800A2080` | `gCarriedGunFlashOffsets` | Two sets of six ray endpoints. The low random bit selects the set. |
| `D_800909A0` | `gMuzzleFlashTextureStart` | Source 95 uses three frames starting with this word. The six beams set this index and use frame zero. |

## Smoke and owner events

The 0x20-byte smoke request holds the owner and unique ID, an
attachment number, a position callback index, a fractional count,
flags and the previous sample. Tick callback 65 skips the first
sample and movements over five units. The extra 0x10 bytes at
sprite +0xA8 follow [SpriteSway](../../../include/game_effects.h).
The two phases come before their steps, followed by two floats for
lateral motion and a damping factor.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151D3E04` | `gun_get_joint_position` | Transforms an offset into world space. Falls back to actor coordinates plus the given height. |
| `func_151D4C38` | `gun_smoke_event` | Event set 53 destroys a matching emitter on 0x3C and clears the position flag on 4. Other events use the owner helper. |
| `func_151D4D04` | `gun_smoke_sprite_update` | Sprite update 32 calls the two-axis sway helper and damps velocity from the extra block. |
| `func_15131828` | `sprite_apply_horizontal_sway` | Reads two amplitudes and two byte phases for X and Z offsets. Advances each phase by its step times the frame ticks. |
| `func_15149514` | `effect_forward_owner_event` | Forwards the event, code, owner address, key address and effect to effect_follow_owner_event. |
| `D_80090864` | `gGunSmokeTextureIds` | Smoke update chooses source 108, a single 32 by 32 frame with ID 0x71F. |

## Pending shots

The [frame loop](../../../src/game/system/game_main_loop.c) calls the
[actor pass](../../../src/game/players/player_aim_and_actions.c) once when work is pending.
Bit 1 casts from the view, 4 and 8 trace the two joint configurations,
and 2 processes the weapon action. Both views of the request byte
in C use the same offset.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150636F0` | `actor_process_shot_requests` | Visits active actors with request bits. Resolves aim before processing the firing action and clears the byte after each actor. |
| `D_800CC2B0` | `gActorShotRequestsPending` | Set alongside the bits at actor extension +0x1B4. The frame loop calls the processor when this byte is nonzero. |
| `func_15063628` | `actor_trace_view_aim` | Casts from viewOrigin along viewDirection and passes the actor to the target marker. |
| `func_150636A4` | `actor_mark_snipe_target` | Reads the hit actor from the shot path. Sets its snipedTimer to 30 and records the firing actor index. |
