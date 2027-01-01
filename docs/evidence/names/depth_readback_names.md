# Camera depth rows and projected colour samples

[Names and their evidence](README.md)

These US names await review.

[The camera](../../../src/game/camera/camera_obstacle_scan.c) chooses a screen row from the projection of its look-at point. With mode bit 8 set and a valid row, [level_draw](../../../src/game/rendering/level_draw.c) can copy it into the camera's own buffer. This copy spans the screen width.

The point sampler runs only for view zero. Its first loop consumes slots tagged with the current framebuffer index plus one. It takes the first depth pixel, decodes it with gDepthEncodings and compares it with the stored projection. The absolute difference must be less than 300 for the colour to be accepted. Its second loop changes state 3 to the framebuffer tag, puts 0xFFFF in the first depth cell and only issues a copy for coordinates inside the view.

The GAME code contains no call to the queue function and the data has no pointer to it. The fields at 0x10 and 0x38 are copied or stored with no visible consumer. The entry at 0x8008A080 is null. Its use as a callback base is clear from the indirect call. Whether the following ground selectors share its table is unresolved.

## Reading the buffers

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1512E5F0` | `camera_copy_depth_row` | Loads the depth buffer at depthRow times gScreenWidth and sets the colour image to the camera's rowDepths before a texture rectangle. |
| `func_15173D00` | `depth_sample_copy_pixels` | Issues two copy rectangles at the same column and row, first from gDepthBuffer and then from the current framebuffer. Both targets have width four. |
| `func_151742EC` | `depth_samples_process` | Called by level_draw. Checks the previous pixels for a depth match and schedules the queued requests. |
| `func_151745F0` | `depth_sample_queue` | Looks for state zero, stores XYZ and a callback index, optionally copies nine words and sets state 3. Returns one when full. |

## Requests and results

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800DD348` | `gDepthSampleRequests` | The queue and both loops in depth_samples_process index three entries of stride 0x3C. |
| `D_800DD300` | `gDepthSampleProjectedZ` | The third projection output is truncated to an integer and used for the later depth comparison. |
| `D_800DD310` | `gDepthSamplePixels` | Three four-pixel destinations for the depth copy. The first 16-bit value is the packed depth. |
| `D_800DD328` | `gDepthSampleColorPixels` | The parallel colour destinations. A depth match extracts the high five bits of each component from the first pixel. |
| `D_800DD340` | `gDepthSampleLastColor` | Receives the entire packed colour word on a match, before the callback test. |
| `D_8008A080` | `gDepthSampleColorCallbacks` | The index at 0x34 selects a call with the entry and RGB. Minus one skips the call. The only declared word is zero. |
