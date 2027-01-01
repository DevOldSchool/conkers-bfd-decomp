# Surface model and particle bursts

[Names and their evidence](README.md)

These US names await review.

## Fragment models

The [surface emitter](../../../src/game/effects/particle_spread_and_emission.c) gets its local
axes from a triangle. It flips the third axis when its dot product with
the supplied normal is negative. It picks an index below `modelCount`
for both the model and the scale. Independent count fields choose how
many times to do this.

[The bullet impact](../../../src/game/zones/electric_danger_zones.c) passes a single
model and scale. [A segment explosion](../../../src/game/weapons/vehicle_and_projectile_effects.c)
passes nine. Its local `ExplosionSurfaceBurst` puts the direction and
triangle at the same offsets as `normal` and `triangle` in the
[shared packet](../../../include/game_effects.h). The center explosion
uses a different packet with yaw and pitch ranges for `model_effect_emit`.

## Rays and cones

`liquid_splat_emit_by_rays` casts from the configured origin and tests
the distance and surface before it can make a splat.
`liquid_trail_emit_from_surface` builds the cone before passing it to
`liquid_trail_emit_in_cone`. Both pass the event key and group along.
