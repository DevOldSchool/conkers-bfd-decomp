#include "types.h"
#define F3DEX_GBI_2
#include "PR/gbi.h"
#include "game_render_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1A11B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_helper_groups.md
 */

#define ABS(x) ((x) < 0 ? -(x) : (x))

Gfx *view_set_scissor(Gfx *, s16, s32, s32, s32, s32);
Gfx *render_set_color_image(Gfx *);

Gfx *func_15173D00(Gfx *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s16 arg6) {
    gDPPipeSync(arg0++);
    gDPSetRenderMode(arg0++, 0, 0);
    gDPSetTexturePersp(arg0++, G_TP_NONE);
    gDPSetCycleType(arg0++, G_CYC_COPY);
    gDPSetAlphaCompare(arg0++, G_AC_NONE);
    gDPSetTextureLUT(arg0++, G_TT_NONE);
    gDPSetColorDither(arg0++, G_CD_DISABLE);
    gDPSetAlphaDither(arg0++, G_AD_DISABLE);
    gDPLoadTextureBlock(arg0++, gDepthBuffer + arg2 * gScreenWidth, G_IM_FMT_RGBA, G_IM_SIZ_16b, (s32)gViews[arg6].width, 1, 0,
        G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetColorImage(arg0++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 4, arg4);
    gDPSetScissor(arg0++, G_SC_NON_INTERLACE, 0, 0, (s32)gViews[arg6].width, 1);
    gSPTextureRectangle(arg0++, 0 << 2, 0 << 2, 3 << 2, 1 << 2, G_TX_RENDERTILE, arg1 << 5, 0, 4 << 10, 1 << 10);
    gDPLoadTextureBlock(arg0++, gFrameBuffers[gFrameBufferIndex] + arg2 * gScreenWidth, G_IM_FMT_RGBA, G_IM_SIZ_16b, (s32)gViews[arg6].width, 1, 0,
        G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetColorImage(arg0++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 4, arg5);
    gSPTextureRectangle(arg0++, 0 << 2, 0 << 2, 3 << 2, 1 << 2, G_TX_RENDERTILE, arg1 << 5, 0, 4 << 10, 1 << 10);
    arg0 = view_set_scissor(render_set_color_image(arg0), gViewCurrent, 0, 0, 0, 0);
    gDPSetTexturePersp(arg0++, G_TP_PERSP);
    return arg0;
}

typedef struct {
    f32 field_0;
    f32 field_4;
    f32 field_8;
    u8 state;
    u8 pad_D[3];
    u8 field_10[0x24];
    s8 field_34;
    u8 pad_35[3];
    s32 field_38;
} Game1A11B0Entry;

/* D_8008A080, which func_151742EC indexes below, is one null word that game_16EE20.c defines in front of its
 * selector callbacks at gActorGroundEffectSelectors (declared in globals.h). The GAME code has no call to func_151745F0, which
 * sets field_34 here, and the GAME data no pointer to it, so the call never runs and its argument list rests on
 * the call at 0x15174424 alone.
 */
extern Game1A11B0Entry D_800DD348[];

void view_project_to_viewport(s16, f32, f32, f32, f32 *, f32 *, f32 *);

Gfx *func_151742EC(Gfx *arg0, s32 arg1) {
    f32 x;
    f32 y;
    f32 z;
    s32 i;
    Game1A11B0Entry *entry;
    DepthEncoding *encoding;
    u16 packed;
    s32 depth;
    s32 sx;
    s32 sy;
    s32 r;
    s32 g;
    s32 b;
    u16 *pixel;
    u16 *colorPixel;

    if (arg1 != 0) {
        return arg0;
    }
    for (i = 0; i < 3; i++) {
        entry = &D_800DD348[i];
        if (entry->state != gFrameBufferIndex + 1) {
            continue;
        }
        packed = D_800DD310[i][0];
        encoding = &gDepthEncodings[packed >> 13];
        depth = (u32)(encoding->base + (((packed >> 2) & 0x7FF) << encoding->shift)) >> 3;
        // RULE-EXCEPTION: block, the scope of diff keeps move a1,t7 at 0x151743B4; function-scope diff scores 265
        {
            s32 diff = depth - D_800DD300[i];

            if (ABS(diff) < 300) {
                r = (D_800DD328[i][0] >> 8) & 0xF8;
                g = (D_800DD328[i][0] >> 3) & 0xF8;
                b = (D_800DD328[i][0] << 2) & 0xF8;
                D_800DD340 = D_800DD328[i][0];
                if (entry->field_34 != -1) {
                    D_8008A080[entry->field_34](entry, r, g, b);
                }
            }
        }
        entry->state = 0;
    }
    for (i = 0; i < 3; i++) {
        entry = &D_800DD348[i];
        if (entry->state == 3) {
            pixel = D_800DD310[i];
            colorPixel = D_800DD328[i];
            *pixel = 0xFFFF;
            entry->state = gFrameBufferIndex + 1;
            view_project_to_viewport(arg1, entry->field_0, entry->field_4, entry->field_8, &x, &y, &z);
            sx = x;
            sy = y;
            D_800DD300[i] = z;
            if (sx >= (s32)gViews[arg1].left && sx < (s32)gViews[arg1].right &&
                sy >= (s32)gViews[arg1].top && sy < (s32)gViews[arg1].bottom) {
                arg0 = func_15173D00(arg0, sx, sy, 1, (s32)pixel, (s32)colorPixel, arg1);
            }
        }
    }
    return arg0;
}

s32 func_151745F0(f32 arg0, f32 arg1, f32 arg2, void *arg3, s8 arg4, s32 arg5) {
    typedef struct { u32 words[9]; } Copy9;
    s32 i;
    Game1A11B0Entry *entry;
    for (i = 0; i < 3; i++) {
        entry = &D_800DD348[i];
        if (entry->state == 0) {
            entry->field_0 = arg0;
            entry->field_4 = arg1;
            entry->state = 3;
            entry->field_8 = arg2;
            entry->field_34 = arg4;
            entry->field_38 = arg5;
            if (arg3 != 0) {
                *(Copy9 *)entry->field_10 = *(Copy9 *)arg3;
            }
            return 0;
        }
    }
    return 1;
}
