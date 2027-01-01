# Cutscene control flags and actor tracks

[Names and their evidence](README.md)

These US names await review.

The [control events](../../../src/game/cutscenes/cutscene_events.c) set the flags.
Follow their consumers in the [playback unit](../../../src/game/cutscenes/cutscene_tracks.c)
and [lip sync update](../../../src/game/animation/lip_sync.c).

## Playback controls

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008FD84` | `gCutsceneFrontendSkipRequest` | The front-end menu sets this on input during early playback. cutscene_can_skip clears it and returns one in LEVEL_FRONTEND. |
| `D_800C3662` | `gCutsceneHideLevel` | Command 0x6D sets this to the inverse of its first byte. While slot zero is playing, level_draw in level_draw.c skips the level-specific draw and the level display lists when the flag is set. |
| `D_800C3680` | `gCutsceneSkipCameraRestore` | Command 0x7B in LEVEL_FRONTEND suppresses the usual camera command 6. cutscene_restore_camera_and_objects clears the flag after the check. |
| `D_800C3C8B` | `gCutsceneFadeAtEnd` | Command 0x59 sets the flag. cutscene_end checks it before requesting a 30-tick fade to black. |
| `D_800C3A58` | `gCutsceneActionRestoreTicks` | Set to two when restoring without a following cutscene. cutscene_update counts it down. The action routines in player_aim_and_actions.c reapply held item animations and attachments while it is nonzero. |
| `D_800D18D0` | `gCutsceneLipSyncActorIndex` | Command 0x7E stores the difference between the actor pointer and gActors. cutscene_update_lip_sync uses the selected actor for actor_set_mouth_shape. |

## Actor paths

For a nonempty actor channel (kind 2), `cutscene_controls_actor`
returns 1 when the actor's own ID matches, or 2 for a parent match.
It compares the channel index with an actor ID, not a team number.
During motion the [surface search](../../../src/game/collision/collision_surfaces.s)
reads the excluded slot at `0x150A4FA0` under its address label.

The two local views agree with [Actor and PlacedObject](../../../include/types.h).
For an actor, +0x76, +0x78 and +0x7A are the move, target and facing
angles. +0x118 is the water height tested before setting inWater.
The current XZ and Y scales at +0x14C and +0x150 have targets eight
bytes later. The ground query receives storage starting at +0x184,
+0x188, +0x18C and +0x1A2. These ranges include gaps between outputs.

On a prop, angles start at zero, the position at +0x10 and scales at
+0x2C. The track selects the transform source at +0x4E, clears the high
view-mask bit at +0x6F and clamps alpha at +0x8A.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800CBFDF` | `gActorParentUniqueIdBase` | cutscene_controls_actor indexes this base by parentIndexPlusOne times 0x32C. Adding one stride reaches the first actor's unique_id at +0x3B. A direct actor uses its own ID. |
| `D_800D35DC` | `gCollisionExcludedActorPlusOne` | actors_update and cutscene_move_actor store the actor slot plus one, then clear it. collision_find_actor_surfaces skips the corresponding model when building the list of candidates. |
