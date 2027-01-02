# Twin gun attachment points and saved shot paths

[Names and their evidence](README.md)

These US names await review.

[The twin gun unit](../../../src/game/weapons/twin_gun.c)
uses both points on the weapon and points relative to a hand
joint. The [cutscene command](../../../src/game/cutscenes/cutscene_events.c)
supplies an attachment and requests five points. The
[actor event](../../../src/game/animation/actor_animation_events.c) passes no
attachment and uses four points for a normal shot.

## Hand and muzzle

The cutscene path uses the fifth point for aim. The ordinary
path obtains direction from the actor. Without joint matrices
only the ordinary path can proceed, using a lateral offset
of 34 and height of 49. Both pass a start and direction to
[the view projection](../../../src/game/weapons/gunfire_and_explosion_effects.c).
The ten vectors at 0x800AAB80 have no identified reader.

The smoke callbacks pass the actor, output position and hand
index to `twin_gun_get_muzzle_position`. The hand index selects
both the joint matrix and the muzzle offset. Neither callback
uses its attachment ID.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800AAB00` | `gTwinGunJointOffsets` | Byte offsets 576 and 256. The muzzle flash shifts them right by six for joint indices 9 and 4. |
| `D_800AAB08` | `gTwinGunMuzzleOffsets` | First transformed point for both firing paths and the hand smoke callbacks. Also the first point of the flash. |
| `D_800AAB20` | `gTwinGunAimOffsets` | The attachment-aimed shot subtracts the muzzle from this point to get the direction. Also the second point of the flash. |
| `D_800AAB68` | `gTwinGunShotStartOffsets` | Fourth input to the ordinary shot. Its transformed position is the reference for gun_project_view_aim and the start for bullet_create. |
| `func_151C69CC` | `twin_gun_get_muzzle_position` | The left smoke callback selects hand 0 and the right selects hand 1. Both transform the muzzle by the hand joint. |

## Casing ejection

The slow shot uses the first three points for the flash and
casing. It then looks up attachment 0x1B. Its saved path is
at object offset 0x38. Compare the [ShotPath fields](../../../include/game_collision.h)
hit, start and type at 0x08, 0x2C and 0x59.

A zero type suppresses the shot. The local copy receives the
hit position as its start for type 1. For types of at least
two the start lies 10 percent past the hit along the line
from the muzzle. [Slow bullet creation](../../../src/game/weapons/slow_bullet.c)
passes this copy to [bullet_trace_path](../../../src/game/weapons/bullet_trace.c).
The trace can replace the saved start with the current origin.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800AAB38` | `gTwinGunCasingOffsets` | Second transformed point in both firing paths. Supplies the casing position. |
| `D_800AAB50` | `gTwinGunEjectionOffsets` | Third transformed point in both firing paths. Subtracting the second gives the vector passed to shell_casing_create. |

## Saved aim marker and bank camera

[Event creation](../../../src/game/events/event_effect.c) attaches an
aim marker to the spawned actor with key 0x1B. The
[marker state](../../../src/game/ui/aim_marker.c) starts at 0x28
and holds the owner, two sprites, a ShotPath and the active
byte. That places the path at 0x38 and the byte at 0x9C,
matching the slow shot's reads. On event 0x3E either a matching
actor address or a matching key takes the destruction path.

The [bank camera](../../../src/game/camera/camera_update_bank.c) takes
the ray direction's yaw minus 180 degrees. Projection of
its position on the line through the two endpoints contributes
a separate interpolation factor.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150F6DB0` | `aim_marker_request_removal` | Native effect event 36 resolves the spawn index. Sends the actor address and key with event 0x3E to timed effects. |
| `D_800D9A50` | `gAimMarkerRayDirection` | The marker asks for the aim vector, scales it by 0.001 and passes it to shot_cast_ray. The bank camera reads the same vector for yaw. |
| `D_800A1B80` | `gBankCameraProjectionStart` | Base of the projection at Z -5530. Used in both subtractions. |
| `D_800A1B8C` | `gBankCameraProjectionEnd` | Second endpoint of the projection at Z 1198. Both endpoints have X zero and Y 98. |
