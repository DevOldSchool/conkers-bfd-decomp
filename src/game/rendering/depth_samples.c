#include "types.h"
#define F3DEX_GBI_2
#include "PR/gbi.h"
#include "game_render_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/rendering/depth_samples.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_helper_groups.md
 */

#define ABS(x) ((x) < 0 ? -(x) : (x))

Gfx *view_set_scissor(Gfx *, s16, s32, s32, s32, s32);
Gfx *render_set_color_image(Gfx *);

Gfx *depth_sample_copy_pixels(Gfx *gdl, s32 x, s32 y, s32 arg3, s32 depthPixels, s32 colorPixels, s16 view) {
    gDPPipeSync(gdl++);
    gDPSetRenderMode(gdl++, 0, 0);
    gDPSetTexturePersp(gdl++, G_TP_NONE);
    gDPSetCycleType(gdl++, G_CYC_COPY);
    gDPSetAlphaCompare(gdl++, G_AC_NONE);
    gDPSetTextureLUT(gdl++, G_TT_NONE);
    gDPSetColorDither(gdl++, G_CD_DISABLE);
    gDPSetAlphaDither(gdl++, G_AD_DISABLE);
    gDPLoadTextureBlock(gdl++, gDepthBuffer + y * gScreenWidth, G_IM_FMT_RGBA, G_IM_SIZ_16b,
                        (s32)gViews[view].width, 1, 0,
        G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetColorImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 4, depthPixels);
    gDPSetScissor(gdl++, G_SC_NON_INTERLACE, 0, 0, (s32)gViews[view].width, 1);
    gSPTextureRectangle(gdl++, 0 << 2, 0 << 2, 3 << 2, 1 << 2, G_TX_RENDERTILE, x << 5, 0, 4 << 10, 1 << 10);
    gDPLoadTextureBlock(gdl++, gFrameBuffers[gFrameBufferIndex] + y * gScreenWidth, G_IM_FMT_RGBA, G_IM_SIZ_16b,
                        (s32)gViews[view].width, 1, 0,
        G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetColorImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 4, colorPixels);
    gSPTextureRectangle(gdl++, 0 << 2, 0 << 2, 3 << 2, 1 << 2, G_TX_RENDERTILE, x << 5, 0, 4 << 10, 1 << 10);
    gdl = view_set_scissor(render_set_color_image(gdl), gViewCurrent, 0, 0, 0, 0);
    gDPSetTexturePersp(gdl++, G_TP_PERSP);
    return gdl;
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 state;
    u8 unk_D[3];
    u8 payload[0x24];
    s8 callback;
    u8 unk_35[3];
    s32 unk_38;
} DepthSampleRequest;

/* gDepthSampleColorCallbacks is one null word just before gActorGroundEffectSelectors in ground_effects_and_render_helpers.c.
 * No GAME call or data pointer reaches depth_sample_queue, which sets the callback index.
 * Only the indirect call at 0x15174424 gives the argument list.
 */
extern DepthSampleRequest gDepthSampleRequests[];

void view_project_to_viewport(s16, f32, f32, f32, f32 *, f32 *, f32 *);

Gfx *depth_samples_process(Gfx *gdl, s32 view) {
    f32 x;
    f32 y;
    f32 z;
    s32 i;
    DepthSampleRequest *entry;
    DepthEncoding *encoding;
    u16 packed;
    s32 depth;
    s32 sx;
    s32 sy;
    s32 r;
    s32 g;
    s32 b;
    u16 *depthPixels;
    u16 *colorPixels;

    if (view != 0) {
        return gdl;
    }
    for (i = 0; i < 3; i++) {
        entry = &gDepthSampleRequests[i];
        if (entry->state != gFrameBufferIndex + 1) {
            continue;
        }
        packed = gDepthSamplePixels[i][0];
        encoding = &gDepthEncodings[packed >> 13];
        depth = (u32)(encoding->base + (((packed >> 2) & 0x7FF) << encoding->shift)) >> 3;
        // RULE-EXCEPTION: block, the scope of diff keeps move a1,t7 at 0x151743B4; function-scope diff scores 265
        {
            s32 diff = depth - gDepthSampleProjectedZ[i];

            if (ABS(diff) < 300) {
                r = (gDepthSampleColorPixels[i][0] >> 8) & 0xF8;
                g = (gDepthSampleColorPixels[i][0] >> 3) & 0xF8;
                b = (gDepthSampleColorPixels[i][0] << 2) & 0xF8;
                gDepthSampleLastColor = gDepthSampleColorPixels[i][0];
                if (entry->callback != -1) {
                    gDepthSampleColorCallbacks[entry->callback](entry, r, g, b);
                }
            }
        }
        entry->state = 0;
    }
    for (i = 0; i < 3; i++) {
        entry = &gDepthSampleRequests[i];
        if (entry->state == 3) {
            depthPixels = gDepthSamplePixels[i];
            colorPixels = gDepthSampleColorPixels[i];
            *depthPixels = 0xFFFF;
            entry->state = gFrameBufferIndex + 1;
            view_project_to_viewport(view, entry->x, entry->y, entry->z, &x, &y, &z);
            sx = x;
            sy = y;
            gDepthSampleProjectedZ[i] = z;
            if (sx >= (s32)gViews[view].left && sx < (s32)gViews[view].right &&
                sy >= (s32)gViews[view].top && sy < (s32)gViews[view].bottom) {
                gdl = depth_sample_copy_pixels(gdl, sx, sy, 1, (s32)depthPixels, (s32)colorPixels, view);
            }
        }
    }
    return gdl;
}

s32 depth_sample_queue(f32 x, f32 y, f32 z, void *payload, s8 callback, s32 arg5) {
    typedef struct { u32 words[9]; } DepthSamplePayload;
    s32 i;
    DepthSampleRequest *entry;
    for (i = 0; i < 3; i++) {
        entry = &gDepthSampleRequests[i];
        if (entry->state == 0) {
            entry->x = x;
            entry->y = y;
            entry->state = 3;
            entry->z = z;
            entry->callback = callback;
            entry->unk_38 = arg5;
            if (payload != 0) {
                *(DepthSamplePayload *)entry->payload = *(DepthSamplePayload *)payload;
            }
            return 0;
        }
    }
    return 1;
}
