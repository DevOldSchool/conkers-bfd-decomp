#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/rendering/view_render_setup.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

s32 memory_alloc(s32, s32, s32, s32);
void views_init_level_lights_and_planes(s32);
void view_layout(s32, s32, s32, s16);
void views_set_clip_planes(s32);

void views_init(s32 lastIndex, s32 arg1) {
    f32 scaled;
    s32 reducedWidth;
    register s32 last;
    s32 capacity;
    s32 view;

    gViewLastIndex = lastIndex;
    last = gViewLastIndex;
    if (lastIndex == 0) {
        capacity = 1;
    } else {
        capacity = last + 2;
    }
    gViews = (GameRenderView *)memory_alloc(capacity * 0x180, 1, 1, 0);
    gViewports = memory_alloc(capacity * 0x10, 1, 1, 0);
    if (gViewLastIndex == 1) {
        scaled = (gTwoPlayerLayoutWidth - 2.0f) * 0.8f;
        reducedWidth = scaled;
        gTwoPlayerWidthScale = (reducedWidth - reducedWidth % 4) / (gTwoPlayerLayoutWidth - 2.0f);
    }
    views_init_level_lights_and_planes(gLevel);
    last = gViewLastIndex;
    view = 0;
    if (last >= 0) {
        do {
            view_layout(view, last, 0x3FF, 0);
            last = gViewLastIndex;
            view += 1;
        } while (last >= view);
    }
    if (last != 0) {
        view_layout(view, 0, 0x3FF, 0);
    }
    gViewCountPending = 1;
    gViewHeaderPending = 1;
    gSkyClearBlack = 0;
    views_set_clip_planes(arg1);
}

void display_list_write_header(void) {
    s32 i;
    Gfx *gdl;

    for (i = 0; i < 2; i++) {
        gdl = gDisplayLists[i];
        { Gfx *command = gdl++; command->words.w0 = 0xDB060000; command->words.w1 = 0; }
        { Gfx *command = gdl++; command->words.w0 = 0xDB060000; command->words.w1 = 0; }
        { Gfx *command = gdl++; command->words.w0 = 0xDE000000; command->words.w1 = (u32)&gViewSetupDL; }
        { Gfx *command = gdl++; command->words.w0 = 0xFE000000; command->words.w1 = (u32)gDepthBuffer; }
        { Gfx *command = gdl++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&gViews[0].viewports[i]; }
        gDisplayListStarts[i] = gdl;
    }
}
/* Call context: view_clamp_screen_rect: unique active project prototype */
void view_clamp_screen_rect(f32 *, f32 *, f32 *, f32 *);

Gfx *view_set_scissor(Gfx *gdl, s16 view, s32 arg2, s32 arg3, s32 maxY, s32 mode) {
    { Gfx *command = gdl++; command->words.w0 = 0xE7000000; command->words.w1 = 0; }
    if (view == 0xFF) {
        { Gfx *command = gdl++; command->words.w0 = _SHIFTL(0xED, 24, 8) | _SHIFTL((s32)((f32)(2) * 4.0f), 12, 12) | _SHIFTL((s32)((f32)(0) * 4.0f), 0, 12); command->words.w1 = _SHIFTL(mode, 24, 2) | _SHIFTL((s32)((f32)(gScreenWidth - 2) * 4.0f), 12, 12) | _SHIFTL((s32)((f32)(gScreenHeight) * 4.0f), 0, 12); }
    } else {
        f32 ulx;
        f32 lrx;
        f32 uly;
        f32 lry;

        ulx = gViews[view].left;
        lrx = gViews[view].right;
        uly = gViews[view].top;
        if (maxY != 0) {
            if ((f32)maxY < gViews[view].bottom) {
                lry = (f32)maxY;
            } else {
                lry = gViews[view].bottom;
            }
        } else {
            lry = gViews[view].bottom;
        }
        view_clamp_screen_rect(&ulx, &uly, &lrx, &lry);
        { Gfx *command = gdl++; command->words.w0 = _SHIFTL(0xED, 24, 8) | _SHIFTL((s32)((f32)(ulx) * 4.0f), 12, 12) | _SHIFTL((s32)((f32)(uly) * 4.0f), 0, 12); command->words.w1 = _SHIFTL(mode, 24, 2) | _SHIFTL((s32)((f32)(lrx) * 4.0f), 12, 12) | _SHIFTL((s32)((f32)(lry) * 4.0f), 0, 12); }
    }
    return gdl;
}

Gfx *render_set_color_image(Gfx *gdl) {
    {
        Gfx *command = gdl++;

        command->words.w0 = ((gScreenWidth - 1) & 0xFFF) | 0xFF100000;
        command->words.w1 = (u32)gFrameBuffers[gFrameBufferIndex];
    }
    return gdl;
}

