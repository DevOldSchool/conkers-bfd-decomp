# Twin jets and the underside beam

[Names and their evidence](README.md)

These US names await review.

[The attachment switch](../../../src/game/actors/actor_attachments.c)
starts twin jets for 0x3D and requests their removal on
detach. [The timed version](../../../src/game/effects/twin_jets_zone_lights_and_million_display.c)
has different endpoints and an extra light. Both versions
keep a pair of spark pointers and a pair of glow pointers
after the 0x28-byte timer. They transform four points with
joint 1 and store the same two lines in both pairs.

## Twin jets

In [the untimed pair](../../../src/game/weapons/projectile_trails_and_twin_jets.c)
controller button 0x8000 selects scale targets 6 and 21
and glow size 1.5 instead of 3, 8 and 1. The timed update
sets 6, 15 and 1.3060001 until fewer than ten ticks remain.
Then it sets all three targets to zero.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151BD7F4` | `twin_jets_request_removal` | Sends the actor and its unique ID with event 0x3B. The parent checks both in twin_jets_event. |
| `D_800AA778` | `gTwinJetStart0` | First input, positive X. Becomes the start of spark 0 and glow 0. |
| `D_800AA784` | `gTwinJetStart1` | Second input, negative X. Becomes the start of spark 1 and glow 1. |
| `D_800AA790` | `gTwinJetEnd0` | Third input, positive X. Becomes the end of the first pair. |
| `D_800AA79C` | `gTwinJetEnd1` | Fourth input, negative X. Becomes the end of the second pair. |
| `D_800A1CC0` | `gTimedTwinJetLightOffset` | The timed constructor attaches the light at this point on joint 1, midway between the two starts. |
| `D_800A1CCC` | `gTimedTwinJetStart0` | First start with X 24. The glow and spark use the same result. |
| `D_800A1CD8` | `gTimedTwinJetStart1` | Second start with X -24. |
| `D_800A1CE4` | `gTimedTwinJetEnd0` | First end with X 30 and Y -70. |
| `D_800A1CF0` | `gTimedTwinJetEnd1` | Second end with X -30 and Y -70. |

## Spark beam

[The spark callbacks](../../../src/game/weapons/twin_jet_sparks_and_glow.c)
handle both twin jets and the underside beam.
[The beam dispatcher](../../../src/game/effects/quad_and_beam_effects.c)
maps callback sets 8 and 9 to events 6 and 7. The ribbon
builder multiplies width by one scale and the end vector
by height times the other scale.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151BE210` | `jet_spark_update` | Secondary beam update slot 37. Picks new targets for width, height and opacity on independent countdowns and eases the ribbon scales. |
| `func_151BE4B8` | `jet_spark_build_vertices` | Vertex slot 29. Checks the actor ID and interaction state, then multiplies each scale by the average of XZ and Y scale. |
| `func_151BE604` | `jet_spark_event` | Beam event slots 6 and 7. Forwards the actor and key at the start of the spark payload to effect_follow_owner_event. |
| `func_151BE644` | `twin_jet_unlink_spark` | Clears the indexed entry in the parent timer's two spark pointers, if a parent is present. |
| `func_151BE674` | `twin_jet_spark_free_later` | Set 8. Unlinks before beam_effect_free_later. |
| `func_151BE6A0` | `twin_jet_spark_free` | Set 8. Unlinks before beam_effect_free. |

## Glow

Both constructors pass 0x78 to [the flare
constructor](../../../src/game/effects/beams/flare_beams.c). It copies
that many bytes from a local shape declared as 0x5C bytes.
The caller then copies the 0x18-byte glow at offset 0x170.
The original declarations and copy lengths are retained.
The extra bytes in the first copy do not establish more
fields in the shape.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800AA7A8` | `gTwinJetGlowTextures` | Four texture indices 96 to 99. The constructor starts on 96. These are also used by rocket sprites. |
| `func_151BE6CC` | `twin_jet_glow_update` | Secondary beam update slot 42. Changes texture when the timer becomes negative, then chooses another 3 to 10 ticks and smooths the flare size. |
| `func_151BE788` | `jet_glow_event` | Flare event slots 15 and 16. Passes the owner and key at offsets 0x180 and 0x184 to effect_follow_owner_event. |
| `func_151BE7C8` | `twin_jet_unlink_glow` | Clears the indexed glow slot using the parent and index after the 0x170-byte flare. |
| `func_151BE7F8` | `twin_jet_glow_free_later` | Flare set 15. Unlinks before flare_beam_free_later. |
| `func_151BE824` | `twin_jet_glow_free` | Flare set 15. Unlinks before flare_beam_free. |

## Underside beam

[The single beam](../../../src/game/levels/level_init_throne_room.c)
uses the same motion settings and vertex and update slots.
[Its controller](../../../src/game/effects/actors/attachment_tiles_smoke_and_beam.c)
sets the scale targets to 4 and 8. The child has no
index in this constructor. Its [unlink
callback](../../../src/game/effects/beams/underside_beam_unlink.c) writes just
the first pointer after the actor and key.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A1B18` | `gUndersideBeamStart` | First transform input in underside_beam_update. Goes to the beam position. |
| `D_800A1B24` | `gUndersideBeamEnd` | Second input in the root matrix transform. Goes to the other end. |
| `func_150F6400` | `underside_beam_unlink` | Clears the beam in the controller at offset 0x30. The parent pointer is at 0x160, as in a twin jet spark. |
| `func_150F6420` | `underside_beam_child_free_later` | Beam set 9. Clears the single child pointer before beam_effect_free_later. |
| `func_150F644C` | `underside_beam_child_free` | Beam set 9. Clears the single child pointer before beam_effect_free. |
