# Swaying object contact in the Volcano Race

[Names and their evidence](README.md)

These US names await review.

The two readers are the [level loader](../../../src/game/placed_objects/placed_object_loading.c)
and [script commands](../../../src/game/events/event_placed_object.c). They read
[89 records](../../../src/game/data/game_data_80088C90.c).
[Update 40](../../../src/game/placed_objects/placed_object_mesh_and_sway.c) checks the player
itself. Its separate contact slot is empty.

## Placed object selection

The sound call is independent of the
[level check](../../../src/game/players/sway_pickup_and_money_effects.c).
See [the level IDs](../../../include/level_ids.h) for
W1_VOLCANO_RACE and WMP_VOLCANO_RACE. The level check
ignores the object argument.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80088C90` | `gPlacedObjectBehaviors` | The level loader and script selection code take the update function, contact function and all-actors flag from each 12-byte row. |
| `func_1511DD98` | `placed_object_play_sway_contact_sounds` | Called on the transition to mode 3. Chooses the main sound by object model, with extra choices for actor models 0x3B and 0x80. |
| `func_151D6970` | `volcano_race_create_sway_contact_effects` | The same transition passes the player and object. Only level 0x32 or 0x33 calls the burst creator with event key 255 and group 1. |

## Actor effects

Compare the two calls in
[the burst creator](../../../src/game/effects/particles/volcano_race_burst.c) with the
[sprite callback tables](../../../src/game/effects/sprite_effects.c).
Smoke copies 12 bytes after SpriteEffect. The flash copies 28.
For both, an inactive owner or a different unique ID ends the
update before the position is read.

After the eight-byte owner prefix the flash fields match the
formulas of sprite_effect_update_cutscene_flash. The
[joint 5 splash](../../../src/game/effects/twin_jets_zone_lights_and_million_display.c) passes those
five floats without the owner prefix to that callback at slot 39.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150D6730` | `actor_create_volcano_race_burst` | Creates 15 to 25 grey sprites with texture source 108 and one expanding flash with source 121. Both payloads start with the player pointer and key. |
| `func_150D6C98` | `volcano_race_burst_get_position` | Both initial positions and both sprite updates copy the actor coordinates and add 60 to Y. |
| `func_150D6CC4` | `volcano_race_smoke_update` | Sprite update 30. Checks the owner, follows it and integrates the separate offset with damped velocity. |
| `func_150D6E60` | `volcano_race_smoke_event` | Event set 8. Exchanges owners and keys on event 45. Event 0 tests both the actor pointer and key for removal. |
| `func_150D6F0C` | `volcano_race_flash_update` | Sprite update 31. Follows the owner and uses the square root of elapsed time for size and a quadratic fade for alpha. |
| `func_150D7068` | `volcano_race_flash_event` | Event set 9. Applies the same swap and removal tests to the flash. |
