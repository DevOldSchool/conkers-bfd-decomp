# Trails sampled from actors and moving models

[Names and their evidence](README.md)

These US names await review.

The [projectile effect table](../../../src/game/weapons/projectile_effect_dispatch.c)
reaches two [different trails](../../../src/game/effects/trails/projectile_and_linked_trails.c).
Slot 8 launches the sprite and the actor trail separately. Slot 12
uses a trail that creates its own sprite and updates its position.
The [trail dispatcher](../../../src/game/effects/trails/trail_effects.c)
distinguishes the three update slots from the draw and event slots.

## The actor trail

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151B6420` | `projectile_trail_age` | Primary trail update 11 steps the countdown backward through the ring, advances the tail and recomputes intensity relative to the oldest point. |
| `func_151B65D4` | `projectile_trail_sample` | Secondary update 11 follows the actor while its key matches and speed is at least 15. Accumulates distance and interpolates new points. |
| `func_151B6928` | `projectile_trail_draw` | Trail draw 11 reads these points and source 31 to generate a strip facing the camera. |
| `func_151B70B4` | `projectile_trail_event` | Event set 13 clears secondary update on owner removal. Event 0x2D swaps the saved actor and key. |

## The sprite link

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008FB90` | `gLinkedTrailPositionCallbacks` | The first sampler reads an actor, the second a moving model. Called on creation and before each insertion. |
| `D_8008FB98` | `gLinkedTrailEventCallbacks` | The same selector chooses an actor event handler or a null entry for the model path. |
| `D_800AA460` | `gLinkedTrailSpriteTextures` | The linked sprite uses a random source index from 96 through 99. |
| `func_151B7678` | `linked_trail_get_actor_position` | Checks interaction state and unique ID before copying world coordinates. |
| `func_151B76CC` | `linked_trail_get_model_position` | Builds a scaled rotation matrix with the model position as translation, then transforms a local point. |
| `func_151B77F4` | `linked_trail_sample` | Trail secondary update 14 samples a position, moves the sprite with it and stores the distance from the previous point. |
| `func_151B7998` | `linked_trail_trim` | Third update 2 limits the strip length and interpolates a partial segment at the tail. Sets the per-point alpha from distance. |
| `func_151B7C38` | `linked_trail_draw` | Draw 14 renders quads from the live points using texture source 120 and per-point alpha. |
| `func_151B82CC` | `linked_trail_event` | Event set 16 dispatches by the selector in the trail state. |
| `func_151B8318` | `linked_trail_actor_event` | For selector 0, destroys the trail if event 0 names its actor or key. |
| `D_8009087C` | `gLinkedTrailTextureIds` | Source 120 has one 256 by 1 frame with ID 0xB39. |

## Scene command 0x1A

[Scene playback](../../../src/game/cutscenes/cutscene_events.c) takes the start
from the path and the destination from the track state, adding
the track height to Y. In mode 1 the [launch](../../../src/game/effects/windmill_and_cutscene_effects.c)
normalizes this vector and gives the model a 300 tick timer.
The packet appended to the model holds the trail pointer, while
the data copied into the trail points back to the model.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150B0094` | `cutscene_launch_model_with_trail` | A nonzero direction creates model 0xD2 with speed 80 and free callback set 7. Stores its selector 1 trail after the model. |
| `func_150B02C0` | `cutscene_model_release_trail` | Destroys the trail pointed to by the first word after the model when present. |
| `func_150B02F0` | `cutscene_model_with_trail_free_later` | Runs the release helper and model_effect_free_later for callback set 7. |
| `func_150B031C` | `cutscene_model_with_trail_free` | Runs the same release helper and model_effect_free. |

## Releasing the sprite

The [free callbacks](../../../src/game/effects/trails/linked_trail_release.c)
read the sprite pointer at offset zero. The other end of this
link uses the model release path above only for selector 1.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151B8370` | `linked_trail_release_sprite` | Loads the first word of the trail payload and destroys the linked sprite if set. |
| `func_151B83A0` | `linked_trail_free_later` | Releases the sprite before trail_effect_free_later for set 16. |
| `func_151B83CC` | `linked_trail_free` | Releases the sprite before trail_effect_free for the same set. |

## The projectile with a light

[projectile_create_lit_trail](../../../src/game/weapons/vehicle_and_projectile_effects.c)
passes a 0x1C-byte [TrailEffectParams](../../../include/game_effects.h)
to [trail_effect_create](../../../src/game/effects/trails/trail_effects.c),
which copies the header and allocates 40 points of 0x14 bytes each.
The caller copies 0x24 bytes of `LitProjectileTrailInit` into a
separate 0x28-byte payload.
[The callbacks](../../../src/game/weapons/projectile_trails_and_twin_jets.c) use the same
actor, key, position and four floats in that order. Here and in
the ten point version, one accumulator controls insertion and
another controls the first texture coordinate. Only the latter
wraps in the point record.

The same function requests an optional [blood trail](../../../src/game/effects/blood.c)
with emitter 4, callback set 1 and update 0. The
[light](../../../src/game/effects/light.c) follows the three
coordinate pointers with update 14 and event set 31.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151BC64C` | `lit_projectile_trail_age` | Primary update 10 subtracts the tick count from point lifetimes. Caps alpha by the remaining life, moves the tail and copies its position for lighting. |
| `func_151BC794` | `lit_projectile_trail_sample` | Secondary update 10 checks the actor and key, steps toward its position and writes points with twelve ticks of life. |
| `func_151BCA90` | `lit_projectile_trail_draw` | Draw 10 uses source 31 and the texture coordinate and alpha of each point for a camera facing strip. |
| `func_151BD21C` | `lit_projectile_trail_event` | Event set 12 stops sampling for a matching actor or key on event zero and handles the two directions of actor exchange on event 0x2D. |
| `func_151BC5A4` | `blood_trail_owner_event` | The blood trail event handler calls this for set 1. It destroys on owner removal and updates both the actor and its key on exchange. |

## The wavy ribbon

The [creator](../../../src/game/effects/beams/beam_height_and_trail_creation.c) picks a length from
400 to 800 and a starting phase over one turn. Each point is
0x28 bytes. The [sampler](../../../src/game/effects/trails/ribbon_trail_sample.c)
writes distance at 0xC, clears 0x14, and stores a scaled offset and
unit normal at 0x18 and 0x20. The
[third update](../../../src/game/effects/trails/ribbon_trail_wave.c) writes the signed
displacement at 0x14. The [draw routine](../../../src/game/effects/ground/joint_strands_and_ground_tracks.c)
reads it back. In all three views of the ring, 0x2D is the oldest
point and 0x2E is the next free slot.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151CEC54` | `ribbon_trail_sample` | Secondary update 15 checks the actor key, samples the actor or sprite and computes a horizontal normal. Flag 2 adjusts the preceding normal from adjacent segments. |
| `func_151CF120` | `ribbon_trail_trim_and_wave` | Third update 3 clips the strip to the length in its payload, then computes a sine displacement at each point and advances the phase. |
| `func_151CF380` | `ribbon_trail_draw` | Draw 15 combines that displacement along the normal with the two opposite edge offsets and emits pairs of triangles. |
| `func_151CF844` | `ribbon_trail_event` | Set 17 forwards events to effect_follow_owner_event when the stored actor is present. |
