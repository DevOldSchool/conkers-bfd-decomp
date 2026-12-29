#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_476D0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

s32 memory_alloc(s32, s32, s32, s32);
void func_150006E0(s32);
void view_layout(s32, s32, s32, s16);
void views_set_clip_planes(s32);

void views_init(s32 arg0, s32 arg1) {
    f32 scaled;
    s32 temp_ft4;
    register s32 temp_s1;
    s32 var_s0;
    s32 var_s0_2;

    gViewLastIndex = arg0;
    temp_s1 = gViewLastIndex;
    if (arg0 == 0) {
        var_s0 = 1;
    } else {
        var_s0 = temp_s1 + 2;
    }
    gViews = (GameRenderView *)memory_alloc(var_s0 * 0x180, 1, 1, 0);
    D_800BE62C = memory_alloc(var_s0 * 0x10, 1, 1, 0);
    if (gViewLastIndex == 1) {
        scaled = (D_800BE63C - 2.0f) * 0.8f;
        temp_ft4 = scaled;
        D_800BE6B8 = (temp_ft4 - temp_ft4 % 4) / (D_800BE63C - 2.0f);
    }
    func_150006E0(gLevel);
    temp_s1 = gViewLastIndex;
    var_s0_2 = 0;
    if (temp_s1 >= 0) {
        do {
            view_layout(var_s0_2, temp_s1, 0x3FF, 0);
            temp_s1 = gViewLastIndex;
            var_s0_2 += 1;
        } while (temp_s1 >= var_s0_2);
    }
    if (temp_s1 != 0) {
        view_layout(var_s0_2, 0, 0x3FF, 0);
    }
    D_800BE617 = 1;
    D_800BE614 = 1;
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
        { Gfx *command = gdl++; command->words.w0 = 0xDE000000; command->words.w1 = (u32)&D_8002C930; }
        { Gfx *command = gdl++; command->words.w0 = 0xFE000000; command->words.w1 = (u32)gDepthBuffer; }
        { Gfx *command = gdl++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&gViews[0].viewports[i]; }
        D_800BE9D8[i] = gdl;
    }
}
/* Call context: func_1501AF44: unique active project prototype */
void func_1501AF44(f32 *, f32 *, f32 *, f32 *);

Gfx *view_set_scissor(Gfx *arg0, s16 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    { Gfx *command = arg0++; command->words.w0 = 0xE7000000; command->words.w1 = 0; }
    if (arg1 == 0xFF) {
        { Gfx *command = arg0++; command->words.w0 = _SHIFTL(0xED, 24, 8) | _SHIFTL((s32)((f32)(2) * 4.0f), 12, 12) | _SHIFTL((s32)((f32)(0) * 4.0f), 0, 12); command->words.w1 = _SHIFTL(arg5, 24, 2) | _SHIFTL((s32)((f32)(gScreenWidth - 2) * 4.0f), 12, 12) | _SHIFTL((s32)((f32)(gScreenHeight) * 4.0f), 0, 12); }
    } else {
        f32 ulx;
        f32 lrx;
        f32 uly;
        f32 lry;

        ulx = gViews[arg1].left;
        lrx = gViews[arg1].right;
        uly = gViews[arg1].top;
        if (arg4 != 0) {
            if ((f32)arg4 < gViews[arg1].bottom) {
                lry = (f32)arg4;
            } else {
                lry = gViews[arg1].bottom;
            }
        } else {
            lry = gViews[arg1].bottom;
        }
        func_1501AF44(&ulx, &uly, &lrx, &lry);
        { Gfx *command = arg0++; command->words.w0 = _SHIFTL(0xED, 24, 8) | _SHIFTL((s32)((f32)(ulx) * 4.0f), 12, 12) | _SHIFTL((s32)((f32)(uly) * 4.0f), 0, 12); command->words.w1 = _SHIFTL(arg5, 24, 2) | _SHIFTL((s32)((f32)(lrx) * 4.0f), 12, 12) | _SHIFTL((s32)((f32)(lry) * 4.0f), 0, 12); }
    }
    return arg0;
}

Gfx *render_set_color_image(Gfx *arg0) {
    {
        Gfx *command = arg0++;

        command->words.w0 = ((gScreenWidth - 1) & 0xFFF) | 0xFF100000;
        command->words.w1 = (u32)gFrameBuffers[gFrameBufferIndex];
    }
    return arg0;
}

Gfx *render_fill_rect(Gfx *arg0, s32 ulx, s32 uly, s32 lrx, s32 lry) {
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
    { Gfx *command = arg0++; command->words.w0 = _SHIFTL(0xF6, 24, 8) | _SHIFTL(lrx, 14, 10) | _SHIFTL(lry, 2, 10); command->words.w1 = _SHIFTL(ulx, 14, 10) | _SHIFTL(uly, 2, 10); }
    return arg0;
}
void matrix_transform_point_w(void *, f32, f32, f32, f32 *, f32 *, f32 *, f32 *);

