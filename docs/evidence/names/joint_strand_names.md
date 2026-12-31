# Joint strands and the joint 2 spray

[Names and their evidence](README.md)

These US names await review.

[The strand callbacks](../../../src/game/animation/actor_animation_events.c) subtract 0x55 to get the strand index or send the stop event. The creator takes the owner's current animation and the mean of its XZ and Y scales. A change of animation ends the strand. Drawing checks the actor key and joint matrices and generates six quads along the line. The alpha byte sets environment alpha. The width factor scales the perpendicular from the line to the camera.

[The spray](../../../src/game/effects/ground/joint_strands_and_ground_tracks.c) subtracts its first transformed point from its second. [The cone functions](../../../src/game/effects/particle_spread_and_emission.c) normalize that vector to length 1000 and fill two unit tangents. The spread at offset 0x28 controls the disc radius used to vary the direction. It is 750 for drops and liquid trails, then 1000 for the sprites.

The drop fields at 0x1C and 0x20 supply gravity. The separate trail request agrees with LiquidTrailEmission, including width at 0x0C, gravity at 0x14, the velocity multiplier at 0x1C and the fade controls at 0x3C. Sprite callback set 11 stores a child trail pointer in the four bytes immediately following SpriteEffect.

## Strands

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800AAF5C` | `gJointStrandStarts` | Two XYZ offsets on joint 2, selected by the strand index. Their X components are minus 109 and 109. |
| `D_800AAF74` | `gJointStrandEnd` | The common offset on the other joint in joint_strand_draw. |
| `D_800AAF80` | `gJointStrandEndJoints` | The same index selects joint 23 or 34 to transform the end. |

## Spray and release

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800AAF84` | `gJointSprayOrigin` | First input to matrix_transform_offsets. Its output supplies the position for drops, trails and sprites. |
| `D_800AAF90` | `gJointSprayTarget` | The second input. Subtracting the transformed origin from its output gives the cone normal. |
| `func_151D0ED8` | `joint_spray_destroy_trail` | Destroys the nonzero link at 0xA8 that actor_create_joint_2_spray receives from trail_create_from_actor_or_sprite. |
| `func_151D0F08` | `joint_spray_sprite_free_later` | Sprite release set 11 destroys the trail before sprite_effect_free_later. |
| `func_151D0F34` | `joint_spray_sprite_free` | The same set destroys the trail before sprite_effect_free. |
