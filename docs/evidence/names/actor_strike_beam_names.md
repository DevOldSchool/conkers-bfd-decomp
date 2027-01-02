# Actor strike beam

[Names and their evidence](README.md)

These US names await review.

[Action 42](../../../src/game/events/event_effect.c) resolves a spawn index
from the low twelve bits and passes the actor to
[the beam initializer](../../../src/game/effects/beams/sound_cooldowns_and_strike_beam.c). It requires
full opacity, samples the ground and applies hit 0x39. It sets red to
255 and green and blue to zero, height to 1500 and width to zero.
It creates a flickering light and, if ground was found, a separate
glow five units above it. No level or specific weapon is assumed.

[The beam tables](../../../src/game/effects/quad_and_beam_effects.c) connect the 0x5C
bytes following the beam to its callbacks. The flags include 0x400000.
Set 11 selects event slot 9 and release slot 11 in both release tables.

## Creation and impact

The payload starts with the actor and its unique ID. Width grows
as time remaining falls from 50 to 20, stays at full width down
to 10 and shrinks thereafter. The update tests the timer before
subtracting the frame step. The branch guarded by the byte at
0x58 applies the hit and sound 0x69D only with an actor. Rumble,
shake and optional ground effects share the same latch. The next
byte records whether the initial ground query succeeded. The beam
can still finish after an event has cleared the owner.

[The color table](../../../src/game/events/event_27_zone_burst.c) ends immediately
before the first float of this unit. `beam_effect_create_with_colors`
passes the table to `quad_set_vertex_colors`.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150FCFD4` | `actor_strike_beam_create` | Creates the beam on the actor with texture 0x59, second update 43, vertex callback 36, callback set 11 and room for the payload. |
| `D_800A1EEC` | `gActorStrikeBeamColors` | Four white corners with alpha 255, 0, 0, 255. The constructor passes this table to the main beam. The ground glow uses gBeamDefaultColors. |
| `func_150FD514` | `actor_strike_beam_update` | Second update 43. Tracks X and Z, ramps width to 60 and applies hit 0x16 once during the last ten ticks. Ground contact also enables smoke and a scorch mark. |
| `func_150FDB0C` | `actor_strike_beam_owner_event` | Event slot 9. Event 0x2D exchanges actor pointers and keys. Event 0 clears the pointer on an address or key match. |

## Drawing and release

[The vertex and cleanup routines](../../../src/game/effects/beams/strike_beam_vertices_and_release.c)
read another view of the same payload. The floats at 0x14 and 0x18
are derived from two phase angles advancing in opposite directions.
The pointers at 0x24 and 0x28 receive the light and the optional
ground beam. Sound 0x69E supplies the first handle. The cleanup reads
a second handle but the initializer shows no assignment for it.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150FDBA0` | `actor_strike_beam_build_vertices` | Vertex callback 36. Writes the first animated S coordinate to corners 0 and 3 and the second to corners 1 and 2 of the shifted billboard. |
| `func_150FDC2C` | `actor_strike_beam_cleanup` | Destroys the light and glow if present and stops nonzero sound handles at payload offsets 0x54 and 0x56. |
| `func_150FDCAC` | `actor_strike_beam_free_later` | Deferred release slot 11 cleans up before calling beam_effect_free_later. |
| `func_150FDCD8` | `actor_strike_beam_free` | Immediate release slot 11 cleans up before calling beam_effect_free. |
