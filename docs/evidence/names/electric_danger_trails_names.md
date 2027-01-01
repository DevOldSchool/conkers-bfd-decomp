# Electric danger trails

[Names and their evidence](README.md)

These US names await review.

## From the zone to the timer

[zone_create_electric_danger](../../../src/game/zones/zone_effect_setup.c) stores
the zone, its area, the leaf at its center and a clear flag byte in
16 bytes after a timed effect. The [tick and event tables](../../../src/game/effects/timed_effects.c)
select slots 0x44 and 0x2F.

[The handlers](../../../src/game/zones/electric_danger_zones.c) set bit 0 on event
0x38 and clear it on 0x39. The tick reports the zone's center to the
bot danger list only while the bit is set. The burst checks the view
mask in the leaf and scales the number of trails by the area.

## Trail data

`electric_danger_emit_burst` passes a 0x1C-byte
[TrailEffectParams](../../../include/game_effects.h) and a separate
`ElectricTrailMotion` to [colored_trail_create](../../../src/game/effects/trails/colored_trails.c).
[trail_effect_create](../../../src/game/effects/trails/trail_effects.c)
copies the parameters into the trail header. The wrapper copies 0x3C
bytes from the motion argument to the trail's data. The velocity
vector occupies the three floats after width. Gravity and the color,
geometry, fade, width and callback fields are at the same offsets as
in `ColoredTrailMotion`. The point callback is -1 and the length
callback is 0.
