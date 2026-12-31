#include "types.h"
#define F3DEX_GBI_2
#include "PR/gbi.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/screen/framebuffer_motion_blur.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_type4b_framebuffer_groups.md
 */

Gfx *framebuffer_draw_copy(Gfx *arg0, u16 *arg1, s32 arg2, s32 arg3) {
    u32 width;
    u32 y;
    u32 height;
    u16 *address;
    u32 rows;
    u32 x;
    u32 cols;

    width = gScreenWidth;
    height = gScreenHeight;
    // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x88 that no instruction touches; without this local the frame is 0x90 not 0x98 (score 84), an unused declaration scores 26; copying arg2/arg3 or leaving address unread also scores 0 (interchangeable), the read copy follows motion_trail_blend_buffer
    address = arg1;
    gDPPipeSync(arg0++);
    gDPSetCombineMode(arg0++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetOtherMode(arg0++, G_AD_DISABLE | G_CD_DISABLE | G_CK_NONE | G_TC_FILT | G_TF_POINT | G_TT_NONE | G_TL_TILE | G_TD_CLAMP | G_TP_NONE | G_CYC_1CYCLE | G_PM_NPRIMITIVE | 0xF,
        G_RM_OPA_SURF | G_RM_OPA_SURF2);
    gSPLoadGeometryMode(arg0++, 0);
    gSPTexture(arg0++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    rows = 16;
    for (y = 0; y < height; y += rows) {
        if (y + rows > height) rows = height - y;
        for (x = 0, cols = 128; x < width; x += cols) {
            if (x + cols > width) cols = width - x;
            gDPLoadTextureTile(arg0++, address, G_IM_FMT_RGBA, G_IM_SIZ_16b, width, height, x, y, x + cols - 1, y + rows - 1, 0,
                G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gSPTextureRectangle(arg0++, x << 2, y << 2, (x + cols) << 2, (y + rows) << 2, G_TX_RENDERTILE, x << 5, y << 5, 1 << 10, 1 << 10);
            gDPPipeSync(arg0++);
        }
    }
    gDPSetOtherMode(arg0++, G_AD_DISABLE | G_CD_MAGICSQ | G_CK_NONE | G_TC_FILT | G_TF_POINT | G_TT_NONE | G_TL_TILE | G_TD_CLAMP | G_TP_PERSP | G_CYC_1CYCLE | G_PM_NPRIMITIVE | 0xF,
        G_RM_OPA_SURF | G_RM_OPA_SURF2);
    return arg0;
}

void framebuffer_blur(void *arg0) {
    s32 height;
    s32 width;
    s32 y;
    s32 x;
    u16 red;
    u16 green;
    u16 blue;
    u16 previous;
    u16 current;
    u16 next;
    u16 *row;
    u16 *cursor;

    width = gScreenWidth;
    height = gScreenHeight;
    row = arg0;
    for (y = 0; y < height; y++) {
        cursor = row + 1;
        current = row[1];
        next = row[2];
        for (x = 1; x < width - 1; x++) {
            previous = current;
            current = next;
            next = cursor[2];
            red = (current >> 11) & 31;
            red += (previous >> 12) & 15;
            red += (next >> 12) & 15;
            green = (current >> 6) & 31;
            green += (previous >> 7) & 15;
            green += (next >> 7) & 15;
            blue = (current >> 1) & 31;
            blue += (previous >> 2) & 15;
            blue = (blue + ((next >> 2) & 15)) & 0x3E;
            // RULE-EXCEPTION: dead store, the reference builds the packed pixel in previous's register (0x151D629C or $t4,$t6,$t8; $t4 is previous, reloaded by move $t4,$t0 at 0x151D6348) before the next iteration overwrites it; plain cursor[1] = ... scores 90, an unused u16 local scores 90, chaining through red/green/blue/next instead scores 455-1200
            cursor[1] = previous = ((red & 0x3E) << 10) | ((green & 0x3E) << 5) | blue | 1;
            cursor++;
        }
        row += width;
    }
}
Gfx *motion_trail_blend_buffer(Gfx *gdl, s32 buffer, s32 rightInset, s32 alpha) {
    u32 width;
    u32 y;
    u32 height;
    s32 address;
    u32 stride;

    width = gScreenWidth;
    height = gScreenHeight;
    address = buffer;
    stride = width * 8;
    gDPSetPrimColor(gdl++, 0, 0, 255, 255, 255, alpha);
    gDPSetCombineMode(gdl++, G_CC_MODULATEI_PRIM, G_CC_MODULATEI_PRIM);
    gDPSetOtherMode(gdl++,
                    G_AD_DISABLE | G_CD_DISABLE | G_CK_NONE | G_TC_FILT | G_TF_POINT | G_TT_NONE | G_TL_TILE | G_TD_CLAMP | G_TP_NONE | G_CYC_1CYCLE | G_PM_NPRIMITIVE | 0xF,
        G_RM_CLD_SURF | G_RM_CLD_SURF2);
    gSPLoadGeometryMode(gdl++, 0);
    gSPTexture(gdl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    for (y = 0; y < height; y += 4) {
        gDPLoadTextureBlock(gdl++, address + 0x80000000, G_IM_FMT_RGBA, G_IM_SIZ_16b, width, 4, 0,
            G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gSPTextureRectangle(gdl++, 0 << 2, y << 2, (width - rightInset) << 2, (y + 4) << 2, G_TX_RENDERTILE, 0, 0,
                            1 << 10, 1 << 10);
        gDPPipeSync(gdl++);
        address += stride;
    }
    return gdl;
}
void memory_set_tag(void *, s32);

void motion_trail_set(s32 alpha, s32 mode) {
    if ((gLevel != LEVEL_THE_WINDMILL) || (gMemoryExpanded != 0)) {
        if (mode == 0) {
            alpha = 0;
        }
        gMotionTrailAlpha = alpha;
        if (alpha != 0) {
            gMotionTrailMode = mode;
        } else {
            gMotionTrailMode = 0;
        }
        if ((alpha == 0) && (gMotionTrailBuffer != 0)) {
            memory_set_tag((void *)gMotionTrailBuffer, 3);
            gMotionTrailBuffer = 0;
        }
    }
}
Gfx *render_set_color_image(Gfx *);
s32 memory_alloc(s32, s32, s32, s32);
Gfx *motion_trail_blend_buffer(Gfx *, s32, s32, s32);
Gfx *framebuffer_draw_copy(Gfx *, u16 *, s32, s32);


Gfx *motion_trail_draw(Gfx *arg0) {
    u32 flags;

    if (((u8)gMotionTrailAlpha == 0 && gLevel != LEVEL_W1_VOLCANO_RACE && gLevel != LEVEL_WMP_VOLCANO_RACE) || gPaused != 0) {
        return arg0;
    }
    flags = (u8)gMotionTrailAlpha;
    if (flags != 0) {
        gDPPipeSync(arg0++);
        if (gMotionTrailBuffer != 0) {
            arg0 = motion_trail_blend_buffer(arg0, gMotionTrailBuffer, 0, flags);
        } else {
            gMotionTrailBuffer = memory_alloc(gScreenWidth * gScreenHeight * 2, 1, 3, 1);
            if (gMotionTrailBuffer == 0) {
                return arg0;
            }
        }
        gDPSetColorImage(arg0++, G_IM_FMT_RGBA, G_IM_SIZ_16b, gScreenWidth, gMotionTrailBuffer);
        gDPSetScissor(arg0++, G_SC_NON_INTERLACE, 0, 0, gScreenWidth, gScreenHeight);
        arg0 = framebuffer_draw_copy(arg0, gFrameBuffers[gFrameBufferIndex], 0, 4);
        gDPSetOtherMode(arg0++, G_AD_DISABLE | G_CD_MAGICSQ | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE | G_TL_TILE | G_TD_CLAMP | G_TP_PERSP | G_CYC_1CYCLE | G_PM_NPRIMITIVE | 0xF,
            G_RM_ZB_OPA_SURF | G_RM_ZB_OPA_SURF2);
        gSPSetGeometryMode(arg0++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH);
        arg0 = render_set_color_image(arg0);
    }
    return arg0;
}
