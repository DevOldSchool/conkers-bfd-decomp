# Actor beam joints, child effects and visibility

[Names and their evidence](README.md)

These US names await review.

[The preset creator](../../../src/game/effects/beams/actor_beam_presets.c) passes the
[two vectors and byte](../../../src/game/data/game_data_800A21A0.c)
to [the actor beam constructor](../../../src/game/effects/beams/actor_beam_create.c).
The byte previously called a style selects a joint.
The next byte gets the actor index. The byte at 0x22 comes from
the camera at actor offset 0x318. Its offset 0x23D within
[Camera](../../../include/types.h) is the view index.
An owner without a camera supplies 255.

## Presets and beam motion

[The first beam update](../../../src/game/effects/beams/actor_beam_vertices_and_release.c) takes
a shot path when flag 2 is set. For path type zero it projects
2000 units along the direction and clears the hit indication
used by the surface, end sprite and light. The beam, starting
sprite and flare still have a segment. A missed collision ray
on the other path hides the whole beam.

The [beam tables](../../../src/game/effects/quad_and_beam_effects.c) select two
vertex builders. For the main strip, the float at 0x58 starts
at -32768 and is wrapped into signed halfword range. It sets S
at the first endpoint. The other endpoint adds length times
a rate modulated by the phase at 0x50.

| Was | Name | Evidence |
| --- | --- | --- |
| `gBeamPresetStyles` | `gBeamPresetJoints` | The preset creator passes the byte with the two position vectors. Update 21 reads it back at payload offset 0x20 and indexes jointMatrices. |
| `func_15101378` | `actor_beam_update_endpoints` | Checks the actor and key. Transforms the start by its joint, obtains an endpoint from a ray or the shot path, then positions and enables the children. |
| `func_151019C4` | `actor_beam_build_vertices` | Beam vertex callback 18. Builds a strip facing the camera, limiting the drawn length to 3508. |
| `func_15101F50` | `actor_beam_surface_build_vertices` | Beam vertex callback 19. Builds an aligned quad at the hit using two normalized directions from the saved triangle. |
| `func_151022AC` | `actor_beam_animate` | Beam second update 31. Interpolates width and alpha, scrolls the texture and changes the sizes and brightness of child effects. |
| `func_151025F4` | `actor_beam_start_sprite_pulse` | Sprite update 11. Produces two sine waves whose outputs are multiplied by the beam width for the starting sprite. |

## Visibility

Compare the two [sprite draw tests](../../../src/game/effects/sprite_effects.c)
with [flare visibility](../../../src/game/effects/beams/flare_beams.c).
The first-person check reads the extension at actor offset 0x31C
and the byte at 0x197. A missing owner also hides the effect in
the matching view.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1510281C` | `actor_beam_start_sprite_visible` | Sprite draw test 0. Reads the parent at 0xD0 and the enable bit at 0xD4. Suppresses the owner's first-person view. |
| `func_15102884` | `actor_beam_end_sprite_visible` | Sprite draw test 1. Reads bit zero of the byte after the parent pointer. |
| `func_151028AC` | `actor_beam_flare_visible` | Flare visibility slot 0. Same view test as the starting sprite, with the parent at 0x170 and the enable bit at 0x174. |

## Lifetime

The beam's five pointers are in the same order at creation,
update and release. The surface beam and starting sprite keep
the parent at offsets 0x14 and 0x28 of their respective payloads.
The [light](../../../src/game/effects/light.c), flare and ending
sprite keep it at offset zero.

The flare uses beam set 3 and its own release set 1. The
constructor passes 0x68 bytes from a 0x5C-byte local prefix
to flare_beam_effect_create. The link at 0x170 is written
afterward. The declarations and copy size are unchanged.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15101090` | `actor_beam_free_later` | Callback set 1. Stops a nonzero sound and destroys each present child before queueing the beam. |
| `func_15101148` | `actor_beam_free` | Callback set 1. Frees the five child slots and beam immediately. No sound stop in this path. |
| `func_151011E8` | `actor_beam_surface_free_later` | Clears the parent's surface pointer at 0x28. Beam set 2 uses this for deferred release. |
| `func_15101210` | `actor_beam_surface_free` | Clears the parent's surface pointer at 0x28. Beam set 2 uses this for immediate release. |
| `func_15101238` | `actor_beam_light_free_later` | Clears the parent's light pointer at 0x2C. Light set 7 uses this for deferred release. |
| `func_15101260` | `actor_beam_light_free` | Clears the parent's light pointer at 0x2C. Light set 7 uses this for immediate release. |
| `func_15101288` | `actor_beam_start_sprite_free_later` | Clears the parent's startSprite pointer at 0x24. Sprite set 1 uses this for deferred release. |
| `func_151012B0` | `actor_beam_start_sprite_free` | Clears the parent's startSprite pointer at 0x24. Sprite set 1 uses this for immediate release. |
| `func_151012D8` | `actor_beam_flare_free_later` | Clears the parent's flare pointer at 0x30. Flare set 1 uses this for deferred release. |
| `func_15101300` | `actor_beam_flare_free` | Clears the parent's flare pointer at 0x30. Flare set 1 uses this for immediate release. |
| `func_15101328` | `actor_beam_end_sprite_free_later` | Clears the parent's endSprite pointer at 0x34. Sprite set 5 uses this for deferred release. |
| `func_15101350` | `actor_beam_end_sprite_free` | Clears the parent's endSprite pointer at 0x34. Sprite set 5 uses this for immediate release. |