void func_1501A764(s16 arg0, f32 arg1, f32 arg2, f32 arg3, f32 *arg4,
                   f32 *arg5, f32 *arg6) {
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    matrix_transform_point_w(gViewProjectionMatrices[arg0], arg1, arg2, arg3,
                   &sp34, &sp30, &sp2C, &sp28);
    sp28 = 1.0f / sp28;
    *arg4 = gViews[arg0].center_x +
            ((gViews[arg0].field0C + 5.0f) * sp34 * sp28);
    *arg5 = gViews[arg0].center_y -
            ((gViews[arg0].field10 + 5.0f) *
             sp30 * sp28);
    arg3 = sp2C * sp28;
    *arg6 = (arg3 *
             (f32)gViews[arg0].viewports[gFrameBufferIndex].vp.vscale[2] +
             (f32)gViews[arg0].viewports[gFrameBufferIndex].vp.vtrans[2]) * 32.0f;
}
s32 func_1501AE94(s32);
void func_1501B0A0(s32, s32);
f32 cosf(f32);
f32 sinf(f32);
void view_set_field_of_view_twice(s32, f32, f32, f32);

void view_layout(s32 arg0, s32 arg1, s32 arg2, s16 arg3) {
    f32 angle;
    s32 half;
    f32 ratio;
    f32 aspect;
    f32 sine;

    gViews[arg0].width = (f32)D_800BE638[arg1];
    gViews[arg0].height = (f32)D_800BE650[arg1];
    if (arg1 != 0) {
        gViews[arg0].width -= 2.0f;
        gViews[arg0].height -= 2.0f;
    }
    gViews[arg0].base_x = D_80082FA8[arg1];
    gViews[arg0].base_y = 2.0f;
    if (arg1 == 1) {
        gViews[arg0].width *= D_800BE6B8;
        gViews[arg0].scale_x = 103.02f * D_800BE6B8;
        gViews[arg0].scale_y = 50.0f;
    } else {
        gViews[arg0].scale_x = 60.6f;
        gViews[arg0].scale_y = 50.0f;
    }
    gViews[arg0].value_x = gViews[arg0].scale_x;
    gViews[arg0].value_y = gViews[arg0].scale_y;
    gViews[arg0].aspect = gViews[arg0].width / gViews[arg0].height;
    gViews[arg0].field0C = gViews[arg0].width * 0.5f;
    gViews[arg0].field10 = gViews[arg0].height * 0.5f;
    gViews[arg0].center_x = gViewCenters[arg1][arg0][0];
    gViews[arg0].center_y = gViewCenters[arg1][arg0][1];
    gViews[arg0].left = gViews[arg0].center_x - gViews[arg0].field0C;
    gViews[arg0].top = gViews[arg0].center_y - gViews[arg0].field10;
    gViews[arg0].right = gViews[arg0].center_x + gViews[arg0].field0C;
    gViews[arg0].bottom = gViews[arg0].center_y + gViews[arg0].field10;
    if (arg3 != 0) {
        func_1501B0A0(arg0, arg1);
    } else {
        ratio = (f32)D_800BE638[0] / (f32)D_800BE650[0];
        aspect = gViews[arg0].width / gViews[arg0].height;
        gViews[arg0].spriteScaleX = (gViews[arg0].width / (f32)D_800BE638[0]) * (ratio / aspect);
        gViews[arg0].spriteScaleY = gViews[arg0].height / (f32)D_800BE650[0];
    }
    half = arg2 >> 1;
    angle = gViews[arg0].scale_x * 0.5f * 0.017453292f;
    sine = sinf(angle);
    gViews[arg0].tangentPerPixelX = sine / (cosf(angle) * gViews[arg0].field0C);
    angle = gViews[arg0].scale_y * 0.5f * 0.017453292f;
    sine = sinf(angle);
    gViews[arg0].tangentPerPixelY = sine / (cosf(angle) * gViews[arg0].field10);
    ((Vp *)D_800BE62C)[arg0].vp.vscale[0] = 2.0f * (gViews[arg0].width + 10.0f);
    ((Vp *)D_800BE62C)[arg0].vp.vscale[1] = 2.0f * (gViews[arg0].height + 10.0f);
    ((Vp *)D_800BE62C)[arg0].vp.vscale[2] = half;
    ((Vp *)D_800BE62C)[arg0].vp.vscale[3] = 0;
    ((Vp *)D_800BE62C)[arg0].vp.vtrans[0] = gViews[arg0].center_x * 4.0f;
    ((Vp *)D_800BE62C)[arg0].vp.vtrans[1] = gViews[arg0].center_y * 4.0f;
    ((Vp *)D_800BE62C)[arg0].vp.vtrans[2] = half;
    ((Vp *)D_800BE62C)[arg0].vp.vtrans[3] = 0;
    gViews[arg0].viewports[gFrameBufferIndex] = ((Vp *)D_800BE62C)[arg0];
    gViews[arg0].viewports[!gFrameBufferIndex] = gViews[arg0].viewports[gFrameBufferIndex];
    gViews[arg0].field84 = 1.0f;
    gViews[arg0].unk_01 = func_1501AE94(arg0);
    func_1501AF44(&gViews[arg0].left, &gViews[arg0].top, &gViews[arg0].right, &gViews[arg0].bottom);
    view_set_field_of_view_twice(arg0, 0.0f, 0.0f, gViews[arg0].field84);
    gViewOrder[arg0] = arg0;
}

