# Dino Arena particles and actor target rings

[Names and their evidence](README.md)

These US names await review.

These are two examples of the [beam dispatcher](../../../src/game/effects/quad_and_beam_effects.c)
reaching both an update and a vertex callback. The two effects
use the same header but different payloads.

## Dino Arena

[Dino Arena setup](../../../src/game/levels/level_init_dino_arena.c) starts
two timers. Only the second has tick 23 and the eight byte
payload. The [texture speed setter](../../../src/game/levels/dino_arena_texture_swings.c)
shares its input with the rate setter. The
[emission tick](../../../src/game/effects/beams/fading_beam_and_arena_particles.c) subtracts 1
for each attempt, including a rejection by the view test.
Its angle test uses a direct absolute difference after wrapping
the view yaw, without a second wrap of the difference.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80088870` | `gDinoArenaParticleTimer` | Reset at level setup and assigned by level_w1_dino_arena_init. Its eight payload bytes hold the pending emission amount and the rate. |
| `func_150CDB6C` | `dino_arena_set_particle_rate` | texture_swings_set_target calls this alongside the speed changes. Inputs from 0 through 255 write the second float divided by 255. |
| `func_150CD7F8` | `dino_arena_emit_particles` | Timer tick 23 accumulates the rate times 0.08 times the frame step. Each whole unit above the threshold tries a polar position and may emit a burst. |
| `D_80088874` | `gDinoArenaParticleAngles` | Five base angles in radians. The tick adds a random fraction of 0.6 and checks the difference from the adjusted view yaw. |

## Drifting beams

[fading_beam_emit](../../../src/game/effects/particle_spread_and_emission.c) randomizes
velocity, life, gravity, width and height. At [creation](../../../src/game/effects/beams/fading_beam_and_arena_particles.c)
the two update indices are 19 and 30. Both tables point at the
same routine, and the regular beam update checks both slots.
The motion payload starts at 0x110. The float at 0x114 used
by the vertex code is the Y velocity, also written by the
update. The phase and the three angles are separate fields.
The [vector helper](../../../src/game/effects/ground_effects_and_render_helpers.c) takes
yaw first, then pitch, then distance. Thus the random value
times 360 is the yaw. The value that starts at zero and grows
on descent is the distance, and the phase controls pitch.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008AC60` | `gFadingBeamColorCallbacks` | One entry pointing to particle_color_from_palette. Color index -1 instead supplies opaque white. |
| `D_800A5FE0` | `gFadingBeamPalette` | Five RGB triples selected by a random value modulo five. The callback separately selects alpha from 155 to 255. |
| `func_150CCEB0` | `fading_beam_create` | Copies the velocity, drag, gravity and minimum Y velocity. Selects both movement slots and stores 0x40 bytes after the beam. |
| `func_150CD17C` | `fading_beam_update` | Moves the beam, applies gravity and drag and limits downward velocity. While descending it adds a swaying offset. Called in both update slots. |
| `func_150CD59C` | `fading_beam_build_vertices` | Vertex callback 17 rotates the four corners. Adds the offset only when the float at 0x114 is negative. |
| `D_80090974` | `gFadingBeamTextureIds` | Source 87 points at the single ID 0x617 for a 16 by 16 image. Zone effects also use it. |

## Actor target rings

The [timer](../../../src/game/effects/timed_effects.c) uses tick 92 and
event 68. [The tick](../../../src/game/levels/haunted_house_and_target_rings.c) starts
a count of three on a change to a nonzero target index. It
computes the two perpendicular vectors at emission time. The
beam continues to track the origin while using these saved
axes.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A1950` | `gTargetRingOrigin` | Joint 15 transforms the first point on creation and on every update. |
| `D_800A195C` | `gTargetRingDirectionPoint` | Subtracting the transformed origin from this second point gives the input to vector_get_perpendiculars. |
| `func_150F31D4` | `target_ring_beam_event` | Set 12 maps to event 10, which forwards the actor and key at the start of the payload. |
| `func_150F3214` | `target_ring_beam_update` | Update 38 checks the actor and key. Sets both dimensions from the square root of age, reduces alpha quadratically, then advances age. |
| `func_150F337C` | `target_ring_beam_vertices` | Vertex callback 37 passes the two perpendiculars at 0x12C and 0x138 as the width and height axes. |
| `D_80090A24` | `gTargetRingTextureIds` | Texture source 121 uses the single ID 0xDD0 for the rings. The same source also appears in sprite effects. |
