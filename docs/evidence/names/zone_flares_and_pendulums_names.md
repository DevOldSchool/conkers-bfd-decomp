# Zone flares and pendulum lights

[Names and their evidence](README.md)

These US names await review.

The [zone initializer](../../../src/game/zones/zone_effect_setup.c)
puts type 17 in the flare constructor. It marks the zone
with flag 4. The high byte of the word at 0x18 selects
both the texture index and rendering mode. The remaining
bytes give blue, green and red in descending order.
The word at 0x1C selects the behavior.

The [flare callback](../../../src/game/effects/beams/flare_beams.c)
and [light callback](../../../src/game/effects/light.c)
read the same 24-byte layout. Both use the position saved
at creation and the object's current X and Z angles.
They use the second float differently.

## Flare modes

Modes 1 to 4 and 9 to 12 choose sets 2 to 9.
Modes 5 to 7 choose sets 12 to 14, the color stage
callbacks. Mode 19 clears the projection bit and uses
set 17, which handles 0x53 and 0x54.

Mode 8 selects the size pulse at secondary slot 41.
The attachment modes select placed objects 2 to 7,
offset -80 and direction scale 0.0125. With these
parameters the beam starts 80 units along the rotated
negative Y axis and extends another 500 units.

The local flare shape is 0x5C bytes. The initial copy
length is 0x60, 0x70 for the pulse or 0x78 for an
attachment. The latter two also copy their payload to
0x170. The original copy lengths are preserved.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150130B4` | `zone_create_flare_beam` | Type 17. Starts a flare with a callback set, pulse or placed object attachment according to the zone word at 0x1C. |
| `func_15141928` | `flare_beam_update_from_object` | Beam update 37 for modes 13 to 18. Uses object angles directly, and multiplies the vector from the saved origin by the second float times 500. |
| `D_800909EC` | `gZoneFlareTexture104Ids` | Texture choice 2 in this zone. One 32 by 32 frame with ID 0x11F. |
| `D_80090A38` | `gZoneFlareTexture126Ids` | Texture choice 4. One 64 by 64 frame with ID 0x235. |

## Pendulum lights

[The zone light table](../../../src/game/zones/zone_lights_and_ground_sprites.c)
assigns both groups to light update slot 23. This path
scales the angles before rotation. The local attachment
stores the offset as a float. The light update passes
its bits through a signed word parameter, and
light_set_pendulum_position reads it as a float.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150B060C` | `light_pendulum_init_attachment` | Looks up a placed object by ID and reports failure for a null result. Otherwise saves its position, offset -150 and angle scale 4.5. |
| `D_80082BEC` | `gLightPendulumObjectIds` | Slots 73 to 75 use IDs 7 to 9. The Windmill uses the second row, IDs 8 to 10. |
| `D_80082BF4` | `gLongLightPendulumObjectIds` | Slots 80 to 85 use IDs 2 to 7. The constructor stores offset -400 and angle scale 4. |

## Light events

Both constructors copy their table to the stack and
index its bytes. Both configure a 300-tick light with
update -1 and no trailing data.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80082BE0` | `gZoneLightEventSets` | The first four sets for light slots 3 to 6, in order from 1 to 4. |
| `D_80082BE4` | `gZoneLightEventSets2` | Slots 8 to 12 start lights with sets 10, 9, 12, 11 and 13 respectively. |