Gfx *render_fill_rect(Gfx *gdl, s32 ulx, s32 uly, s32 lrx, s32 lry) {
    if (ulx < 3) {
        ulx = 2;
    }
    if (uly <= 0) {
        uly = 0;
    }
    if (lrx >= gScreenWidth - 2) {
        lrx = gScreenWidth - 2;
    }
    if (lry >= gScreenHeight) {
        lry = gScreenHeight;
    }
    { Gfx *command = gdl++; command->words.w0 = _SHIFTL(0xF6, 24, 8) | _SHIFTL(lrx, 14, 10) | _SHIFTL(lry, 2, 10); command->words.w1 = _SHIFTL(ulx, 14, 10) | _SHIFTL(uly, 2, 10); }
    return gdl;
}
void matrix_transform_point_w(void *, f32, f32, f32, f32 *, f32 *, f32 *, f32 *);

void view_project_to_viewport(s16 view, f32 x, f32 y, f32 z, f32 *screenX,
                   f32 *screenY, f32 *depth) {
    f32 clipX;
    f32 clipY;
    f32 clipZ;
    f32 w;
    matrix_transform_point_w(gViewProjectionMatrices[view], x, y, z,
                   &clipX, &clipY, &clipZ, &w);
    w = 1.0f / w;
    *screenX = gViews[view].centerX +
            ((gViews[view].halfWidth + 5.0f) * clipX * w);
    *screenY = gViews[view].centerY -
            ((gViews[view].halfHeight + 5.0f) *
             clipY * w);
    z = clipZ * w;
    *depth = (z *
             (f32)gViews[view].viewports[gFrameBufferIndex].vp.vscale[2] +
             (f32)gViews[view].viewports[gFrameBufferIndex].vp.vtrans[2]) * 32.0f;
}
s32 view_bounds_fit_screen(s32);
void view_adjust_layout_fov(s32, s32);
f32 cosf(f32);
f32 sinf(f32);
void view_set_field_of_view_twice(s32, f32, f32, f32);

void view_layout(s32 view, s32 layout, s32 maxDepth, s16 adjustFov) {
    f32 angle;
    s32 half;
    f32 ratio;
    f32 aspect;
    f32 sine;

    gViews[view].width = (f32)gViewLayoutWidths[layout];
    gViews[view].height = (f32)gViewLayoutHeights[layout];
    if (layout != 0) {
        gViews[view].width -= 2.0f;
        gViews[view].height -= 2.0f;
    }
    gViews[view].baseScaleX = gViewLayoutBaseScaleX[layout];
    gViews[view].baseScaleY = 2.0f;
    if (layout == 1) {
        gViews[view].width *= gTwoPlayerWidthScale;
        gViews[view].baseFovX = 103.02f * gTwoPlayerWidthScale;
        gViews[view].baseFovY = 50.0f;
    } else {
        gViews[view].baseFovX = 60.6f;
        gViews[view].baseFovY = 50.0f;
    }
    gViews[view].fovX = gViews[view].baseFovX;
    gViews[view].fovY = gViews[view].baseFovY;
    gViews[view].aspect = gViews[view].width / gViews[view].height;
    gViews[view].halfWidth = gViews[view].width * 0.5f;
    gViews[view].halfHeight = gViews[view].height * 0.5f;
    gViews[view].centerX = gViewCenters[layout][view][0];
    gViews[view].centerY = gViewCenters[layout][view][1];
    gViews[view].left = gViews[view].centerX - gViews[view].halfWidth;
    gViews[view].top = gViews[view].centerY - gViews[view].halfHeight;
    gViews[view].right = gViews[view].centerX + gViews[view].halfWidth;
    gViews[view].bottom = gViews[view].centerY + gViews[view].halfHeight;
    if (adjustFov != 0) {
        view_adjust_layout_fov(view, layout);
    } else {
        ratio = (f32)gViewLayoutWidths[0] / (f32)gViewLayoutHeights[0];
        aspect = gViews[view].width / gViews[view].height;
        gViews[view].spriteScaleX = (gViews[view].width / (f32)gViewLayoutWidths[0]) * (ratio / aspect);
        gViews[view].spriteScaleY = gViews[view].height / (f32)gViewLayoutHeights[0];
    }
    half = maxDepth >> 1;
    angle = gViews[view].baseFovX * 0.5f * 0.017453292f;
    sine = sinf(angle);
    gViews[view].tangentPerPixelX = sine / (cosf(angle) * gViews[view].halfWidth);
    angle = gViews[view].baseFovY * 0.5f * 0.017453292f;
    sine = sinf(angle);
    gViews[view].tangentPerPixelY = sine / (cosf(angle) * gViews[view].halfHeight);
    ((Vp *)gViewports)[view].vp.vscale[0] = 2.0f * (gViews[view].width + 10.0f);
    ((Vp *)gViewports)[view].vp.vscale[1] = 2.0f * (gViews[view].height + 10.0f);
    ((Vp *)gViewports)[view].vp.vscale[2] = half;
    ((Vp *)gViewports)[view].vp.vscale[3] = 0;
    ((Vp *)gViewports)[view].vp.vtrans[0] = gViews[view].centerX * 4.0f;
    ((Vp *)gViewports)[view].vp.vtrans[1] = gViews[view].centerY * 4.0f;
    ((Vp *)gViewports)[view].vp.vtrans[2] = half;
    ((Vp *)gViewports)[view].vp.vtrans[3] = 0;
    gViews[view].viewports[gFrameBufferIndex] = ((Vp *)gViewports)[view];
    gViews[view].viewports[!gFrameBufferIndex] = gViews[view].viewports[gFrameBufferIndex];
    gViews[view].projectionScale = 1.0f;
    gViews[view].boundsFitScreen = view_bounds_fit_screen(view);
    view_clamp_screen_rect(&gViews[view].left, &gViews[view].top, &gViews[view].right, &gViews[view].bottom);
    view_set_field_of_view_twice(view, 0.0f, 0.0f, gViews[view].projectionScale);
    gViewOrder[view] = view;
}

