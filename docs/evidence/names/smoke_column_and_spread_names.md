# Indexed explosions and smoke columns

[Names and their evidence](README.md)

These US names await review.

[Event selector 7](../../../src/game/events/event_effect.c) tests the full
argument for 999, which uses a position supplied by the event.
Otherwise it passes the low byte to [the indexed explosion](../../../src/game/weapons/tracer_streams_and_blasts.c).
Only values 4 to 7 read a position. The light and particle spread
share the same point 200 units above it. Rumble is requested separately
for view mask 1, group 0.

[The spread reader](../../../src/game/effects/particle_spread_and_emission.c) treats the address
of the first halfword as a `ParticleAngleSpread`. All 0x5C bytes
of the local layout agree, including the position at 0x10, damping
at 0x40 and callback index at 0x58. The yaw can cover all 256 byte
angles and the stream count ranges from 10 to 15.

## Event positions

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150E81A8` | `event_create_indexed_explosion` | Looks up the point for a supported index, raises Y and requests an explosion light, a particle spread and rumble. |
| `D_800A1290` | `gEventExplosionPositions` | Eight XYZ triples fit before the model table at 0x800A12F0. Only the last four are read by this function. |

## Smoke column

Timer 40 accumulates a fractional emission count at payload
offset 0x0C after the column's XYZ position. Each sprite uses
texture 0x6C. [Sprite update](../../../src/game/effects/sprite_effects.c) passes
the sprite and its previous position to the selected routine.

The first two payload bytes at sprite offset 0xA8 start at zero.
The next two are independently set to 4 through 8. The two floats
at 0xAC and 0xB0 scale the X and Z offsets. This is the first 12
bytes of the `SpriteSway` layout. The maker declares the four bytes
signed. The sway helper reads them as unsigned and wraps each phase
in a byte. This callback uses no damping field.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150E8824` | `smoke_column_sprite_sway` | Sprite update 25 passes the amplitude pair, phase pair and phase step pair to `sprite_apply_horizontal_sway`. It always returns one. |
