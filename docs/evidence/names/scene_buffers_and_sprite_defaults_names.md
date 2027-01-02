# Sky rendering, visibility and sprite defaults

[Names and their evidence](README.md)

These US names await review.

[Level model loading](../../../src/game/levels/level_model_and_collision.c) and
[sky setup](../../../src/game/levels/level_geometry.c) both keep pointers for later
rendering work. The two tables are independent. The model slot number
indexes the first one. The selected kind of sky decides what the second
pointer addresses.

The maintained assembly in [the sky renderer](../../../src/game/rendering/sky_visible_points.s)
and [the clip test](../../../src/game/rendering/visibility_triangle_filter.s) keeps the address labels.
The names in the US symbol map identify the same addresses in a fresh split.
The five assembly entries retain their original classification and calling
conventions. The names label the independent assembly spans as well as
the C callers.

## Model and sky rendering

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800B0E20` | `gLevelModelSecondaryRegions` | The loader adds the model base to a nonzero offset at +8, then saves the result by slot alongside the vertices and display lists. The [model evidence](../data-layout/us_unreferenced_model_normals.md) traces this second header pair and distinguishes the four saved pointers from their target data. |
| `D_800DBE80` | `gSkyData` | [Sky selection](../../../src/game/rendering/sky_render.c) frees the old allocation and loads folder 0xD into this pointer or generates a table of points there. The face renderer indexes tile bytes and [the gradient renderer](../../../src/game/rendering/sky_gradient.c) uses it as an image. |
| `D_800D35E8` | `gVisibilityVertexTests` | The [visibility pass](../../../src/game/rendering/visibility_triangle_filter.s) advances by four bytes per loaded vertex. It writes the sign of X, the side-plane result and the in-front result at offsets zero through two. Triangles read all three tests for each corner. |
| `D_800D3670` | `gVisibilityFarClipLimit` | Both [initial setup](../../../src/game/levels/level_music_and_views.c) and [a clip plane change](../../../src/game/rendering/view_projection.c) store 100 minus the far distance. The assembly loads the result into $f29 and sets OUT_FAR for a coordinate at or below that limit. |

## Drawing visible geometry

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150FB4C0` | `sky_emit_visible_points` | [The sky caller](../../../src/game/rendering/sky_points.c) sets the backdrop and supplies a display list and view matrix. The assembly transforms up to 8000 packed points and emits commands for the visible ones. |
| `func_150A515C` | `visibility_copy_side_tested_triangles` | The simpler filter in [the same assembly](../../../src/game/rendering/visibility_triangle_filter.s) enters this loop after setup. A triangle with a vertex inside the side planes or with vertices on opposite sides reaches the command store. The loop also restores the caller’s frame. |
| `D_8009F690` | `gVisibilityUnusedCopyPassValue` | The other filter loads 0.1 into $f13 as it switches to its copy pass. None of the paths through that pass read the register before the return. The name describes this load only. |
| `func_150A5378` | `visibility_filter_level_list` | [The level renderer](../../../src/game/rendering/level_draw.c) supplies a display list, a view matrix and one bit for the viewport. This entry walks the level tree and marks triangles for the copy pass. |
| `func_150A5708` | `visibility_copy_marked_triangles` | The second part of that same routine checks the marks as it copies commands. It restores the saved registers and returns the advanced output pointer. This is an internal continuation. |
| `func_150A5AB8` | `visibility_point_outcode` | The tree walk tests up to eight corners per node. This private helper takes integer coordinates in registers t0 through t2 and sets bits in t3 for the planes outside which the point lies. |

## Copied values and entry selection

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80095CC4` | `gGroundSpritePairDefaults` | The [constant data](../../../src/game/data/game_data_80095BE0.c) holds one byte for each of the 15 slots, all set to two. The [type initializer](../../../src/game/zones/zone_lights_and_ground_sprites.c) reads the byte even when it skips texture setup. |
| `D_800DDC20` | `gGroundSpriteSlotPairs` | The same initializer writes the slot default to both bytes in its row. The texture ID goes into gGroundSpriteTextureIds separately. The later use of this pair is unknown. |
| `D_8008CBF4` | `gParticleSquareUnusedValues` | [Square scatter](../../../src/game/effects/particles/particle_emitters_and_sprites.c) copies three floats into a local beside the size ranges and palette. The copy goes unread. The code uses a literal 143 for the base size. |
| `func_15161238` | `light_entry_passes_filter` | The [light unit](../../../src/game/effects/light.c) rejects a zero first word, a byte of 0xFF at +4 or the excluded entry itself. No caller establishes what those two fields mean. |
