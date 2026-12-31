# Camera packet aliases and view timers

[Names and their evidence](README.md)

These US names await review.

The [camera update](../../../src/game/camera/camera_camera.c) uses separate symbols inside two larger objects. The indexed setter accesses all four bytes at gCameraSnapFrames (0x800DBFF4). The direct coordinate stores fall inside gCutsceneCameraPacket (0x800C3600). Compare the [packet layout](../../../include/types.h), the [cutscene camera writes](../../../src/game/cutscenes/cutscene_tracks.c) and the [event decoder](../../../src/game/cutscenes/cutscene_events.c). The pitch name applies to the angle-mode access here. In target mode the same packet field holds a Y coordinate.

[Level camera slot 35](../../../src/game/camera/level_camera_updates.c) passes the camera to the [Molehole update](../../../src/game/camera/camera_update_outside_molehole.c). Its flags and time step are at 0x84 and 0x7B4. The [zone, spring and alpha handlers](zone_object_alpha_names.md) explain how command 0x12 changes the opacity for each pair of descriptors.

## Camera updates

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15128680` | `camera_before_aim_mode_noop` | Empty camera call between camera_force_aim_button and camera_update_aim_mode. |
| `D_800DBFF5` | `gCameraSnapFramesView1` | Second byte of gCameraSnapFrames. The unrolled update decrements it when nonzero. |
| `D_800DBFF6` | `gCameraSnapFramesViews2And3` | The last two view counters start two bytes after gCameraSnapFrames. |

## Scene placement

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800C3614` | `gCutsceneCameraPositionX` | The actor placement path writes the X coordinate at gCutsceneCameraPacket plus 0x14. |
| `D_800C3618` | `gCutsceneCameraPositionY` | The Y coordinate at offset 0x18 is 96 units above the actor. |
| `D_800C361C` | `gCutsceneCameraPositionZ` | The Z coordinate at offset 0x1C includes the forward and sideways displacement. |
| `D_800C3624` | `gCutsceneCameraPitch` | The angle-mode placement path writes -180 to the field at offset 0x24, where cutscene placement also writes pitch. |
| `D_800C365C` | `gCutsceneEvent13Values` | Scene event kind 5, value 0x13 stores its argument at the scene slot. Scene setup and camera placement clear the byte. Its downstream meaning is unknown. |

## Outside the Molehole

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80088990` | `gMoleholeObjectAlpha` | Four current spring values sent to the placed objects after conversion to a byte. |
| `D_800889A0` | `gMoleholeTargetAlpha` | Each zone selects 192 when active and 255 otherwise. |
| `D_800889B0` | `gMoleholeAlphaVelocity` | Third argument to math_spring_to_target for each of the four springs. |
| `D_800889C0` | `gMoleholeZoneDescriptors` | Event query descriptors 0x4039 through 0x403C select the four camera zones. |
| `D_800889D0` | `gMoleholeObjectDescriptors` | Commands to descriptors 0x30E4 through 0x30E7 send the current alpha to the matching objects. |
