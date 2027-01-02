# Expanding quads, ground marks and tiled images

[Names and their evidence](README.md)

These US names await review.

The [class table](../../../src/game/effects/effect_dispatch_and_lifetime.c) chooses the update,
draw and setup callbacks. The allocation size and the arguments to
each drawing command distinguish several kinds of quad. These names
describe the geometry and animation. None depends on identifying a
texture by eye.

The key argument is copied to byte 0xC by effect_create. This is the
byte compared with the event key by effect_destroy_by_key. A key
of 0xFF is common among the callers.

## Expanding quads

In [expanding_quads.c](../../../src/game/effects/expanding_quads.c), mode 2 turns
Y and Z by the first angle, then X and Z by the second. Both
constructors save byte 0x94. Its purpose remains unclear.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15165F80` | `expanding_quad_create` | Type 4. A heading of -1 keeps Y constant. Otherwise the sine and negative cosine set the horizontal direction of an upright quad. |
| `func_15166118` | `expanding_quad_create_rotated` | Also type 4. Stores two byte angles and chooses the third vertex calculation. |
| `func_15166204` | `expanding_quad_update` | Adds the growth rate times the tick count to the half-size. Removes the effect when the timer expires. |
| `func_15166268` | `expanding_quad_draw` | Uses the current buffer's four vertices. Slows the growth during the second half and reduces primitive alpha as the timer runs down. |
| `func_151668B8` | `expanding_quad_draw_setup` | Loads the next texture frame and selects the render mode before the type 4 draw loop. |
| `D_8008B3A0` | `gExpandingQuadSetupDL` | Start list in row 4. The renderer follows it with the texture setup callback. |
| `D_800DCE40` | `gExpandingQuadTexturePhase` | Saved frame value. Advances by 0x80 each setup and wraps at 0x500. |
| `D_800903F4` | `gExpandingQuadTexture` | The texture source in the type 4 setup callback. |
| `D_800903E0` | `gExpandingQuadTextureIds` | The five frame IDs referenced by gExpandingQuadTexture. Its phase advances by half a frame. |
| `D_800DD220` | `gEffectSetupTextureFrame` | Cleared in effect_draw_layer and passed to texture_source_load as the frame by the type 4 and 0xD callbacks. |
| `D_800DD224` | `gEffectSetupTextureWrapMode` | The layer sets this to 2 and type 4 changes it to 1. The loader passes it to the tile wrap calculation. |
| `D_800DD228` | `gEffectSetupTextureSource` | Cleared before a class draws. Both setup callbacks put the source address here. |
| `D_800DD230` | `gEffectSetupTextureOwner` | Address passed in the owner slot through texture_source_load to texture_source_resolve. |

## Three transformed strips

Compare the [three transforms and the vertex list](../../../src/game/effects/triple_strips.c).
The matrices are prepared at creation. The draw callback scrolls
texture coordinates as the timer runs down.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151669A0` | `triple_strip_create` | Type 0xD. Builds three fixed transforms at 0x40-byte intervals around the same position and sets a countdown. |
| `func_15166B50` | `triple_strip_update` | Decrements the countdown. On step 5 each transform supplies the position of a moving effect. At zero it destroys the parent. |
| `func_15166D68` | `triple_strip_draw` | Loads the three matrices in turn. For each one it changes six texture coordinates and emits four triangles. |
| `func_15166F6C` | `triple_strip_draw_setup` | Selects the class texture and loads it with the shared frame and wrap mode. |
| `func_15166FD8` | `triple_strip_restore_identity` | Loads gMatrixIdentity after the last draw in the class. |
| `D_8008B3E0` | `gTripleStripVertices` | Six vertices shared by the three draws. Two triangular ends at X = -400 and X = 0 supply the corners of the two faces. |
| `D_8008B440` | `gTripleStripSetupDL` | Start list for class 0xD, with the texture selected separately by the setup callback. |
| `D_8009054C` | `gTripleStripTexture` | Source passed to texture_source_load by the type 0xD setup. |
| `D_80090548` | `gTripleStripTextureIds` | The single frame table referenced by gTripleStripTexture. |

