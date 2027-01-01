#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_render_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/rendering/sprite_drawing.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_render_effect_lifecycles.md
 */

/* Four texture-load tables indexed by texel size (4, 8, 16 and 32 bits), used by texture_load_resolved and by menu_and_hud_draw: rounding term, shift from texels to 16-bit words, bytes per texel of a tile line, and texel size used for the block load.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 gTextureLoadRoundBias[4] = { 3, 1, 0, 0 };
const u8 gTextureLoadCountShift[4] = { 2, 1, 0, 0 };
const u8 gTextureTileLineFactors[4] = { 1, 1, 2, 2 };
const u8 gTextureLoadTexelSizes[4] = { 2, 2, 2, 3 };

void matrix_multiply(void *, void *, void *);
void guMtxL2F(f32 [4][4], Mtx *);

void view_multiply_matrices(s32 view) {
    f32 viewMatrix[4][4];
    f32 projection[4][4];

    guMtxL2F(viewMatrix, (Mtx *)gViewMatrices[gFrameBufferIndex] + view);
    guMtxL2F(projection, &gViews[view].matrices[gFrameBufferIndex]);
    matrix_multiply(viewMatrix, projection, gViewCombinedMatrices + view * sizeof(viewMatrix));
}

typedef struct SpriteDrawCommand {
    u32 w0;
    u32 w1;
} SpriteDrawCommand;

SpriteDrawCommand *sprite_draw_begin(SpriteDrawCommand *arg0) {
    { SpriteDrawCommand *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)gSpriteDrawSetupDL; }
    gSpriteTextureImage = 0;
    return arg0;
}
struct SpriteDrawState;

void texture_source_resolve(TextureSource *, s32, struct SpriteDrawState *);
s32 texture_load_resolved(Gfx *, ResolvedTexture *, s32, s32, s32, s32, s32, s32, s32, s32);

s32 texture_source_load(s32 gdl, TextureSource *source, s32 frame, struct SpriteDrawState *owner, s32 tmem, s32 tile,
                        s32 offsetS, s32 wrapMode, s32 minUsers) {
    texture_source_resolve(source, frame, owner);
    return texture_load_resolved((Gfx *)gdl, &gResolvedTexture, tmem, tile, 0, offsetS, wrapMode, 0x100, 0x100,
                                 minUsers);
}
s32 texture_source_load_with_offset(s32 gdl, TextureSource *source, s32 frame, struct SpriteDrawState *owner,
                                    s32 tmem, s32 tile, s32 offsetS, s32 wrapMode, s32 tileS, s32 tileT,
                                    s32 minUsers) {
    texture_source_resolve(source, frame, owner);
    return texture_load_resolved((Gfx *)gdl, &gResolvedTexture, tmem, tile, 0, offsetS, wrapMode, tileS, tileT,
                                 minUsers);
}

typedef struct SpriteDrawState {
    u8 pad0[6];
    s16 scaleX;
    s16 scaleY;
    u8 alpha;
    u8 frameStep;
    u8 framePhase;
    u8 flipFlags;
    u8 padE[2];
    ResolvedTexture *texture;
} SpriteDrawState;

void texture_source_resolve(TextureSource *source, s32 frame, SpriteDrawState *owner) {
    u32 image;

    if (owner != 0) {
        owner->texture = &gResolvedTexture;
    }
    image = source->image.id;
    if (image < 0x10000000U) {
        gResolvedTexture.image = image;
    } else {
        gResolvedTexture.image = ((u32 *)image)[frame >> 8];
    }
    gResolvedTexture.width = source->width;
    gResolvedTexture.height = source->height;
    gResolvedTexture.format = source->format;
    gResolvedTexture.size = source->size;
    gResolvedTexture.frames = source->frames;
}
/* Call context: flat_asset_load: unique active project prototype */
s32 flat_asset_load(s32, s32 *, s32, s32);

