# Actor scripts, hit voices and death actions

[Names and their evidence](README.md)

These US names await review.

The [command table and interpreter](../../../src/game/actors/actor_script_commands.c)
give the command numbers and argument order. The [actor update](../../../src/game/actors/actor_movement_combat_and_animation.c)
passes the actor to `actor_script_run`. The same file supplies the
attack, death action and move lookup consumers.

## Script lookup and inputs

The 16 bytes immediately before a model's routes are the
`ModelRouteHeader`. Its first pointer supplies eight-byte
`ActorScriptEntry` records. The next pointer is the move table returned
by `actor_get_moves`. A missing list and a missing key have different
behavior. If the fallback search reaches its null value without
finding the key, the US code stays in a loop.

In `ActorScriptState`, command, timer and script occupy the same
offsets as `Actor.scriptCommand` (+0x218), `scriptTimer` (+0x21C) and
`scriptKey` (+0x232). The interpreter subtracts
`gActorTimeStepPercent` unless the timer is 25500. The usual expiry makes the
next command eligible. Some action code reuses the timer, including
the rider interpolation at `0x150566A8`.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80086A88` | `gActorFallbackScriptEntries` | actor_find_script_command switches to these entries at the end of a model list. Keys 1 and 0xFA both select the same program. |
| `D_8009A120` | `gActorDefaultScript` | The 25 bytes selected by both fallback entries. A missing route or a null entries pointer returns this program directly. |
| `D_800BE9EC` | `gActorScriptCheatMode` | Test 14 of actor_script_test_value. In menu_and_match_flow.c cheat bits 0x400000 and 0x800000 set 1 and 2 in order, after a reset to 0. |
| `D_800D1898` | `gActorScriptTimeScales` | Event command 0x33 writes a 16.16 value converted to float at index arg2[2]. actor_script_set_time_scale copies the selected entry to timeScale. |

## Actor commands

The [model list](../../../config/model-inspection.json) identifies
bank 01 entry 58 (0x3A) as Fire Imp.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1507BAD0` | `actor_script_set_hit_voice` | Command 18 stores the argument word at +0xFC. After an impact callback, actor_receive_attack resolves the nonzero sound and plays it on the target at volume 0x5DC0. |
| `func_15075DC8` | `actor_script_forward_chase` | Command 38 delegates directly to actor_script_chase. |
| `func_150762D4` | `actor_script_create_triple_strip` | Command 39 calls triple_strip_create at X, Y + 100, Z with scale 0.45 and key 255. |
| `func_1507AE78` | `actor_script_set_sight_height_alt` | Command 46 writes argument 0 to sightHeight, just like the distinct handler for command 205. |
| `func_15077174` | `actor_script_set_death_action` | Command 124 writes the byte at +0x10E. actor_death.c calls actor_start_death_action for nonzero values below 0xF0. The low seven bits select the action kind and the byte resets to 0xFF. |
| `func_15079790` | `actor_script_place_fire_imp` | Command 187 selects model 0x3A and offsets X and Z independently from the spawn path origin by -250 through 249. Nonzero argument 2 sets id to 0xFF instead. |
| `func_1507A210` | `actor_script_stop_and_animate` | Command 199 sets moveMode to zero and scriptTimer to 100 times argument 0, masks moveFlags with 0xFD and runs actor_script_set_animation. |
| `func_15077318` | `actor_script_set_hidden` | Command 212 sets or clears bit zero at +0x101. In actor_draw_and_pose.c the set bit hides the actor in all four views and ends the visibility check. |

## First actor fields

Add each offset to `gActors` at 0x800CC2D0. The indexed accesses
advance by 0x32C, the size of one [Actor](../../../include/types.h).
These labels can refer into later actors through that stride.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800CC30C` | `gFirstActorXzVelocity` | +0x3C, xz_velocity. The speed comparisons load a float directly or with the actor stride. |
| `D_800CC335` | `gFirstActorParentIndexPlusOne` | +0x65, parentIndexPlusOne. The camera calls in windmill_camera_and_death_drips.c and camera_update_dino_arena.c subtract one before entering aim. |
| `D_800CC3D4` | `gFirstActorStunned` | +0x104, stunned. The script tests the selected actor's byte with the actor stride. |
| `D_800CC3F5` | `gFirstActorImmune` | +0x125, immune. The script writes the owner's byte or that of a selected actor. |
| `D_800CC5A0` | `gFirstActorAnimation` | +0x2D0, animation. Script time tests and copies load the selected playback state pointer. |
