#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_render_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_C2350.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_render_effect_lifecycles.md
 */

/* Four texture-load tables indexed by texel size (4, 8, 16 and 32 bits), used by func_150950D4 and by game_215960: rounding term, shift from texels to 16-bit words, bytes per texel of a tile line, and texel size used for the block load.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 D_8009DEB0[4] = { 3, 1, 0, 0 };
const u8 D_8009DEB4[4] = { 2, 1, 0, 0 };
const u8 D_8009DEB8[4] = { 1, 1, 2, 2 };
const u8 D_8009DEBC[4] = { 2, 2, 2, 3 };

void matrix_multiply(void *, void *, void *);
void guMtxL2F(void *, s32);

void view_multiply_matrices(s32 arg0) {
    u8 sp58[0x40];
    u8 sp18[0x40];

    guMtxL2F(sp58, (s32)(gViewMatrices[gFrameBufferIndex] + (arg0 << 6)));
    guMtxL2F(sp18, (s32)&gViews[arg0].matrices[gFrameBufferIndex]);
    matrix_multiply(sp58, sp18, gViewCombinedMatrices + arg0 * 0x40);
}

typedef struct GameC2350Command {
    u32 w0;
    u32 w1;
} GameC2350Command;

GameC2350Command *sprite_draw_begin(GameC2350Command *arg0) {
    { GameC2350Command *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)D_800873D0; }
    D_800D2CA0 = 0;
    return arg0;
}
struct GameC2350Owner;

void texture_source_resolve(TextureSource *, s32, struct GameC2350Owner *);
s32 func_150950D4(Gfx *, ResolvedTexture *, s32, s32, s32, s32, s32, s32, s32, s32);

s32 texture_source_load(s32 arg0, TextureSource *arg1, s32 arg2, struct GameC2350Owner *arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    texture_source_resolve(arg1, arg2, arg3);
    return func_150950D4((Gfx *)arg0, &gResolvedTexture, arg4, arg5, 0, arg6, arg7, 0x100, 0x100, arg8);
}
s32 func_15094FE8(s32 arg0, TextureSource *arg1, s32 arg2, struct GameC2350Owner *arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10) {
    texture_source_resolve(arg1, arg2, arg3);
    return func_150950D4((Gfx *)arg0, &gResolvedTexture, arg4, arg5, 0, arg6, arg7, arg8, arg9, arg10);
}

typedef struct GameC2350Owner {
    u8 pad0[6];
    s16 field_6;
    s16 field_8;
    u8 field_A;
    u8 field_B;
    u8 field_C;
    u8 field_D;
    u8 padE[2];
    ResolvedTexture *field_10;
} GameC2350Owner;

void texture_source_resolve(TextureSource *arg0, s32 arg1, GameC2350Owner *arg2) {
    u32 data;

    if (arg2 != 0) {
        arg2->field_10 = &gResolvedTexture;
    }
    data = arg0->image.id;
    if (data < 0x10000000U) {
        gResolvedTexture.image = data;
    } else {
        gResolvedTexture.image = ((u32 *)data)[arg1 >> 8];
    }
    gResolvedTexture.width = arg0->width;
    gResolvedTexture.height = arg0->height;
    gResolvedTexture.format = arg0->format;
    gResolvedTexture.size = arg0->size;
    gResolvedTexture.frames = arg0->frames;
}
/* Call context: flat_asset_load: unique active project prototype */
s32 flat_asset_load(s32, s32 *, s32, s32);

