# Projectile origins and muzzle flash offsets

[Names and their evidence](README.md)

These US names await review.

See [the tables and callers](../../../src/game/animation/actor_animation_events.c).
All offsets below are local to a joint. The transformed
positions depend on the current actor.

## Projectile placement

A supplied world position bypasses the offset transform.
Otherwise the caller selects a joint and handles both fixed
and floating matrices. The nearby attack move table keeps
its address label. Its index is the same projectile kind.
The last creation argument skips setting the attack move,
adds flag 0x8000 and requests an actor extension.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80099AD8` | `gThrownObjectSpawnOffsets` | The projectile kind selects one of 19 records. The last halfword chooses a bone, and the first three give the coordinates transformed by that matrix. |

## Muzzle flashes

Check the third and fourth arguments of
[muzzle_flash_create](../../../src/game/weapons/bullet_hole_and_muzzle_flash.c).
All three callbacks require joint matrices and at least one
of the low four view bits clear. The first point goes through
a matrix transform in the caller. Both original points go
to the flash helper.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80099B70` | `gActorRocketFlashStart` | Joint 4. The rocket callback also uses this offset for the light position. |
| `D_80099B7C` | `gActorRocketFlashEnd` | Second point in the same rocket flash. |
| `D_80099B88` | `gActorMuzzleFlashStart` | Joint 1. The muzzle flash callback transforms this point for the sprite. |
| `D_80099B94` | `gActorMuzzleFlashEnd` | Second point on that ray. |
| `D_80099BA0` | `gActorTwinFlashStart` | The low byte of the argument selects joint 1 or 2 for the twin flash. |
| `D_80099BAC` | `gActorTwinFlashEnd` | The same second point goes to the flash helper on either joint. |

## Wound effects

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80099BBC` | `gActorStunnedDripOffset` | The drip callback checks player zero for stun and health, then transforms this offset with the current actor's joint 15. |
| `D_80099BEC` | `gActorWoundPieceModels` | The wound callback passes these six model IDs to model_effect_emit. |
| `D_80099C04` | `gActorWoundPieceScales` | Six unit scales at the same indices as the model IDs. |
