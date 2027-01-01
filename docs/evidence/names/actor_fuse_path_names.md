# Actor fuse path and glow

[Names and their evidence](README.md)

These US names await review.

[actor_fuse_effect_create](../../../src/game/effects/actors/actor_fuse_effect.c) sets attachment ID 0x54 and flag 1 for model 0x34. The update selects the four-part path when that flag is set and otherwise uses the three-part actor path. At a ratio of one the index is clamped to the final segment before the fraction is calculated. Both paths feed the child position. Separate accumulators spend one unit per spark burst or liquid drop.

The glow takes sprite update slot 0x26. [sprite_effect_pulse_size](../../../src/game/effects/sprite_effects.c) reads the 16 bytes copied after the sprite. The phases and rates precede the base size at 4, the width amplitude at 8 and the height amplitude at 0xC.

## Child glow

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A0340` | `gFuseGlowTextures` | The low two random bits select one of 96, 97, 98 or 99 for the sprite texture. |

## Actor and attachment paths

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A0350` | `gFuseJointOffsets` | The three-part path scales one of these offsets and transforms it through the actor joint. |
| `D_800A0374` | `gFuseJoints` | Actor joint matrices 1, 2 and 3 transform the three segments. |
| `D_800A0378` | `gFuseAttachmentOffsets` | The four-part path uses the fraction within each segment to scale the corresponding offset. |
| `D_800A03A8` | `gFuseAttachmentJoints` | Joint indices 1 through 4 reach attachment_transform_points alongside the scaled offset. |
