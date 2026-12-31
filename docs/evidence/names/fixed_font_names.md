# Fixed 8 by 12 font

[Names and their evidence](README.md)

These US names await review.

[The four routines and their data](../../../src/game/ui/font8x12.c) use the [F3DEX2 commands](../../../lib/ultralib/include/PR/gbi.h) G_TEXRECT, G_RDPHALF_1 and G_RDPHALF_2. The screen coordinates use two fractional bits. The texture coordinates use five, with steps of eight texels horizontally and twelve vertically between glyph origins. Both increments in the last command are 1 << 10.

The render tile has format 4 and size 0. Its far corner 0x0FC, 0x1FC gives inclusive texel coordinates 63, 127. The code does not establish when this font was displayed.

## Font data

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800848D0` | `gFont8x12Characters` | Eighty character codes in glyph order. The underscore appears twice. |
| `D_80084920` | `gFont8x12EmptyDisplayList` | The two commands between the characters and texture are G_NOOP and G_ENDDL. No caller is identified. |
| `D_80084930` | `gFont8x12Texture` | Both texture image commands in font8x12_setup point here. The 64 by 128 four-bit intensity tile occupies 4096 bytes. |

## Display list

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150412C0` | `font8x12_setup` | Loads the texture and sets up the render tile before returning the advanced command pointer. |
| `func_150413FC` | `font8x12_draw_text` | Consumes a zero-terminated string and emits a glyph every eight pixels. |
| `func_15041480` | `font8x12_glyph_index` | Scans the 80 entries from the beginning. Returns the first match or 80 when the search runs out. |
| `func_15041508` | `font8x12_draw_glyph` | Emits an eight by twelve texture rectangle. The index modulo eight gives the column and integer division gives the row. |
