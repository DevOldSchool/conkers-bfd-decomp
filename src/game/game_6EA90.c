#include "types.h"

/*
 * Reviewed source unit: src/game/game_6EA90.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_record_glyph_emitter_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150417AC
 * - func_150428D4
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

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
typedef struct Game6EA90Command {
    u32 w0;
    u32 w1;
} Game6EA90Command;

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

typedef struct Game6EA90SpriteState {
    u8 unk_00[6];
    s16 scaleX;
    s16 scaleY;
    s8 alpha;
    u8 unk_0B[2];
    u8 flip;
    u8 unk_0E[0xE];
} Game6EA90SpriteState;

s32 func_15042C40(u8);
f32 func_15047C00(f32);
Game6EA90Command *func_15094F70(Game6EA90Command *, u8 *, s32, Game6EA90SpriteState *, s32, s32, s32, s32, s32);
Game6EA90Command *func_15095A48(Game6EA90Command *, Game6EA90SpriteState *, f32, f32);
extern s32 D_80082FA4;
extern f32 D_800380A0;
extern f32 D_800380A4;
extern u8 D_800859A0[];
extern u8 D_800873D0[];
extern u8 D_80087408[];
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
extern s32 D_800A4AC8[];
extern Game6EA90View *D_800BE628;
extern u8 D_800BE9C0;
extern Game6EA90Command *D_800BE9C8[];
extern s32 D_800BE9E4;
extern s32 D_800BEBA4;
extern u16 D_800CBD4E;
extern u8 D_800CBD50;
extern u8 D_800CBD57;
extern u8 D_800CBD58[4];
extern u8 D_800CBD5C;
extern u8 D_800CBD5D;
extern u8 D_800CBD5E;
extern s32 D_800D2CA0;
extern u8 D_800D2DAB;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_150417AC CURRENT (61017) */
Game6EA90Command *func_150417AC(Game6EA90Command *gdl, f32 x, f32 y, u8 *text, u8 r, u8 g, u8 b, u8 a, f32 scaleX,
                                f32 scaleY, s32 length) {
    u8 *sprite;
    u8 glyph;
    Game6EA90SpriteState state;
    s32 frame;
    s32 w;
    s32 h;
    s32 prevW;
    s32 prevH;
    s32 i;
    s32 red;
    s32 green;
    s32 blue;
    s32 alphaBase;
    u8 phase;
    f32 wobble;
    f32 pulse;
    s32 font;
    s32 plain;
    f32 lift;
    s32 kind;
    f32 size;
    f32 advanceX;
    f32 advanceY;
    u8 *cursor;
    Game6EA90View *view;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 alpha;
    u8 *metrics;
    f32 sx;
    f32 sy;
    f32 offsetY;
    f32 fy;
    s32 dsdx;
    s32 dtdy;
    s32 xl;
    s32 yl;
    s32 xh;
    s32 yh;
    s32 s;
    s32 t;
    s32 lrs;
    f32 px;
    f32 py;

    if (text == NULL) {
        return gdl;
    }
    view = &D_800BE628[D_80082FA4];
    alpha = a;
    prevH = -1;
    prevW = -1;
    w = 0;
    i = 0;
    gdl->w0 = 0xE7000000;
    gdl->w1 = 0;
    gdl++;
    gdl->w0 = 0xFA000100;
    gdl->w1 = (r << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | (alpha & 0xFF);
    gdl++;
    D_800CBD57 = r;
    D_800CBD58[0] = g;
    D_800CBD58[1] = b;
    D_800CBD58[2] = alpha;
    D_800CBD58[3] = 0;
    D_800CBD5D = 0;
    cr = r;
    cg = g;
    cb = b;
    alphaBase = alpha;
    red = r;
    green = g;
    blue = b;
    phase = 0;
    D_800CBD5E += D_800BE9E4 * 6;
    glyph = 0;
    pulse = 0.0f;
    if (length > 0) {
        cursor = text + i;
        scaleX = scaleX * view->scaleX * D_800380A0;
        scaleY = scaleY * view->scaleY * D_800380A4;
        do {
            if (D_800CBD57 != cr || D_800CBD58[0] != cg || D_800CBD58[1] != cb || D_800CBD58[2] != alphaBase) {
                D_800CBD57 = cr;
                D_800CBD58[0] = cg;
                D_800CBD58[1] = cb;
                D_800CBD58[2] = alphaBase;
                alpha = alphaBase;
                gdl->w0 = 0xFA000100;
                gdl->w1 = (D_800CBD57 << 24) | (D_800CBD58[0] << 16) | (D_800CBD58[1] << 8) | D_800CBD58[2];
                gdl++;
            }
            if (D_800CBD58[3] != 0) {
                u32 faded = (u32)((D_800CBD58[2] - 0x7F) * pulse + 127.0f) & 0xFF;

                alpha = faded;
                if (D_800CBD58[2] < faded) {
                    alpha = D_800CBD58[2];
                }
                gdl->w0 = 0xFA000100;
                gdl->w1 = (D_800CBD57 << 24) | ((D_800CBD58[0] & 0xFF) << 16) | ((D_800CBD58[1] & 0xFF) << 8) |
                          (alpha & 0xFF);
                gdl++;
            }
            if (D_800CBD5D != 0) {
                wobble = (func_15047C00(((D_800CBD5E + phase) & 0xFF) * 0.024543693f) + 1.0f) * 1.5f;
                phase += 0x4E;
            }
            if (*cursor == 0xBC) {
                D_800CBD50 = 0xFF;
            } else {
                font = 0;
                glyph = func_15042C40(*cursor);
                if (glyph >= 0xA1) {
                    D_800CBD50 = glyph;
                } else {
                    D_800CBD50 = 0xFF;
                }
            }
            switch (D_800CBD50) {
                case 0xA1:
                    D_800CBD58[3] = 0;
                    cr = red;
                    cg = green;
                    cb = blue;
                    D_800CBD5D = 0;
                    break;
                case 0xA2:
                    cr = 0xFF;
                    cg = 0;
                    cb = 0;
                    break;
                case 0xA3:
                    cr = 0;
                    cg = 0xFF;
                    cb = 0;
                    break;
                case 0xA4:
                    cr = 0;
                    cg = 0;
                    cb = 0xFF;
                    break;
                case 0xA5:
                    cr = 0xFF;
                    cg = 0xFF;
                    cb = 0;
                    break;
                case 0xA6:
                    D_800CBD58[3] = 1;
                    D_800CBD5C += D_800BE9E4 * 8;
                    pulse = (func_15047C00((u8)D_800CBD5C * 0.024543693f) + 1.0f) * 0.5f;
                    break;
                case 0xA7:
                    D_800CBD5D = 1;
                    break;
                case 0xA8:
                    sprite = D_800915DC;
                    frame = 0;
                    break;
                case 0xA9:
                    sprite = D_800915EC;
                    frame = 0;
                    break;
                case 0xAE:
                    sprite = D_800915FC;
                    frame = 0;
                    break;
                case 0xAF:
                    sprite = D_8009160C;
                    frame = 0;
                    break;
                case 0xB0:
                    sprite = D_8009161C;
                    frame = 0;
                    break;
                case 0xAA:
                    sprite = D_8009162C;
                    frame = 0;
                    break;
                case 0xAB:
                    sprite = D_8009163C;
                    frame = 0;
                    break;
                case 0xAC:
                    sprite = D_8009164C;
                    frame = 0;
                    break;
                case 0xAD:
                    sprite = D_8009165C;
                    frame = 0;
                    break;
                case 0xB2:
                    sprite = D_800916AC;
                    frame = (D_800CBD4E >> 8) & 3;
                    break;
                case 0xB4:
                    sprite = D_800916C8;
                    frame = (D_800CBD4E >> 8) & 3;
                    break;
                case 0xB3:
                    sprite = D_800916E4;
                    frame = (D_800CBD4E >> 8) & 3;
                    break;
                case 0xB5:
                    sprite = D_80091700;
                    frame = (D_800CBD4E >> 8) & 3;
                    break;
                case 0xB6:
                    sprite = D_80091710;
                    frame = 0;
                    break;
                case 0xB7:
                    sprite = D_80091720;
                    frame = 0;
                    break;
                case 0xB8:
                    sprite = D_80091730;
                    frame = 0;
                    break;
                case 0xB9:
                    sprite = D_80091740;
                    frame = 0;
                    break;
                case 0xBA:
                    sprite = D_80091750;
                    frame = 0;
                    break;
                case 0xBB:
                    sprite = D_80091764;
                    frame = (D_800CBD4E >> 10) & 1;
                    break;
                case 0xB1:
                    frame = (D_800CBD4E >> 8) % 10;
                    sprite = D_80091690;
                    break;
            }
            gdl->w0 = 0xE7000000;
            gdl->w1 = 0;
            gdl++;
            plain = 1;
            if (font != 1) {
                plain = 0;
                if (glyph == 0x60) {
                    x += 4.0f * D_800380A0;
                } else if (glyph < 0xA1 || glyph >= 0xA8) {
                    if (glyph >= 0xA8 && glyph < 0x100) {
                        Game6EA90Command *dl;

                        func_150415E0(glyph, &w, &h, &lift, &kind, &size);
                        if (D_800CBD5D != 0) {
                            lift += wobble;
                        }
                        view = &D_800BE628[D_80082FA4];
                        frame <<= 8;
                        advanceX = view->scaleX * ((w >> 1) * size) * D_800380A0;
                        state.flip = 0;
                        state.alpha = alpha;
                        px = x + advanceX;
                        advanceY = view->scaleY * ((h >> 1) * size) * D_800380A4;
                        py = y + advanceY;
                        state.scaleX = scaleX * size;
                        state.scaleY = scaleY * size;
                        gdl->w0 = 0xDE000000;
                        gdl->w1 = (u32)D_800873D0;
                        gdl++;
                        D_800D2DAB = 1;
                        gdl->w0 = 0xEF002C3F;
                        gdl->w1 = D_800A4AC8[0xCC / 4] | D_800A4AC8[0xC8 / 4] | 4;
                        gdl++;
                        if (kind == 0) {
                            gdl->w0 = 0xFCFFB3FF;
                            gdl->w1 = 0xFF65FEFF;
                            gdl++;
                        }
                        dl = func_15094F70(gdl, sprite, frame, &state, 0, 0, 0, 2, 3);
                        if (D_800D2CA0 != (s32)0x80000000) {
                            dl = func_15095A48(dl, &state, px, py - lift);
                        }
                        dl->w0 = 0xDE000000;
                        dl->w1 = (u32)D_80087408;
                        dl++;
                        dl->w0 = 0xDE000000;
                        dl->w1 = (u32)D_800859A0;
                        dl++;
                        gdl = dl;
                        D_800D2DAB = 0;
                        y = py - advanceY;
                        x = px + advanceX * 0.5f;
                    } else {
                        plain = 1;
                    }
                }
            }
            if (plain) {
                metrics = ((u8 **)&D_80085994)[font] + glyph * 4;
                sx = scaleX * 0.00024414062f;
                w = metrics[0];
                offsetY = 0.0f;
                sy = scaleY * 0.00024414062f;
                h = metrics[1];
                if (D_800CBD5D != 0) {
                    offsetY = 0.0f + wobble;
                }
                px = x + metrics[2] * D_800380A0 * sx;
                fy = (metrics[3] - offsetY) * D_800380A4;
                view = &D_800BE628[D_80082FA4];
                py = y + fy * sy;
                if (view->left <= px + w * D_800380A0 && px < view->right && view->top <= py + h * D_800380A4 &&
                    py < view->bottom) {
                    dsdx = 0x400000 / (s32)scaleX;
                    dtdy = 0x400000 / (s32)scaleY;
                    if (w != prevW || h != prevH) {
                        gdl->w0 = ((((w + 7) >> 3) & 0x1FF) << 9) | 0xF5880000;
                        gdl->w1 = 0x03080200;
                        gdl++;
                        gdl->w0 = 0xF2000000;
                        gdl->w1 = ((((((w + 7) & 0xFFF8) - 1) * 4) & 0xFFF) << 12) | 0x03000000 | ((h * 4) & 0xFFF);
                        gdl++;
                    }
                    gdl->w0 = 0xFD900000;
                    gdl->w1 = (s32)D_80085990[font] + glyph * 0xE0;
                    gdl++;
                    lrs = ((((w + 7) & 0xFFF8) * (h + 1) + 1) >> 1) - 1;
                    gdl->w0 = 0xF3000000;
                    gdl->w1 = ((MIN(lrs, 0x7FF) & 0xFFF) << 12) | 0x01000000;
                    gdl++;
                    xl = px * 4.0f;
                    yl = (s32)py * 4;
                    xh = (s16)(s32)(px * 4.0f + (f32)((w * (s32)scaleX) / 4096) * 4.0f);
                    yh = ((s32)(f32)((h * (s32)scaleY) / 4096) + (s32)py) * 4;
                    gdl->w0 = (MAX(yh, 0) & 0xFFF) | 0xE4000000 | ((MAX((s16)xh, 0) & 0xFFF) << 12);
                    gdl->w1 = (MAX(yl, 0) & 0xFFF) | 0x03000000 | ((MAX((s16)xl, 0) & 0xFFF) << 12);
                    gdl++;
                    if ((s16)xl < 0) {
                        if ((s16)dsdx < 0) {
                            s = MAX(((s16)xl * (s16)dsdx) >> 7, 0);
                        } else {
                            s = MIN(((s16)xl * (s16)dsdx) >> 7, 0);
                        }
                    } else {
                        s = 0;
                    }
                    if ((s32)py & 0x20000000) {
                        if ((s16)dtdy < 0) {
                            t = MAX((yl * (s16)dtdy) >> 7, 0);
                        } else {
                            t = MIN((yl * (s16)dtdy) >> 7, 0);
                        }
                    } else {
                        t = 0;
                    }
                    gdl->w0 = 0xE1000000;
                    gdl->w1 = ((((s32)((py - (s32)py) * 32.0f) * -0x1000 + 0x20000) / (s32)scaleY - t) & 0xFFFF) |
                              ((-s & 0xFFFF) << 16);
                    gdl++;
                    gdl->w0 = 0xF1000000;
                    gdl->w1 = (dsdx << 16) | (dtdy & 0xFFFF);
                    gdl++;
                    metrics = ((u8 **)&D_80085994)[font] + glyph * 4;
                    fy = (metrics[3] - offsetY) * D_800380A4;
                }
                y = py - fy * sx;
                x = px + (metrics[0] - 1) * D_800380A0 * sy;
            }
            cursor++;
            i++;
            prevW = w;
            prevH = h;
            if (gdl != NULL && D_800BEBA4 < gdl - D_800BE9C8[D_800BE9C0]) {
                gdl->w0 = 0xE7000000;
                gdl->w1 = 0;
            }
        } while (i < length);
    }
    return gdl;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_150417AC */
#pragma GLOBAL_ASM("asm/nonmatchings/game_6EA90/func_150417AC.s")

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
