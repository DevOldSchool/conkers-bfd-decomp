# Camera setup from the scene header

[Names and their evidence](README.md)

These US names await review.

[camera_init](../../../src/game/camera/camera_setup.c) passes the view to the [dispatch function](../../../src/game/camera/level_camera_callbacks.c). The byte at 0x0E of the scene header selects a row. Row 0 skips initialization by the level. This table has 27 entries. The separate camera update selector follows at 0x0F.

The [level survey](level_functions.md#callback-tables) identified the rows used by the 67 US scene headers. A check of the reconstructed u8_0E fields finds no selection of rows 18, 19, 20 or 26. Their names describe the settings each applies. Rows 18 through 20 choose distance presets 1, 2 and 3 respectively. All three enable mask 0xF and select angle preset 1. Row 26 enables only bits 0 and 2, starts at distance preset 2 and sets bit 0x4000, which enables the actor depth test when the movement mode allows it.

The partial camera structures agree with [Camera](../../../include/types.h). In particular availableModes is at 0x84, angleOffsetPreset at 0x134, distancePreset at 0x1B4 and allowedPresets at 0x1E0. The writes at 0x348, 0x34C and 0x374 set target height, default height and target distance. The normal path through [camera_apply_distance_preset](../../../src/game/camera/camera_camera.c) sets these from the table. Other paths depend on movement mode and the followed actor. Cog Land sets them directly to 230, 230 and 290. The tank initializer sets them to 117, 117 and 370.

## Table and dispatch

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80082B40` | `gLevelCameraInitCallbacks` | The scene camera initializer byte indexes this table. Its first nonzero slot sets up Cog Land. |
| `func_15005A60` | `camera_run_level_init` | Reads the selector once, skips zero and passes the view to the chosen function. |

## Rows with no US scene assignment

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15005EE0` | `camera_init_distance_2_angle_1` | Row 19 applies distance 2 with all four presets available, then selects angle preset 1. |
| `func_15005F20` | `camera_init_distance_3_angle_1` | Row 20 does the same for distance 3. |
| `func_15006170` | `camera_init_presets_0_and_2` | Row 26 uses mask 5, applies distance 2 and enables the 0x4000 depth check. |

## Per-view camera point setup

The [point setup](../../../src/game/camera/camera_fixed_point.c) precedes the scene call. No reader here establishes the purpose of the individual fields. The caller passes an actor in addition to the two declared parameters of the definition. The existing prototype exception remains in place.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151298C0` | `camera_init_point_state` | Called by camera_init with the view and resource before the scene callback. Only initializes state if gCameraPointCount is nonzero. |
| `D_800DC028` | `gCameraPointInitStates` | The writes use a stride of 0x24 and the camera's view index. They set the halfword at 2 to 0 and the floats at 4 and 8 to -1 and 1/90. |
