# Font metrics, inline icons and screen scaling

[Names and their evidence](README.md)

These US names await review.

[text_draw and text_measure](../../../src/game/ui/text_layout_and_draw.c)
share the character lookup and inline icon dimensions.
The [font decoder](../../../src/game/ui/font_loading.c) supplies the
four-byte metric records and bitmap slots used by both paths.
The lookup tests 95 entries in order, so the first occurrence of
a repeated byte wins. The names preserve the original fallback
for unmapped characters.

## Font lookup and shared scale

The scale variables are written in [video_init](../../../src/main/init_39C0.c)
and read in GAME. Both US symbol lists carry the same addresses.
The [five commands](../../../src/game/data/game_data_800859A0.c)
are also used by the [HUD](../../../src/game/ui/hud_layouts_and_ring_buffer.c).

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15042C40` | `font_glyph_index` | Folds ASCII lowercase, returns 0x60 for space and searches gGlyphCharacters. Unmatched bytes pass through, including the icon controls. |
| `func_150415E0` | `text_icon_metrics` | Returns width, height, vertical lift, the opaque flag and scale for codes 0xA8 through 0xFF. Outside that range only width, height and lift are zeroed. |
| `D_800C68B0` | `gFontGlyphPixels` | First pointer in gGlyphBitmaps. One 224-byte slot per glyph. The decoder pads each row to a multiple of eight and swaps halves of alternate rows. |
| `D_800CBBD0` | `gFontGlyphMetrics` | First pointer in gGlyphMetrics. The decoder writes width and height plus one, then X and Y offsets, four bytes per glyph. |
| `D_800380A0` | `gScreenScaleX` | video_init divides gScreenWidth by 292. Text measurement applies it to width and depth. The drawing path multiplies the horizontal scale by it. |
| `D_800380A4` | `gScreenScaleY` | video_init divides gScreenHeight by 216. Applied to measured height and vertical drawing scale. |
| `D_800859A0` | `gTextDrawSetupDL` | Five commands for text rendering. The HUD and text box paths issue it before text. The glyph loop restores it after an inline sprite. |

## Drawing state

[level_update_scenery](../../../src/game/levels/level_scenery_callbacks.c) advances the
shared icon clock. The wave and pulse phases have separate write sites
inside text_draw.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800CBD4E` | `gTextIconPhase` | The scenery update increments this halfword by ticks shifted left six. The icon path shifts it by eight or ten to choose a frame. |
| `D_800CBD50` | `gTextControlCode` | Receives a code at or above 0xA1 or the 0xFF sentinel. The following switch chooses a text effect or image. |
| `D_800CBD57` | `gTextPrimRed` | Red component compared and written with the primitive color. Control 0xA2 selects red. |
| `D_800CBD58` | `gTextPrimGreen` | Green component. Control 0xA3 selects green. |
| `D_800CBD59` | `gTextPrimBlue` | Blue component. Control 0xA4 selects blue. |
| `D_800CBD5A` | `gTextPrimAlpha` | The alpha from the caller, also the upper bound on the pulse. |
| `D_800CBD5B` | `gTextPulseEnabled` | Set by 0xA6 and cleared on entry and by 0xA1. Enables alpha modulation. |
| `D_800CBD5C` | `gTextPulsePhase` | Advances by eight times the frame ticks at the 0xA6 control and feeds the pulse cosine. |
| `D_800CBD5D` | `gTextWaveEnabled` | Set by 0xA7 and cleared on entry and by 0xA1. Enables a moving vertical offset. |
| `D_800CBD5E` | `gTextWavePhase` | Advances by six times the frame ticks in text_draw and combines with the running phase for each character. |

## Inline icons