## Tiled images

The [creator](../../../src/game/effects/screen/tiled_image_effect.c) copies an opaque payload.
The [draw view](../../../include/game_effects.h) names its fields.
It shares the animated effect update table and wraps the frame at
the frame count shifted left eight bits.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15169900` | `tiled_image_effect_create` | Allocates 0x4C bytes for type 0x5E and copies the image parameters into the payload. |
| `func_15169968` | `tiled_image_effect_create_default` | Supplies 0xFF for the key. |
| `func_15169988` | `tiled_image_effect_update` | Calls the optional animation callback, advances the frame by a signed step and counts down a nonzero timer. |
| `func_15169A48` | `tiled_image_effect_draw` | Sets the colour, optional palette and render mode. Passes the rectangle and integer frame to image_draw_tiled. |

## Surface decals

The [two paths](../../../src/game/effects/ground/ground_decals.c) use the same
animation state. The triangle path selects a square coordinate
table by texture width. The flat path reads width and height
separately. Check the 5 fractional bits of the vertex texture
coordinates before interpreting the corner values as pixels.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15171CA0` | `decal_allocate` | Allocates type 0xF or 0x43 with four vertices. Records the lifetime, packed colour, texture, flags and frame step. |
| `func_15171D4C` | `decal_create` | Queries the ground for a sloped quad unless bit 1 requests a flat square at the supplied Y coordinate. |
| `func_15171F04` | `decal_create_on_triangle` | Builds the vertices directly from the supplied collision surface. Discards the effect if the projection fails. |
| `func_15171FC0` | `decal_update` | Advances the frame and counts down the lifetime. With bit 2 set it starts removal at the end of the animation. |
| `func_151720C4` | `decal_draw` | Extracts five bits per colour channel, fades with the timer and draws the four vertices using the selected texture. |
| `func_151725FC` | `decal_set_vertices_on_triangle` | Uses collision_triangle_slopes to build two surface axes. Rotates the texture coordinates by yaw minus 225 degrees. |
| `func_15172B20` | `decal_set_vertices_on_ground` | Offsets the query by heading and distance. Requires a surface and a ground height other than -10000 before placing the vertices. |
| `D_800A6FD0` | `gDecalTexcoords64` | Four corners with a 2048-unit side. The default case rotates about (1024, 1024). |
| `D_800A6FE0` | `gDecalTexcoords32` | For width 32 each side spans 1024 units. |
| `D_800A6FF0` | `gDecalTexcoords16` | For width 16 each side spans 512 units. |
| `D_8008CC30` | `gDecalSetupDL` | The list before decal draws in rows 0xF and 0x43. |
| `D_8008CC58` | `gDecalEndDL` | The list after both classes of decal draw. |

## Radial spikes

