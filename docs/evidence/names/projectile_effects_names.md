# Thrown objects, projectile impacts and explosion debris

[Names and their evidence](README.md)

These US names await review.

The [actor state table](../../../src/game/actors/actor_and_player_updates.c) uses
entry 4 for [thrown objects](../../../src/game/actors/actor_death_and_projectiles.c).
[Their constructor](../../../src/game/animation/actor_animation_events.c) writes the
mode to +0x278 and the initial delay to +0x282. It also invokes
several entries in the separate projectile effect table.
These effect indices do not identify the actor state.

## Thrown objects and the effect table

[The dispatcher](../../../src/game/weapons/projectile_effect_dispatch.c) copies two positions
before calling any valid slot. The second comes from shared globals
recorded by the thrown object update. A direct call from a shot
does not establish that both positions belong to the same actor.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150538CC` | `thrown_object_update` | Actor state 4 reads the throw mode, hit mode and gravity delay set in thrown_object_create. Handles motion, contacts and removal. |
| `D_800CC254` | `gThrownPreGroundX` | X recorded after movement and before actor_update_ground. |
| `D_800CC258` | `gThrownPreGroundY` | The Y component saved at the same point. |
| `D_800CC25C` | `gThrownPreGroundZ` | The Z component saved at the same point. |
| `D_800CC260` | `gThrownHitMask` | A nonzero actor_test_attack result saved by the thrown object update. The hit effect walks it one bit per actor. |
| `func_1506AC8C` | `actor_dispatch_projectile_effect` | Checks the index against 15, copies the actor's old position and saved pre-ground coordinates, then calls the effect with the actor and payload. |
| `D_80086110` | `gProjectileEffectCallbacks` | Fifteen slots used for creation, contact and removal. Slots 2 and 3 also handle two branches of shot_apply_hit. |
| `D_800D1560` | `gProjectileEffectStart` | Copy of the dispatch actor's old X, Y and Z coordinates. |
| `D_800D1570` | `gProjectileEffectEnd` | Copy of the three saved coordinates. The two surface callbacks subtract the start to get a ray direction. |

## The fifteen callbacks

The [first ten](../../../src/game/weapons/projectile_effect_callbacks.c) and
[last five](../../../src/game/weapons/projectile_effect_dispatch.c) handlers share one table.
The two missile handlers use a position at +4 and a final index
at +0x10. The [actor release path](../../../src/game/effects/cutscene_sprays_and_projectile_effects.c)
populates that index from parentIndexPlusOne. The animation pair
in slot 9 can be checked against the
[flamethrower timer](../../../src/game/effects/characterflamethrower.c).

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1506A5F0` | `projectile_emit_debris` | Slot 0 sends three fragments at the actor position through velocity mode 1. |
| `func_1506A6FC` | `projectile_start_drip` | Slot 1 creates a drip effect with the actor and its unique ID. |
| `func_1506A724` | `projectile_explode_on_surface` | Slot 2 passes the two positions to the explosion that raycasts for a surface. |
| `func_1506A760` | `projectile_explode_at_midpoint` | Slot 3 chooses the explosion centered halfway between the two positions. |
| `func_1506A79C` | `projectile_impact_model_34` | Slot 4 passes the actor position and the difference of the two saved positions to impact kind 0, model 0x34. |
| `func_1506A83C` | `projectile_start_lit_trail` | Slot 5 requests a trail with a light and an optional blood trail emitter. |
| `func_1506A864` | `projectile_create_light` | Slot 6 creates a light 50 units above the actor, with update 15, callback set 5 and a 300 tick timer. |
| `func_1506A968` | `projectile_impact_model_4d` | Slot 7 uses the same displacement as slot 4 but requests impact kind 1, model 0x4D. |
| `func_1506AA08` | `projectile_start_sprite_and_trail` | Slot 8 starts a sprite using texture source 41 and a trail using the three slot 11 callbacks. |
| `func_1506AA48` | `projectile_start_flamethrower_timer` | Slot 9 saves the owner and two animations. The timed effect uses tick 35 and expiry 7 to start the flamethrower. |
| `func_1506AAE0` | `projectile_emit_actor_hits` | Slot 10 passes each actor selected by the hit mask and the two saved positions to actor_create_hit_effects. |
| `func_1506AB7C` | `projectile_explode_missile_1` | Slot 11 unpacks the owner, position and index for missile_explode with kind 1. |
| `func_1506AC0C` | `projectile_start_linked_sprite_trail` | Slot 12 supplies the actor and key to the trail that keeps a sprite at its sampled point. |
| `func_1506AC58` | `projectile_start_actor_trail` | Slot 13 calls the actor or sprite trail constructor with only the actor, in mode 2. |
| `func_1506ABC4` | `projectile_explode_missile_2` | Slot 14 unpacks the same payload for missile_explode with kind 2. |

