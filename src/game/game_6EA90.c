#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include <PR/gbi.h>

/*
 * Reviewed source unit: src/game/game_6EA90.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_record_glyph_emitter_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150428D4
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game6EA90Glyph {
    u8 width;
    u8 height;
    u8 xOffset;
    u8 yOffset;
} Game6EA90Glyph;

/*
 * This unit's .data from 0x80085930: the 95 characters func_15042C40 maps to glyph
 * indices, then pointers to the glyph bitmap and glyph metric buffers (95 x 224 and
 * 95 x 4 bytes in .bss), with end-of-object padding to 0x800859A0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
extern u8 D_800C68B0[][224];
extern u8 D_800CBBD0[];

u8 D_80085930[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ&\\^:,$\"=!.>#{([<-%+?})];/~'\304\344\326\366\334\374\337\300\340\302\342\307\347\311\351\310\353\312\352\313\352\316\356\317\357\324\364\333\364\331\372@";
/* The typedef keeps IDO's symbol size at one pointer; `u8 (*x[])[224]` is recorded as 224 bytes. */
typedef u8 Game6EA90GlyphBitmap[224];
Game6EA90GlyphBitmap *D_80085990[] = { D_800C68B0 };
u8 *D_80085994[] = { D_800CBBD0 };

void func_150415E0(s32 arg0, s32 *arg1, s32 *arg2, f32 *arg3, s32 *arg4, f32 *arg5) {
    if ((arg0 >= 0xA8) && (arg0 < 0x100)) {
        *arg5 = 1.0f;
        switch (arg0) {
            case 0xA8:
            case 0xA9:
                *arg1 = 0x20;
                *arg2 = 0x12;
                *arg3 = 3.1f;
                *arg4 = 1;
                break;
            case 0xAA:
            case 0xAB:
            case 0xAC:
            case 0xAD:
                *arg1 = 0x20;
                *arg2 = 0x1B;
                *arg3 = 2.0f;
                *arg4 = 1;
                *arg5 = 0.603f;
                break;
            case 0xAE:
                *arg1 = 0x10;
                *arg2 = 0x11;
                *arg3 = -1.6f;
                *arg4 = 1;
                break;
            case 0xAF:
            case 0xB0:
                *arg1 = 0x2E;
                *arg2 = 0x10;
                *arg3 = 2.0f;
                *arg4 = 1;
                break;
            case 0xB6:
            case 0xB7:
            case 0xB8:
            case 0xB9:
                *arg1 = 0x10;
                *arg2 = 0xC;
                *arg3 = 2.0f;
                *arg4 = 0;
                break;
            case 0xBA:
                *arg4 = 0;
                *arg3 = 0.2f;
                *arg1 = 0x37;
                *arg2 = 0xC;
                break;
            case 0xB1:
                *arg1 = 0x26;
                *arg2 = 0x18;
                *arg3 = 2.0f;
                *arg4 = 1;
                *arg5 = 0.726f;
                break;
            default:
                *arg1 = 0xC;
                *arg2 = 0x10;
                *arg3 = 2.0f;
                *arg4 = 0;
                break;
        }
    } else {
        *arg3 = 0.0f;
        *arg1 = 0;
        *arg2 = 0;
    }
}

typedef struct Game6EA90Sprite {
    u8 unk_00[6];
    s16 scaleX;
    s16 scaleY;
    u8 alpha;
    u8 unk_0B[2];
    u8 flip;
    u8 unk_0E[2];
    void *data;
} Game6EA90Sprite;

typedef struct Game6EA90View {
    u8 unk_00[0x14];
    f32 scaleX;
    f32 scaleY;
    u8 unk_1C[8];
    f32 top;
    f32 bottom;
    f32 left;
    f32 right;
    u8 unk_34[0x14C];
} Game6EA90View;