The [spike array](../../../src/game/effects/particles/radial_spikes.c) takes 0x780 bytes,
twelve records at a stride of 0xA0. The drawing loop advances both
a byte offset and an index. Each child has a matrix per frame buffer.
The [unit data map](../data-layout/game_unit_data.md) places the
local conversion factor immediately after the four vertices.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151875E0` | `radial_spikes_create` | Type 6. Divides 12 children into three groups of four with 90-degree spacing and random jitter. Each child gets its own travel speed and duration. |
| `func_15187978` | `radial_spikes_update` | Advances the child translations at decreasing speed. Frees the array after the parent timer turns negative. |
| `func_15187A98` | `radial_spikes_draw` | Places each child along its rotated X axis and scales primitive alpha by the fraction of its duration left. |
| `func_15187D6C` | `radial_spikes_rotation_yxz` | For child mode 1 the rows match Y, then X, then Z rotations with row vectors. Entry [1][2] is sin(x) and [0][2] is -sin(y) cos(x). |
| `D_8008D4F0` | `gRadialSpikesSetupDL` | Start list in row 6 of gEffectTypes. |
| `D_8008D520` | `gRadialSpikesEndDL` | End list for the same row. |
| `D_8008D538` | `gRadialSpikeVertices` | The shared point at X = -625 and three points at X = 625 form the three triangular faces. |
| `D_8008D578` | `sRadialSpikeRadiansPerDegree` | Function-local float. Each angle is multiplied by 0.017453292 before the sine and cosine calls. |

## Tumbling strips

The [falling and rising paths](../../../src/game/effects/scenery/tumbling_strips.c)
use opposite signs for vertical motion. The first subtracts speedY
and the second adds it. In the drawing path the low nibble of
viewMasks records views that have seen the strip. For type 8 the
high nibble records later rejections in those views. The
[point test](../../../src/game/rendering/view_frustum_test.c) uses the supplied
matrix and near and far planes.

The [texture definitions](../../../src/game/data/game_data_80090150.c)
give the frame counts. The [level caller](../../../src/game/placed_objects/cog_land_gears.c)
converts a random fraction to a frame number. The
[flock caller](../../../src/game/effects/scenery/creature_flock_models.c) chooses a frame
for each strip it scatters.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15179FE0` | `tumbling_strip_create` | Initializes a strip with random spin and horizontal speed. The caller in level_w1_cog_land_update asks for type 8 with texture frame 0 or 1. |
| `func_1517A1EC` | `tumbling_strip_update` | Advances position and all three angles. After the timer expires it reduces alpha. Type 8 can end early when the two view masks agree. |
| `func_1517A3A0` | `tumbling_strip_draw` | Tests the view for types 8 and 9. Builds a matrix for the selected buffer, sets primitive alpha and submits the six-vertex strip. |
| `func_1517A644` | `tumbling_strip_create_at_ground` | Type 9. Starts at ground height plus three with an upward speed and three random spin rates. |
| `func_1517A84C` | `tumbling_strip_update_landing` | Drops the strip back to its starting height and levels it. Sets a 60-tick fade on contact. |
| `func_1517A958` | `tumbling_strip_draw_setup` | Resets the cached alpha to -1 before the draws for types 8, 9, 0xC and 0x59. |
| `func_1517A9A8` | `tumbling_strip_load_frame` | Compares the frame against the render cache. Loads it with eight fractional bits on a change. |
| `func_1517AA20` | `tumbling_strip_scatter_at_ground` | The flock code passes a horizontal speed and a count. At speed 12 and up this requests strips at random XZ offsets around the target. |
| `func_1517AB7C` | `tumbling_strip_restore_view` | Row 0xC and row 0x59 call view_load_matrices after drawing. |
| `func_1510AEE0` | `view_point_outside_frustum` | Returns 1 on failure of a near, far, horizontal or vertical test. For an inside point it can return the remaining horizontal and vertical margins as fractions of depth. |
| `D_800DD450` | `gTumblingStripLastAlpha` | Compared with the effect alpha before issuing the primitive colour command. Reset once per class. |
| `D_8008CD90` | `gTumblingStripVertices` | Six positions with texture coordinates used by the four triangles. |
| `D_8008CDF0` | `gTumblingStripDL` | Loads the six vertices and draws four triangles with successive pairs sharing an edge. |
| `D_8008CE20` | `gTumblingStripDepthSetupDL` | Types 8 and 9. Selects the translucent render mode with depth testing before the shared material. |
| `D_8008CE40` | `gTumblingStripOverlaySetupDL` | Types 0xC and 0x59. Selects translucent rendering without the Z buffer before the same material. |
| `D_8008CE60` | `gTumblingStripMaterialDL` | Both setup lists call this list. It combines the texture with shade and primitive alpha and clears culling. |
| `D_80090614` | `gTumblingStripTexture` | Two 32 by 44 frames selected by the strip draw callback. |
| `D_8009060C` | `gTumblingStripTextureIds` | The frame table in gTumblingStripTexture. The level and scatter paths choose between its two entries. |

