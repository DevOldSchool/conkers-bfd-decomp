# Actor height control and carried movement

[Names and their evidence](README.md)

These US names await review.

The [actor dispatch](../../../src/game/actors/actor_and_player_updates.c) calls these [updates](../../../src/game/actors/actor_special_movement.c) by interaction_state. The names describe behavior shared by a state and leave the character or level open.

## Height and movement

In state 7 the signed heading difference sets a roll correction clamped to six degrees in either direction. State 9 can align with the next path point or track an actor's height. State 16 checks horizontal distance and submersion before changing extra velocity.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150B12FC` | `actor_update_banked_path` | State 7 keeps the path height and smooths the change in move angle into roll before physics. |
| `func_150B1484` | `actor_update_scripted_flight` | State 9 controls height from spawn, path and target positions. Movement mode 14 sets vertical speed from time to the scripted target. |
| `func_150B10F0` | `actor_update_water_pull` | State 16 pulls actor zero at an offset from the direction of the center while in water and lowers it near the center. |

## Carried object and carrier

State 11 searches for interaction state 10, places it 170 units below itself during the swing and writes its own actor index plus 100 into the linked actor. State 10 uses the biased stun lookup during its pitch test. Slot 37 of the [texture table](../../../src/game/effects/effect_dispatch_and_lifetime.c) selects the vertical drop.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150B19E0` | `actor_update_dripping_pickup` | State 10 tests for pickup, updates carried position, changes pitch and can emit a falling drop while carried. |
| `func_150B17DC` | `actor_update_swinging_carrier` | State 11 finds the state 10 actor, sets its pitch and position below the carrier and advances its facing angle. |
| `D_800B86A4` | `gCarrierStunnedById` | The base plus carrierActor times 0x32C lands on the carrier's stunned byte for IDs encoded as slot plus 100. |
| `D_8008CAE0` | `gEffectTextureSource37` | This is gEffectTextureSources plus 37 pointers. State 10 passes the pointed-to descriptor to moving_effect_create. |
