# Race path targets and camera updates

[Names and their evidence](README.md)

These US names await review.

Trace [race_entry_update](../../../src/game/levels/path_racing_and_bots.c)
through [the actor update](../../../src/game/actors/actor_death_and_projectiles.c).
The [match command](../../../src/game/events/event_match_and_spring.c) takes
an entry index and stick speed. The actor path can pass a
different lookahead step with zero speed.

## Path targets

The [node](../../../include/types.h) byte at 0xF is a
race code. The route search tests it for branches, the
camera checks it on types 5 and 6, and advancing through a
node also reads it. In the forward direction codes 5 and 6
select speeds 75 and 55. In reverse, 7, 8 and 9 select 75,
55 and 65. The selector values are 1, 2 and 3.

The angle calculation reads the first actor's model yaw,
even when the target position comes from another actor.
See the [second reader](../../../src/game/ui/text_boxes.c).

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800D239C` | `gRaceTargetX` | X coordinate from the projected curve or a point ahead of the actor. The update copies it to spawn path point 1. |
| `D_800D23A0` | `gRaceTargetY` | Path point height. The actor uses this height plus 100 for the vertical difference. |
| `D_800D23A4` | `gRaceTargetZ` | Z coordinate of the same point. The actor update subtracts the current Z. |
| `D_800CC310` | `gActorFirstYaw` | Actor zero plus 0x40. Supplies the angle for the zero input case. The speech code indexes from the same location at actor stride. |
| `D_800D2390` | `gRaceJumpSpeedIndex` | Cleared by the entry update. Passing certain path nodes selects one of three upward speeds. |

## Timing and camera

The [entry](../../../include/game_objects.h) caches the
stick speed at 0x48. Timing and camera selection both read
that byte. See the [late camera pass](../../../src/game/system/game_main_loop.c)
and [lap display](../../../src/game/ui/hud_gauges_timer_and_radar.c).

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800D23A9` | `gRaceCameraUpdatePending` | The entry sets it. The main loop checks it before updating all cameras and race_update_cameras clears it on entry. |
| `D_800E0BE7` | `gRaceLapLimit` | Caps multiplayer progress at the lap after the limit. The race HUD reads the same byte for the total. |

## Script context

The [event loop](../../../src/game/events/task_scripts.c) stores
the key before testing the purge bit. Compare the
[task operation](../../../src/game/events/event_task.c) and the
script BSS lookups in bot_table_init and the path code.
The stored key alone does not imply a script is running.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800D2E48` | `gCurrentEventScriptKey` | The event loop stores the low ten bits of the current node key. A purge of that script abandons execution. The path unit uses it for script storage. |
