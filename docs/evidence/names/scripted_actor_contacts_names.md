# Scripted actors and carried flags

[Names and their evidence](README.md)

These US names await review.

The [actor dispatch table](../../../src/game/actors/actor_and_player_updates.c)
is indexed by interaction state. Its entries include the
[scripted movement update](../../../src/game/actors/actor_scripted_movement.c)
and the [health check](../../../src/game/players/player_lift_and_actor_motion.c).
The ordinary player path also consumes the two task requests.

## State handlers

The [bank 1 records](../../../config/model-inspection.json)
identify models 168 and 169 as the green and red flags.
The [pickup test](../../../src/game/actors/actor_movement_combat_and_animation.c) restricts
them by team, and the carrier attachment uses joint 9 and
checks animations 0x1B0 and 0x1B1 for these two models.
Subtract 100 from the carrier's `carriedActor` to find the
flag slot. The flag's `carrierActor` must also be at least 100.
The handler checks its range without comparing it to the
original actor index.
Both [events](../../../src/game/animation/actor_animation_events.c) operate on the
current actor. See the [save and restore](../../../src/game/players/player_death_and_respawn.c)
around the call. The event that sets the carried script clears
the carried actor's command and stun. The drop call runs even
when the model test fails.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15052590` | `actor_update_scripted_movement` | The shared update in slots 2 and 17 handles script movement or stun, physics, carrying and cutscene motion. |
| `func_15052464` | `actor_remove_if_dead` | Slot 25. Calls actor_remove with reason one if the health byte at 0x1CA is zero. |
| `func_1504BB88` | `actor_consume_task_requests` | Handles and clears task bits 0x10 and 2. The first disables running and can start animation 0xD6. The second tests the carried actor. |
| `func_1504BAF0` | `actor_drop_carried_with_flag_script` | Always requests a drop. First requests script 3 for a carried team flag with both links in range. |

## Placed object link

In [spawn setup](../../../src/game/actors/actor_spawning_and_shots.c),
`SpawnRecord.objectLink` supplies seven low bits and moves
bit 7 into bit 15 of `Actor.objectLink` at 0x92. The next
signed halfword in the spawn record is `objectOffsetY`,
copied to actor offset 0x90. The
[object transform](../../../src/game/placed_objects/placed_object_update_and_draw.c) also
uses this offset as a vertical translation. The
[collision code](../../../src/game/levels/multiplayer_volcano_race.c) reuses it
to save a radius.

The link update skips bit 15 on the ordinary path. Bits 12
through 14 select the type and the low 12 bits select a
placed object. Type 3 writes the actor number plus 100.
Removing the actor clears the object's transform source.
The other detach path also clears the actor link. The
initial seven-bit value cannot itself encode type 3. The
type-zero helper returns zero on both branches, so its
intended lookup remains unknown.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1504AF10` | `actor_update_placed_object_link` | For link type 3, sets transformSource and copies position plus the Y offset, or removes the link on request. |
