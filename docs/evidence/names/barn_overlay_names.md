# Barn overlay commands and moving screen images

[Names and their evidence](README.md)

These US names await review.

[The cutscene interpreter](../../../src/game/cutscenes/cutscene_events.c)
maps event 0x42 subcommands 0, 1 and 3 through 9
to barn commands 1, 4, 2 and 5 through 10 respectively.
[The level update](../../../src/game/effects/screen/barn_overlay.c)
dispatches once per command. Selector 3 has no action.
The pulse and the ten stored images have separate lifetimes.

## Cutscene commands

Command 10 tests slots 6 and 7 before replacing them.
In both cases the original destroy call takes slot 5,
which has already received its new row. The two calls
and indices remain as written.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800D9890` | `gBarnOverlayCommand` | Event 0x42 writes this selector. The barn level update consumes it. Handlers set it back to 3. |
| `D_800D9894` | `gBarnOverlayPulse` | Receives the result of framebuffer_pulse_create. Commands 1 and 4 destroy a previous pulse if present. |
| `D_800D9898` | `gBarnOverlayImages` | Ten handles cleared at startup and walked for destruction by command 4. |
| `func_150B6C90` | `barn_overlay_start` | Command 1 replaces the red framebuffer pulse and clears the image handles. |
| `func_150B6D34` | `barn_overlay_stop_rows` | Command 2 sets the cycle count of the three scrolling rows to 1 to let them settle. |
| `func_150B6D78` | `barn_overlay_clear` | Command 4 destroys the pulse and each non-null image, clearing the slots. |
| `func_150B7484` | `barn_overlay_open_top` | Command 5 grows the top image at (60, 60) in slot 0 using callback 6. |
| `func_150B7560` | `barn_overlay_animate_top` | Command 6 removes slot 0 and starts the same grid in slot 3 with 15 frames and a step of 77. |
| `func_150B765C` | `barn_overlay_open_left` | Command 7 opens the panel at X 60 in slot 1. |
| `func_150B768C` | `barn_overlay_open_right` | Command 9 opens the panel at X 230 in slot 2. |
| `func_150B76BC` | `barn_overlay_open_panel` | Both lower panels grow at Y 170. The caller supplies the X position and the handle index. |
| `func_150B77A8` | `barn_overlay_scroll_left` | Command 8 replaces slot 1 with the scrolling texture in slot 4 and its surrounding panel in slot 8. |
| `func_150B791C` | `barn_overlay_scroll_right` | Command 10 replaces slot 2 with the three moving rows in slots 5 through 7 and the panel in slot 9. |

## Animated image callbacks

[The tiled image update](../../../src/game/effects/screen/tiled_image_effect.c)
dispatches before decrementing the timer. The first word
at 0x18 holds either a target frame or banner progress for
the right-hand rows. The other two words hold target Y and
the cycle count. Callback 7 instead reads the three words as
end point, duration and start point. Two markers use frame
zero from above and below. Two use frame one from the sides.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150B6DFC` | `barn_overlay_scroll_s` | Slot 4 adds 48 per tick to the texture S offset and resets it to -3072 above 2048. |
| `func_150B6E3C` | `barn_overlay_update_row` | Slot 5 cycles Y and frame. After the stop request it settles at the target frame and Y. The middle row switches to slot 8. |
| `func_150B709C` | `barn_overlay_move_banner` | Slot 8 moves the replacement image from (230, 170) to (146, 120) and repeats the alpha ramp there. |
| `func_150B71A8` | `tiled_image_grow_axes` | Slot 6 raises X scale by 256 per tick up to 4096. Only then does Y grow. |
| `func_150B7220` | `cutscene_create_sliding_markers` | Event 0x43 creates four red images approaching the supplied point from each axis. The scene index supplies the effect key. |
| `func_150B73F0` | `tiled_image_slide` | Slot 7 interpolates between two packed XY pairs using the fraction of time left in 16.16. |

## Image descriptors

All seven [texture sources](../../../src/game/data/game_data_80090150.c)
describe single tiles. Pixel dimensions come from the effect.
The top panel and the two side panels select grids larger than one tile.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800918DC` | `gBarnOverlayTopImage` | The 88 by 88 image shared by the opening and animated top panel. |
| `D_800918E8` | `gBarnOverlayPanelImage` | The 88 by 64 panel used on both sides. |
| `D_800918F4` | `gBarnOverlayScrollImage` | The 64 by 64 image with update slot 4. |
| `D_80091900` | `gBarnOverlayScrollStrip` | The 64 by 1 secondary source passed with the scrolling image. |
| `D_8009190C` | `gBarnOverlayRowImage` | Three 64 by 16 frames used in the three right-hand rows. |
| `D_80091918` | `gBarnOverlayBannerImage` | The middle row switches to this 128 by 16 image when the cycle counter reaches three. |
| `D_80091924` | `gCutsceneMarkerImage` | Two 16 by 16 frames for the vertical and horizontal markers. |
