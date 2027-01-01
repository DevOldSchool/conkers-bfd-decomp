# Zone tracer origins and aim

[Names and their evidence](README.md)

These US names await review.

[Actor effect 3](../../../src/game/zones/zone_triggers.c) passes a source index
from the event at 0x18 to [zone_fire_tracer](../../../src/game/weapons/tracer_streams_and_blasts.c).
It checks the actor, cutscene and chance before picking two points.
A nonzero horizontal separation allows it to seed timed effect 15.
The four source rows end where the first segment starts. The routine
has no independent index check.

The stream's 0x44 bytes start at offset 0x28 of the timer. The initial
two floats and their sine offsets feed the yaw and pitch arguments to
`vector_from_yaw_pitch`. Byte 0x40 selects the ray test in
[the beam constructor](../../../src/game/weapons/tracer_beam_create.c). Only row 2
sets it. The random value from 170 to 255 goes to the beam's alpha.

## Three independent selectors

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A1190` | `gTracerSources` | The start, end and motion selectors are all -1 in row 0. The other three rows supply the timer range and the surface test flag. |
| `D_80088A20` | `gTracerStartCallbacks` | Start indices 0, 1 and 2 choose one of three ways to fill the first vector. |
| `D_80088A2C` | `gTracerTargetCallbacks` | Rows 1 and 2 pass the actor to slot 0. Row 3 selects slot 1. |
| `D_80088A34` | `gTracerAimCallbacks` | Both entries receive end minus start and write eight floats at the front of the emission record. |
| `func_150E6FAC` | `tracer_target_near_actor` | Copies the actor position without attachment 0x16. With it, offsets by -80 times the backwards vector, 100 upwards and a random horizontal radius. |
| `func_150E70CC` | `tracer_target_actor_position` | Copies the three floats at offsets 0x14, 0x18 and 0x1C of the actor passed by the zone. |
| `func_150E70EC` | `tracer_aim_at_target` | Derives yaw from X and Z and pitch from the horizontal distance and Y. Random spreads are below 0.09 and 0.07 radians. |
| `func_150E71E4` | `tracer_aim_fixed_pitch` | Uses the target yaw but centres the pitch at -0.5654867 radians. Both spreads are fixed. |

## Origins from zones

[Zone type 3, entry 16](../../../src/game/zones/zone_effect_setup.c) writes the
two pointers as separate symbols. Start callback 1 reads them through
one array. The declarations preserve both views of the same addresses.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15014040` | `zone_register_tracer_origin` | Sets flag 4 and stores the zone for index 0 or 1 from its word at 0x18. |
| `D_800D9A20` | `gTracerOriginZones` | The reader selects one of two zone pointers with the low bit of a random word. |
| `D_800D9A24` | `gTracerSecondOriginZone` | The write for index 1 is one US pointer past the base of the reader's pair. |
| `func_150E6ED8` | `tracer_start_in_zone` | Passes the chosen zone and the address of the first output coordinate to `zone_random_point`. |

## Origins on line segments

The six entries form two chains by equality of all three coordinates
at each join. The random choice is independent for each stream. No
traversal order or map identity is assumed.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150E6E34` | `tracer_start_on_weighted_line` | The first draw selects the line at a threshold of 0.56322235. One further draw interpolates all three coordinates. |
| `D_80088A3C` | `gTracerFirstLine` | Points to the segment chosen below the threshold. |
| `D_80088A40` | `gTracerSecondLine` | Points to the other segment, including equality. |
| `D_800A11D0` | `gTracerLineAtY1150` | Both endpoints of the first line have Y 1150. |
| `D_800A11E8` | `gTracerLineAtY1000` | Both endpoints of the second line have Y 1000. |
| `func_150E6F18` | `tracer_start_on_path_segment` | Takes a random word modulo six, then interpolates along the chosen segment. |
| `D_80088A44` | `gTracerPathSegments` | The first three pointers trace a path at negative X and the last three a separate path at positive X. |
| `D_800A1200` | `gTracerNegativeXPathStart` | Slot 0 begins at Z 4084 and ends at the start of slot 1. |
| `D_800A1218` | `gTracerNegativeXPathMiddle` | Slot 1 connects the two shared points at Z 5929 and 8012. |
| `D_800A1230` | `gTracerNegativeXPathEnd` | Slot 2 continues from Z 8012 to 9425. |
| `D_800A1248` | `gTracerPositiveXPathStart` | Slot 3 begins the other path at Z 4711 and ends at the start of slot 4. |
| `D_800A1260` | `gTracerPositiveXPathMiddle` | Slot 4 connects the two shared points at Z 6531 and 8330. |
| `D_800A1278` | `gTracerPositiveXPathEnd` | Slot 5 continues from Z 8330 to 9595. |