The suffix is the control byte in hexadecimal. The
[selector check](../../../scripts/texture_cpu_glyphs.py) resolves
all 20 arms against the [source and ID tables](../../../src/game/data/game_data_80090150.c).
It verifies 42 frame selections including the four-word lists with a
count byte of three. The [C button comparison](../data-layout/us_texture_referenced_sources.md)
identifies the four images for AA through AD as a group. The
[menu text codec](../../../scripts/menu_text_codec.py) also maps B6
through B9 by their descriptor addresses.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800915DC` | `gTextIconA8` | Control 0xA8 selects this 32 by 32 source with count byte 0. |
| `D_800915D8` | `gTextIconA8Ids` | Texture IDs for 0xA8, always frame zero. |
| `D_800915EC` | `gTextIconA9` | Control 0xA9 selects this 32 by 32 source with count byte 0. |
| `D_800915E8` | `gTextIconA9Ids` | Texture IDs for 0xA9, always frame zero. |
| `D_8009162C` | `gTextIconAA` | Control 0xAA selects this 32 by 32 source with count byte 0. The resource is one of the four C buttons. |
| `D_80091628` | `gTextIconAAIds` | Texture IDs for 0xAA, always frame zero. |
| `D_8009163C` | `gTextIconAB` | Control 0xAB selects this 32 by 32 source with count byte 0. The resource is one of the four C buttons. |
| `D_80091638` | `gTextIconABIds` | Texture IDs for 0xAB, always frame zero. |
| `D_8009164C` | `gTextIconAC` | Control 0xAC selects this 32 by 32 source with count byte 0. The resource is one of the four C buttons. |
| `D_80091648` | `gTextIconACIds` | Texture IDs for 0xAC, always frame zero. |
| `D_8009165C` | `gTextIconAD` | Control 0xAD selects this 32 by 32 source with count byte 0. The resource is one of the four C buttons. |
| `D_80091658` | `gTextIconADIds` | Texture IDs for 0xAD, always frame zero. |
| `D_800915FC` | `gTextIconAE` | Control 0xAE selects this 16 by 32 source with count byte 0. |
| `D_800915F8` | `gTextIconAEIds` | Texture IDs for 0xAE, always frame zero. |
| `D_8009160C` | `gTextIconAF` | Control 0xAF selects this 32 by 16 source with count byte 0. |
| `D_80091608` | `gTextIconAFIds` | Texture IDs for 0xAF, always frame zero. |
| `D_8009161C` | `gTextIconB0` | Control 0xB0 selects this 32 by 16 source with count byte 0. |
| `D_80091618` | `gTextIconB0Ids` | Texture IDs for 0xB0, always frame zero. |
| `D_80091690` | `gTextIconB1` | Control 0xB1 selects this 32 by 32 source with count byte 10. |
| `D_80091668` | `gTextIconB1Ids` | Texture IDs for 0xB1, ten positions with a return through the middle four IDs. |
| `D_800916AC` | `gTextIconB2` | Control 0xB2 selects this 16 by 16 source with count byte 3. |
| `D_8009169C` | `gTextIconB2Ids` | Texture IDs for 0xB2, frames 0 through 3 despite the count byte of 3. |
| `D_800916E4` | `gTextIconB3` | Control 0xB3 selects this 16 by 16 source with count byte 3. |
| `D_800916D4` | `gTextIconB3Ids` | Texture IDs for 0xB3, frames 0 through 3 despite the count byte of 3. |
| `D_800916C8` | `gTextIconB4` | Control 0xB4 selects this 16 by 16 source with count byte 3. |
| `D_800916B8` | `gTextIconB4Ids` | Texture IDs for 0xB4, frames 0 through 3 despite the count byte of 3. |
| `D_80091700` | `gTextIconB5` | Control 0xB5 selects this 16 by 16 source with count byte 3. |
| `D_800916F0` | `gTextIconB5Ids` | Texture IDs for 0xB5, frames 0 through 3 despite the count byte of 3. |
| `D_80091710` | `gTextIconB6` | Control 0xB6 selects this 16 by 16 source with count byte 1. |
| `D_8009170C` | `gTextIconB6Ids` | Texture IDs for 0xB6, always frame zero. |
| `D_80091720` | `gTextIconB7` | Control 0xB7 selects this 16 by 16 source with count byte 1. |
| `D_8009171C` | `gTextIconB7Ids` | Texture IDs for 0xB7, always frame zero. |
| `D_80091730` | `gTextIconB8` | Control 0xB8 selects this 16 by 16 source with count byte 1. |
| `D_8009172C` | `gTextIconB8Ids` | Texture IDs for 0xB8, always frame zero. |
| `D_80091740` | `gTextIconB9` | Control 0xB9 selects this 16 by 16 source with count byte 1. |
| `D_8009173C` | `gTextIconB9Ids` | Texture IDs for 0xB9, always frame zero. |
| `D_80091750` | `gTextIconBA` | Control 0xBA selects this 32 by 16 source with count byte 1. |
| `D_8009174C` | `gTextIconBAIds` | Texture IDs for 0xBA, always frame zero. |
| `D_80091764` | `gTextIconBB` | Control 0xBB selects this 16 by 16 source with count byte 2. |
| `D_8009175C` | `gTextIconBBIds` | Texture IDs for 0xBB, the slower alternating pair. |
