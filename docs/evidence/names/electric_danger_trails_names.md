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

[colored_trail_create](../../../src/game/effects/trails/colored_trails.c) copies 0x3C
bytes from the motion argument to the trail's data. The velocity
vector occupies the three floats after width. Gravity and the color,
geometry, fade, width and callback fields are at the same offsets as
in `ColoredTrailMotion`. The point callback is -1 and the length
callback is 0. The spawn view covers only the first 0x18 bytes of
[TrailEffectParams](../../../include/game_effects.h).
