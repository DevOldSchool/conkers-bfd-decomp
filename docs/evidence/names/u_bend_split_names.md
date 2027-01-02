# U Bend split and spray motion

[Names and their evidence](README.md)

These US names await review.

[U Bend](../../../src/game/levels/u_bend_and_split_spray.c) checks the contact bit for
player zero while the death stage is zero. Three objects use this
split. The fourth, FB, bursts the actor into parts and calls
player_die with reason 6 instead.

The [split](../../../src/game/effects/actors/actor_impact_effects.c) copies the model ID,
position, orientation, scales and animation. The six bytes copied
from 0x68 cover the texture indices and both pairs of blink
control and code bytes in [Actor](../../../include/types.h).
The word at 0xF8 corresponds to noShoveFlags.

## Two actors

Both halves get [state 40](../../../src/game/actors/actor_and_player_updates.c).
The [movement callback](../../../src/game/levels/split_half_and_raptor_nest.c) reads
0xBC and 0x148 as pitch and roll increments. They decay by factors
of 0.99 and 0.95, while horizontal speed decays by 0.97.
These meanings are local to this state. The original actor starts
with speed -3 and a negative pitch increment. The other starts
with speed 10 and a positive pitch increment.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15194AB4` | `actor_hide_upper_body` | Hides joints 1 through 15. The upper body burst calls it after spawning fragments. For models 0x75 and 0x80 it also attaches sets 0x73 and 0x72 respectively. |
| `func_151951E0` | `player_split_in_two` | Called on U Bend contact with objects FA, F9 or F8. It kills the player with reason 5, leaves the lower half on the player and gives a second actor the upper half and a copy of the animation. |
| `func_150D13A0` | `actor_update_split_half` | Actor state 40, assigned to both halves. Adds the two steps to pitch and roll, damps both and horizontal speed, then calls actor_move. |

## Two opposing sprays

[blood_spray_create](../../../src/game/effects/blood.c) copies
the 0x3C-byte packet to [BloodSprayEffect](../../../include/game_effects.h)
at 0x18. The first byte is the unique actor key from 0x3B.
Cycle slot 6 selects the low random power callback. Shape slot 7
advances each endpoint by velocity times sample age and multiplies
the vector between them by that power for liquid_mist_create.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150D10E4` | `blood_spray_create_for_split_half` | Sends both actors to joint 0. The second endpoint is 30 units above the first for the original actor and 30 below for the second one. |
