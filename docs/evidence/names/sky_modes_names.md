# Sky modes, face selection and color storage

[Names and their evidence](README.md)

These US names await review.

[sky_init_level](../../../src/game/levels/level_geometry.c) interprets
the scene header. The mode selects a drawing function and the
selection identifies the tiled backdrop within mode 4.
[sky_draw_view](../../../src/game/rendering/sky_render.c) supplies
the camera position, pitch, yaw, roll and the draw limit for the
current view. The handlers consume different subsets of those
arguments.

## Backdrop modes

[Mode 1](../../../src/game/rendering/sky_points.c) calls the
[point renderer](../../../src/game/rendering/sky_visible_points.s) last.
Its C return type stays void. Mode 2 reads a different
interpretation of the same pointer in
[sky_gradient](../../../src/game/rendering/sky_gradient.c). The address
label D_800DBE80 remains in use by the point assembly.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1510FEA0` | `sky_draw_view` | Resets both sets of per-view colors, clears depth on the first view, adjusts the camera angles and dispatches through the scene mode. |
| `func_151103C8` | `sky_draw_solid` | Mode 0 fills the current view with the backdrop color and draws dividers for split views. |
| `func_150F9AB0` | `sky_draw_points` | Mode 1 clears the view to black, builds the view matrix and calls the point renderer. |
| `func_150D1810` | `sky_draw_gradient` | Mode 2 draws a four by 256 texture. Pitch scrolls its T coordinates and roll feeds the matrix. |
| `func_15110600` | `sky_draw_level_fill` | Mode 3 fills the screen inset by two pixels for the tunnel levels or Rock Solid during action 3. Otherwise it returns the input list. |
| `func_15111AF4` | `sky_draw_tiled` | Mode 4 selects the faces by pitch, yaw, level and limit. It emits any final partial batch after the face loop. |
| `D_800891D8` | `gSkyDrawCallbacks` | The five entries are indexed by the scene header mode. The point wrapper relies on the final assembly call's return register. |
| `func_151108C4` | `sky_get_draw_limit` | Returns a level-dependent limit from position, rotation, zones and cutscene state. Zero skips the mode callback. Mode 4 converts it to a row limit. |
| `func_15110544` | `sky_fill_rect` | Sets the color image and a packed RGBA5551 fill color before render_fill_rect. |
| `func_151106A8` | `sky_clear_depth` | On view zero sets the depth buffer as color image and fills with 0xFFFC. Also handles the view dividers and restores the color target. |
| `func_151102CC` | `sky_build_rotation` | Constructs the Y rotation and composes X then Z, from the yaw, pitch and roll supplied by the caller. |
| `func_15110360` | `sky_build_view_matrix` | Combines that rotation with the selected view matrix. Both the point renderer and lens flare projection use it. |

## Backdrop inputs

The [tile layout](../data-layout/us_tiled_view_edges.md)
has six columns and twelve rows per face. The first four faces
convert the limit to rows by rounding up after scaling by
12/320. The upper and lower faces bypass this conversion.
Barn Outside can reach the sixth face. Volcano Inside starts
at face 4.

The format map is indexed by the texture slot, column and row.
Selection 1 has an alternate run starting at 0x1673 on face 2,
columns 2 and 3 and rows 4 through 6. The replacement changes
the image index only. The format still comes from the same map.
The six panel records follow the order of the face loop.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1511172C` | `sky_set_selection` | Selection 1 switches to point mode. In mode 4, a changed selection releases the old map and loads its replacement from bank 0D. |
| `func_15111858` | `sky_generate_points` | Fills 8000 eight-byte records with the high halves of float coordinates, a random kind and alpha. |
| `func_15110CFC` | `sky_draw_face_tiles` | Walks texture columns within rows. Uses column times rows plus the row to index the image and format, batching four vertices per tile. |
| `D_80089130` | `gSkyFaceBaseSets` | Seven physical rows with five texture bases in each. |
| `D_800891BC` | `gSkyFaceBases` | The scene selection indexes these pointers. The final two point at physical rows 6 and 5 respectively. |
| `D_800A2DA0` | `sSkyFaces` | Six 360 by 360 panels. Opposite corner pairs identify the fixed axis. The last face reuses texture slot zero. |
| `D_800DBEA8` | `gSkyFillColor` | Three bytes initialized from the scene color. The solid and conditional fill modes read them as red, green and blue. |
| `D_800DBEAB` | `gSkyLoadBeyondLimit` | Set for Haunted House. A visible tile beyond the limit is loaded and then skipped before writing vertices. |
| `D_800DBEAC` | `gSkyUseHarbourReturnTiles` | Initialized from the Harbour Return task bit and also set by a cutscene. Selects six replacement tiles in selection 1 on face 2. |
| `D_800DBEB0` | `gSkyMatrices` | Allocated in 128-byte blocks per view. Both the tiled and gradient paths select a 64-byte matrix by view and frame buffer. |
| `D_800BE635` | `gSkyClearBlack` | A nonzero byte requests a full-screen black fill after depth clear and before mode selection. |
| `D_800C3681` | `gCutsceneSkipSky` | The cutscene command with value 0x7C sets this byte to the inverse of the supplied flag. Playback returns early when set. |
| `D_800C3682` | `gSkyUseDarkFill` | Cutscene command 0x84 controls the fixed fill with RGB 22, 28, 27 in place of the mode draw. |

