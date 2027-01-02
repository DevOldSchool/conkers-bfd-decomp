# Ground sprite emitter and slot recycling

[Names and their evidence](README.md)

These US names await review.

[Effect type 0x25](../../../src/game/effects/effect_dispatch_and_lifetime.c) is created by
[actor_start_effect_type_25](../../../src/game/effects/actor_start_effects.c). The
[emitter](../../../src/game/effects/ground/ground_sprite_emitter.c) copies a 0x1C-byte packet into
offset 0x18 of a 0x48-byte header. Eight-byte slots follow it. Both lists
use signed indices and end at -1.

The actor path uses ground Y. Flag 2 selects a supplied point with 65
subtracted from Y. Flag 4 restricts emission by animation and the speed
check also reads the actor. Flag 1 enables the timer. These names describe
the placement and lifetime of the sprites without assigning a particular
material to texture 0x6C.

The event key at 0x0C comes from effect_create. The emitter passes it
to sprite_effect_create_with_ground with a four-byte parent payload.

## Emitter and ownership

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150C0AC0` | `ground_sprite_emitter_create` | Creates type 0x25 with room for the requested number of slots. The active list starts empty and the free list contains every slot. |
| `func_150C0C38` | `ground_sprite_emitter_update` | Moves existing sprites to the source. Movement and speed gate new texture 0x6C sprites with random horizontal offsets. A successful creation moves the free head to the active head. |
| `func_150C09B0` | `ground_sprite_emitter_event` | Forwards the event with the owner and unique ID fields at offsets 0x20 and 0x24 to effect_follow_owner_event. |
| `func_150C1198` | `ground_sprite_emitter_recycle_slot` | Expiry callback 0 in gSpriteEffectExpiredCallbacks. The word following the sprite points back to the emitter. The callback unlinks the matching active slot and pushes it onto the free list. |

## Teardown

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150C0A48` | `ground_sprite_emitter_destroy_sprites` | Walks only the active slots and calls effect_destroy on each stored sprite. |
| `func_150C09F0` | `ground_sprite_emitter_free_later` | Destroys active sprites before effect_free_later queues the parent for release. |
| `func_150C0A1C` | `ground_sprite_emitter_free` | Destroys active sprites before freeing the parent immediately. |
