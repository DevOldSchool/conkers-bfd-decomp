# Level vertex colors and palette blending

[Names and their evidence](README.md)

These US names await review.

[Level setup](../../../src/game/effects/level_effect_setup.c) calls [the palette builder](../../../src/game/rendering/level_vertex_colors.c). [The blending code](../../../src/game/rendering/level_vertex_color_blend.c) reads the saved colors when updating the live vertices.

## Capturing the original colors

Scene flag 1 includes level vertices and flag 2 includes placed objects. Flag 4 requests copies in the order of each group's indices. This permits an original color to be recovered even after a previous blend overwrites the destination vertex.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150127B0` | `level_colors_init` | During level loading, scene flags select the copies to allocate before the first color blend. |
| `func_15012C84` | `level_colors_append_vertices` | Appends the first three color bytes from each vertex and advances a shared vertex count. |
| `D_800BE510` | `gLevelVertexPalettes` | Four pointers into the packed RGB allocation. Each populated level vertex array starts at the current count times three. |
| `D_800BE524` | `gObjectPaletteStarts` | Each placed object receives its first RGB triple index or 0xFFFF for no source vertices. |
| `D_800BE528` | `gPaletteVertexCount` | The append cursor counts vertices. Each contributes three bytes. |
| `D_800BE520` | `gLevelGroupPalettes` | When flag 4 is set these separate RGB triples are indexed by model, color group and position within the group. |

## Environment colors

In the SDK GBI definitions G_SETENVCOLOR is 0xFB and G_ENDDL is 0xDF. The scan compares the signed opcode byte with -5 and -33. Alpha is omitted.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15012ED8` | `level_colors_scan_environment` | Scans the first level display list for G_SETENVCOLOR commands up to G_ENDDL. |
| `D_800BE530` | `gLevelEnvColors` | Stores the high three bytes of each environment color command's second word. |
| `D_800BE550` | `gLevelEnvColorIndices` | Stores the command index of each saved RGB triple. |
| `D_800BE564` | `gLevelEnvColorCount` | Starts at zero and advances once per environment color command. |

## Blending

Group 255 expands to the entire model. The channel result adds the signed difference times weight, shifted right by eight, to the original color. A weight of zero restores that color.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151739B0` | `level_colors_blend_groups` | Looks up vertex indices and blends each original RGB triple toward the group's color using an eight-bit fractional weight. |
| `func_15173C60` | `level_colors_blend` | Selects model zero, the main level vertex array and either a single group or all groups. |
| `func_15173C90` | `object_blend_vertex_colors` | Resolves a placed object by ID, clears the high model flag and selects that object's vertices in the current frame buffer. |