s32 func_1501AE94(s32 arg0) {
    f32 upper_a;
    f32 upper_b;

    upper_a = (f32) gScreenWidth - 2.0f;
    upper_b = (f32) gScreenHeight;
    if ((gViews[arg0].left < 2.0f) || (upper_a < gViews[arg0].right)) {
        return 0;
    }
    if ((gViews[arg0].top < 0.0f) || (upper_b < gViews[arg0].bottom)) {
        return 0;
    }
    return 1;
}
void func_1501AF44(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0_4;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 temp_fv1_3;
    f32 temp_fv1_4;
    f32 var_fa0;
    f32 var_fa0_2;
    f32 var_fa0_3;
    f32 var_fa0_4;

    temp_fv0 = *arg0;
    if (temp_fv0 < 2.0f) {
        *arg0 = 2.0f;
    } else {
        temp_fv1 = (f32) gScreenWidth - 2.0f;
        if (temp_fv1 < temp_fv0) {
            var_fa0 = temp_fv1;
        } else {
            var_fa0 = temp_fv0;
        }
        *arg0 = var_fa0;
    }
    temp_fv0_2 = *arg2;
    if (temp_fv0_2 < 2.0f) {
        *arg2 = 2.0f;
    } else {
        temp_fv1_2 = (f32) gScreenWidth - 2.0f;
        if (temp_fv1_2 < temp_fv0_2) {
            var_fa0_2 = temp_fv1_2;
        } else {
            var_fa0_2 = temp_fv0_2;
        }
        *arg2 = var_fa0_2;
    }
    temp_fv0_3 = *arg1;
    if (temp_fv0_3 < 0.0f) {
        *arg1 = 0.0f;
    } else {
        temp_fv1_3 = (f32) gScreenHeight;
        if (temp_fv1_3 < temp_fv0_3) {
            var_fa0_3 = temp_fv1_3;
        } else {
            var_fa0_3 = temp_fv0_3;
        }
        *arg1 = var_fa0_3;
    }
    temp_fv0_4 = *arg3;
    if (temp_fv0_4 < 0.0f) {
        *arg3 = 0.0f;
        return;
    }
    temp_fv1_4 = (f32) gScreenHeight;
    if (temp_fv1_4 < temp_fv0_4) {
        var_fa0_4 = temp_fv1_4;
    } else {
        var_fa0_4 = temp_fv0_4;
    }
    *arg3 = var_fa0_4;
}
f32 cosf(f32);
f32 sinf(f32);
f32 math_atan2(f32, f32);
void view_set_field_of_view(s32, f32, f32, f32, f32);

void func_1501B0A0(s32 arg0, s32 arg1) {
    f32 angleX;
    f32 angleY;
    f32 tanX;
    f32 tanY;
    f32 distX;
    f32 distY;
    f32 x;
    f32 y;

    angleX = gViews[arg0].scale_x * 0.008726646f;
    angleY = gViews[arg0].scale_y * 0.008726646f;
    tanX = sinf(angleX) / cosf(angleX);
    tanY = sinf(angleY) / cosf(angleY);
    distX = (f32)D_800BE638[arg1] / (2.0f * tanX);
    distY = (f32)D_800BE650[arg1] / (2.0f * tanY);
    x = math_atan2(gViews[arg0].field0C, distX) * 114.59155f - gViews[arg1].scale_x;
    y = math_atan2(gViews[arg0].field10, distY) * 114.59155f - gViews[arg1].scale_y;
    view_set_field_of_view(arg0, x, y, 1.0f, 0.0f);
}
f32 cosf(f32);
f32 sinf(f32);

void view_update_planes(s32 arg0) {
    f32 s;
    f32 n;
    f32 c;
    f32 hx;
    GameRenderView *view;
    f32 hy;

    view = &gViews[arg0];
    hx = view->value_x * 0.5f;
    hy = view->value_y * 0.5f;
    c = cosf(-hx * 0.017453292f);
    s = sinf(-hx * 0.017453292f);
    n = -c;
    view->unk_88.x = -n;
    view->unk_94.x = n;
    view->unk_94.z = s;
    view->unk_88.z = s;
    view->unk_94.y = 0.0f;
    view->unk_88.y = 0.0f;
    c = cosf(hy * 0.017453292f);
    s = -sinf(hy * 0.017453292f);
    n = -c;
    view->unk_A0.x = 0.0f;
    view->unk_A0.y = n;
    view->unk_A0.z = s;
    view->unk_AC.x = 0.0f;
    view->unk_AC.y = -n;
    view->unk_AC.z = s;
}