## Flat quad callbacks

Compare the [update](../../../src/game/effects/flat_quad_update.c) with
[the draw path](../../../src/game/effects/flat_quad_and_actor_velocity.c). The last byte passed
to texture_animate_frame selects such actions as clamping a frame
or reversing the step at a boundary. The [colour helpers](../../../src/game/effects/ground_effects_and_render_helpers.c)
can select a channel from either input or multiply by the scale.
The callback tables describe dispatch sites. Neither supplies a
live handler in this build.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1515BAE0` | `flat_quad_effect_update` | Type 0x61. Checks the timer, optional update callback and texture animation. Consults the expiry callback before destroying an expired quad. |
| `func_1515BBF0` | `flat_quad_effect_draw` | Computes both colours, selects the texture, combine mode and render mode, then draws two triangles through vertices 0 and 2. |
| `D_8008B050` | `gFlatQuadSetupDL` | Start list in row 0x61. |
| `D_8008B068` | `gFlatQuadEndDL` | End list in row 0x61. |
| `D_8008B078` | `gFlatQuadUpdateCallbacks` | Indexed by updateCallback when the signed index is not -1. Its only initializer is NULL. |
| `D_8008B07C` | `gFlatQuadExpiryCallbacks` | Indexed by expiredCallback after the expiry check. Its only initializer is NULL. |

## Scrolling view overlay

The [two rectangle commands](../../../src/game/effects/screen/scrolling_overlay.c) run
from zero to 0x500 by 0x3C0 in quarter pixels. That is 320 by 240
pixels. The texture steps are 0x400 and 0x200. For the list address
start at 0x800DCE50, skip 104 four-byte heads for group zero,
then another 60 heads.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151D26C0` | `scrolling_overlay_create` | Makes a type 0x3C in group 1 for a single view. Initializes phase, opacity and level to zero. |
| `func_151D2718` | `scrolling_overlay_fade_out` | Walks the group 1 list and sets a negative step only on nodes matching the view ID. |
| `func_151D275C` | `scrolling_overlay_update` | Ramps opacity, advances the texture phase modulo 256 and removes the node when the level leaves the range 0 through 300. |
| `func_151D2830` | `scrolling_overlay_draw` | Compares the view with the stored ID. Draws two textured rectangles with different texture steps and opacity, both offset by phase. |
| `D_800DD0E0` | `gScrollingOverlayList` | The address of gEffectLists[1][0x3C], the list walked by the fade request. |

## Impact camera and motion trail

Follow the [impact check](../../../src/game/effects/actors/actor_impact_effects.c) into
[the camera change](../../../src/game/camera/impact_camera_effect.c) and
[framebuffer blending](../../../src/game/effects/screen/framebuffer_motion_blur.c). The
camera update requests mode 2 with alpha 210, then scales that
alpha back to zero. The trail setter skips the Windmill without
expanded memory.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15104170` | `impact_camera_effect_create` | Called from impact_create_cheat_effects. Records owner, source and trigger mode in a type 0x64 effect. |
| `func_151041E4` | `impact_camera_effect_update` | Triggers on animation frame 19 or a countdown. Aims the owner's camera at the source, changes the time divisor, and later returns the view to the owner. |
| `func_1510448C` | `impact_camera_effect_draw` | Uses byte 0x1B of the same effect to scale the opacity of a black rectangle in view zero. |
| `func_151D66F0` | `motion_trail_set` | Stores the active alpha and mode. A zero mode disables the trail. Releasing the buffer clears its address. |
| `func_151D6418` | `motion_trail_blend_buffer` | Called before motion_trail_draw saves the next frame. Overlays the previous RGBA16 buffer four lines at a time with primitive alpha. |