## Contact effects

[Shot handling](../../../src/game/actors/actor_spawning_and_shots.c) passes a triangle
directly to [the impact path](../../../src/game/weapons/gunfire_and_explosion_effects.c).
Slots 4 and 7 request a fresh cast. Model selection for kinds
0 through 5 yields 0x34, 0x4D, 0x57, 0x58, 0x0C and zero.
The code skips the model when its index is zero or more than two views are active. The
[segment explosion](../../../src/game/weapons/vehicle_and_projectile_effects.c) shares
the same placed object bit test for the scorch mark.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151D3480` | `shot_create_surface_impact` | Takes a surface or obtains one by casting along the supplied direction. Selects a model by impact kind and creates a bullet hole only on an eligible surface. |
| `func_151D3D50` | `shot_impact_model_swing` | Model update 12. Oscillates the Y rotation about the stored angle until a local timer runs out. |
| `func_15145C90` | `placed_object_allows_surface_mark` | The surface callers accept a negative index or a placed object with bit 0x80 in viewMask. |
| `func_151BB61C` | `explosion_create_along_segment` | Starts effects at the first point and casts along the segment direction for a scorch mark, smoke and particles. |
| `func_151BBA9C` | `explosion_create_at_segment_center` | Uses the midpoint for the fireball, shake, rumble, sound and light. Checks the actor ground for a scorch mark. |
| `func_151BBEE4` | `explosion_create_orange_light` | Both paths start a light at the supplied position with RGB 255, 97, 54 and timer 5 to 20. |
| `func_151BBFBC` | `explosion_create_large_scorch` | Calls scorch_mark_create with a scale from 75 to 150 and a lifetime of 299 through 503. |
| `func_151D5648` | `cutscene_create_explosion_flash` | At the scene track position starts sparks, a light and a short expanding model. |

## Debris and attached trails

[The death effect](../../../src/game/effects/actors/actor_debris_explosion.c) and the slot
0 request share the [fragment emitter](../../../src/game/effects/particles/explosion_debris.c).
At +0x18 the first angle rotates in the XZ plane. The angle at
+0x1C sets elevation with a negative sine on Y. Mode 0 samples
horizontal and vertical speed independently. Mode 1 uses radial
speed, mode 2 copies the supplied vector and mode 3 scales it.

The extra block starts at model +0x170. The landing threshold is
a vertical velocity of -18. A larger value stops the fragment and
caps the remaining timer at 32. Equality still bounces. The last
two halfwords supply the lifetime base and range for
[the optional flames](../../../src/game/effects/fire/flame_lava_and_rising_beams.c).
The trail pointer at +4 of the extra block can also be cleared
before impact or at [expiry](../../../src/game/effects/trails/trail_sparks_and_debris_expiry.c).

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151A6C90` | `actor_create_debris_explosion` | Death cases 0x4F and 0x83 launch six to nine fragments, shake the view and start the light, sparks, expanding model and rumble. |
| `func_151A6F00` | `explosion_emit_debris` | Throws models of index 0x1B with four velocity modes. Gives each model a trail that follows its position fields. |
| `func_151A73EC` | `explosion_debris_update_trail` | Secondary model update 5 destroys the linked trail below 32 timer ticks. |
| `func_151A743C` | `explosion_debris_hit_ground` | Ground callback 4 removes the trail on contact. Settles and optionally emits flames for a light landing, otherwise damps the bounce and spin. |
| `func_151A7908` | `explosion_debris_expire` | Model expiry 1 destroys any remaining trail and clears its pointer. |
| `func_150E0348` | `projectile_create_drip` | Attaches blood_drip_create to the actor with no joint offset, a timer of 300 and emitter 11. |
| `func_151BC104` | `projectile_create_lit_trail` | Creates a trail and light for the owner. Adds blood trail emitter 4 below three views and five players including bots. |
| `func_151B6320` | `projectile_create_actor_trail` | Starts a ten point trail at the actor with its unique ID and callback set 13. |
| `func_151B7144` | `projectile_create_sprite` | Initializes a sprite with source 41 at the same actor coordinates. |
| `func_151B7328` | `trail_create_with_linked_sprite` | Copies caller data behind a trail state, samples an initial position by selector and creates a linked sprite. |
| `func_151CEAAC` | `trail_create_from_actor_or_sprite` | Creates a 25 point trail with the actor pointer and key, the optional sprite pointer and mode 0 or 2. |
| `func_151CEC10` | `trail_get_actor_or_sprite_position` | Takes the sprite position when present and otherwise reads the actor's world coordinates. |
