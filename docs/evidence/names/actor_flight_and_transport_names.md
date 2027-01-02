# Actor flight and transport

[Names and their evidence](README.md)

These US names await review.

Start with the [actor state table](../../../src/game/actors/actor_and_player_updates.c).
The [flight handler](../../../src/game/actors/actor_flight_motion.c)
and [transport handler](../../../src/game/levels/multiplayer_volcano_race.c)
share movement and item state with the player.

## Airborne updates

The sign of the turn can change the roll correction when
byte 0x226 is 0xFF. The flight update saves moveAngle
before running the script and physics and passes the saved
value to the roll helper. The [second caller](../../../src/game/actors/actor_special_movement.c)
also preserves the original angle.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15052760` | `actor_update_turn_roll` | Compares the previous movement angle to the current angle, scales the difference by the time step and approaches the resulting roll. |
| `func_150528C8` | `actor_update_flight` | State 12. Tracks a path or actor height, applies pitch and turn roll and handles airborne item use before the cutscene update. |
| `func_15052EF0` | `actor_refresh_immunity_and_pose` | State 15. Sets immunity to 100, selects animation zero and updates yaw from facing. |

## Transport

Check the [catch and launch helpers](../../../src/game/actors/actor_catch_and_launch.c)
against the [release path](../../../src/game/actors/actor_movement_combat_and_animation.c)
and the [scripted movement call](../../../src/game/actors/actor_scripted_movement.c)
into the [model cases](../../../src/game/actors/actor_death_and_projectiles.c).
The catch stores the owner index plus 100 in carriedActor.
For interaction state 32, model 0x48 with attachment 0x7A
uses a parent link in the opposite direction. The catch
definition falls through its end even though the transport
caller tests a result. The name makes no return guarantee.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150D7928` | `actor_update_transport` | State 32. Checks for riders, starts the pull into position, catches the owner and can clear transport on release. |
| `func_1505327C` | `actor_launch_owner` | Sets vertical velocity and gravity. Starts 70 pull steps toward the actor or the translation of a chosen joint. |
| `func_15052F9C` | `actor_catch_owner` | Attaches a descending owner inside the height limit or accepts a forced catch. State 32 uses the transport field instead of the usual parent link. |
| `func_15052F58` | `actor_clear_passenger_and_set_script` | Clears carriedActor and restarts the selected script on the indexed actor. A departing passenger passes the parent's index. |
| `func_15054F74` | `actor_update_scripted_model` | Handles the launch and catch for model 12, facing for 75 and a danger timer for 27 and 126. |

## Race items

The [item update](../../../src/game/levels/path_racing_and_bots.c) writes the
current flags to [extension](../../../include/types.h) byte
0x128 and the charge to the halfword at 0x12C. The values
600, 1800 and 3 go with flags 1, 0x80 and 0x10.
[Speed and immunity](../../../src/game/actors/tank_controls_and_immune_states.c) use
frame ticks. The [hit branch](../../../src/game/animation/actor_animation_events.c)
decrements by one. The [HUD](../../../src/game/ui/hud_gauges_timer_and_radar.c)
scales the same value for the bars.

Race actions 0x30 and 0x31 set the charge to 120. Both the
flight handler and the [player update](../../../src/game/players/player_movement_and_slopes.c)
apply horizontal speed 254 while time remains. The distinct
signed and unsigned views retain their declarations.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150D7790` | `race_use_item` | Actions 0x30 and 0x31 start a boost. Actions 0x32 and 0x33 launch objects. Only 0x33 tries to copy race progress to a new entry. |
