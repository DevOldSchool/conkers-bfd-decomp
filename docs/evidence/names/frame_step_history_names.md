# Frame timing and pause display

[Names and their evidence](README.md)

These US names await review.

In [the frame loop](../../../src/game/system/game_main_loop.c) frame_update_time_step records the incoming tick count before applying the time divisor. The two history bytes are reset together by [level initialization](../../../src/game/levels/level_start.c).

## Time step and history

The step tick accumulator and the divisor accumulator are different. The former retains a single odd tick across updates. The latter is local to the divisor branch. The history stores the floating time step after scaling.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800BE5E0` | `gFrameStepTicks` | The low bit carries into the next tick addition. Shifting the sum right by one gives gFrameSteps. |
| `D_800BE9B0` | `gDisplayTickPhase30` | The remainder of gDisplayTicks divided by 30. |
| `D_800BE619` | `gFrameHistoryIndex` | Selects the next slot in a circular array of ten time steps and wraps to zero after slot nine. |
| `D_800BE61A` | `gFrameHistoryCount` | Counts up to ten. During this initial period the smoothed values track the current step directly. |
| `D_800BE9B8` | `gSmoothedFrameTimeStep` | After the initial ten samples this is the sum of the history multiplied by 0.1. |
| `D_800BE9BC` | `gSmoothedFrameTimeStepInverse` | The corresponding reciprocal, with zero for a zero step. |

## View and overlay drawing

[The camera](../../../src/game/camera/camera_camera.c) clears pressed buttons when drawing is disabled. The name describes the two draw guards without assigning a cause. The pause effect uses the depth buffer as the copy and blur destination.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80084480` | `gViewDrawDisabled` | Both view_draw_level and view_draw_scene return before drawing when this flag is nonzero. Camera input also checks it. |
| `D_80082F90` | `sPauseBlurStage` | On pause the overlay copies the previous frame at stage zero and blurs through stage four. Leaving pause clears the stage. |
