# World vectors, hit cylinders and explosion rays

[Names and their evidence](README.md)

These US names await review.

The [world vector](../../../include/types.h) holds three floats.
The [missile caller](../../../src/game/animation/actor_animation_events.c) copies the actor's
X, Y and Z positions into them in that order. The [camera](../../../src/game/camera/camera_camera.c)
uses the same layout for a displacement between two points. The
[world bounds test](../../../src/game/effects/ground_effects_and_render_helpers.c) applies the
same absolute limit to X and Z and a separate lower limit to Y.
The layout agrees with `Vec3f`. The two existing typedefs stay separate.

## Hit tests

[The cylinder query](../../../src/game/effects/flat_quad_and_actor_velocity.c) adds the centre
offset to the actor's Y coordinate. It returns a radius and a **half**
height. A model index of 0xBB or more gives the unadjusted position and
unit dimensions.

[The ellipsoid test](../../../src/game/effects/ground_effects_and_render_helpers.c) scales Y by the
ratio at 0xDC, normalizes the transformed delta and uses its length in
the sphere test. It restores the two hit points with the reciprocal at
0xE0. The [shot test](../../../src/game/actors/actor_spawning_and_shots.c) uses these two
members of `Actor` directly. In the ellipsoid test the last three
pointers are replaced with local addresses when **nonzero**. There is
no direct caller establishing a safe way to omit them.

The sphere calculation can exchange the roots before returning them.
With the origin inside the sphere, the first distance can be positive
and the second negative. The length test accepts this case directly.
The segment helper clamps the result to an endpoint when necessary.
Its fraction still describes the projection on the infinite line.

## Missile attacks

[The two release callbacks](../../../src/game/weapons/projectile_effect_dispatch.c) pass hit
modes 1 and 2. The [explosion](../../../src/game/weapons/missile_explosion.c) picks
two attacks by mode and skips both for zero. The low byte of the event
key goes to the effects. [Both attacks](../../../src/game/weapons/gunfire_and_explosion_effects.c)
use the same owner index and carrier. Their ray starts 90 units back
along the supplied direction, or at the explosion with a height
adjustment if an actor is supplied without a direction.
[The receiver](../../../src/game/actors/actor_movement_combat_and_animation.c) saves that pointer as
`gAreaAttackRayOrigin`.
