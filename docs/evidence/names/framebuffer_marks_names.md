# Framebuffer squares

[Names and their evidence](README.md)

These US names await review.

[Both routines](../../../src/game/rendering/framebuffer_squares.c) add a horizontal offset to column 200 and use gScreenWidth as the row stride, starting at row 225.

## Direct framebuffer writes

The solid loop sets the opposite buffer pointer once, before both loops. It leaves that pointer on the depth buffer at the end of each iteration. Later pixels therefore write a temporary color to depth, then clear it. The outlined version keeps three separate pointers throughout. The names describe the pixels written without assuming what caused a marker to be shown.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15040D9C` | `framebuffer_draw_solid_square` | Fills an eight by eight square in the current framebuffer with 0xF800 and clears depth. Only the first pixel also goes to the other framebuffer. |
| `func_15040FCC` | `framebuffer_draw_outlined_square` | Writes the same color along all four edges, clears the six by six interior in both buffers and zeroes depth throughout. |