s32 func_15042C40(u8);
f32 func_15047C00(f32);
s32 func_15094F70(s32, void *, s32, void *, s32, s32, s32, s32, s32);
s32 func_15095A48(s32, void *, f32, f32);
extern f32 D_800380A0;
extern f32 D_800380A4;
extern s32 D_80082FA4;
extern Game6EA90View *D_800BE628;
extern s32 D_800BE9E4;
extern u8 D_800BE9C0;
extern s32 D_800BE9C8[];
extern s32 D_800BEBA4;
extern u8 D_800CBD50;
extern u8 D_800CBD57;
extern u8 D_800CBD58;
extern u8 D_800CBD59;
extern u8 D_800CBD5A;
extern u8 D_800CBD5B;
extern u8 D_800CBD5C;
extern u8 D_800CBD5D;
extern u8 D_800CBD5E;
extern u16 D_800CBD4E;
extern u32 D_800D2CA0;
extern u8 D_800D2DAB;
extern s32 D_800A4AC8[][2];
extern u8 D_800859A0[];
extern Gfx D_800873D0[];
extern Gfx D_80087408[];
extern u8 D_800915DC[];
extern u8 D_800915EC[];
extern u8 D_800915FC[];
extern u8 D_8009160C[];
extern u8 D_8009161C[];
extern u8 D_8009162C[];
extern u8 D_8009163C[];
extern u8 D_8009164C[];
extern u8 D_8009165C[];
extern u8 D_80091690[];
extern u8 D_800916AC[];
extern u8 D_800916C8[];
extern u8 D_800916E4[];
extern u8 D_80091700[];
extern u8 D_80091710[];
extern u8 D_80091720[];
extern u8 D_80091730[];
extern u8 D_80091740[];
extern u8 D_80091750[];
extern u8 D_80091764[];

