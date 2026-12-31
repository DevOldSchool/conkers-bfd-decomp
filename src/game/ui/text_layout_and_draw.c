#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include <PR/gbi.h>
#include "game_render_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/ui/text_layout_and_draw.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_record_glyph_emitter_groups.md
 */

typedef struct TextGlyphMetrics {
    u8 width;
    u8 height;
    u8 xOffset;
    u8 yOffset;
} TextGlyphMetrics;

/*
 * This unit's .data from 0x80085930: the 95 characters font_glyph_index maps to glyph
 * indices, then pointers to the glyph bitmap and glyph metric buffers (95 x 224 and
 * 95 x 4 bytes in .bss), with end-of-object padding to 0x800859A0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */

u8 gGlyphCharacters[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ&\\^:,$\"=!.>#{([<-%+?})];/~'\304\344\326\366\334\374\337\300\340\302\342\307\347\311\351\310\353\312\352\313\352\316\356\317\357\324\364\333\364\331\372@";
GlyphBitmap *gGlyphBitmaps[] = { gFontGlyphPixels };
u8 *gGlyphMetrics[] = { gFontGlyphMetrics };

void text_icon_metrics(s32 code, s32 *width, s32 *height, f32 *lift, s32 *opaque, f32 *scale) {
    if ((code >= 0xA8) && (code < 0x100)) {
        *scale = 1.0f;
        switch (code) {
            case 0xA8:
            case 0xA9:
                *width = 0x20;
                *height = 0x12;
                *lift = 3.1f;
                *opaque = 1;
                break;
            case 0xAA:
            case 0xAB:
            case 0xAC:
            case 0xAD:
                *width = 0x20;
                *height = 0x1B;
                *lift = 2.0f;
                *opaque = 1;
                *scale = 0.603f;
                break;
            case 0xAE:
                *width = 0x10;
                *height = 0x11;
                *lift = -1.6f;
                *opaque = 1;
                break;
            case 0xAF:
            case 0xB0:
                *width = 0x2E;
                *height = 0x10;
                *lift = 2.0f;
                *opaque = 1;
                break;
            case 0xB6:
            case 0xB7:
            case 0xB8:
            case 0xB9:
                *width = 0x10;
                *height = 0xC;
                *lift = 2.0f;
                *opaque = 0;
                break;
            case 0xBA:
                *opaque = 0;
                *lift = 0.2f;
                *width = 0x37;
                *height = 0xC;
                break;
            case 0xB1:
                *width = 0x26;
                *height = 0x18;
                *lift = 2.0f;
                *opaque = 1;
                *scale = 0.726f;
                break;
            default:
                *width = 0xC;
                *height = 0x10;
                *lift = 2.0f;
                *opaque = 0;
                break;
        }
    } else {
        *lift = 0.0f;
        *width = 0;
        *height = 0;
    }
}

typedef struct TextIconSprite {
    u8 unk_0[6];
    s16 scaleX;
    s16 scaleY;
    u8 alpha;
    u8 unk_B[2];
    u8 flip;
    u8 unk_E[2];
    void *data;
} TextIconSprite;

s32 font_glyph_index(u8);
f32 cosf(f32);
s32 texture_source_load(s32, void *, s32, void *, s32, s32, s32, s32, s32);
s32 sprite_draw(s32, void *, f32, f32);

Gfx *text_draw(Gfx *dl, f32 x, f32 y, const u8 *text, u8 red, u8 green, u8 blue,
                                u8 alpha, f32 scaleX, f32 scaleY, s32 count) {
    u8 glyph;
    TextureSource *image;
    TextIconSprite sprite;
    s32 frame;
    GameRenderView *view;
    f32 sx;
    f32 sy;
    s32 width;
    s32 height;
    s32 prevWidth;
    s32 prevHeight;
    f32 off;
    s32 sw;
    s32 th;
    s32 dsdx;
    s32 i;
    s32 dtdy;
    f32 w;
    s32 phase;
    // RULE-EXCEPTION: compiler-deleted, the reference spills &text[i] to 0x90 (0x15041964) and gSpriteDrawEndDL to 0x94; without this initialiser the two slots swap. `iy = y;` before or at the top of the loop gives the same code
    s32 iy = y;
    f32 h;
    s32 overflow;
    s32 baseRed;
    s32 baseGreen;
    s32 baseBlue;
    u8 r;
    u8 g;
    u8 b;
    u8 baseAlpha;
    u8 wavePhase;
    f32 wobble;
    f32 pulse;
    s32 font;
    s32 draw;
    s32 offset;
    u8 c;
    Gfx *start;

    if (text == NULL) {
        return dl;
    }
    // RULE-EXCEPTION: interchangeable, the reference adds base then index (0x1504181C addu v1,t6,t8); &gViews[gViewCurrent] adds index then base and does not match
    view = (GameRenderView *)((u8 *)gViews + gViewCurrent * sizeof(GameRenderView));
    scaleX *= view->spriteScaleX;
    scaleY *= view->spriteScaleY;
    scaleX *= gScreenScaleX;
    scaleY *= gScreenScaleY;
    prevWidth = prevHeight = -1;
    width = 0;
    i = 0;
    gDPPipeSync(dl++);
    gDPSetPrimColor(dl++, 1, 0, red, green, blue, alpha);
    gTextPrimRed = red;
    gTextPrimGreen = green;
    gTextPrimBlue = blue;
    gTextPrimAlpha = alpha;
    gTextPulseEnabled = 0;
    gTextWaveEnabled = 0;
    r = red;
    g = green;
    b = blue;
    baseAlpha = alpha;
    baseRed = red;
    baseGreen = green;
    baseBlue = blue;
    wavePhase = 0;
    gTextWavePhase += gFrameTicks * 6;
    glyph = 0;
    pulse = 0.0f;
    sw = scaleX;
    th = scaleY;
    while (i < count) {
        start = dl;
        if (r != gTextPrimRed || g != gTextPrimGreen || b != gTextPrimBlue || baseAlpha != gTextPrimAlpha) {
            gTextPrimRed = r;
            gTextPrimGreen = g;
            gTextPrimBlue = b;
            gTextPrimAlpha = baseAlpha;
            alpha = gTextPrimAlpha;
            gDPSetPrimColor(dl++, 1, 0, gTextPrimRed, gTextPrimGreen, gTextPrimBlue, gTextPrimAlpha);
        }
        if (gTextPulseEnabled != 0) {
            red = gTextPrimRed;
            green = gTextPrimGreen;
            blue = gTextPrimBlue;
            alpha = (gTextPrimAlpha - 0x7F) * pulse + 127.0f;
            if (gTextPrimAlpha < alpha) {
                alpha = gTextPrimAlpha;
            }
            gDPSetPrimColor(dl++, 1, 0, red, green, blue, alpha);
        }
        if (gTextWaveEnabled != 0) {
            phase = gTextWavePhase + wavePhase;
            wobble = (cosf((phase & 0xFF) * 0.024543693f) + 1.0f) * 1.5f;
            wavePhase += 0x4E;
        }
        // RULE-EXCEPTION: frame, the reference reserves the word at 0x124 that no instruction touches; without this local the frame is 0x1b0 not 0x1b8. An unused u8 gives the same code
        c = text[i];
        if (c == 0xBC) {
            gTextControlCode = 0xFF;
        } else {
            font = 0;
            glyph = font_glyph_index(c);
            if (glyph >= 0xA1) {
                gTextControlCode = glyph;
            } else {
                gTextControlCode = 0xFF;
            }
        }
        switch (gTextControlCode) {
            case 0xA1:
                gTextPulseEnabled = 0;
                r = baseRed;
                g = baseGreen;
                b = baseBlue;
                gTextWaveEnabled = 0;
                break;
            case 0xA2:
                r = 0xFF;
                g = 0;
                b = 0;
                break;
            case 0xA3:
                r = 0;
                g = 0xFF;
                b = 0;
                break;
            case 0xA4:
                r = 0;
                g = 0;
                b = 0xFF;
                break;
            case 0xA5:
                r = 0xFF;
                g = 0xFF;
                b = 0;
                break;
            case 0xA6:
                gTextPulseEnabled = 1;
                gTextPulsePhase += gFrameTicks * 8;
                pulse = (cosf(gTextPulsePhase * 0.024543693f) + 1.0f) * 0.5f;
                break;
            case 0xA7:
                gTextWaveEnabled = 1;
                break;
            case 0xA8:
                image = &gTextIconA8;
                frame = 0;
                break;
            case 0xA9:
                image = &gTextIconA9;
                frame = 0;
                break;
            case 0xAE:
                image = &gTextIconAE;
                frame = 0;
                break;
            case 0xAF:
                image = &gTextIconAF;
                frame = 0;
                break;
            case 0xB0:
                image = &gTextIconB0;
                frame = 0;
                break;
            case 0xAA:
                image = &gTextIconAA;
                frame = 0;
                break;
            case 0xAB:
                image = &gTextIconAB;
                frame = 0;
                break;
            case 0xAC:
                image = &gTextIconAC;
                frame = 0;
                break;
            case 0xAD:
                image = &gTextIconAD;
                frame = 0;
                break;
            case 0xB2:
                image = &gTextIconB2;
                frame = (gTextIconPhase >> 8) & 3;
                break;
            case 0xB4:
                image = &gTextIconB4;
                frame = (gTextIconPhase >> 8) & 3;
                break;
            case 0xB3:
                image = &gTextIconB3;
                frame = (gTextIconPhase >> 8) & 3;
                break;
            case 0xB5:
                image = &gTextIconB5;
                frame = (gTextIconPhase >> 8) & 3;
                break;
            case 0xB6:
                image = &gTextIconB6;
                frame = 0;
                break;
            case 0xB7:
                image = &gTextIconB7;
                frame = 0;
                break;
            case 0xB8:
                image = &gTextIconB8;
                frame = 0;
                break;
            case 0xB9:
                image = &gTextIconB9;
                frame = 0;
                break;
            case 0xBA:
                image = &gTextIconBA;
                frame = 0;
                break;
            case 0xBB:
                image = &gTextIconBB;
                frame = (gTextIconPhase >> 10) & 1;
                break;
            case 0xB1:
                frame = (gTextIconPhase >> 8) % 10;
                image = &gTextIconB1;
                break;
        }
        gDPPipeSync(dl++);
        // RULE-EXCEPTION: uninitialised read, the reference loads font (0x15041EB0 lw t8,0x130(sp)) although the 0xBC path never stores it
        if (font != 1) {
            draw = 0;
            if (glyph == 0x60) {
                x += 4.0f * gScreenScaleX;
            } else if (glyph < 0xA1 || glyph >= 0xA8) {
                if (glyph >= 0xA8 && glyph < 0x100) {
                    f32 lift;
                    s32 opaque;
                    f32 scale;
                    f32 dx;
                    f32 dy;

                    text_icon_metrics(glyph, &width, &height, &lift, &opaque, &scale);
                    if (gTextWaveEnabled != 0) {
                        lift += wobble;
                    }
                    view = (GameRenderView *)((u8 *)gViews + gViewCurrent * sizeof(GameRenderView));
                    dx = view->spriteScaleX * ((width >> 1) * scale) * gScreenScaleX;
                    x += dx;
                    dy = view->spriteScaleY * ((height >> 1) * scale) * gScreenScaleY;
                    y += dy;
                    sprite.flip = 0;
                    sprite.alpha = alpha;
                    sprite.scaleX = scaleX * scale;
                    sprite.scaleY = scaleY * scale;
                    gSPDisplayList(dl++, gSpriteDrawSetupDL);
                    gSpriteSkipPrimColor = 1;
                    gDPSetOtherMode(dl++, G_AD_DISABLE | G_CD_MAGICSQ | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE | G_TL_TILE | G_TD_CLAMP | G_TP_NONE | G_CYC_1CYCLE | G_PM_NPRIMITIVE | 0xF,
                                    gRenderModes[0x19][0] | gRenderModes[0x19][1] | G_ZS_PRIM);
                    if (opaque == 0) {
                        gDPSetCombine(dl++, 0xFFB3FF, 0xFF65FEFF);
                    }
                    frame <<= 8;
                    dl = (Gfx *)texture_source_load((s32)dl, image, frame, &sprite, 0, 0, 0, 2, 3);
                    if (gSpriteTextureImage != 0x80000000) {
                        dl = (Gfx *)sprite_draw((s32)dl, &sprite, x, y - lift);
                    }
                    gSPDisplayList(dl++, gSpriteDrawEndDL);
                    gSPDisplayList(dl++, gTextDrawSetupDL);
                    gSpriteSkipPrimColor = 0;
                    y -= dy;
                    x += dx * 0.5f;
                } else {
                    draw = 1;
                }
            }
        } else {
            draw = 1;
        }
        if (draw) {
            GlyphBitmap **bank;

            width = ((TextGlyphMetrics *)gGlyphMetrics[font])[glyph].width;
            height = ((TextGlyphMetrics *)gGlyphMetrics[font])[glyph].height;
            sx = scaleX * 0.00024414062f;
            sy = scaleY * 0.00024414062f;
            off = 0.0f;
            if (gTextWaveEnabled != 0) {
                off += wobble;
            }
            x += ((TextGlyphMetrics *)gGlyphMetrics[font])[glyph].xOffset * gScreenScaleX * sx;
            y += (((TextGlyphMetrics *)gGlyphMetrics[font])[glyph].yOffset - off) * gScreenScaleY * sy;
            view = (GameRenderView *)((u8 *)gViews + gViewCurrent * sizeof(GameRenderView));
            if (view->left <= x + width * gScreenScaleX && x < view->right &&
                 view->top <= y + height * gScreenScaleY &&
                y < view->bottom) {
                // RULE-EXCEPTION: frame, the reference reserves a home at 0xe0 that no instruction touches; without this local the frame is 0x1b0 not 0x1b8, and an unused local does not match either
                bank = &gGlyphBitmaps[font];
                offset = glyph * 0xE0;
                dsdx = 0x400000 / sw;
                dtdy = 0x400000 / th;
                if (width != prevWidth || height != prevHeight) {
                    gDPSetTile(dl++, G_IM_FMT_I, G_IM_SIZ_8b, (width + 7) >> 3, 0, 3, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
                    gDPSetTileSize(dl++, 3, 0, 0, (((width + 7) & 0xFFF8) - 1) << 2, height << 2);
                }
                gDPSetTextureImage(dl++, G_IM_FMT_I, G_IM_SIZ_16b, 1, (u8 *)*bank + offset);
                gDPLoadBlock(dl++, 1, 0, 0, (((((width + 7) & 0xFFF8) * (height + 1)) + 1) >> 1) - 1, 0);
                w = width * sw / 4096;
                h = height * th / 4096;
                iy = y;
                gSPScisTextureRectangle(dl++, (s32)(x * 4), iy << 2, (s32)(x * 4 + w * 4), ((s32)h + iy) << 2, 3, 0,
                                        ((32 - (s32)((y - iy) * 32.0f)) * 4096) / th, dsdx, dtdy);
            }
            y -= (((TextGlyphMetrics *)gGlyphMetrics[font])[glyph].yOffset - off) * gScreenScaleY * sx;
            x += (((TextGlyphMetrics *)gGlyphMetrics[font])[glyph].width - 1) * gScreenScaleX * sy;
        }
        i++;
        prevWidth = width;
        prevHeight = height;
        if (dl != NULL) {
            overflow = (gDisplayListLimit < dl - gDisplayLists[gFrameBufferIndex]) ? 1 : 0;
            if (overflow) {
                gDPPipeSync(dl);
                return start;
            }
        }
    }
    return dl;
}

void text_measure(const u8 *text, s32 *width, s32 *height, s32 *depth) {
    s32 i;
    s32 lineHeight;
    s32 maxWidth;
    u8 glyph;
    s32 font;
    s32 draw;

    if (text != NULL) {
        *width = 0;
        *height = 0;
        *depth = 0;
        maxWidth = 0;
        lineHeight = 0;
        i = 0;
        if (*text == 0) {
            *height += 0xC;
        }
        while (text[i] != 0) {
            if (text[i] == 0xBC) {
                i += 2;
                continue;
            }
            font = 0;
            glyph = font_glyph_index(text[i]);
            // The compiler deletes this test, because font is always 0 here, so the ROM does not show it. The form follows
            // text_draw, which draws the same glyph codes and does run the test (0x15041EB0) (ruling of 2026-12-23).
            if (font != 1) {
                draw = 0;
                if (glyph == 0x60) {
                    *width += 4;
                    if (lineHeight < 0xC) {
                        lineHeight = 0xC;
                    }
                } else if (glyph < 0xA1 || glyph >= 0xA8) {
                    if (glyph >= 0xA8 && glyph < 0x100) {
                        s32 advance;
                        s32 glyphHeight;
                        f32 lift;
                        s32 opaque;
                        f32 scale;
                        s32 extent;

                        text_icon_metrics(glyph, &advance, &glyphHeight, &lift, &opaque, &scale);
                        *width += advance * scale;
                        extent = (s32)((s32)(glyphHeight * scale) - lift) + 1;
                        if (lineHeight < extent) {
                            lineHeight = extent;
                        }
                        if (*depth < lift) {
                            *depth = lift;
                        }
                    } else if (glyph < 0xA1) {
                        if (text[i] == '\n') {
                            if (maxWidth < *width) {
                                maxWidth = *width;
                            }
                            *width = 0;
                            if (lineHeight < 0xC) {
                                lineHeight = 0xC;
                            }
                            *height += lineHeight;
                            lineHeight = 0;
                        } else {
                            draw = 1;
                        }
                    }
                }
            } else {
                draw = 1;
            }
            if (draw) {
                *width += ((TextGlyphMetrics *)gGlyphMetrics[font])[glyph].width + ((TextGlyphMetrics *)gGlyphMetrics[font])[glyph].xOffset - 1;
                if (((TextGlyphMetrics *)gGlyphMetrics[font])[glyph].height + ((TextGlyphMetrics *)gGlyphMetrics[font])[glyph].yOffset >= lineHeight) {
                    lineHeight = ((TextGlyphMetrics *)gGlyphMetrics[font])[glyph].height + ((TextGlyphMetrics *)gGlyphMetrics[font])[glyph].yOffset;
                }
            }
            i++;
        }
        if (*width < maxWidth) {
            *width = maxWidth;
        }
        *height += lineHeight;
        *width *= gScreenScaleX;
        *height *= gScreenScaleY;
        *depth *= gScreenScaleX;
    }
}

s32 font_glyph_index(u8 code) {
    u8 folded;
    s32 index;

    folded = ((code >= 0x61) && (code < 0x7B)) ? code - 0x20 : code;
    if (code == 0x20) {
        return 0x60;
    }
    for (index = 0; index < 0x5F; index++) {
        if (folded == gGlyphCharacters[index]) {
            return index;
        }
    }
    return code;
}
