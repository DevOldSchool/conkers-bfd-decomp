# Colored trail packets and point updates

[Names and their evidence](README.md)

These US names await review.

[colored_trail_emit](../../../src/game/effects/particle_spread_and_emission.c) expands
a 0x74-byte request into a 0x1C-byte [TrailEffectParams](../../../include/game_effects.h)
and a separate 0x3C-byte motion packet.
[colored_trail_create](../../../src/game/effects/trails/colored_trails.c)
selects callback set 10 and passes the parameters to
[trail_effect_create](../../../src/game/effects/trails/trail_effects.c),
which copies 0x1C bytes into the trail header. The wrapper selects
slot 8 for both updates and drawing, reserves 0x40 bytes plus any
extra payload and copies the motion packet into the trail data.

The motion packet starts with width, a velocity vector and gravity.
Each 16-byte point keeps its own vertical velocity. The first
update integrates its position and the second applies optional
fade and width decay. The two halfwords at 0x2C and 0x2E
are the start and rate of the fade. The halfword at 0x30 is
the start of width decay.

## Point callbacks

The next byte after the point callback selects
gColoredTrailLengthCallbacks. Growing appends the trail origin
with the starting vertical speed until one slot remains free.
Shrinking backs up the head and fails below three points.

## Color and geometry fields

Follow the packet through colored_trail_draw into
[the two color helpers](../../../src/game/effects/ground_effects_and_render_helpers.c).
Offsets 0x17 through 0x1A supply the second RGB and alpha.
The next four supply the first RGB and its color alpha.
Offset 0x1F is intensity. Bytes 0x15 and 0x16 are the
primitive and environment modes. The words at 0x24 and
0x28 are the set and clear masks for render_set_geometry_mode.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008B080` | `gColoredTrailPointCallbacks` | The signed byte at 0x38 of the trail payload selects this table after the per-point motion loop. Its single entry is null. The checked emitters supply -1 to skip it. |
