# Explosion pieces and aftermath

[Names and their evidence](README.md)

These US names await review.

[explosion_with_aftermath_create](../../../src/game/effects/particles/explosion_aftermath.c) launches 15 model effects. Multiplying each radius by the two radial components reproduces X and Z of the corresponding offset within 0.0002 units in all 15 rows. The first piece takes speed class 0, the next six take class 1 and the last eight take class 2. The random choice of model 0xC4 or 0xC5 is separate.

The same function passes a second packet by its count field to [explosion_emit_debris](../../../src/game/effects/particles/explosion_debris.c). Its members follow the callee's reads and the layout of [DeathDebrisParams](../../../src/game/effects/actors/actor_debris_explosion.c), including the three direction components at 0x30. The local signed flags retain their types. The delayed callback receives just the position after a 0x28-byte timer header.

## Explosion layout

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A0D60` | `gExplosionPieceOffsets` | Position of each model effect relative to the explosion. |
| `D_800A0E14` | `gExplosionPieceRadialX` | Normalized X component. Multiplied by radius and 0.019 to get Z rotation speed. |
| `D_800A0E50` | `gExplosionPieceRadialZ` | Normalized Z component. Multiplied by radius and 0.019 to get X rotation speed. |
| `D_800A0E8C` | `gExplosionPieceRadii` | Horizontal radius of each offset. Multiplies both radial components in the spin calculation. |

## Vertical velocity

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A0EC8` | `gExplosionPieceSpeedClasses` | Fifteen floats with integer values 0 through 2, converted to bytes to index both velocity tables. |
| `D_80088960` | `gExplosionPieceUpSpeedBase` | The three starting values for vertical velocity are 28, 23 and 15. |
| `D_8008896C` | `gExplosionPieceUpSpeedRange` | Scales a random fraction by 4, 5 or 4 before adding the corresponding base. |
