# Event fragment bursts and model settling

[Names and their evidence](README.md)

These US names await review.

[The effect dispatcher](../../../src/game/events/event_effect.c) calls two
different bursts. Action 47 looks up the actor by the low 12 bits of
a spawn index. Action 51 takes no actor and uses zones 76 and 77.

## Actor burst

[The actor path](../../../src/game/effects/actors/actor_smoke_column_burst.c)
passes one model and one scale to [model_effect_emit](../../../src/game/effects/particle_spread_and_emission.c).
The count is 15 plus a draw from 0 to 8. The radius is 40.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15108120` | `actor_burst_with_smoke_column` | Starts smoke at the actor for 500 to 700 ticks, emits fragments 30 units higher and calls `actor_burst_into_parts`. |
| `D_800A2430` | `gActorSmokeBurstModelIds` | The sole choice passed to the random model emitter is 0xE2. |
| `D_800A2434` | `gActorSmokeBurstScales` | The scale multiplier for the same choice is 1. |

## Zone explosion

[The zone path](../../../src/game/effects/actors/shed_pieces_and_edge_trails.c) attempts 13 to 21
model effects and 17 to 25 smoke sprites. Model 1 uses update 8
and ground selector 0. Texture 0x6C uses [sprite update 16](../../../src/game/effects/sprite_effects.c).
The float written at sprite offset 0xA8 is the velocity damping factor.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150BD070` | `event_explode_zones_76_77` | Samples either zone per piece and per smoke sprite. Anchors the final shake and rumble at the centre of zone 76. |

## Ground response

The pieces shed by actor model 0x20 use model resource 1 with
[ground selector 2](../../../src/game/effects/model_effects.c). The callback
receives the previous XYZ followed by the ground height. Its decision
uses the current vertical speed. At exactly -2 it still bounces.

The upright image in `actor_death_model_20_burst` uses the
[0xA8-byte packet layout](../../../include/game_effects.h). The
[initializer](../../../src/game/effects/effect_dispatch_and_lifetime.c) writes vertices into
the first 0x80 bytes, reads the texture at 0xA0 and uses the flags
at 0x98 to set texture coordinates.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150BCFB8` | `model_effect_bounce_or_settle` | Ground callback 2. Sets Y to the ground height plus 1.1 times the offset. For vertical velocity above -2 it clears motion flags and stops. Otherwise it reflects Y and scales velocity and spin by bounce. |
