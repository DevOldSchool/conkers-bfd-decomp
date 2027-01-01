# Queued HUD layouts

[Names and their evidence](README.md)

These US names await review.

[The HUD parser and draw loop](../../../src/game/ui/hud_layouts_and_ring_buffer.c) share a linked list of 0x5C-byte nodes. The startup call in [entrypoint.c](../../../src/game/entrypoint.c) clears the head. The normal draw loop frees nodes and then clears both links.

## Layout queue and formatting

The conversion begins at the space following the four-byte prefix. A copied percent sign replaces that space. The two entry points into this buffer have different argument lists.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15042D50` | `hud_init_layouts` | Startup clears the head and calls hud_draw_queued_layouts with a null display list to initialize style and queue state. |
| `D_800CBD64` | `gHudLayoutHead` | The first allocation sets this word. Drawing casts it back to a node pointer to start the traversal. |
| `D_800CBD68` | `gHudLayoutTail` | The parser links the next allocation through this node and advances the tail. Drawing resets both links. |
| `D_80085CC0` | `gHudFloatFormat` | The float conversion uses this buffer starting with two %s conversions and passes two empty strings before the double. |
| `D_80085CC4` | `gHudConversionFormat` | The parser builds a conversion here, four bytes into gHudFloatFormat. Integer and string substitutions use it directly. |

## Layout placement and style

The four bytes at node offsets 0x12 through 0x15 are copied from another group of globals. The draw loop here does not establish their role.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800CBD70` | `gHudLayoutX` | The position setter and positioned queue call set the horizontal coordinate for unattached nodes. |
| `D_800CBD72` | `gHudLayoutY` | The parser copies the vertical coordinate to unattached nodes and advances it by eleven for text. |
| `D_800CBD74` | `gHudLayoutFlags` | The flags setter supplies the byte copied into flagsRaw on each node. |
| `D_800CBD78` | `gHudLayoutObject` | The attachment call sets this address. The parser copies it into attachedObject and clears it after queuing. |
| `D_800CBD7C` | `gHudLayoutVerticalOffset` | Attached layouts use this signed offset when projecting the object position. |
| `D_800CBD80` | `gHudLayoutScale` | The scale setter writes the value copied or doubled by the parser. The draw loop restores 1.0. |
| `D_800CBD60` | `gHudPrimaryRed` | The red argument of hud_set_primary_rgba supplies primaryRed on each queued node. |
| `D_800CBD61` | `gHudPrimaryGreen` | The green argument supplies primaryGreen. |
| `D_800CBD62` | `gHudPrimaryBlue` | The blue argument supplies primaryBlue. |
| `D_800CBD63` | `gHudPrimaryAlpha` | The alpha argument supplies primaryAlpha, also used when pulsing the image. |

## Image selectors

An image uses a one-based selector. The animated record is 0xC8 bytes into the table, so selector 26 reaches it.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800859E0` | `gHudImageSelectors` | The draw loop indexes eight-byte records by kindSelector minus one and reads tile counts, scale, flags and the flat asset index. |
| `D_80085AA8` | `gHudAnimatedSelector` | This aliases record 25. Pointer equality with that entry selects the frame-dependent asset offset. |