s32 func_150950D4(Gfx *arg0, ResolvedTexture *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    s32 width;
    s32 size;
    s32 masks;
    s32 maskt;
    s32 i;
    s32 fmt;

    if (arg1->frames == 0) {
        arg4 = 0;
    }
    size = D_8009DEB0[arg1->size] + arg1->width * arg1->height;
    if (arg1->format == 5) {
        size += (arg1->width * arg1->height) / 4;
    }
    size >>= D_8009DEB4[arg1->size];
    D_800D2CA0 = arg1->image;
    if (D_800D2CA0 < 0x10000000U) {
        D_800D2CA0 = flat_asset_load(D_800D2CA0, NULL, arg9, 0);
    }
    if (D_800D2CA0 != 0x80000000) {
        D_800D2CA0 += (size + size) * arg4;
    }
    if (arg1->size == 0) {
        width = arg1->width >> 1;
    } else {
        width = arg1->width;
    }
    masks = 1;
    for (i = 2; i < arg1->width; i *= 2) {
        masks++;
    }
    maskt = 1;
    for (i = 2; i < arg1->height; i *= 2) {
        maskt++;
    }
    if (arg1->format != 5) {
        fmt = arg1->format;
    } else {
        fmt = 0;
    }
    gDPPipeSync(arg0++);
    gDPSetTextureImage(arg0++, fmt, D_8009DEBC[arg1->size], 1, D_800D2CA0);
    gDPSetTile(arg0++, fmt, D_8009DEBC[arg1->size], 0, arg2, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
    gDPLoadBlock(arg0++, G_TX_LOADTILE, 0, 0, size - 1, 0);
    gDPSetTile(arg0++, fmt, arg1->size, ((D_8009DEB8[arg1->size] * width) + 7) >> 3, arg2, arg3, 0, arg6, maskt, 0, arg6, masks, 0);
    gDPSetTileSize(arg0++, arg3, (arg7 << 2) + arg5, arg8 << 2, ((arg1->width + arg7 - 1) << 2) + arg5, (arg1->height + arg8 - 1) << 2);
    if (arg1->format == 5) {
        gDPSetTile(arg0++, G_IM_FMT_I, G_IM_SIZ_4b, ((D_8009DEB8[G_IM_SIZ_4b] * (width >> 1)) + 7) >> 3, arg2 + (width * arg1->height) / 4, arg3 + 1, 0, arg6, maskt, 0, arg6, masks, 0);
        gDPSetTileSize(arg0++, arg3 + 1, (arg7 << 2) + arg5, arg8, ((arg1->width + arg7 - 1) << 2) + arg5, (arg1->height + arg8 - 1) << 2);
    }
    if (arg1->format == 2) {
        s32 bits;
        s32 count;

        if (arg1->size == 0) {
            bits = 4;
            count = 0xF;
        } else {
            bits = 8;
            count = 0xFF;
        }
        gDPSetTextureImage(arg0++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, D_800D2CA0 + (arg1->width * arg1->height * bits) / 8);
        gDPLoadSync(arg0++);
        gDPLoadTLUTCmd(arg0++, G_TX_LOADTILE - 1, count);
        gTextureLutMode = 0x8000;
    } else {
        gTextureLutMode = 0;
    }
    return (s32)arg0;
}
void matrix_transform_point_w(void *, f32, f32, f32, f32 *, f32 *, f32 *, f32 *);

s32 func_1509563C(f32 arg0, f32 arg1, f32 arg2, f32 *arg3, f32 *arg4,
                  f32 *arg5, f32 *arg6, f32 arg7) {
    f32 x;
    f32 y;

    matrix_transform_point_w((void *)((u32)gViewCombinedMatrices + ((u32)gViewCurrent << 6)), arg0, arg1, arg2,
                  arg3, arg4, arg5, arg6);
    arg1 = *arg6;
    if ((arg7 <= arg1) || (arg1 <= gNearPlane)) {
        return 0;
    }
    arg0 = 1.0f / arg1;
    x = *arg3;
    y = *arg4;
    x = (gViews[gViewCurrent].field0C + 5.0f) * x * arg0;
    y = (gViews[gViewCurrent].field10 + 5.0f) * y * arg0;
    x += gViews[gViewCurrent].center_x;
    y = gViews[gViewCurrent].center_y - y;
    *arg3 = x;
    *arg4 = y;
    return 1;
}
s32 func_1509563C(f32, f32, f32, f32 *, f32 *, f32 *, f32 *, f32);
s32 sprite_draw_scaled(s32, void *, f32, f32, f32, s32, s32, s32, s32);

GameC2350Command *func_15095760(GameC2350Command *arg0, s16 *input) {
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;

    if (func_1509563C((f32)input[0], (f32)input[1], (f32)input[2],
                      &sp44, &sp40, &sp3C, &sp38, 4000.0f) == 0) {
        return arg0;
    }
    { GameC2350Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    { GameC2350Command *command = arg0++; command->w0 = _SHIFTL(0xEE, 24, 8); command->w1 = _SHIFTL((s32)((sp3C / sp38 * gViews[gViewCurrent].viewports[gFrameBufferIndex].vp.vscale[2] + gViews[gViewCurrent].viewports[gFrameBufferIndex].vp.vtrans[2]) * 32.0f), 16, 16) | _SHIFTL(0, 0, 16); }
    return (GameC2350Command *)sprite_draw_scaled((s32)arg0, input, sp44, sp40, sp38, 1, 0, 0, 0);
}
s32 func_1509563C(f32, f32, f32, f32 *, f32 *, f32 *, f32 *, f32); /* extern */
void sprite_compute_screen_rect(void *, f32, f32, f32, s32, s32 *);

GameC2350Command *func_150958B0(GameC2350Command *arg0, s16 *arg1, s32 *arg2) {
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;

    if (func_1509563C((f32)arg1[0], (f32)arg1[1], (f32)arg1[2], &sp44, &sp40, &sp3C, &sp38, 4000.0f) == 0) {
        *arg2 = 0;
        return arg0;
    }
    sprite_compute_screen_rect(arg1, sp44, sp40, sp38, 1, arg2);
    if (*arg2 != 0) {
        { GameC2350Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
        { GameC2350Command *command = arg0++; command->w0 = _SHIFTL(0xEE, 24, 8); command->w1 = _SHIFTL(sp3C / sp38 * 16352.0f + 16352.0f, 16, 16) | _SHIFTL(0, 0, 16); }
    }
    return arg0;
}
s32 sprite_draw(s32 arg0, void *arg1, f32 arg2, f32 arg3) {
    return sprite_draw_scaled(arg0, arg1, arg2, arg3, 4096.0f, 0, 0, 0, 0);
}
s32 sprite_draw_screen_rect(Gfx *, GameC2350Owner *, s32, s32, s32);

s32 sprite_draw_scaled(s32 arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    s32 sp24;

    sprite_compute_screen_rect(arg1, arg2, arg3, arg4, arg5, &sp24);
    if (sp24 != 0) {
        arg0 = sprite_draw_screen_rect((Gfx *)arg0, arg1, arg6, arg7, arg8);
    }
    return arg0;
}

void sprite_compute_screen_rect(void *arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4, s32 *arg5) {
    f32 scaleX;
    f32 scaleY;
    f32 inv;
    f32 w;
    f32 h;
    ResolvedTexture *tex;

    *arg5 = 0;
    if (((GameC2350Owner *)arg0)->field_6 != 0 && ((GameC2350Owner *)arg0)->field_8 != 0) {
        scaleX = ((GameC2350Owner *)arg0)->field_6;
        scaleY = ((GameC2350Owner *)arg0)->field_8;
    } else {
        return;
    }
    scaleX *= D_800380A0;
    scaleY *= D_800380A4;
    if (arg4 != 0) {
        scaleX *= gViews[gViewCurrent].zoomedSpriteScaleX;
        scaleY *= gViews[gViewCurrent].zoomedSpriteScaleY;
    } else {
        scaleX *= gViews[gViewCurrent].spriteScaleX;
        scaleY *= gViews[gViewCurrent].spriteScaleY;
    }
    tex = ((GameC2350Owner *)arg0)->field_10;
    inv = 1.0f / arg3;
    w = (u32)tex->width * scaleX * inv;
    h = (u32)tex->height * scaleY * inv;
    arg1 -= w * 0.5f;
    arg2 -= h * 0.5f;
    if (gViews[gViewCurrent].left <= arg1 + w && arg1 < gViews[gViewCurrent].right && gViews[gViewCurrent].top <= arg2 + h && arg2 < gViews[gViewCurrent].bottom) {
        *arg5 = 1;
    }
    D_800D2C70 = scaleX;
    D_800D2C74 = scaleY;
    D_800D2C78 = arg1;
    D_800D2C7C = arg2;
    D_800D2C80 = arg3;
    D_800D2C84 = w;
    D_800D2C88 = h;
}
void func_15095D0C(s32 arg0, void *arg1) {
    sprite_draw_screen_rect((Gfx *)arg0, arg1, 0, 0, 0);
}

s32 sprite_draw_screen_rect(Gfx *arg0, GameC2350Owner *arg1, s32 arg2, s32 arg3, s32 arg4) {
    f32 x;
    f32 y;
    f32 scale;
    f32 width;
    f32 height;
    s32 w;
    s32 h;
    s32 xi;
    s32 yi;
    s32 dsdx;
    s32 dtdy;
    s32 s;
    s32 t;
    s32 toff;

    w = D_800D2C70;
    h = D_800D2C74;
    x = D_800D2C78;
    y = D_800D2C7C;
    scale = D_800D2C80;
    if (arg3 != 0) {
        D_800D2C84 -= (D_800D2C70 + D_800D2C70) / D_800D2C80;
        D_800D2C88 -= (D_800D2C74 + D_800D2C74) / D_800D2C80;
        x += D_800D2C70 / D_800D2C80;
        y += D_800D2C74 / D_800D2C80;
    }
    width = D_800D2C84;
    height = D_800D2C88;
    if (width < 2.0f) {
        width = 2.0f;
    }
    xi = x;
    yi = y;
    dsdx = ((s32)scale << 10) / w;
    dtdy = ((s32)scale << 10) / h;
    if (D_800D2DAB == 0) {
        gDPSetPrimColor(arg0++, 1, 0, D_800D2DA8, D_800D2DA9, D_800D2DAA, arg1->field_A);
    }
    s = (s32)((32.0f - (x - (s32)x) * 32) * scale / w) + arg2 + 0x2000;
    toff = (s32)((32.0f - (y - (s32)y) * 32) * scale / h);
    t = toff + arg3 + 0x2000;
    if (arg1->field_D != 0) {
        s32 flip = arg1->field_D;

        if (flip & 1) {
            s = (arg1->field_10->width + 0xFF) << 5;
            dsdx = -dsdx & 0xFFFF;
        }
        if (flip & 2) {
            t = ((arg1->field_10->height + 0xFF) << 5) - toff;
            dtdy = -dtdy & 0xFFFF;
        }
    }
    gSPScisTextureRectangle(arg0++, xi * 4, yi * 4, ((s32)(arg4 + width - 1.0f) + xi) * 4,
                            ((s32)(height - 1.0f) + yi) * 4, 0, s, t, dsdx, dtdy);
    if (arg1->field_10->frames != 0) {
        s32 delta = arg1->field_B * gFrameSteps;

        if (arg1->field_10->frames & 0x80) {
            if (arg1->field_C & 0x80) {
                arg1->field_C -= delta;
                if (!(arg1->field_C & 0x80)) {
                    arg1->field_C = (arg1->field_C + delta) & 0x7F;
                }
            } else {
                arg1->field_C += delta;
                if (arg1->field_C >= (arg1->field_10->frames & 0x7F) * 8) {
                    arg1->field_C = (arg1->field_C - delta) | 0x80;
                }
            }
        } else {
            arg1->field_C += delta;
            if (arg1->field_C >= arg1->field_10->frames * 8) {
                arg1->field_C -= arg1->field_10->frames * 8;
            }
        }
    }
    return (s32)arg0;
}
/*
 * Draws a width x height image as nx * ny texture-sized tiles, one scissored
 * texture rectangle per tile. flags: 1 = tiles carry a one-texel border,
 * 2 = mirror s, 4 = mirror t.
 */
Gfx *image_draw_tiled(Gfx *gdl, TextureSource *arg1, f32 scaleX, f32 scaleY, f32 x, f32 y, s32 width, s32 height,
                   s32 flags, s32 arg9, s32 arg10, s32 arg11) {
    s32 curW;
    s32 curH;
    s32 tileW;
    s32 lastH;
    s32 tileH;
    f32 cx;
    s32 i;
    s32 j;
    s32 s;
    s32 t;
    s32 tBase;
    s32 xl;
    s32 yl;
    s32 dsdx;
    s32 dtdy;
    s32 nx;
    s32 ny;
    s32 xw;
    s32 yw;
    s32 sBase;
    f32 y2;
    f32 hgt;
    f32 cy;
    f32 x2;
    s32 border;
    s32 sOff;
    f32 wid;
    TextureSource tex;

    curW = arg1->width;
    curH = arg1->height;
    border = flags & 1;
    if (border) {
        curW -= 2;
        curH -= 2;
    }
    tileW = curW;
    tileH = curH;
    if (flags & 2) {
        dsdx = (s32)(-4194304.0f / scaleX) & 0xFFFF;
        sBase = (arg1->width + 0xFF) << 5;
    } else {
        dsdx = 4194304.0f / scaleX;
        sBase = 0x2000;
    }
    if (flags & 4) {
        dtdy = (s32)(-4194304.0f / scaleY) & 0xFFFF;
        tBase = (arg1->height + 0xFF) << 5;
    } else {
        dtdy = 4194304.0f / scaleY;
        tBase = 0x2000;
    }
    nx = (width + curW - 1) / curW;
    ny = (height + curH - 1) / curH;
    tex.image.id = arg1->image.id;
    tex.image.id += arg11 * nx * ny;
    x -= (width * scaleX) / 8192;
    y -= (height * scaleY) / 8192;
    tex.width = arg1->width;
    tex.format = arg1->format;
    tex.size = arg1->size;
    tex.frames = 1;
    lastH = height - (ny - 1) * curH;
    cx = x;
    for (i = 0; i < nx; i++) {
        if (i == nx - 1) {
            curW = width - (nx - 1) * tileW;
            tex.width = curW;
            if (border) {
                tex.width += 2;
            }
        }
        // RULE-EXCEPTION: same-role reuse, curH is the tile height, then the height of the column's first row; the reference frame is 0x158, a separate row local makes it 0x160 (score 10085)
        curH = lastH;
        hgt = (curH * scaleY) / 4096;
        tex.height = curH;
        cy = y;
        wid = (curW * scaleX) / 4096;
        x2 = cx + wid;
        xl = (s32)cx;
        xw = (s32)x2 - xl;
        s = sBase;
        if (border) {
            sOff = 32.0f - (cx - (s32)cx) * 32 * (4096 / scaleX);
            s += sOff;
        }
        s += arg9;
        // RULE-EXCEPTION: goto, the skip adds a uopt block, so dsdx gets $t5 (0x15096340 mfc1) and the nx quotient $a1 (0x150963DC mflo); the plain if scores 592; the ROM's own test is 0x150965D8 beqz $t2
        if (!border) {
            goto drawRows;
        }
        tex.height += 2;
    drawRows:
        for (j = 0; j < ny; j++) {
            y2 = cy + hgt;
            t = tBase;
            if (border) {
                t += (s32)(32.0f - (cy - (s32)cy) * 32 * (4096 / scaleY));
            }
            yl = (s32)cy;
            gdl = (Gfx *)texture_source_load((s32)gdl, &tex, 0, NULL, 0, 0, 0, 2, 3);
            tex.image.id++;
            yw = (s32)y2 - yl;
            gSPScisTextureRectangle(gdl++, xl << 2, yl << 2, (xl + xw + arg10) << 2, (yl + yw) << 2, 0, s, t, dsdx, dtdy);
            if (j == 0) {
                tex.height = arg1->height;
                hgt = (tileH * scaleY) / 4096;
            }
            cy = y2;
        }
        cx = x2;
    }
    return gdl;
}

GameC2350Command *sprite_draw_end(GameC2350Command *arg0) {
    { GameC2350Command *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)D_80087408; }
    D_800D2DAB = 0;
    return arg0;
}

/*
 * This unit's .data from 0x800873D0 (partial): the display lists
 * sprite_draw_begin and sprite_draw_end call. game_58F80 and game_6EA90 also call
 * both.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx D_800873D0[] = {
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsDPPipeSync(),
    gsDPSetCombineLERP(0, 0, 0, TEXEL0, PRIMITIVE, 0, TEXEL0, 0,
                       0, 0, 0, TEXEL0, PRIMITIVE, 0, TEXEL0, 0),
    gsDPSetBlendColor(0, 0, 0, 32),
    gsSPClearGeometryMode(G_FOG | G_LOD),
    gsDPSetOtherMode(G_AD_PATTERN | G_CD_MAGICSQ | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE |
                     G_TL_TILE | G_TD_CLAMP | G_TP_NONE | G_CYC_1CYCLE | G_PM_NPRIMITIVE | 0xF,
                     G_AC_NONE | G_ZS_PRIM | G_RM_AA_ZB_TEX_EDGE | G_RM_AA_ZB_TEX_EDGE2),
    gsSPEndDisplayList(),
};
Gfx D_80087408[] = {
    gsSPEndDisplayList(),
};
