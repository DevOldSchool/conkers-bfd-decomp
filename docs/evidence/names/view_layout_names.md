# View layouts, screen bounds and depth projection

[Names and their evidence](README.md)

These US names await review.

[Startup](../../../src/game/levels/level_start.c)
selects the view count. [The layout builder](../../../src/game/rendering/multiplayer_view_layouts.c)
sets the last player index and fills the size and center arrays.
[View setup](../../../src/game/rendering/view_render_setup.c) allocates an
additional full layout for split screens. The player index
and the last index in the renderer occupy different words.

## Screen layout

The two-player width read at 0x800BE63C overlaps element 1
of the five-word array at 0x800BE638. Keep both declarations.
[The width calculation](../data-layout/game_476d0_float_constants.md)
uses the same denominator twice. See also
[the per-view scales](../../../src/game/rendering/level_draw.c).
The load at 0x800BE9EB selects the last byte of the signed word
at 0x800BE9E8. The [distant blast](../../../src/game/weapons/tracer_streams_and_blasts.c)
uses this byte as a shake index and loads the whole word to
look up the camera position for dust and debris. The byte also
selects a camera for [the distance test](../../../src/game/effects/liquids/actor_water_state_and_bubbles.c).

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80087280` | `gViewCountsByPlayerState` | Game startup indexes these eight counts with the initial player state word. Multiplayer levels override the count. |
| `D_800BE9E8` | `gPlayerViewLastIndex` | The selected count minus one. Used for camera effects and passed to views_init, which copies it to gViewLastIndex. |
| `D_800BE9EB` | `gPlayerViewLastIndexByte` | Three camera shakes and a camera distance test read the low byte of the same big-endian index. |
| `D_800BE638` | `gViewLayoutWidths` | Five widths from views_set_layouts. Entries 2 and 3 use half width. |
| `D_800BE63C` | `gTwoPlayerLayoutWidth` | The second entry of the width array, addressed separately by views_init when the last index is 1. |
| `D_800BE650` | `gViewLayoutHeights` | Five heights. Entries 1, 2 and 3 use half height. |
| `D_800BE6B8` | `gTwoPlayerWidthScale` | Ratio of the reduced width rounded down to a multiple of four to the width after subtracting two. Layout 1 applies it to the width and horizontal field of view. |
| `D_80082FA8` | `gViewLayoutBaseScaleX` | Five base values. Layout selects one for each view. The render code adjusts it by the ratio of current to base horizontal field of view. |
| `D_800BE62C` | `gViewports` | Holds the allocation address for 16 bytes per viewport. Both buffered copies are initialized from these Vp structures. |
| `func_1501AE94` | `view_bounds_fit_screen` | Checks the untrimmed bounds against the drawable area before clamping. |
| `func_1501AF44` | `view_clamp_screen_rect` | Clamps both X values to 2 through screen width minus 2 and both Y values to 0 through screen height. |
| `func_1501B0A0` | `view_adjust_layout_fov` | Projects the horizontal and vertical half extents back to angles and passes the offsets to view_set_field_of_view. |

## Projected camera target

[The obstacle camera](../../../src/game/camera/camera_obstacle_scan.c)
uses the look-at X and Z with an adjusted height. The projection
adds five pixels to each half extent and multiplies viewport Z
by 32. The outputs stay together in the original
[three-word allocation](../data-layout/game_unit_defined_globals.md).

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1501A764` | `view_project_to_viewport` | Transforms XYZ by the view projection matrix, divides by W and returns screen coordinates and scaled viewport depth. |
| `D_800DC1F0` | `gCameraTargetScreenX` | First projection output, clamped to left and right for the camera depth scan. |
| `D_800DC1F4` | `gCameraTargetScreenY` | Second projection output, clamped to top and bottom before selecting the depth row. |
| `D_800DC1F8` | `gCameraTargetDepth` | Third projection output. The camera scan takes it as the reference depth. |

## Display list setup

The [main display list](../../../src/main/data/main_data_8002C930.c)
is shared with GAME. Each frame starts with two segment commands,
a call to that list, a depth-buffer command and a viewport command.
[The loop](../../../src/game/system/game_main_loop.c)
and [graphics task setup](../../../src/game/cutscenes/cutscene_tracks.c)
consume the pending flags separately.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800BE614` | `gViewHeaderPending` | View setup sets this byte. The main loop calls display_list_write_header and clears it. |
| `D_800BE617` | `gViewCountPending` | Set at view setup. The graphics task receives the count in its high flags and the byte clears. |
| `D_800BE9D8` | `gDisplayListStarts` | The two pointers after the five header commands, used to initialize gDisplayListHead on the corresponding frames. |
| `D_8002C930` | `gViewSetupDL` | The header calls these five commands before selecting the depth buffer and viewport. They set geometry and other modes, synchronize and end. |
