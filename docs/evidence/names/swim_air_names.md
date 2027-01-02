# Swimming and air use

[Names and their evidence](README.md)

These US names await review.

In the [player update](../../../src/game/players/player_movement_and_slopes.c), the
swim call follows the water test. Its second argument is the
difference between the current and previous water heights with
changes over 30 in either direction discarded. See the
[swim routine](../../../src/game/actors/actor_and_player_updates.c) and
[exit routine](../../../src/game/players/player_lift_and_actor_motion.c).

## Swimming

The halfword at [Actor](../../../include/types.h) offset 0xB2 is
`airUsedTicks` for the player. While the actor is in water state
one, the timer normally grows by `gFrameTicks` while submerged.
With health remaining, the test against water Y minus 50 and
the override bit can reset the count. The
[air gauge](../../../src/game/ui/hud_gauges_timer_and_radar.c) divides the counter by
720. The [zone effect](../../../src/game/zones/zone_triggers.c) can reduce
the same counter.

There are jumps in this scale. A value strictly between 1440
and 1500 advances an additional 120. Above 1560 the damage path
subtracts 60 and can remove health or start death. The air gauge can thus advance
at a different rate from elapsed time underwater.
[Thrown objects](../../../src/game/actors/actor_death_and_projectiles.c) reuse the
halfword as a low-bit toggle. The
[jump path](../../../src/game/actors/actor_movement_combat_and_animation.c) calls the same
exit helper before setting upward speed.

The update view of the extension uses the rise speed at 0x1C
and checks the climb zone at 0x95. The exit view clears that
zone through the pointer at 0x31C.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1504B0FC` | `player_update_swimming` | Reads stick input and the water height delta, updates pitch and air use and returns the swim speed to the player update. |
| `func_15052408` | `player_leave_water` | Clears the water state, air timer, climb zone and pitch. Sets gravity to 4 and forward speed to 15. The jump path also calls it. |

## Level changes

[Level changes](../../../src/game/levels/level_change_request.c) clear the saved
count before the switch. Only the two copying arms preserve it.
The [actor setup](../../../src/game/actors/actor_spawning_and_shots.c) reads the saved
halfword for a player index other than 255.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800CC382` | `gFirstActorAirUsedTicks` | Actor zero plus 0xB2. Both paths preserving the air timer read this halfword. |
| `D_800D2132` | `gLevelChangeAirUsedTicks` | Level change modes 1 and 2 copy the first actor's timer here. Player setup reads it after restoring health. |
