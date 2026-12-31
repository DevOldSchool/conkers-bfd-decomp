# Cutscene pictures and tiled image coordinates

[Names and their evidence](README.md)

These US names await review.

[Cutscene event 0x5C](../../../src/game/cutscenes/cutscene_events.c)
pairs the initial record with records 1, 2 and 3 for the same
image. These give the end, end of fade-in and start of fade-out.
The caller supplies the two fades and the remaining hold.
The first handler switches on the throne room and front end.
A second path calls the throne image builder directly.

## Cutscene event 0x5C

[The throne builder](../../../src/game/cutscenes/cutscene_throne_image.c)
and [the front end builder](../../../src/game/cutscenes/cutscene_frontend_image.c)
pack fade-in and hold into one word and fade-out and total
into the next. [The constructor](../../../src/game/effects/screen/tiled_image_effect.c)
copies 0x3C bytes to offset 0x10. The four halfwords start
at 0x18 and the countdown at 0x24. The value 10000 in
the third private word has no observed role in this fade.
Both builders leave the blend byte unwritten.

[The callbacks](../../../src/game/levels/throne_room_image_fade.c)
run before the timer decrements. When the time left
exceeds hold plus fade-out, alpha is the elapsed fraction
of fade-in times 255. It stays at 255 until fade-out,
then takes the remaining fraction of fade-out times 255.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150F5420` | `cutscene_create_throne_image` | Builds a tiled picture at (146, 100). Selector zero chooses the boot image and a fade. The other selectors add a scale change. |
| `func_1510A930` | `cutscene_create_frontend_image` | Builds a tiled picture with the same two horizontal tiles as the small boot image. Sets fixed X and Y scales and requests the fade alone. |
| `func_150F5590` | `tiled_image_scale_and_fade` | Slot 9 sets both scale factors to 4096 minus four times the remaining timer, then calls the fade. |
| `func_150F55C8` | `tiled_image_fade` | Slot 10 reads the four packed halfwords and sets alpha during the three intervals. |

## Menu and cutscene image sources

[The menu draws](../../../src/game/ui/menu_and_hud_draw.c)
use the grids directly. See also the
[descriptor and resource ranges](../data-layout/us_unreferenced_grid_artwork.md).

[The tiled draw](../../../src/game/rendering/sprite_drawing.c)
establishes the distinction between scale and dimensions.
It divides 4194304 by the factors at 0x38 and 0x3A
for the texture steps. It divides the pixel dimensions
at 0x3C and 0x3E by the usable tile size, rounding up,
to count columns and rows. With border flag 0x10 in
the effect, a 32 by 64 tile contributes 30 by 62.
The halfword at 0x34 adds to S and the one at 0x36
extends the rectangle's right edge. Each successive frame
skips one whole grid of image IDs.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800917EC` | `gBootTopImage` | The two tiles at (146, 28) in the boot screen. The front end also uses this image in its cutscene. |
| `D_800917F8` | `gBootMainImage` | A 5 by 6 grid used in the boot screen, demo screen and cutscene selector zero. |
| `D_80091804` | `gDemoBottomColorImage` | A 5 by 2 RGBA32 grid at (146, 203) in the demo screen. |
| `D_80091810` | `gDemoBottomIntensityImage` | The I8 grid at the same position with the same dimensions. |
| `D_8009181C` | `gEndPictureColorImage` | An 8 by 3 RGBA32 grid at (146, 108) in the end picture. |
| `D_80091828` | `gEndPictureIntensityImage` | The I8 grid drawn over the same rectangle. |
| `D_80091930` | `gThroneImage1` | Selector one takes 270 by 124 pixels from 9 by 2 bordered tiles. |
| `D_80091948` | `gThroneImage2` | Selector two takes 240 by 186 pixels from 8 by 3 bordered tiles. |
| `D_8009193C` | `gThroneImageDefault` | Selectors other than zero, one or two take 270 by 124 pixels from this grid. |