s32 texture_load_resolved(Gfx *gdl, ResolvedTexture *texture, s32 tmem, s32 tile, s32 frame, s32 offsetS,
                          s32 wrapMode, s32 tileS, s32 tileT, s32 minUsers) {
    s32 width;
    s32 size;
    s32 masks;
    s32 maskt;
    s32 i;
    s32 fmt;

    if (texture->frames == 0) {
        frame = 0;
    }
    size = gTextureLoadRoundBias[texture->size] + texture->width * texture->height;
    if (texture->format == 5) {
        size += (texture->width * texture->height) / 4;
    }
    size >>= gTextureLoadCountShift[texture->size];
    gSpriteTextureImage = texture->image;
    if (gSpriteTextureImage < 0x10000000U) {
        gSpriteTextureImage = flat_asset_load(gSpriteTextureImage, NULL, minUsers, 0);
    }
    if (gSpriteTextureImage != 0x80000000) {
        gSpriteTextureImage += (size + size) * frame;
    }
    if (texture->size == 0) {
        width = texture->width >> 1;
    } else {
        width = texture->width;
    }
    masks = 1;
    for (i = 2; i < texture->width; i *= 2) {
        masks++;
    }
    maskt = 1;
    for (i = 2; i < texture->height; i *= 2) {
        maskt++;
    }
    if (texture->format != 5) {
        fmt = texture->format;
    } else {
        fmt = 0;
    }
    gDPPipeSync(gdl++);
    gDPSetTextureImage(gdl++, fmt, gTextureLoadTexelSizes[texture->size], 1, gSpriteTextureImage);
    gDPSetTile(gdl++, fmt, gTextureLoadTexelSizes[texture->size], 0, tmem, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
    gDPLoadBlock(gdl++, G_TX_LOADTILE, 0, 0, size - 1, 0);
    gDPSetTile(gdl++, fmt, texture->size, ((gTextureTileLineFactors[texture->size] * width) + 7) >> 3, tmem, tile,
               0, wrapMode, maskt, 0, wrapMode, masks, 0);
    gDPSetTileSize(gdl++, tile, (tileS << 2) + offsetS, tileT << 2, ((texture->width + tileS - 1) << 2) + offsetS,
                   (texture->height + tileT - 1) << 2);
    if (texture->format == 5) {
        gDPSetTile(gdl++, G_IM_FMT_I, G_IM_SIZ_4b, ((gTextureTileLineFactors[G_IM_SIZ_4b] * (width >> 1)) + 7) >> 3,
                   tmem + (width * texture->height) / 4, tile + 1, 0, wrapMode, maskt, 0, wrapMode, masks, 0);
        gDPSetTileSize(gdl++, tile + 1, (tileS << 2) + offsetS, tileT,
                       ((texture->width + tileS - 1) << 2) + offsetS, (texture->height + tileT - 1) << 2);
    }
    if (texture->format == 2) {
        s32 bits;
        s32 count;

        if (texture->size == 0) {
            bits = 4;
            count = 0xF;
        } else {
            bits = 8;
            count = 0xFF;
        }
        gDPSetTextureImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1,
                           gSpriteTextureImage + (texture->width * texture->height * bits) / 8);
        gDPLoadSync(gdl++);
        gDPLoadTLUTCmd(gdl++, G_TX_LOADTILE - 1, count);
        gTextureLutMode = 0x8000;
    } else {
        gTextureLutMode = 0;
    }
    return (s32)gdl;
}
void matrix_transform_point_w(void *, f32, f32, f32, f32 *, f32 *, f32 *, f32 *);

s32 sprite_project_point(f32 worldX, f32 worldY, f32 worldZ, f32 *screenX, f32 *screenY,
                  f32 *clipZ, f32 *clipW, f32 farLimit) {
    f32 x;
    f32 y;

    matrix_transform_point_w((void *)((u32)gViewCombinedMatrices + ((u32)gViewCurrent << 6)), worldX, worldY, worldZ,
                  screenX, screenY, clipZ, clipW);
    worldY = *clipW;
    if ((farLimit <= worldY) || (worldY <= gNearPlane)) {
        return 0;
    }
    worldX = 1.0f / worldY;
    x = *screenX;
    y = *screenY;
    x = (gViews[gViewCurrent].halfWidth + 5.0f) * x * worldX;
    y = (gViews[gViewCurrent].halfHeight + 5.0f) * y * worldX;
    x += gViews[gViewCurrent].centerX;
    y = gViews[gViewCurrent].centerY - y;
    *screenX = x;
    *screenY = y;
    return 1;
}
s32 sprite_project_point(f32, f32, f32, f32 *, f32 *, f32 *, f32 *, f32);
s32 sprite_draw_scaled(s32, void *, f32, f32, f32, s32, s32, s32, s32);

