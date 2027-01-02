# Effect event keys

[Names and their evidence](README.md)

These US names await review.

The US [allocator](../../../src/game/effects/effect_dispatch_and_lifetime.c) names its view
of the first fields `EffectAllocation`. In `effect_create` the load
at 0x15167ABC takes the low byte of the fifth argument. The store at
0x15167AC0 writes it to offset 0x0C, just past `EffectLink`, after
linking the object. The allocation size and alignment are separate
arguments.

The name `eventKey` follows the test in `effect_destroy_by_key`.
For events 0x0F and 0x10 the loads at 0x151696B4 and 0x151696B8
compare `EffectEvent.subject.key` with that byte. Only a match calls
`effect_destroy`. Several views already use this name, including
`SweepEffect` and `ModelEffect`.

The following [effect types](../../../include/game_effects.h) keep
the same byte after the link. Each listed constructor reaches
`effect_create`. Some always pass 0xFF. The name describes how the
byte is initialized and carried forward. Which events reach an
object depends on its callbacks.

| Field at 0x0C | Source |
| --- | --- |
| `TimedEffect.eventKey` | [timer_callback_object_create](../../../src/game/effects/timed_effects.c) chooses 0x23 or 0x5F. [flamethrower_timer_create_trail](../../../src/game/effects/characterflamethrower.c) passes the byte and the group to the trail constructor. |
| `TrailEffect.eventKey` | [trail_effect_create](../../../src/game/effects/trails/trail_effects.c) passes its event key after sizing the point list. |
| `QuadEffect.eventKey`, `BeamEffect.eventKey` | [quad_effect_create and beam_effect_create_with_colors](../../../src/game/effects/quad_and_beam_effects.c) both pass the key in argument five. |
| `LightEffect.eventKey` | [light_effect_create_with_light](../../../src/game/effects/light.c) supplies the key for type 0x35. |
| `SpriteEffect.eventKey` | [sprite_effect_create_with_ground](../../../src/game/effects/sprite_effects.c) passes the key with the sprite type. |
| `ActorStateEffect.eventKey` | [actor_state_effect_create](../../../src/game/effects/actor_state_effect_create.c) passes 0xFF for type 0x2E. Its splash callbacks pass the byte on. |
| `MeshEffect.eventKey` | [mesh_effect_create](../../../src/game/effects/mesh_effects.c) allocates the mesh and its buffers with one call. |
| `AttachedEffect.eventKey` | [attached_effect_create](../../../src/game/effects/actor_start_effects.c) uses 0xFF for type 0x24. |
| `UpdatedEffect.eventKey` | [effect_control_active](../../../src/game/effects/actor_start_effects.c) uses the shared prefix of types 0x21, 0x2E, 0x30, 0x32 and 0x46. The joint emitter, actor state, rope rider, actor velocity and tether line constructors all use the allocator. |
| `BloodDripEffect.eventKey`, `BloodTrailEffect.eventKey` | [blood_drip_create and blood_trail_create](../../../src/game/effects/blood.c) take the key after the payload size. The drip and trail callbacks forward it. |
| `ListedParticleEffect.eventKey`, `ParticleListEffect.eventKey` | [listed_particle_create and particle_list_create](../../../src/game/effects/particle_lists.c) pass the key for types 0x3D and 0x3E. |
| `DripSpriteEffect.eventKey` | [upright_sprite_create](../../../src/game/effects/effect_dispatch_and_lifetime.c) supplies the fifth argument for type 0x0E. The drip update passes the byte on to the ripple. |
| `TextBoxEffect.eventKey` | [text_box_create](../../../src/game/ui/text_box_creation.c) passes the key for type 0x51. The type lives in [game_objects.h](../../../include/game_objects.h). |
| `TripleStripEffect.eventKey` | [triple_strip_create](../../../src/game/effects/triple_strips.c) allocates type 0x0D with the key. This view is local to the constructor's unit. |

The allocator's own member was `field_C`. Each other member above
was `unk_0C`. `FlatQuadEffect` keeps its old field name because its
creator is unknown.
