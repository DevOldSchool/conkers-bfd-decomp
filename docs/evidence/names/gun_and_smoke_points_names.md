# Gun and smoke attachment points

[Names and their evidence](README.md)

These US names await review.

[The gun](../../../src/game/weapons/attached_gun_and_stuffing.c) uses two different pairs with a common start. [The scene track](../../../src/game/cutscenes/cutscene_events.c) also looks up attachment 0x46 and transforms just the muzzle for its flash and light.

[The smoke update](../../../src/game/effects/actors/attachment_tiles_smoke_and_beam.c) transforms both points with matrix 5. The light offset is in the same data section, but its reader is the arc update in another file.

## Attachment 0x46

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800AAA90` | `gAttachedGunMuzzle` | The first point passed to attachment_transform_points. It supplies the bullet position and the flash start. |
| `D_800AAA9C` | `gAttachedGunFlashEnd` | The end point in the [muzzle_flash_create signature](../../../src/game/weapons/bullet_hole_and_muzzle_flash.c). Its X coordinate is about 10.82 units past the muzzle. |
| `D_800AAAA8` | `gAttachedGunBulletEnd` | The second transformed point in attached_gun_fire. The output is the endpoint argument to bullet_create. |

## Smoke and light

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A1B00` | `gJoint5SmokeStart` | Local Z 14. The first transformed point supplies the position before the update adds displacement. |
| `D_800A1B0C` | `gJoint5SmokeEnd` | Local Z 78. Subtracting the start from this point gives the vector used for smoke velocity. |
| `D_800A1B30` | `gJointArcOrigin` | [The arc update](../../../src/game/effects/beams/flare_release_and_joint_arcs.c) transforms this point with the first joint matrix and converts all three coordinates to integers for light_effect_create. It passes the same local point to actor_joint_electric_arc_create with joint 0. |
