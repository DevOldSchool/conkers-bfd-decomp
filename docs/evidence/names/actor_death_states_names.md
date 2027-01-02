# Actor death states

[Names and their evidence](README.md)

These US names await review.

Follow the [state table](../../../src/game/actors/actor_and_player_updates.c) to
[actor_death_and_projectiles.c](../../../src/game/actors/actor_death_and_projectiles.c). The state
numbers below are decimal. A shared calculation does not
imply a shared entry point. The two yaw updates have different
callers in the state table.

## Model dispatch

See [actor_die](../../../src/game/actors/actor_death.c). Flag 2 enters
state 42, 0x80 calls the corpse setup with 1200 and 1 starts
a fade in state 8. Flag 4 requests a
[death effect](../../../src/game/players/player_death_and_respawn.c) before these
tests. Its result can select state 13 if none of the earlier
branches handled the death.

The corpse helper uses the halfword at actor offset 0x21C.
It compares against `gFrameSteps` but subtracts `gFrameTicks`.
When the comparison expires it stores zero and checks the
matrix pointer. The sink helper has no such check.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150535F4` | `actor_check_death` | At zero health, removes a missing model directly or calls actor_die according to descriptor flags, ground clearance and byte 0x10F. |
| `func_150536D0` | `actor_enter_death_effect_state` | A death effect result of one takes this path after the higher-priority flag checks. It selects state 13 and clears the two collision sizes. |
| `func_150536E8` | `actor_update_death_effect_yaw` | State 13. Converts facing plus a quarter turn to model yaw. |
| `func_1505371C` | `actor_update_fade_yaw` | State 8. The same calculation for the state entered by actor_die_with_fade. |
| `func_15055B64` | `actor_update_corpse` | State 39. Counts down the time set by actor_become_corpse and waits for the joint matrix pointer to clear before removal. |
| `func_15055BF8` | `actor_update_sinking_death` | State 42. Reduces Y by one time step per update. Below ground height minus 100 it requests removal with reason zero. |

## Player death

Compare the [landing path](../../../src/game/actors/actor_movement_combat_and_animation.c)
and the [zone action](../../../src/game/zones/zone_triggers.c).
The entry point sets the counter to 100. Updates add frame
steps, multiplying both scales and horizontal speed by 0.95
while the counter is below 141. At the threshold the code
ORs the player bit into the out mask and tests the result.
For a nonzero result it sets state 5, clears health, opacity,
motion and collision sizes and returns.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15055C88` | `player_begin_shrinking_death` | Starts the opacity change, stops movement, sets state 41 and requests death type 9. |
| `func_15055D48` | `player_update_shrinking_death` | State 41. Scales the actor down and advances the overEdge counter toward the player-out test. |

## Other update helpers

The [scripted update](../../../src/game/actors/actor_scripted_movement.c) calls the
scale helper. The [sound array](../../../src/game/actors/actor_and_player_updates.c)
follows the sixteen strafe angles. Argument five equal to one
skips that array and selects sound 0x60D. Both paths also use
a random pitch offset.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15053750` | `actor_approach_target_scale` | Moves both horizontal and vertical scale toward their respective targets by at most scaleStep. |
| `func_15053894` | `actor_update_removal_counter` | State 3. Increments the byte at 0x7F before comparing it with 31 and requesting removal. |
| `D_8009919C` | `gExplosionSoundChoices` | Six sound numbers selected with the random remainder modulo six in explosion_play_sound. |
