# Scattered shots and the active actor test

[Names and their evidence](README.md)

These US names await review.

[actor_fire_scattered_bullet](../../../src/game/weapons/scattered_bullet.c) uses two transforms. The shared aim ray is independent of the muzzle joint. On a hit, it displaces the impact in X and Z and aims from the selected muzzle to that point. The two [script callbacks](../../../src/game/animation/actor_animation_events.c) pass sides 0 and 1.

The neighboring predicate has no identified caller. Its model set matches the [Conker hit sphere group](shot_tracer_names.md) and the pair tested in [tank_update](../../../src/game/actors/tank_controls_and_immune_states.c). The name describes its result without assigning it to a shot callback.

## Aim and muzzle offsets

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A1500` | `gScatteredShotRayStart` | First point on joint 2. Its transformed position starts the collision ray. |
| `D_800A150C` | `gScatteredShotRayEnd` | Second point on joint 2. Subtracting the first gives the cast direction and the shot direction on a miss. |
| `D_800A1518` | `gScatteredShotMuzzles` | The low byte of the side selects a local muzzle point. Its transform supplies the bullet and light positions. |
| `D_800A1530` | `gScatteredShotFlashTargets` | Second local offset supplied to muzzle_flash_create for each side. |
| `D_800A1548` | `gScatteredShotJoints` | The muzzle transform and flash both select joint 2 on side zero and joint 4 on side one. |

## Actor predicate

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150EC3D4` | `actor_is_other_active_conker_or_tank` | Rejects the excluded pointer, zero interaction state and model 0xFF. Only model IDs 0 through 4, 0x28 and 0x77 pass. |
