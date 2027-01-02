# Animation event inputs and actor look modes

[Names and their evidence](README.md)

These US names await review.

The [animation event loop and tables](../../../src/game/animation/actor_animation_events.c)
give the callback indices. Use the [actor script table](../../../src/game/actors/actor_script_commands.c)
for the separate command number.

## Playback

The [respawn path](../../../src/game/players/respawn_points_and_stats.c) asks for
filtered playback up to time 800. The event record contains
a time, a byte ID and a word parameter. A change in animation
token makes the loop reload time without advancing the index.

The turn helper also uses the address of the filter list
plus 12 to reach the next table. Its separate address labels
remain in use. Only the nine list bytes belong to the filter.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80099A30` | `gAnimationEventFilterIds` | The zero ends a list of eight event IDs. Filtered playback suppresses callbacks for other IDs. |
| `D_80099AB4` | `gDrunkWalkAnimations` | Indexed by the random walk choice when hangover is zero. |
| `D_80099ABC` | `gHangoverWalkAnimations` | Alternative walk IDs. Training maps choice 7 back to 0 on this path. |
| `func_15072A14` | `animation_end_restart_idle` | Animation end slot 43 clears the extension byte at 0x66 and calls player_play_idle. |

## Look modes

The [look override](../../../src/game/actors/actor_look_targets.c) tests
bits 0 through 2 of the flags at [actor offset 0x2F8](../../../include/types.h).
Modes 1 through 3 override the target. Modes 4 and 5 filter
players and other actors. The two writers preserve all high
bits before ORing the input. They do not mask that input
down to three bits. The [animation update](../../../src/game/players/player_idle.c)
also writes these flags.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15072DA0` | `actor_event_set_look_mode` | Event 104 clears the low three bits and ORs in the event parameter. |
| `func_150792FC` | `actor_script_set_look_mode` | Script command 177 does the same with the first script argument. |
| `func_150730D0` | `actor_event_set_primary_look_override` | Event 131 sets 0x100 only for parameter 1. The primary look slot uses this bit to retain a target and apply fixed limits. |

## Height check

The [height test](../../../src/game/camera/scene_camera_threshold.c) uses the
first camera and reads the scene header regardless of the
level passed by the event. Equality fails the test.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15178E50` | `scene_camera_above_threshold` | Returns one when scene header byte 0x14 is 1 and the camera height truncated to an integer exceeds the signed threshold. The level parameter is unused. |
| `func_1506DDC0` | `actor_event_emit_above_threshold` | Event 51 checks camera height before requesting a particle emitter for the current actor. |

## Parameters

The US parameter is a big-endian word at 0x800D1580.
The last two bytes share storage with that word. The actor
alias points inside gActors, at a different address.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1506DB30` | `actor_event_copy_script_argument` | Event 34 copies the low byte of the event parameter into the first script argument. The following call is to an empty function. |
| `D_800D1582` | `gActorEventParameterLowHalf` | The low halfword feeds the sound and voice calls. |
| `D_800D1583` | `gActorEventParameterLowByte` | The low byte goes to actor_find_by_id. |
| `D_800CC3D7` | `gActorFirstHasHit` | Alias at offset 0x107 of the first actor. The event handler writes the parameter byte there. |