s32 view_bounds_fit_screen(s32 view) {
    f32 maxX;
    f32 maxY;

    maxX = (f32) gScreenWidth - 2.0f;
    maxY = (f32) gScreenHeight;
    if ((gViews[view].left < 2.0f) || (maxX < gViews[view].right)) {
        return 0;
    }
    if ((gViews[view].top < 0.0f) || (maxY < gViews[view].bottom)) {
        return 0;
    }
    return 1;
}
void view_clamp_screen_rect(f32 *left, f32 *top, f32 *right, f32 *bottom) {
    f32 x0;
    f32 x1;
    f32 y0;
    f32 y1;
    f32 maxLeft;
    f32 maxRight;
    f32 maxTop;
    f32 maxBottom;
    f32 newLeft;
    f32 newRight;
    f32 newTop;
    f32 newBottom;

    x0 = *left;
    if (x0 < 2.0f) {
        *left = 2.0f;
    } else {
        maxLeft = (f32) gScreenWidth - 2.0f;
        if (maxLeft < x0) {
            newLeft = maxLeft;
        } else {
            newLeft = x0;
        }
        *left = newLeft;
    }
    x1 = *right;
    if (x1 < 2.0f) {
        *right = 2.0f;
    } else {
        maxRight = (f32) gScreenWidth - 2.0f;
        if (maxRight < x1) {
            newRight = maxRight;
        } else {
            newRight = x1;
        }
        *right = newRight;
    }
    y0 = *top;
    if (y0 < 0.0f) {
        *top = 0.0f;
    } else {
        maxTop = (f32) gScreenHeight;
        if (maxTop < y0) {
            newTop = maxTop;
        } else {
            newTop = y0;
        }
        *top = newTop;
    }
    y1 = *bottom;
    if (y1 < 0.0f) {
        *bottom = 0.0f;
        return;
    }
    maxBottom = (f32) gScreenHeight;
    if (maxBottom < y1) {
        newBottom = maxBottom;
    } else {
        newBottom = y1;
    }
    *bottom = newBottom;
}
f32 cosf(f32);
f32 sinf(f32);
f32 math_atan2(f32, f32);
void view_set_field_of_view(s32, f32, f32, f32, f32);

void view_adjust_layout_fov(s32 view, s32 layout) {
    f32 angleX;
    f32 angleY;
    f32 tanX;
    f32 tanY;
    f32 distX;
    f32 distY;
    f32 offsetX;
    f32 offsetY;

    angleX = gViews[view].baseFovX * 0.008726646f;
    angleY = gViews[view].baseFovY * 0.008726646f;
    tanX = sinf(angleX) / cosf(angleX);
    tanY = sinf(angleY) / cosf(angleY);
    distX = (f32)gViewLayoutWidths[layout] / (2.0f * tanX);
    distY = (f32)gViewLayoutHeights[layout] / (2.0f * tanY);
    offsetX = math_atan2(gViews[view].halfWidth, distX) * 114.59155f - gViews[layout].baseFovX;
    offsetY = math_atan2(gViews[view].halfHeight, distY) * 114.59155f - gViews[layout].baseFovY;
    view_set_field_of_view(view, offsetX, offsetY, 1.0f, 0.0f);
}
f32 cosf(f32);
f32 sinf(f32);

void view_update_planes(s32 viewIndex) {
    f32 sine;
    f32 negativeCosine;
    f32 cosine;
    f32 halfFovX;
    GameRenderView *view;
    f32 halfFovY;

    view = &gViews[viewIndex];
    halfFovX = view->fovX * 0.5f;
    halfFovY = view->fovY * 0.5f;
    cosine = cosf(-halfFovX * 0.017453292f);
    sine = sinf(-halfFovX * 0.017453292f);
    negativeCosine = -cosine;
    view->leftNormal.x = -negativeCosine;
    view->rightNormal.x = negativeCosine;
    view->rightNormal.z = sine;
    view->leftNormal.z = sine;
    view->rightNormal.y = 0.0f;
    view->leftNormal.y = 0.0f;
    cosine = cosf(halfFovY * 0.017453292f);
    sine = -sinf(halfFovY * 0.017453292f);
    negativeCosine = -cosine;
    view->topNormal.x = 0.0f;
    view->topNormal.y = negativeCosine;
    view->topNormal.z = sine;
    view->bottomNormal.x = 0.0f;
    view->bottomNormal.y = -negativeCosine;
    view->bottomNormal.z = sine;
}
