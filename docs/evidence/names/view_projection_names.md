# Per-view angles, frustum planes and projection scales

[Names and their evidence](README.md)

These US names await review.

[Layout setup](../../../src/game/rendering/view_render_setup.c)
halves each dimension and locates the four edges about
the center. The bounds flag records whether those edges
fit before clamping. The two base scales feed
[view_update_scale](../../../src/game/rendering/level_draw.c).
They are separate from the two angles in degrees.

[Field of view setup](../../../src/game/rendering/view_projection.c)
adds camera and cutscene offsets to the base angles.
The horizontal angle is passed as the fourth argument
to [the GAME version of guPerspectiveF](../libraries/game_sdk_trig_perspective_variants.md).
It takes the cotangent of each half-angle independently.
Both the projection and the two
zoomed sprite scales take the projection scale.
The camera varies it while
[adjusting the near plane](../../../src/game/camera/camera_camera.c).

[The plane update](../../../src/game/rendering/view_render_setup.c)
uses half of each current angle. The X components
of the left and right normals have opposite signs,
as do the Y components of the top and bottom normals.
The [box test](../../../src/game/rendering/view_box_and_visibility.s)
identifies the four offsets at 0x88, 0x94, 0xA0 and 0xAC.

## Orthographic projection

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800D9B28` | `gViewOrthoMatrix` | The destination of guOrtho at clip setup. The view half extents set the four bounds, with near 1, far 10000 and scale 1. |