## Color aliases

Each existing color array has four rows of three bytes.
The first byte is accessed through the array symbol. The
other eleven have individual address aliases. sky_draw_view
writes zero to all twelve bytes in each array. The names
use the view index followed by the color type and channel.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800D9B69` | `gView0PrimitiveGreen` | Byte 1 of gViewPrimitiveColors, row 0 and channel 1. |
| `D_800D9B6A` | `gView0PrimitiveBlue` | Byte 2 of gViewPrimitiveColors, row 0 and channel 2. |
| `D_800D9B6B` | `gView1PrimitiveRed` | Byte 3 of gViewPrimitiveColors, row 1 and channel 0. |
| `D_800D9B6C` | `gView1PrimitiveGreen` | Byte 4 of gViewPrimitiveColors, row 1 and channel 1. |
| `D_800D9B6D` | `gView1PrimitiveBlue` | Byte 5 of gViewPrimitiveColors, row 1 and channel 2. |
| `D_800D9B6E` | `gView2PrimitiveRed` | Byte 6 of gViewPrimitiveColors, row 2 and channel 0. |
| `D_800D9B6F` | `gView2PrimitiveGreen` | Byte 7 of gViewPrimitiveColors, row 2 and channel 1. |
| `D_800D9B70` | `gView2PrimitiveBlue` | Byte 8 of gViewPrimitiveColors, row 2 and channel 2. |
| `D_800D9B71` | `gView3PrimitiveRed` | Byte 9 of gViewPrimitiveColors, row 3 and channel 0. |
| `D_800D9B72` | `gView3PrimitiveGreen` | Byte 10 of gViewPrimitiveColors, row 3 and channel 1. |
| `D_800D9B73` | `gView3PrimitiveBlue` | Byte 11 of gViewPrimitiveColors, row 3 and channel 2. |
| `D_800D9B79` | `gView0EnvironmentGreen` | Byte 1 of gViewEnvironmentColors, row 0 and channel 1. |
| `D_800D9B7A` | `gView0EnvironmentBlue` | Byte 2 of gViewEnvironmentColors, row 0 and channel 2. |
| `D_800D9B7B` | `gView1EnvironmentRed` | Byte 3 of gViewEnvironmentColors, row 1 and channel 0. |
| `D_800D9B7C` | `gView1EnvironmentGreen` | Byte 4 of gViewEnvironmentColors, row 1 and channel 1. |
| `D_800D9B7D` | `gView1EnvironmentBlue` | Byte 5 of gViewEnvironmentColors, row 1 and channel 2. |
| `D_800D9B7E` | `gView2EnvironmentRed` | Byte 6 of gViewEnvironmentColors, row 2 and channel 0. |
| `D_800D9B7F` | `gView2EnvironmentGreen` | Byte 7 of gViewEnvironmentColors, row 2 and channel 1. |
| `D_800D9B80` | `gView2EnvironmentBlue` | Byte 8 of gViewEnvironmentColors, row 2 and channel 2. |
| `D_800D9B81` | `gView3EnvironmentRed` | Byte 9 of gViewEnvironmentColors, row 3 and channel 0. |
| `D_800D9B82` | `gView3EnvironmentGreen` | Byte 10 of gViewEnvironmentColors, row 3 and channel 1. |
| `D_800D9B83` | `gView3EnvironmentBlue` | Byte 11 of gViewEnvironmentColors, row 3 and channel 2. |
