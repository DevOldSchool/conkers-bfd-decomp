#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_42DD0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 */

typedef struct Game42DD0Range {
    u8 *start;
    u8 *end;
} Game42DD0Range;

extern Game42DD0Range gFontRomRanges[];
u8 *memory_alloc_block(s32, s32, s32, s32, s32);
void rom_read(s32, s32, s32, s32);
void memory_free(s32);
void font_decode_glyph(void *, s32, s32);

void font_load(s16 bank) {
    u8 *buffer;
    u8 *cursor;
    s32 index;

    buffer = memory_alloc_block(0x2800, 1, 2, 1, 0);
    rom_read((s32)gFontRomRanges[bank].start, (s32)buffer, (s32)gFontRomRanges[bank].end - (s32)gFontRomRanges[bank].start, 1);
    cursor = buffer;
    index = 0;
    while ((u32)(cursor + 0xF) < (u32)buffer + (u32)gFontRomRanges[bank].end - (u32)gFontRomRanges[bank].start) {
        font_decode_glyph(cursor, index, bank);
        cursor += (cursor[4] << 24) + (cursor[5] << 16) + (cursor[6] << 8) + cursor[7];
        index++;
    }
    memory_free((s32)buffer);
}
void font_decode_glyph(void *arg0, s32 glyph, s32 bank) {
    u8 *source = arg0;
    s32 x;
    s32 y;
    s32 input_offset;
    s32 row_stride;
    s32 swizzle;
    s32 shade;
    s32 run;
    s32 i;

    gGlyphMetrics[bank][glyph * 4] = source[0] + 1;
    gGlyphMetrics[bank][glyph * 4 + 1] = source[1] + 1;
    gGlyphMetrics[bank][glyph * 4 + 2] = source[2];
    gGlyphMetrics[bank][glyph * 4 + 3] = source[3];
    input_offset = 8;
    row_stride = (gGlyphMetrics[bank][glyph * 4] + 7) & 0xFFF8;

    for (x = 0; x < gGlyphMetrics[bank][glyph * 4]; x++) {
        gGlyphBitmaps[bank][glyph][x] = 0;
    }
    for (y = 1; y < gGlyphMetrics[bank][glyph * 4 + 1] + 1; y++) {
        if ((y & 1) == 0) {
            swizzle = 0;
        } else {
            swizzle = 4;
        }
        for (x = 0; x < gGlyphMetrics[bank][glyph * 4]; x++) {
            if (x == 0) {
                gGlyphBitmaps[bank][glyph][(x ^ swizzle) + y * row_stride] = 0;
            } else {
                run = (source[input_offset] & 0xF) + 1;
                shade = source[input_offset] & 0xF0;
                input_offset++;
                for (i = 0; i < run; i++) {
                    gGlyphBitmaps[bank][glyph][((x + i) ^ swizzle) + y * row_stride] = shade;
                }
                x += run - 1;
            }
        }
        for (; x < row_stride; x++) {
            gGlyphBitmaps[bank][glyph][(x ^ swizzle) + y * row_stride] = 0;
        }
    }
    for (x = 0; x < row_stride; x++) {
        gGlyphBitmaps[bank][glyph][x + y * row_stride] = 0;
    }
}

/*
 * This unit's complete .data section, 0x80082F80-0x80082F88 plus end-of-object padding to 0x80082F90.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game42DD0Range gFontRomRanges[] = { { (u8 *)0x40F10, (u8 *)0x42450 } };
