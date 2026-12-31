# Free camera control

[Names and their evidence](README.md)

These US names await review.

[This routine](../../../src/game/camera/camera_free_and_menu.c) reads the camera index at 0x23D and the controller pointer at 0x36C. Its position, focus, look-at, angle and ground query outputs line up with the [Camera fields](../../../include/types.h). Each of the three speed arrays holds four floats, one per view.

Pressing down on the directional pad toggles the high bit at 0x5F0. While it is set the routine saves yaw instead of moving the camera. Otherwise it places the look-at point 600 units from the camera and copies it to the focus. Both paths refresh the floor and water results. The routine alone does not show which mode calls it.

## Camera movement

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15129C30` | `camera_update_free_movement` | Reads the stick to turn and move along the view direction. C buttons change height and strafe. Holding Z redirects the horizontal C buttons to roll. A and B change pitch. |
| `D_80089560` | `gFreeCameraVerticalSpeed` | Each held C down or C up step adds 0.2 to this view's speed. The camera Y update uses that speed times the unscaled tick count. |
| `D_80089570` | `gFreeCameraStrafeRollSpeed` | C left or right adds 0.4 for sideways movement or 0.2 with Z held for roll. Both use the same per-view storage. |
| `D_80089580` | `gFreeCameraPitchSpeed` | A or B adds 0.0125. Pitch changes by the speed times the unscaled tick count. |
