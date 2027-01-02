# Camera height, depth hits and keep-out zones

[Names and their evidence](README.md)

These US names await review.

## Height and floor

In [camera_update_floor](../../../src/game/camera/camera_obstacle_scan.c) the value
at actor offset 0x28 is height above ground. The camera uses a different
measurement for the rope. It reads the height at extension offset 0x114
or takes the first output of [actor_get_size](../../../src/game/actors/actor_size.c).
The rope calculation adds 85% of that height to the adjusted focus Y.
The extension's byte at 0x4E is the transport value. Both offsets agree
with [ActorExtension](../../../include/types.h).

The triangle test and ground query write the floor at camera offset
0x35C. This can be replaced by the water surface or the actor's ground.
The rope update sets 0x848 with the mode bit and clears it when restoring
the focus fraction and clearing the rope direction.

## Depth scan

The four distance presets are copied into each of four views. The first
halfword gives the horizontal search radius. The last two are the limits
compared with the depth difference, selected by the last argument to
`camera_depth_hit_test`. The second halfword is scaled and smoothed,
but that alone does not establish what its result controls.

The scan checks the row to the left and right of the projected point.
A hit records the pixel offset, the depth difference and whether the
offset stayed the same or decreased. The old comparison moves to the
next byte. The swing angle uses the first two offsets. Four 12-byte
hits and the side byte fit the 0x4C stride, with four entries cleared
by the 0x130-byte reset.

## Collision and keep-out

The probe copies the camera's position and floor into the actor layout
for `actor_collide_with_triangles`. The corrected position goes back to
the camera. The keep-out calculation uses camera focus at 0x2A4, position
at 0x2F8 and yaw at 0x37C. It measures distance in XZ from the center at
0x93C, rotates the point about that center, preserves the camera's Y
and clears the activation byte at 0x948. These local views describe
only the fields used by their respective routines.
