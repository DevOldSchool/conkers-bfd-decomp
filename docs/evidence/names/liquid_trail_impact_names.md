# Liquid trail impacts, splash vertices and mist

[Names and their evidence](README.md)

These US names await review.

[The motion loop](../../../src/game/effects/trails/trail_motion.c) dispatches
the previous X, Y and Z, the contact height and the ground points
after the trail. The last two inputs pass on the stack.
The [slot 3 callback](../../../src/game/effects/trails/trail_water_hit_hook.c) ignores
its inputs. Its four-argument declaration is unchanged.

## Water contact

[Liquid trails](../../../src/game/effects/liquids/liquid_effects.c) optionally
select ground slot 7 and water slot 4. The constructor reserves
16 extra bytes but copies a 12-byte extension after TrailMotion.
Its two floats control different contacts. Ground multiplies
width by the first and by either 3 or 1.1, then adds 2 to the
contact height. Water multiplies width by the second and by 11
and uses the supplied height. Both select motion update 4 to
shrink the trail.

## Splash and mist

[Beam second update 20 and vertex callback 14](../../../src/game/effects/quad_and_beam_effects.c)
share the horizontal and vertical multipliers at 0x4C and 0x50.
The first changes half the span along the view axis. The second
changes the height above the base. The vertex callback fills
four vertices from a 64-byte template, seeding both halves of
a fresh double buffer.

The 28-byte mist extension starts at 0xA8, after SpriteEffect.
Sprite update 5 uses flag 1 for the three oscillating offset
components. Flag 2 applies [horizontal damping](../../../src/game/effects/sprite_effects.c)
to the velocity at 0x58. The signed steps written at creation
are read back as bytes and the angles wrap.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15189FD0` | `trail_motion_water_hit_noop` | Slot 3 of gTrailMotionWaterHitCallbacks returns one without reading or changing the trail. The caller stops on zero. |
