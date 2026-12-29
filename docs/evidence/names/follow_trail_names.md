# Follow trails on actor joints

[Names and their evidence](README.md)

These US names await review.

[The owner callbacks](flame_camera_blood_names.md) test the actor, its key and the visibility of its model. An optional check can hide the point. The owner needs two valid positions less than 12 units apart to start the strip. A gap or a larger movement detaches the old strip. Its points keep rising during the 20 tick fade. The movement limit is independent of the 80 unit limit along the strip.

The follow packet starts at 0x28 and the actor, key, point and check at 0x40. In the strip, the owner pointer and the previous sample are followed by three zeroed floats at offsets 0x10, 0x14 and 0x18 of the payload. The sample callback uses the first two for time and phase. The third feeds the S coordinate at the live end. Each 0x1C byte point has its own velocity along Y, segment length, alpha and S coordinate.

## Point selection

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800AB280` | `gFollowTrailPointOffsets` | follow_trail_update_actor_point transforms one of seven XYZ offsets with matrix_transform_offset. Attachment and actor effect handlers pass indices 0 through 6 to actor_point_trail_create. |
| `D_800AB2D4` | `gFollowTrailPointJoints` | The same point index selects a joint matrix using one of these seven bytes. |
| `func_151D747C` | `actor_point_trails_send_stop` | The cleanup for attachments 0x1D and 0x82 sends event 0x3D with the actor and its key. A match on either destroys the follow effect. |

## Sampling and drawing

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151D792C` | `follow_trail_update_points` | Trail first update 13 raises each point, places the light at the oldest point and rejects detached trails with fewer than two points. |
| `func_151D7A38` | `follow_trail_sample` | Trail second update 16 interpolates the owner position when the phase exceeds one. The 25 slot ring discards its oldest sample on wrap to the tail. |
| `func_151D8718` | `follow_trail_raise_point` | Adds acceleration times the time step to the Y velocity and applies displacement using the old velocity and half the acceleration. |
| `func_151D7CD0` | `follow_trail_trim_and_fade` | Trail third update 4 measures backwards from the newest end, clips at 80 units and assigns texture coordinates and alpha by distance. |
| `func_151D80C4` | `follow_trail_draw` | Trail draw 16 uses texture source 31. Each pair of vertices spans 11 units across the view with alpha and S from the trail. |

## Release

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151D8764` | `follow_trail_unlink` | Clears the owner's pointer to the strip if the strip is still linked. |
| `func_151D8780` | `follow_trail_strip_free_later` | Trail release set 18 unlinks the strip before trail_effect_free_later. |
| `func_151D87AC` | `follow_trail_strip_free` | Release set 18 also unlinks before trail_effect_free. |