Gfx *func_150417AC(Gfx *dl, f32 x, f32 y, u8 *text, u8 red, u8 green, u8 blue,
                                u8 alpha, f32 scaleX, f32 scaleY, s32 count) {
    u8 glyph;
    u8 *image;
    Game6EA90Sprite sprite;
    s32 frame;
    Game6EA90View *view;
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
    // RULE-EXCEPTION: compiler-deleted, the reference spills &text[i] to 0x90 (0x15041964) and D_80087408 to 0x94; without this initialiser the two slots swap. `iy = y;` before or at the top of the loop gives the same code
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
    // RULE-EXCEPTION: interchangeable, the reference adds base then index (0x1504181C addu v1,t6,t8); &D_800BE628[D_80082FA4] adds index then base and does not match
    view = (Game6EA90View *)((u8 *)D_800BE628 + D_80082FA4 * sizeof(Game6EA90View));
    scaleX *= view->scaleX;
    scaleY *= view->scaleY;
    scaleX *= D_800380A0;
    scaleY *= D_800380A4;
    prevWidth = prevHeight = -1;
    width = 0;
    i = 0;
    gDPPipeSync(dl++);
    gDPSetPrimColor(dl++, 1, 0, red, green, blue, alpha);
    D_800CBD57 = red;
    D_800CBD58 = green;
    D_800CBD59 = blue;
    D_800CBD5A = alpha;
    D_800CBD5B = 0;
    D_800CBD5D = 0;
    r = red;
    g = green;
    b = blue;
    baseAlpha = alpha;
    baseRed = red;
    baseGreen = green;
    baseBlue = blue;
    wavePhase = 0;
    D_800CBD5E += D_800BE9E4 * 6;
    glyph = 0;
    pulse = 0.0f;
    sw = scaleX;
    th = scaleY;
    while (i < count) {
        start = dl;
        if (r != D_800CBD57 || g != D_800CBD58 || b != D_800CBD59 || baseAlpha != D_800CBD5A) {
            D_800CBD57 = r;
            D_800CBD58 = g;
            D_800CBD59 = b;
            D_800CBD5A = baseAlpha;
            alpha = D_800CBD5A;
            gDPSetPrimColor(dl++, 1, 0, D_800CBD57, D_800CBD58, D_800CBD59, D_800CBD5A);
        }
        if (D_800CBD5B != 0) {
            red = D_800CBD57;
            green = D_800CBD58;
            blue = D_800CBD59;
            alpha = (D_800CBD5A - 0x7F) * pulse + 127.0f;
            if (D_800CBD5A < alpha) {
                alpha = D_800CBD5A;
            }
            gDPSetPrimColor(dl++, 1, 0, red, green, blue, alpha);
        }
        if (D_800CBD5D != 0) {
            phase = D_800CBD5E + wavePhase;
            wobble = (func_15047C00((phase & 0xFF) * 0.024543693f) + 1.0f) * 1.5f;
            wavePhase += 0x4E;
        }
        // RULE-EXCEPTION: frame, the reference reserves the word at 0x124 that no instruction touches; without this local the frame is 0x1b0 not 0x1b8. An unused u8 gives the same code
        c = text[i];
        if (c == 0xBC) {
            D_800CBD50 = 0xFF;
        } else {
            font = 0;
            glyph = func_15042C40(c);
            if (glyph >= 0xA1) {
                D_800CBD50 = glyph;
            } else {
                D_800CBD50 = 0xFF;
            }
        }
        switch (D_800CBD50) {
            case 0xA1:
                D_800CBD5B = 0;
                r = baseRed;
                g = baseGreen;
                b = baseBlue;
                D_800CBD5D = 0;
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
                D_800CBD5B = 1;
                D_800CBD5C += D_800BE9E4 * 8;
                pulse = (func_15047C00(D_800CBD5C * 0.024543693f) + 1.0f) * 0.5f;
                break;
            case 0xA7:
                D_800CBD5D = 1;
                break;
            case 0xA8:
                image = D_800915DC;
                frame = 0;
                break;
            case 0xA9:
                image = D_800915EC;
                frame = 0;
                break;
            case 0xAE:
                image = D_800915FC;
                frame = 0;
                break;
            case 0xAF:
                image = D_8009160C;
                frame = 0;
                break;
            case 0xB0:
                image = D_8009161C;
                frame = 0;
                break;
            case 0xAA:
                image = D_8009162C;
                frame = 0;
                break;
            case 0xAB:
                image = D_8009163C;
                frame = 0;
                break;
            case 0xAC:
                image = D_8009164C;
                frame = 0;
                break;
            case 0xAD:
                image = D_8009165C;
                frame = 0;
                break;
            case 0xB2:
                image = D_800916AC;
                frame = (D_800CBD4E >> 8) & 3;
                break;
            case 0xB4:
                image = D_800916C8;
                frame = (D_800CBD4E >> 8) & 3;
                break;
            case 0xB3:
                image = D_800916E4;
                frame = (D_800CBD4E >> 8) & 3;
                break;
            case 0xB5:
                image = D_80091700;
                frame = (D_800CBD4E >> 8) & 3;
                break;
            case 0xB6:
                image = D_80091710;
                frame = 0;
                break;
            case 0xB7:
                image = D_80091720;
                frame = 0;
                break;
            case 0xB8:
                image = D_80091730;
                frame = 0;
                break;
            case 0xB9:
                image = D_80091740;
                frame = 0;
                break;
            case 0xBA:
                image = D_80091750;
                frame = 0;
                break;
            case 0xBB:
                image = D_80091764;
                frame = (D_800CBD4E >> 10) & 1;
                break;
            case 0xB1:
                frame = (D_800CBD4E >> 8) % 10;
                image = D_80091690;
                break;
        }
        gDPPipeSync(dl++);
        // RULE-EXCEPTION: uninitialised read, the reference loads font (0x15041EB0 lw t8,0x130(sp)) although the 0xBC path never stores it
        if (font != 1) {
            draw = 0;
            if (glyph == 0x60) {
                x += 4.0f * D_800380A0;
            } else if (glyph < 0xA1 || glyph >= 0xA8) {
                if (glyph >= 0xA8 && glyph < 0x100) {
                    f32 lift;
                    s32 opaque;
                    f32 scale;
                    f32 dx;
                    f32 dy;

                    func_150415E0(glyph, &width, &height, &lift, &opaque, &scale);
                    if (D_800CBD5D != 0) {
                        lift += wobble;
                    }
                    view = (Game6EA90View *)((u8 *)D_800BE628 + D_80082FA4 * sizeof(Game6EA90View));
                    dx = view->scaleX * ((width >> 1) * scale) * D_800380A0;
                    x += dx;
                    dy = view->scaleY * ((height >> 1) * scale) * D_800380A4;
                    y += dy;
                    sprite.flip = 0;
                    sprite.alpha = alpha;
                    sprite.scaleX = scaleX * scale;
                    sprite.scaleY = scaleY * scale;
                    gSPDisplayList(dl++, D_800873D0);
                    D_800D2DAB = 1;
                    gDPSetOtherMode(dl++, G_AD_DISABLE | G_CD_MAGICSQ | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE | G_TL_TILE | G_TD_CLAMP | G_TP_NONE | G_CYC_1CYCLE | G_PM_NPRIMITIVE | 0xF,
                                    D_800A4AC8[0x19][0] | D_800A4AC8[0x19][1] | G_ZS_PRIM);
                    if (opaque == 0) {
                        gDPSetCombine(dl++, 0xFFB3FF, 0xFF65FEFF);
                    }
                    frame <<= 8;
                    dl = (Gfx *)func_15094F70((s32)dl, image, frame, &sprite, 0, 0, 0, 2, 3);
                    if (D_800D2CA0 != 0x80000000) {
                        dl = (Gfx *)func_15095A48((s32)dl, &sprite, x, y - lift);
                    }
                    gSPDisplayList(dl++, D_80087408);
                    gSPDisplayList(dl++, D_800859A0);
                    D_800D2DAB = 0;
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
            Game6EA90GlyphBitmap **bank;

            width = ((Game6EA90Glyph *)D_80085994[font])[glyph].width;
            height = ((Game6EA90Glyph *)D_80085994[font])[glyph].height;
            sx = scaleX * 0.00024414062f;
            sy = scaleY * 0.00024414062f;
            off = 0.0f;
            if (D_800CBD5D != 0) {
                off += wobble;
            }
            x += ((Game6EA90Glyph *)D_80085994[font])[glyph].xOffset * D_800380A0 * sx;
            y += (((Game6EA90Glyph *)D_80085994[font])[glyph].yOffset - off) * D_800380A4 * sy;
            view = (Game6EA90View *)((u8 *)D_800BE628 + D_80082FA4 * sizeof(Game6EA90View));
            if (view->left <= x + width * D_800380A0 && x < view->right && view->top <= y + height * D_800380A4 &&
                y < view->bottom) {
                // RULE-EXCEPTION: frame, the reference reserves a home at 0xe0 that no instruction touches; without this local the frame is 0x1b0 not 0x1b8, and an unused local does not match either
                bank = &D_80085990[font];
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
            y -= (((Game6EA90Glyph *)D_80085994[font])[glyph].yOffset - off) * D_800380A4 * sx;
            x += (((Game6EA90Glyph *)D_80085994[font])[glyph].width - 1) * D_800380A0 * sy;
        }
        i++;
        prevWidth = width;
        prevHeight = height;
        if (dl != NULL) {
            overflow = (D_800BEBA4 < (((s32)dl - D_800BE9C8[D_800BE9C0]) >> 3)) ? 1 : 0;
            if (overflow) {
                gDPPipeSync(dl);
                return start;
            }
        }
    }
    return dl;
}

#if 0 /* CONKER_DEFERRED_CANDIDATE func_150428D4 CURRENT (4150) */
void func_150428D4(u8 *arg0, s32 *arg1, s32 *arg2, s32 *arg3) {
    s32 sp68;
    s32 sp64;
    s32 sp60;
    f32 sp5C;
    s32 sp58;
    f32 sp54;
    s32 temp_a0;
    s32 temp_s3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_s0;
    s32 var_s5;
    s32 var_t0;
    u8 *temp_v0_4;
    u8 *var_s2;
    u8 var_a0;
    u8 var_v0;
    u8 *temp_v0_5;

    if (arg0 != NULL) {
        *arg1 = 0;
        *arg2 = 0;
        *arg3 = 0;
        var_s5 = 0;
        var_s0 = 0;
        if (*arg0 == 0) {
            *arg2 += 0xC;
        }
        var_s2 = arg0;
        if (*arg0 != 0) {
            var_a0 = *var_s2;
            var_v0 = var_a0;
            do {
                if (var_v0 == 0xBC) {
                    var_s2 += 2;
                } else {
                    temp_v0 = func_15042C40(var_a0);
                    temp_v1 = temp_v0 & 0xFF;
                    temp_s3 = temp_v0 & 0xFF;
                    var_t0 = 0;
                    if (temp_v1 == 0x60) {
                        *arg1 += 4;
                        if (var_s0 < 0xC) {
                            var_s0 = 0xC;
                        }
                    } else if ((temp_v1 < 0xA1) || (temp_v1 >= 0xA8)) {
                        if ((temp_v1 >= 0xA8) && (temp_v1 < 0x100)) {
                            sp68 = 0;
                            func_150415E0(temp_s3, &sp64, &sp60, &sp5C, &sp58, &sp54);
                            var_t0 = sp68;
                            *arg1 = (s32) ((f32) *arg1 + ((f32) sp64 * sp54));
                            temp_v0_2 = (s32) ((f32) (s32) ((f32) sp60 * sp54) - sp5C) + 1;
                            if (var_s0 < temp_v0_2) {
                                var_s0 = temp_v0_2;
                            }
                            if ((f32) *arg3 < sp5C) {
                                *arg3 = (s32) sp5C;
                            }
                        } else if (temp_v1 < 0xA1) {
                            if (*var_s2 == 0xA) {
                                temp_v0_3 = *arg1;
                                if (var_s5 < temp_v0_3) {
                                    var_s5 = temp_v0_3;
                                }
                                *arg1 = 0;
                                if (var_s0 < 0xC) {
                                    var_s0 = 0xC;
                                }
                                *arg2 += var_s0;
                                var_s0 = 0;
                            } else {
                                var_t0 = 1;
                            }
                        }
                    }
                    var_s2 += 1;
                    if (var_t0 != 0) {
                        temp_v1_2 = temp_s3 * 4;
                        temp_v0_4 = D_80085994[0] + temp_v1_2;
                        *arg1 = (*arg1 + temp_v0_4[0] + temp_v0_4[2]) - 1;
                        temp_v0_5 = D_80085994[0] + temp_v1_2;
                        temp_a0 = temp_v0_5[3] + temp_v0_5[1];
                        if (temp_a0 >= var_s0) {
                            var_s0 = temp_a0;
                        }
                    }
                }
                var_a0 = *var_s2;
                var_v0 = var_a0;
            } while (var_a0 != 0);
        }
        if (*arg1 < var_s5) {
            *arg1 = var_s5;
        }
        *arg2 += var_s0;
        *arg1 = (s32) ((f32) *arg1 * D_800380A0);
        *arg2 = (s32) ((f32) *arg2 * D_800380A4);
        *arg3 = (s32) ((f32) *arg3 * D_800380A0);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_150428D4 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_6EA90/func_150428D4.s")

s32 func_15042C40(u8 arg0) {
    u8 c;
    s32 i;

    c = ((arg0 >= 0x61) && (arg0 < 0x7B)) ? arg0 - 0x20 : arg0;
    if (arg0 == 0x20) {
        return 0x60;
    }
    for (i = 0; i < 0x5F; i++) {
        if (c == D_80085930[i]) {
            return i;
        }
    }
    return arg0;
}