SpriteDrawCommand *sprite_draw_projected(SpriteDrawCommand *gdl, s16 *input) {
    f32 screenX;
    f32 screenY;
    f32 clipZ;
    f32 clipW;

    if (sprite_project_point((f32)input[0], (f32)input[1], (f32)input[2],
                      &screenX, &screenY, &clipZ, &clipW, 4000.0f) == 0) {
        return gdl;
    }
    { SpriteDrawCommand *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
    { SpriteDrawCommand *command = gdl++; command->w0 = _SHIFTL(0xEE, 24, 8); command->w1 = _SHIFTL((s32)((clipZ / clipW * gViews[gViewCurrent].viewports[gFrameBufferIndex].vp.vscale[2] + gViews[gViewCurrent].viewports[gFrameBufferIndex].vp.vtrans[2]) * 32.0f), 16, 16) | _SHIFTL(0, 0, 16); }
    return (SpriteDrawCommand *)sprite_draw_scaled((s32)gdl, input, screenX, screenY, clipW, 1, 0, 0, 0);
}
s32 sprite_project_point(f32, f32, f32, f32 *, f32 *, f32 *, f32 *, f32); /* extern */
void sprite_compute_screen_rect(void *, f32, f32, f32, s32, s32 *);

SpriteDrawCommand *sprite_prepare_projected_rect(SpriteDrawCommand *gdl, s16 *input, s32 *visible) {
    f32 screenX;
    f32 screenY;
    f32 clipZ;
    f32 clipW;

    if (sprite_project_point((f32)input[0], (f32)input[1], (f32)input[2], &screenX, &screenY, &clipZ, &clipW,
         4000.0f) == 0) {
        *visible = 0;
        return gdl;
    }
    sprite_compute_screen_rect(input, screenX, screenY, clipW, 1, visible);
    if (*visible != 0) {
        { SpriteDrawCommand *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
        { SpriteDrawCommand *command = gdl++; command->w0 = _SHIFTL(0xEE, 24, 8); command->w1 = _SHIFTL(clipZ / clipW * 16352.0f + 16352.0f, 16, 16) | _SHIFTL(0, 0, 16); }
    }
    return gdl;
}
s32 sprite_draw(s32 arg0, void *arg1, f32 arg2, f32 arg3) {
    return sprite_draw_scaled(arg0, arg1, arg2, arg3, 4096.0f, 0, 0, 0, 0);
}
s32 sprite_draw_screen_rect(Gfx *, SpriteDrawState *, s32, s32, s32);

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
    if (((SpriteDrawState *)arg0)->scaleX != 0 && ((SpriteDrawState *)arg0)->scaleY != 0) {
        scaleX = ((SpriteDrawState *)arg0)->scaleX;
        scaleY = ((SpriteDrawState *)arg0)->scaleY;
    } else {
        return;
    }
    scaleX *= gScreenScaleX;
    scaleY *= gScreenScaleY;
    if (arg4 != 0) {
        scaleX *= gViews[gViewCurrent].zoomedSpriteScaleX;
        scaleY *= gViews[gViewCurrent].zoomedSpriteScaleY;
    } else {
        scaleX *= gViews[gViewCurrent].spriteScaleX;
        scaleY *= gViews[gViewCurrent].spriteScaleY;
    }
    tex = ((SpriteDrawState *)arg0)->texture;
    inv = 1.0f / arg3;
    w = (u32)tex->width * scaleX * inv;
    h = (u32)tex->height * scaleY * inv;
    arg1 -= w * 0.5f;
    arg2 -= h * 0.5f;
    if (gViews[gViewCurrent].left <= arg1 + w && arg1 < gViews[gViewCurrent].right && gViews[gViewCurrent].top <= arg2 + h && arg2 < gViews[gViewCurrent].bottom) {
        *arg5 = 1;
    }
    gSpriteRectScaleX = scaleX;
    gSpriteRectScaleY = scaleY;
    gSpriteRectLeft = arg1;
    gSpriteRectTop = arg2;
    gSpriteRectDivisor = arg3;
    gSpriteRectWidth = w;
    gSpriteRectHeight = h;
}
void sprite_draw_screen_rect_default(s32 gdl, void *sprite) {
    sprite_draw_screen_rect((Gfx *)gdl, sprite, 0, 0, 0);
}

s32 sprite_draw_screen_rect(Gfx *arg0, SpriteDrawState *arg1, s32 arg2, s32 arg3, s32 arg4) {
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

    w = gSpriteRectScaleX;
    h = gSpriteRectScaleY;
    x = gSpriteRectLeft;
    y = gSpriteRectTop;
    scale = gSpriteRectDivisor;
    if (arg3 != 0) {
        gSpriteRectWidth -= (gSpriteRectScaleX + gSpriteRectScaleX) / gSpriteRectDivisor;
        gSpriteRectHeight -= (gSpriteRectScaleY + gSpriteRectScaleY) / gSpriteRectDivisor;
        x += gSpriteRectScaleX / gSpriteRectDivisor;
        y += gSpriteRectScaleY / gSpriteRectDivisor;
    }
    width = gSpriteRectWidth;
    height = gSpriteRectHeight;
    if (width < 2.0f) {
        width = 2.0f;
    }
    xi = x;
    yi = y;
    dsdx = ((s32)scale << 10) / w;
    dtdy = ((s32)scale << 10) / h;
    if (gSpriteSkipPrimColor == 0) {
        gDPSetPrimColor(arg0++, 1, 0, gSpritePrimRed, gSpritePrimGreen, gSpritePrimBlue, arg1->alpha);
    }
    s = (s32)((32.0f - (x - (s32)x) * 32) * scale / w) + arg2 + 0x2000;
    toff = (s32)((32.0f - (y - (s32)y) * 32) * scale / h);
    t = toff + arg3 + 0x2000;
    if (arg1->flipFlags != 0) {
        s32 flip = arg1->flipFlags;

        if (flip & 1) {
            s = (arg1->texture->width + 0xFF) << 5;
            dsdx = -dsdx & 0xFFFF;
        }
        if (flip & 2) {
            t = ((arg1->texture->height + 0xFF) << 5) - toff;
            dtdy = -dtdy & 0xFFFF;
        }
    }
    gSPScisTextureRectangle(arg0++, xi * 4, yi * 4, ((s32)(arg4 + width - 1.0f) + xi) * 4,
                            ((s32)(height - 1.0f) + yi) * 4, 0, s, t, dsdx, dtdy);
    if (arg1->texture->frames != 0) {
        s32 delta = arg1->frameStep * gFrameSteps;

        if (arg1->texture->frames & 0x80) {
            if (arg1->framePhase & 0x80) {
                arg1->framePhase -= delta;
                if (!(arg1->framePhase & 0x80)) {
                    arg1->framePhase = (arg1->framePhase + delta) & 0x7F;
                }
            } else {
                arg1->framePhase += delta;
                if (arg1->framePhase >= (arg1->texture->frames & 0x7F) * 8) {
                    arg1->framePhase = (arg1->framePhase - delta) | 0x80;
                }
            }
        } else {
            arg1->framePhase += delta;
            if (arg1->framePhase >= arg1->texture->frames * 8) {
                arg1->framePhase -= arg1->texture->frames * 8;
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
Gfx *image_draw_tiled(Gfx *gdl, TextureSource *source, f32 scaleX, f32 scaleY, f32 x, f32 y, s32 width, s32 height,
                   s32 flags, s32 sOffset, s32 rightEdgeOffset, s32 frame) {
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

    curW = source->width;
    curH = source->height;
    border = flags & 1;
    if (border) {
        curW -= 2;
        curH -= 2;
    }
    tileW = curW;
    tileH = curH;
    if (flags & 2) {
        dsdx = (s32)(-4194304.0f / scaleX) & 0xFFFF;
        sBase = (source->width + 0xFF) << 5;
    } else {
        dsdx = 4194304.0f / scaleX;
        sBase = 0x2000;
    }
    if (flags & 4) {
        dtdy = (s32)(-4194304.0f / scaleY) & 0xFFFF;
        tBase = (source->height + 0xFF) << 5;
    } else {
        dtdy = 4194304.0f / scaleY;
        tBase = 0x2000;
    }
    nx = (width + curW - 1) / curW;
    ny = (height + curH - 1) / curH;
    tex.image.id = source->image.id;
    tex.image.id += frame * nx * ny;
    x -= (width * scaleX) / 8192;
    y -= (height * scaleY) / 8192;
    tex.width = source->width;
    tex.format = source->format;
    tex.size = source->size;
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
        s += sOffset;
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
            gSPScisTextureRectangle(gdl++, xl << 2, yl << 2, (xl + xw + rightEdgeOffset) << 2, (yl + yw) << 2, 0, s, t, dsdx, dtdy);
            if (j == 0) {
                tex.height = source->height;
                hgt = (tileH * scaleY) / 4096;
            }
            cy = y2;
        }
        cx = x2;
    }
    return gdl;
}

SpriteDrawCommand *sprite_draw_end(SpriteDrawCommand *arg0) {
    { SpriteDrawCommand *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)gSpriteDrawEndDL; }
    gSpriteSkipPrimColor = 0;
    return arg0;
}

/*
 * This unit's .data from 0x800873D0 (partial): the display lists
 * sprite_draw_begin and sprite_draw_end call. actor_draw_and_pose and text_layout_and_draw also call
 * both.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx gSpriteDrawSetupDL[] = {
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
Gfx gSpriteDrawEndDL[] = {
    gsSPEndDisplayList(),
};
