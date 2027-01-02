# Sight sprites, zoom limits and panel events

[Names and their evidence](README.md)

These US names await review.

Compare the [sight constructors and callbacks](../../../src/game/effects/effects_sight.c)
with the [screen dispatcher](../../../src/game/effects/screen/screen_effects.c).
The sprites share event slot 7. Sight event handling tests
for removal by camera or actor, then looks up another callback
with the payload selector. The texture numbers select entries
of [gTextureSources](../../../src/game/data/game_data_80090150.c).

## Zoom and flash

The payload flag 4 selects a cutscene track. In that mode
sight_get_zoom interpolates using the track value at offset
0x28 as a percentage. Otherwise it averages the camera's
two field of view offsets. Both paths clamp to the same
interval. A change updates the bar height or the positions
of the twelve markers, depending on the sprite's update slot.

The bar has selector 3. The flash lasts 35 time units. The
backing uses selector zero, no update and two more pixels
in each half size.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800AAC80` | `gSightZoomFlashColor` | Event 0x46 sets the bar to this opaque red before the return to normal. |
| `D_800AAC90` | `gSightZoomBarColors` | Five RGBA presets. Both initial bar color and destination of the flash. |
| `D_800AACE0` | `gSightZoomBackingColors` | The second sprite has no update and alpha 65 for all five styles. |
| `D_800AAD30` | `gSightZoomHalfWidths` | Half width before adding two for the backing. |
| `D_800AAD44` | `gSightZoomHalfHeights` | Half height before adding two for the backing. The bar subtracts one for the portion that varies. |
| `D_800AAD58` | `gSightZoomBarX` | Center X of both sprites. The first three styles use -90 and the last two use 37. |
| `D_800AAD6C` | `gSightMinZoomOffsets` | Lower bound on the camera's mean field of view offset. Side sprites use row 3 and panels row 4. |
| `D_800AAD94` | `gSightInverseZoomRanges` | Reciprocals of the distances from each minimum to zero. The second column is for exactly two views. |

## Aim and side sprites

The side sprite pair uses selectors 1 and 2. Event 0x37
checks both the camera and side before restarting a half
sine in Y and resetting the shared alpha progression.
Selector 2 shifts the pair 20 units higher.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8009098C` | `gSightCorner93TextureIds` | The four corners from sight_create_corners_5d with one view. |
| `D_80090990` | `gSightCorner101TextureIds` | The four corners from sight_create_corners_65 with one view. |
| `D_800909B8` | `gSightDotTextureIds` | Slot 100. Used at the center by sight_create_dot and sight_create_crosshair, and also by aim_marker_create. |
| `D_800909BC` | `gSightCorner114TextureIds` | Replaces 101 when the last view index is positive. |
| `D_800909C0` | `gSightCorner115TextureIds` | Replaces 93 when the last view index is positive. |
| `D_80090A2C` | `gSightSideReadyTextureIds` | Slot 123 takes the alpha that recovers toward 255 after a shot. |
| `D_80090A30` | `gSightSideShotTextureIds` | Slot 124 takes the complement of that alpha, so it appears on the shot. |
| `D_80090994` | `gSightZoomMarkerTextureIds` | Slot 153. Each marker's X and Y come from the angle around a radius of 55. |
| `D_80090998` | `gSightYawScaleTextureIds` | Slot 154. S scrolls by the negative yaw term. |
| `D_8009099C` | `gSightPitchScaleTextureIds` | Slot 155. T scrolls by the pitch term. |
| `D_80090A90` | `gSightVerticalMarkTextureIds` | Slot 156 appears at Y plus and minus 55. |
| `D_80090A94` | `gSightHorizontalMarkTextureIds` | Slot 157 appears at X plus and minus 55. |
| `D_80090A98` | `gSightDiagonalMarkTextureIds` | Slot 158 appears at all four sign combinations of X and Y at 44. |
| `D_80090AF0` | `gSightSingleSpriteTextureIds` | Slot 180 from sight_create_single_sprite with both half sizes 65. |

## Panel rows and events

The panel payload byte at 0x0D is 4 for the upper row and
5 for the lower row. Update 11 uses those values to choose
the sign of the vertical offset. Event 7 also consumes this
byte. The load at 0x151CAB54 uses 0x8008FC10 plus four times
the selector, reaching 0x8008FC20 and 0x8008FC24.

The C callback array only declares slots 0 through 3.
The two indexed reads go beyond that declaration. The two
words remain a separate object in source. Their US use can
be checked by sending a screen event to each row and observing
the address of the load. No direct reference to the second
symbol is needed.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008FC20` | `gSightPanelNullEvents` | The two words loaded by sight_event for selectors 4 and 5. Both reads return zero. |
| `D_8008FC28` | `gSightPanelTextures` | Four texture numbers for each row, selected left to right. The lower row sets the vertical flip bit. |
| `D_80090AF4` | `gSightPanelTexture181Ids` | Slot 181 at the left of both rows. |
| `D_80090AF8` | `gSightPanelTexture182Ids` | Slot 182 in the second column. |
| `D_80090AFC` | `gSightPanelTexture183Ids` | Slot 183 in the third column. |
| `D_80090B00` | `gSightPanelTexture184Ids` | Slot 184 at the right of both rows. |
