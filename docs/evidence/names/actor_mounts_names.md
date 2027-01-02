# Rider input, aiming and flight updates

[Names and their evidence](README.md)

These US names await review.

[Actor dispatch](../../../src/game/actors/actor_and_player_updates.c) calls one of 43 callbacks by interaction_state. The names identify what each callback does. The [spawn loader](../../../src/game/levels/spawn_data.c) can override a record's initial state, including state 21 for two player appearances.

## Mounts

[State 31](../../../src/game/actors/rideable_actor.c) distinguishes kind 0x21 from the other column. In US level spawn data, the bull paddock uses 0x21 and the dinosaur arena uses 0x53. [State 36](../../../src/game/actors/actor_aim_mount.c) uses a different pair of scripts for kind 0x23. Its view angles at extension offsets 0x16C and 0x170 match ActorExtension. The rideable's flag at 0x1AC is onFire and guards actor_burn_touching_players.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150CE740` | `actor_update_rideable` | State 31 selects rider or multiplayer controls, steers, banks and launches or catches its owner. |
| `D_800A0810` | `gRideActionScripts` | Jump and run button tests select the first two scripts. Multiplayer adds two to the index and kind 0x21 adds four. |
| `D_800A0818` | `gRideMountSettings` | Two columns select the launch script, catch script and parent joint passed to the owner transitions. The final row is unused here. |
| `D_800BE648` | `gRiderButtonsPressed` | The carried actor code indexes this biased halfword base. Codes 100 through 103 read gControllerPressed for pads zero through three. |
| `func_150BDB70` | `actor_update_aim_mount` | State 36 launches a touching player, catches the owner and copies the mounted player's first-person aim. |

## Flight and pushing

[Flight](../../../src/game/actors/flying_carrier.c) and [push response](../../../src/game/actors/actor_pushed_movement.c) take different inputs. [player_update](../../../src/game/players/player_movement_and_slopes.c) sets the pushed actor's byte at 0x87 and uses the stored X and Z movement at offsets 0xBC and 0x148. Other states reuse these fields.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150F34F4` | `actor_update_flying_carrier` | State 21 steers in pitch and yaw from the controller, sets vertical speed, and picks up or releases another actor. |
| `func_150F34A0` | `actor_flight_animation_speed` | State 21 passes pitch and uses the return value for animation speed. Below -5 the speed rises by 0.01 per degree. |
| `func_150E0BE0` | `actor_update_pushed_movement` | State 26 consumes the push flag from player_update, turns and saves displacement for the next push. |
| `D_800CC346` | `gFirstActorMoveAngle` | Actor zero plus 0x76. State 26 reads this halfword as the turn target. |

## Empty updates

The empty functions in [actor_death_and_projectiles.c](../../../src/game/actors/actor_death_and_projectiles.c) and [player_lift_and_actor_motion.c](../../../src/game/players/player_lift_and_actor_motion.c) are distinct table entries. The names say nothing about whether a level reaches either slot.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150548D8` | `actor_state_5_noop` | Slot 5 receives an actor and returns without updating it. |
| `func_15052458` | `actor_state_6_noop` | Slot 6 has its own empty update entry. |
