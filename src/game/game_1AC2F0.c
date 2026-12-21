#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include <PR/gbi.h>

/*
 * Reviewed source unit: src/game/game_1AC2F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1517FB9C
 * - func_15181EE0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game1AC2F0Color {
    u8 red;
    u8 green;
    u8 blue;
} Game1AC2F0Color;

extern Game1AC2F0Color D_800DDDA0[];
extern u8 D_800DDDC0[];
extern s8 D_800DDDAC[];
extern s32 D_800DDE28[];
extern s32 D_800DDDB0[];
void func_1517EE40(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s8 arg4, s32 arg5) {
    Game1AC2F0Color *temp_a0;
    s8 *temp_v0;

    temp_v0 = &D_800DDDAC[arg5];
    if ((arg4 != *temp_v0) || (D_800DDDB0[arg5] < D_800DDE28[arg5]) || (D_800DDDC0[arg5] != 0)) {
        temp_a0 = &D_800DDDA0[arg5];
        temp_a0->green = (u8)arg1;
        temp_a0->blue = (u8)arg2;
        temp_a0->red = (u8)arg0;
        D_800DDE28[arg5] = arg3;
        D_800DDDB0[arg5] = 0;
        *temp_v0 = arg4;
        D_800DDDC0[arg5] = 0;
    }
}

s32 func_1517EF00(s32 arg0) {
    s32 intensity;

    if (D_800DDDC0[arg0] != 0) {
        intensity = D_800DDDC0[arg0];
    } else {
        if (D_800DDE28[arg0] != 0) {
            intensity = (D_800DDDB0[arg0] * 0xFF) / D_800DDE28[arg0];
            intensity = (intensity < 0x100) ? intensity : 0xFF;
        } else {
            intensity = 0xFF;
        }
        if (D_800DDDAC[arg0] == 0) {
            intensity = 0xFF - intensity;
        }
    }
    return intensity;
}

s32 func_1517EF00(s32);

s32 func_1517EFAC(s32 arg0) {
    if (func_1517EF00(arg0) == 0xFF) {
        return 1;
    }
    return 0;
}
extern s32 D_80082FA0;
extern f32 D_800DDDC8[];

s32 func_1517EFDC(void) {
    s32 temp_v0;
    s32 var_s0;
    s32 var_s1;

    temp_v0 = D_80082FA0;
    var_s1 = -1;
    var_s0 = 0;
    if (temp_v0 >= 0) {
        do {
            if ((func_1517EF00(var_s0) > 0) || (D_800DDDC8[var_s0] > 0.0f)) {
                var_s1 += 1;
            }
            var_s0 += 1;
        } while ((temp_v0 = D_80082FA0) >= var_s0);
    }
    if (var_s1 == temp_v0) {
        return 1;
    }
    return 0;
}
typedef struct Game1AC2F0FillCommand {
    u32 word0;
    u32 word1;
} Game1AC2F0FillCommand;

typedef struct Game1AC2F0FillViewportPrefix {
    u8 unknown00[0x24];
    f32 top24;
    f32 bottom28;
    f32 left2C;
    f32 right30;
} Game1AC2F0FillViewportPrefix;

extern s32 D_800BE628;

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
s32 func_1517F08C(s32 arg0, s32 alpha, s32 red, s32 green, s32 blue, s32 viewport_index) {
    { Game1AC2F0FillCommand *command = (Game1AC2F0FillCommand *)arg0; arg0 += sizeof(Game1AC2F0FillCommand); command->word0 = _SHIFTL(0xE7, 24, 8); command->word1 = 0; }
    { Game1AC2F0FillCommand *command = (Game1AC2F0FillCommand *)arg0; arg0 += sizeof(Game1AC2F0FillCommand); command->word0 = 0xFCFFFFFF; command->word1 = 0xFFFDF6FB; }
    { Game1AC2F0FillCommand *command = (Game1AC2F0FillCommand *)arg0; arg0 += sizeof(Game1AC2F0FillCommand); command->word0 = _SHIFTL(0xFA, 24, 8) | _SHIFTL(0, 8, 8) | _SHIFTL(0, 0, 8); command->word1 = _SHIFTL(red, 24, 8) | _SHIFTL(green, 16, 8) | _SHIFTL(blue, 8, 8) | _SHIFTL(alpha, 0, 8); }
    { Game1AC2F0FillCommand *command = (Game1AC2F0FillCommand *)arg0; arg0 += sizeof(Game1AC2F0FillCommand); command->word0 = 0xEF002CFF; command->word1 = 0x00504344; }
    { Game1AC2F0FillCommand *command = (Game1AC2F0FillCommand *)arg0; arg0 += sizeof(Game1AC2F0FillCommand); command->word0 = _SHIFTL(0xF6, 24, 8) | _SHIFTL(((Game1AC2F0FillViewportPrefix *)((u8 *)D_800BE628 + viewport_index * 0x180))->bottom28, 2, 10) | _SHIFTL(((Game1AC2F0FillViewportPrefix *)((u8 *)D_800BE628 + viewport_index * 0x180))->right30, 14, 10); command->word1 = _SHIFTL(((Game1AC2F0FillViewportPrefix *)((u8 *)D_800BE628 + viewport_index * 0x180))->top24, 2, 10) | _SHIFTL(((Game1AC2F0FillViewportPrefix *)((u8 *)D_800BE628 + viewport_index * 0x180))->left2C, 14, 10); }
    return arg0;
}

s32 func_1517F08C(s32, s32, s32, s32, s32, s32);

s32 func_1517F3A0(s32 arg0, s32 arg1) {
    s32 intensity;
    Game1AC2F0Color *color;

    intensity = func_1517EF00(arg1);
    if (intensity == 0) {
        return arg0;
    }
    color = &D_800DDDA0[arg1];
    return func_1517F08C(arg0, intensity, color->red, color->green,
                          color->blue, arg1);
}
extern s32 D_800BE9E4;

s32 func_1517F40C(s32 arg0) {
    if (D_800DDDB0[arg0] >= D_800DDE28[arg0]) {
        return 1;
    }
    return 0;
}
void func_1517F448(s32 arg0) {
    if (D_800DDDB0[arg0] != D_800DDE28[arg0]) {
        D_800DDDB0[arg0] += D_800BE9E4;
    }
}
extern Game1AC2F0Color D_800DDD90[];
extern u8 D_800DDD9C[];
extern u16 D_800DDE10[];

void func_1517F488(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Game1AC2F0Color *color = &D_800DDD90[arg5];

    color->red = arg0;
    color->green = arg1;
    color->blue = arg2;
    D_800DDD9C[arg5] = arg3;
    D_800DDE10[arg5] = arg4;
}
s32 func_1517F4D8(s32 arg0, s32 arg1) {
    s32 temp_a1;
    u8 *temp_v0;
    u8 *entry = (u8 *)D_800DDD9C + arg1;

    if (*(u16 *)((u8 *)D_800DDE10 + (arg1 * 2)) == 0) {
        return arg0;
    }
    temp_a1 = *entry;
    if (temp_a1 == 0) {
        return arg0;
    }
    temp_v0 = (u8 *)D_800DDD90 + (arg1 * 3);
    return func_1517F08C(arg0, (s32)temp_a1, temp_v0[0], temp_v0[1], temp_v0[2], arg1);
}
extern u8 D_800DDD88;
extern u8 D_800DDD89;
extern u8 D_800DDD8A;
extern u8 D_800DDD8B;
extern u8 D_800DDD8C;
extern u16 D_800DDE08;
extern u8 D_8008D010[][6];

s32 func_1517F564(s32 arg0) {
    s32 intensity;
    u8 *colors;
    f32 scale;
    // RULE-EXCEPTION: uninitialised read, fraction is loaded from a slot never stored when D_800DDD8C is 0 (0x1517F5B4 lwc1 $fv1,0x20($sp)); initialising it scores 6224 (frame 0x20)
    f32 fraction;
    s32 red;
    s32 green;
    s32 blue;

    if ((u16)D_800DDE08 == 0) {
        return arg0;
    }
    if ((u8)D_800DDD8B == 0) {
        return arg0;
    }
    if ((u8)D_800DDD8C != 0) {
        scale = (func_15048A40(D_800DDD89) + 1.0f) * 0.5f;
        intensity = (u8)D_800DDD8B * scale;
        fraction = 0.0f;
    } else {
        intensity = (u8)D_800DDD8B;
    }
    colors = D_8008D010[(u8)D_800DDD8A];
    red = colors[0] + (colors[3] - colors[0]) * fraction;
    green = colors[1] + (colors[4] - colors[1]) * fraction;
    blue = colors[2] + (colors[5] - colors[2]) * fraction;
    return func_1517F08C(arg0, intensity, red, green, blue, 0);
}

void func_1517F720(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    D_800DDE08 = arg1;
    D_800DDD88 = arg2;
    D_800DDD89 = 0;
    D_800DDD8A = arg0;
    D_800DDD8B = arg3;
    D_800DDD8C = (s8) arg4;
}
extern s32 D_80082FA0;
extern s32 D_800BE9E4;

void func_1517F75C(void) {
    s32 i;

    for (i = 0; i <= D_80082FA0; i++) {
        if (D_800BE9E4 < D_800DDE10[i]) {
            D_800DDE10[i] -= D_800BE9E4;
        } else {
            D_800DDE10[i] = 0;
        }
    }
}
void func_1517F7B4(void) {
    u32 remaining;
    s32 elapsed;

    if ((u16) D_800DDE08 != 0) {
        elapsed = D_800BE9E4;
        remaining = (u16)D_800DDE08;
        if (elapsed < (s32)remaining) {
            D_800DDE08 = (u32)(u16) D_800DDE08 - (u32)elapsed;
        } else {
            D_800DDE08 = 0;
        }
        D_800DDD89 = (u32)(u8) D_800DDD89 + ((u32)(u8) D_800DDD88 * (u32)elapsed);
    }
}
typedef struct Game1AC2F0Viewport {
    u8 pad00[4];
    f32 unk_04;
    f32 unk_08;
    f32 halfWidth, halfHeight;
    u8 pad14[0x10];
    f32 offsetY;
    f32 bottom;
    f32 offsetX;
    f32 right;
    u8 pad34[0x14C];
} Game1AC2F0Viewport;
void func_150A7A00(void *, f32, f32, f32, f32 *, f32 *, f32 *, f32 *);
extern u8 D_800D9D10[];
extern s32 D_800BE628;
extern u8 D_800DDDE8[];

void func_1517F814(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    Game1AC2F0Viewport *view;
    f32 *output;

    if (arg0 == 0) {
        func_150A7A00((void *)((u32)D_800D9D10 + ((u32)arg4 << 6)), arg1, arg2, arg3, &x, &y, &z, &w);
        if (w == 0.0f) {
            w = 1.0f;
        }
        view = (Game1AC2F0Viewport *)((u32)D_800BE628 + (u32)arg4 * 0x180U);
        x = (view->halfWidth * x) / w;
        y = (view->halfHeight * y) / w;
        x += view->halfWidth;
        y = view->halfHeight - y;
        x += view->offsetX;
        y += view->offsetY;
    } else {
        x = arg1;
        y = arg2;
        view = (Game1AC2F0Viewport *)((u32)D_800BE628 + (u32)arg4 * 0x180U);
    }
    if (x > 10000.0f) {
        x = 10000.0f;
    } else if (x < -10000.0f) {
        x = -10000.0f;
    }
    if (y > 10000.0f) {
        y = 10000.0f;
    } else if (y < -10000.0f) {
        y = -10000.0f;
    }
    output = (f32 *)(D_800DDDE8 + arg4 * 8);
    output[0] = x - view->halfWidth;
    output[1] = y - view->halfHeight;
}
extern s32 D_800BE628;

void *func_1517F9F4(Game1AC2F0FillCommand *arg0, s32 x1, s32 y1, s32 x2, s32 y2, s32 viewport_index) {
    s32 left;
    s32 bottom;
    s32 top;
    s32 right;
    s32 clamped;
    u8 *view;

    if (x2 < x1) {
        left = x1;
        x1 = x2;
        x2 = left;
    }
    if (y2 < y1) {
        left = y1;
        y1 = y2;
        y2 = left;
    }
    view = (u8 *)D_800BE628 + viewport_index * 0x180;
    left = (s32)*(f32 *)(view + 0x2C);
    top = (s32)*(f32 *)(view + 0x24);
    right = (s32)*(f32 *)(view + 0x30);
    bottom = (s32)*(f32 *)(view + 0x28);
    if ((y1 >= bottom) || (top >= y2) || (x1 >= right) || (left >= x2)) {
        return arg0;
    }
    clamped = x1 < left ? left : (right < x1 ? right : x1);
    x1 = clamped;
    clamped = y1 < top ? top : (bottom < y1 ? bottom : y1);
    y1 = clamped;
    clamped = x2 < left ? left : (right < x2 ? right : x2);
    x2 = clamped;
    clamped = y2 < top ? top : (bottom < y2 ? bottom : y2);
    { Game1AC2F0FillCommand *command = arg0++; command->word0 = _SHIFTL(0xF6, 24, 8) | _SHIFTL(x2, 14, 10) | _SHIFTL(clamped, 2, 10); command->word1 = _SHIFTL(x1, 14, 10) | _SHIFTL(y1, 2, 10); }
    return arg0;
}
#if 0 /* CONKER_DEFERRED_CANDIDATE func_1517FB9C CURRENT (18384) */
Game1AC2F0FillCommand *func_1517FB9C(Game1AC2F0FillCommand *gdl, s32 size, s32 texel, f32 offsetX, f32 offsetY,
                                     s32 viewIndex) {
    Game1AC2F0Viewport *view;
    f32 *offset;
    f32 centerX;
    f32 centerY;
    f32 length;
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    u16 scale;

    view = (Game1AC2F0Viewport *)((u32)D_800BE628 + (u32)viewIndex * 0x180U);
    offset = (f32 *)(D_800DDDE8 + viewIndex * 8);
    centerX = view->halfWidth + offset[0];
    centerY = view->halfHeight + offset[1];
    length = size;
    x0 = centerX + offsetX;
    y0 = centerY + offsetY;
    scale = texel / length * 1024.0f;
    gSPScisTextureRectangle(gdl++, (s32)x0 << 2, (s32)y0 << 2, (s32)(x0 + length) << 2, (s32)(y0 + length) << 2,
                            G_TX_RENDERTILE, (texel << 5) + ((s32)(x0 * 32.0f) & 0x1F),
                            (texel << 5) + ((s32)(y0 * 32.0f) & 0x1F), -scale,
                            -scale);
    x1 = centerX - offsetX - length;
    y1 = centerY - offsetY - length;
    gSPScisTextureRectangle(gdl++, (s32)x1 << 2, (s32)y1 << 2, (s32)(centerX - offsetX) << 2,
                            (s32)(centerY - offsetY) << 2, G_TX_RENDERTILE, 0x1F - ((s32)(x1 * 32.0f) & 0x1F),
                            0x1F - ((s32)(y1 * 32.0f) & 0x1F), scale,
                            scale);
    gSPScisTextureRectangle(gdl++, (s32)x0 << 2, (s32)y1 << 2, (s32)(x0 + length) << 2, (s32)(centerY - offsetY) << 2,
                            G_TX_RENDERTILE, (texel << 5) + ((s32)(x0 * 32.0f) & 0x1F),
                            0x1F - ((s32)(y1 * 32.0f) & 0x1F), -scale,
                            scale);
    gSPScisTextureRectangle(gdl++, (s32)x1 << 2, (s32)y0 << 2, (s32)(centerX - offsetX) << 2, (s32)(y0 + length) << 2,
                            G_TX_RENDERTILE, 0x1F - ((s32)(x1 * 32.0f) & 0x1F),
                            (texel << 5) + ((s32)(y0 * 32.0f) & 0x1F), scale,
                            -scale);
    return gdl;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1517FB9C */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1AC2F0/func_1517FB9C.s")
typedef struct Game1AC2F0Vector {
    f32 field_0;
    f32 field_4;
} Game1AC2F0Vector;

s32 func_1510D0EC(s32, s32 *, s32, s32);
Game1AC2F0FillCommand *func_1517FB9C(Game1AC2F0FillCommand *, s32, s32, f32, f32, s32);
extern Gfx D_8008D018[];
extern s32 D_80090298[];
extern u8 D_800C35EA;
extern u8 D_800DDD78[];
extern u8 D_800DDE1C[];
extern u8 D_800DDE40;
extern f32 *D_800DDE44;
extern f32 *D_800DDE48;
extern f32 *D_800DDE4C;

#define GAME1AC2F0_COMMAND(gdl, w0, w1)                     \
    {                                                       \
        Game1AC2F0FillCommand *command = (gdl)++;           \
        command->word0 = (w0);                              \
        command->word1 = (w1);                              \
    }
#define GAME1AC2F0_VIEW(index) (&((Game1AC2F0Viewport *)D_800BE628)[index])
#define GAME1AC2F0_OFFSET(index) ((Game1AC2F0Vector *)(D_800DDDE8 + (index) * 8))

Game1AC2F0FillCommand *func_15180580(Game1AC2F0FillCommand *gdl, s32 arg1) {
    f32 alpha;
    s32 i;
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;

    if (D_800DDE40 != 0) {
        if (D_800C35EA == 1) {
            // RULE-EXCEPTION: R17 merged variables, one axis local holds x then y scale: 0x15180658 and 0x15180680 both write mul.s $fv0
            f32 axis;

            alpha = *D_800DDE44 * 0.01f;
            if (alpha > 1.0f) {
                alpha = 1.0f;
            } else if (alpha < 0.0f) {
                alpha = 0.0f;
            }
            axis = *D_800DDE48 * 0.01f;
            GAME1AC2F0_OFFSET(arg1)->field_0 = GAME1AC2F0_VIEW(0)->unk_04 * axis;
            axis = -(*D_800DDE4C * 0.01f);
            GAME1AC2F0_OFFSET(arg1)->field_4 = GAME1AC2F0_VIEW(0)->unk_08 * axis;
        } else {
            alpha = 1.0f;
        }
    } else {
        alpha = D_800DDDC8[arg1];
    }
    if (alpha == 0.0f) {
        return gdl;
    }
    GAME1AC2F0_COMMAND(gdl, 0xDE000000, (u32)D_8008D018);
    GAME1AC2F0_COMMAND(gdl, 0xE7000000, 0);
    GAME1AC2F0_COMMAND(gdl, 0xF7000000, 0x10001);
    GAME1AC2F0_COMMAND(gdl, 0xFA000000, 0xFF);
    GAME1AC2F0_COMMAND(gdl, 0xFCFFFFFF, 0xFFFDF6FB);
    GAME1AC2F0_COMMAND(gdl, 0xEF000CFF, 0x0F0A4004);
    GAME1AC2F0_COMMAND(gdl, 0xD9E0FFFE, 0);
    GAME1AC2F0_COMMAND(gdl, 0xD9FFFFFF, 0x200004);
    if (alpha < 1.0f) {
        s16 radius;
        s16 top;
        s16 left;
        s16 bottom;
        s16 right;

        top = GAME1AC2F0_VIEW(arg1)->offsetY;
        left = GAME1AC2F0_VIEW(arg1)->offsetX;
        bottom = GAME1AC2F0_VIEW(arg1)->bottom;
        right = GAME1AC2F0_VIEW(arg1)->right;
        radius = -399.0f * alpha + 400.0f;
        x1 = left;
        y1 = top;
        x2 = right;
        y2 = GAME1AC2F0_VIEW(arg1)->halfHeight + GAME1AC2F0_OFFSET(arg1)->field_4 - radius;
        gdl = func_1517F9F4(gdl, x1, y1, x2, y2, arg1);
        x1 = left;
        y1 = GAME1AC2F0_VIEW(arg1)->halfHeight + GAME1AC2F0_OFFSET(arg1)->field_4 + radius;
        x2 = right;
        y2 = bottom;
        gdl = func_1517F9F4(gdl, x1, y1, x2, y2, arg1);
        x1 = left;
        y1 = GAME1AC2F0_VIEW(arg1)->halfHeight + GAME1AC2F0_OFFSET(arg1)->field_4 - radius;
        y2 = GAME1AC2F0_VIEW(arg1)->halfHeight + GAME1AC2F0_OFFSET(arg1)->field_4 + radius;
        x2 = GAME1AC2F0_VIEW(arg1)->halfWidth + GAME1AC2F0_OFFSET(arg1)->field_0 - radius;
        gdl = func_1517F9F4(gdl, x1, y1, x2, y2, arg1);
        y1 = GAME1AC2F0_VIEW(arg1)->halfHeight + GAME1AC2F0_OFFSET(arg1)->field_4 - radius;
        x1 = GAME1AC2F0_VIEW(arg1)->halfWidth + GAME1AC2F0_OFFSET(arg1)->field_0 + radius;
        y2 = GAME1AC2F0_VIEW(arg1)->halfHeight + GAME1AC2F0_OFFSET(arg1)->field_4 + radius;
        x2 = right;
        gdl = func_1517F9F4(gdl, x1, y1, x2, y2, arg1);
        if (D_800DDE1C[arg1] != 0) {
            GAME1AC2F0_COMMAND(gdl, 0xE7000000, 0);
            GAME1AC2F0_COMMAND(gdl, 0xEF002C0F, 0x0F0A4004);
            GAME1AC2F0_COMMAND(gdl, 0xFCFFFFFF, 0xFFFDF6FB);
            GAME1AC2F0_COMMAND(gdl, 0xFA000000, 0xFF);
            for (i = 0; i < 2; i++) {
                x1 = left;
                y1 = GAME1AC2F0_VIEW(arg1)->halfHeight - 1;
                x2 = right;
                y2 = GAME1AC2F0_VIEW(arg1)->halfHeight + 1;
                gdl = func_1517F9F4(gdl, x1 - i, y1 - i, x2 + i, y2 + i, arg1);
                x1 = GAME1AC2F0_VIEW(arg1)->halfWidth - 1;
                y1 = top;
                x2 = GAME1AC2F0_VIEW(arg1)->halfWidth + 1;
                y2 = bottom;
                gdl = func_1517F9F4(gdl, x1 - i, y1 - i, x2 + i, y2 + i, arg1);
                if (D_800DDE1C[arg1] == 1) {
                    s32 center[2];

                    center[0] = GAME1AC2F0_VIEW(arg1)->halfWidth + GAME1AC2F0_OFFSET(arg1)->field_0;
                    center[1] = GAME1AC2F0_VIEW(arg1)->halfHeight + GAME1AC2F0_OFFSET(arg1)->field_4;

                    y1 = center[1] - 60;
                    x1 = center[0] - 60;
                    y2 = center[1] - 58;
                    x2 = center[0] - 30;
                    gdl = func_1517F9F4(gdl, x1 - i, y1 - i, x2 + i, y2 + i, arg1);
                    y1 = center[1] - 60;
                    x1 = center[0] - 60;
                    y2 = center[1] - 30;
                    x2 = center[0] - 58;
                    gdl = func_1517F9F4(gdl, x1 - i, y1 - i, x2 + i, y2 + i, arg1);
                    y1 = center[1] - 30;
                    x1 = center[0] + 58;
                    y2 = center[1] - 60;
                    x2 = center[0] + 60;
                    gdl = func_1517F9F4(gdl, x1 - i, y1 - i, x2 + i, y2 + i, arg1);
                    y1 = center[1] - 58;
                    x1 = center[0] + 30;
                    y2 = center[1] - 60;
                    x2 = center[0] + 60;
                    gdl = func_1517F9F4(gdl, x1 - i, y1 - i, x2 + i, y2 + i, arg1);
                    y1 = center[1] + 60;
                    x1 = center[0] + 60;
                    y2 = center[1] + 30;
                    x2 = center[0] + 58;
                    gdl = func_1517F9F4(gdl, x1 - i, y1 - i, x2 + i, y2 + i, arg1);
                    y1 = center[1] + 60;
                    x1 = center[0] + 60;
                    y2 = center[1] + 58;
                    x2 = center[0] + 30;
                    gdl = func_1517F9F4(gdl, x1 - i, y1 - i, x2 + i, y2 + i, arg1);
                    y1 = center[1] + 60;
                    x1 = center[0] - 60;
                    y2 = center[1] + 30;
                    x2 = center[0] - 58;
                    gdl = func_1517F9F4(gdl, x1 - i, y1 - i, x2 + i, y2 + i, arg1);
                    y1 = center[1] + 60;
                    x1 = center[0] - 60;
                    y2 = center[1] + 58;
                    x2 = center[0] - 30;
                    gdl = func_1517F9F4(gdl, x1 - i, y1 - i, x2 + i, y2 + i, arg1);
                }
                if (i == 0) {
                    GAME1AC2F0_COMMAND(gdl, 0xE7000000, 0);
                    GAME1AC2F0_COMMAND(gdl, 0xEF002C0F, 0x00504244);
                    GAME1AC2F0_COMMAND(gdl, 0xF7000000, 0);
                    GAME1AC2F0_COMMAND(gdl, 0xFA000000, 0xFFFFFF00);
                }
            }
        }
        GAME1AC2F0_COMMAND(gdl, 0xE7000000, 0);
        GAME1AC2F0_COMMAND(gdl, 0xFCFFFFFF, 0xFFFFF3F9);
        GAME1AC2F0_COMMAND(gdl, 0xD7000002, 0xFFFFFFFF);
        GAME1AC2F0_COMMAND(gdl, 0xFD900000, func_1510D0EC(D_80090298[1], NULL, 3, 0));
        GAME1AC2F0_COMMAND(gdl, 0xF5900000, 0x07000000);
        GAME1AC2F0_COMMAND(gdl, 0xF3000000, 0x077FF000);
        GAME1AC2F0_COMMAND(gdl, 0xF5881000, 0x00098260);
        GAME1AC2F0_COMMAND(gdl, 0xF2002002, 0x000FE0FE);
        GAME1AC2F0_COMMAND(gdl, 0xEF002CFF, 0x005011C4);
        // RULE-EXCEPTION: int 0 for f32 args, both share one zeroed $fs0 (0x15181020 mtc1 $zero, $fs0; 0x15181030 mfc1 $a3, $fs0)
        gdl = func_1517FB9C(gdl, radius, 0x40, 0, 0, arg1);
        if (D_800DDE1C[arg1] != 0) {
            GAME1AC2F0_COMMAND(gdl, 0xE7000000, 0);
            GAME1AC2F0_COMMAND(gdl, 0xFD700000, func_1510D0EC(D_80090298[2], NULL, 3, 0));
            GAME1AC2F0_COMMAND(gdl, 0xF5700000, 0x07000000);
            GAME1AC2F0_COMMAND(gdl, 0xF3000000, 0x077FF000);
            GAME1AC2F0_COMMAND(gdl, 0xF5681000, 0x00098260);
            // RULE-EXCEPTION: int 0 for f32 args, reuses the zeroed $fs0 (0x151810D4 mfc1 $a3, $fs0; 0x151810F4 swc1 $fs0)
            gdl = func_1517FB9C(gdl, radius / 2, 0x40, 0, 0, arg1);
            if (D_800DDE1C[arg1] == 2) {
                GAME1AC2F0_COMMAND(gdl, 0xFCFFFFFF, 0xFFFCF279);
                GAME1AC2F0_COMMAND(gdl, 0xFD100000, func_1510D0EC(D_80090298[D_800DDD78[arg1] + 3], NULL, 3, 0));
                GAME1AC2F0_COMMAND(gdl, 0xF5100000, 0x07000000);
                GAME1AC2F0_COMMAND(gdl, 0xF3000000, 0x073FF000);
                GAME1AC2F0_COMMAND(gdl, 0xF5101000, 0x00094250);
                gdl = func_1517FB9C(gdl, radius / 4, 0x20, 32.0f, 28.0f, arg1);
                gdl = func_1517FB9C(gdl, radius / 4, 0x20, 28.0f, 32.0f, arg1);
                if (D_800DDD78[arg1] < 2) {
                    D_800DDD78[arg1]++;
                } else {
                    D_800DDD78[arg1] = 0;
                }
            }
        }
    } else {
        GAME1AC2F0_COMMAND(gdl,
                           _SHIFTL(0xF6, 24, 8) | _SHIFTL(GAME1AC2F0_VIEW(arg1)->right, 14, 10) |
                               _SHIFTL(GAME1AC2F0_VIEW(arg1)->bottom, 2, 10),
                           _SHIFTL(GAME1AC2F0_VIEW(arg1)->offsetX, 14, 10) | _SHIFTL(GAME1AC2F0_VIEW(arg1)->offsetY, 2, 10));
    }
    GAME1AC2F0_COMMAND(gdl, 0xD9FFFFFF, 1);
    return gdl;
}
typedef struct Game1AC2F0Mode {
    u8 unknown000[0x120];
    u8 state;
    u8 unknown121[3];
    s16 timer;
} Game1AC2F0Mode;

typedef struct Game1AC2F0Player {
    s32 kind;
    u8 unknown004[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 unknown020[0x130];
    f32 height;
    u8 unknown154[0x80];
    u8 *model;
    u8 unknown1D8[0x144];
    Game1AC2F0Mode *mode;
    u8 unknown320[0xC];
} Game1AC2F0Player;

void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
extern f32 D_800A7260[];
extern f32 D_800A7270[];
extern u8 D_800BE9B4;
extern Game1AC2F0Player D_800CC2D0[];
extern u8 D_800DDD70[];
extern u8 D_800DDD74[];
extern u16 D_800DDD80[];
extern f32 D_800DDDD8[];
extern u8 D_800DDE20[];
extern u8 D_800DDE3C[];
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void func_151814FC(void) {
    s32 i;
    Game1AC2F0Player *player;

    for (i = 0; i <= D_80082FA0; i++) {
        if (D_800DDE20[i] != 0) {

            player = &D_800CC2D0[i];
            D_800DDDC8[i] += D_800DDDD8[i] * D_800BE9E4;
            if (player->mode == NULL) {
                D_800DDDC8[i] = 1.0f;
            } else if (player->mode->state == 3) {
                if (D_800A7260[D_80082FA0] <= D_800DDDC8[i]) {
                    D_800DDDC8[i] = D_800A7260[D_80082FA0];
                    player->mode->state = 4;
                    D_800DDD70[i] = 30;
                    D_800DDD74[i] = 0;
                }
            } else if (player->mode->state == 4) {
                if (D_800DDD70[i]) {
                    f32 scale;

                    if (D_800DDD70[i] >= D_800BE9E4) {
                        D_800DDD70[i] -= D_800BE9E4;
                    } else {
                        D_800DDD70[i] = 0;
                    }
                    D_800DDD74[i] += D_800BE9E4 * 20;
                    if (D_800DDD70[i] < 30) {
                        scale = (D_800DDD70[i] * 0.01f) / 30.0f;
                    } else {
                        scale = 0.01f;
                    }
                    D_800DDDC8[i] = D_800A7260[D_80082FA0] + scale * func_15048A40(D_800DDD74[i]);
                } else {
                    D_800DDDC8[i] = D_800A7260[D_80082FA0];
                    player->mode->state = 5;
                }
            } else if (player->mode->state == 5) {
                D_800DDDC8[i] = D_800A7260[D_80082FA0];
            } else if (player->mode->state == 6) {
                D_800DDDD8[i] = 0.009f;
                if (D_800A7270[D_80082FA0] <= D_800DDDC8[i]) {
                    D_800DDDC8[i] = D_800A7270[D_80082FA0];
                    player->mode->state = 7;
                    player->mode->timer = 30;
                    D_800DDDD8[i] = 0.0f;
                }
            } else if (player->mode->state == 8) {
                D_800DDDD8[i] = 0.004f;
                if (D_800DDDC8[i] >= 1.0f) {
                    D_800DDDC8[i] = 1.0f;
                    player->mode->state = 9;
                }
            }
        } else if (D_800DDE3C[i] != 0) {
            Game1AC2F0Player *actor;
            f32 x;
            f32 y;
            f32 z;
            f32 prevX;
            f32 prevY;
            f32 rate;
            f32 diff;
            f32 step;
            s32 sign;

            actor = &D_800CC2D0[i];
            D_800DDDC8[i] += D_800DDDD8[i] * D_800BE9E4;
            if (actor->model != NULL) {
                u8 *model;
                f32 height;

                model = actor->model;
                if (actor->kind == 1) {
                    model += 0x300;
                }
                height = actor->height * 40.0f;
                func_150A7960(model, 0.0f, height, 0.0f, &x, &y, &z);
            } else {
                x = actor->x;
                y = actor->y;
                z = actor->z;
            }
            prevX = ((f32 *)(D_800DDDE8 + i * 8))[0];
            prevY = ((f32 *)(D_800DDDE8 + i * 8))[1];
            func_1517F814(0, x, y, z, i);
            x = ((f32 *)(D_800DDDE8 + i * 8))[0];
            y = ((f32 *)(D_800DDDE8 + i * 8))[1];
            if (D_800BE9B4 != 0) {
                rate = 1.0f;
            } else {
                rate = 0.05f;
            }
            diff = x - prevX;
            step = diff;
            if (fabsf(diff) > 15.0f) {
                sign = (diff < 0) ? -1 : 1;
                step = sign * 15.0f;
                prevX = x - step;
            }
            step *= rate;
            prevX += step;
            diff = y - prevY;
            step = diff;
            if (fabsf(diff) > 11.25f) {
                sign = (diff < 0) ? -1 : 1;
                step = sign * 11.25f;
                prevY = y - step;
            }
            step *= rate;
            prevY += step;
            ((f32 *)(D_800DDDE8 + i * 8))[0] = prevX;
            ((f32 *)(D_800DDDE8 + i * 8))[1] = prevY;
            if (D_800DDE3C[i] == 1) {
                if (D_800DDDC8[i] <= 0.9f) {
                    D_800DDD70[i] = 30;
                    D_800DDDC8[i] = 0.9f;
                    D_800DDDD8[i] = 0.0f;
                    D_800DDE3C[i] = 2;
                }
            } else if (D_800DDE3C[i] == 2) {
                if (D_800DDD70[i]) {
                    f32 scale;

                    if (D_800DDD70[i] >= D_800BE9E4) {
                        D_800DDD70[i] -= D_800BE9E4;
                    } else {
                        D_800DDD70[i] = 0;
                    }
                    D_800DDD74[i] -= D_800BE9E4 * 20;
                    if (D_800DDD70[i] < 30) {
                        scale = (D_800DDD70[i] * 0.01f) / 30.0f;
                    } else {
                        scale = 0.01f;
                    }
                    D_800DDDC8[i] = func_15048A40(D_800DDD74[i]) * scale + 0.9f;
                } else {
                    D_800DDDC8[i] = 0.9f;
                    D_800DDE3C[i] = 3;
                    D_800DDD80[i] = 60;
                }
            } else if (D_800DDE3C[i] == 3) {
                if (D_800BE9E4 < D_800DDD80[i]) {
                    D_800DDD80[i] -= D_800BE9E4;
                } else {
                    D_800DDE3C[i] = 4;
                    D_800DDDD8[i] = -0.009f;
                }
            } else if (D_800DDDC8[i] <= 0.0f) {
                D_800DDE3C[i] = 0;
                D_800DDDC8[i] = 0.0f;
            }
        } else if (D_800DDDD8[i] != 0.0f) {
            f32 speed;

            speed = D_800DDDD8[i];
            if (speed > 0.0f) {
                if (D_800DDDC8[i] >= 1.0f) {
                    D_800DDDD8[i] = 0.0f;
                    D_800DDDC8[i] = 1.0f;
                }
            } else if (D_800DDDC8[i] <= 0.0f) {
                D_800DDDD8[i] = 0.0f;
                D_800DDDC8[i] = 0.0f;
            }
            D_800DDDC8[i] += D_800DDDD8[i] * D_800BE9E4;
        }
    }
}
extern f32 D_800DDDC8[];

s32 func_15181CC8(s32 arg0) {
    if (D_800DDDC8[arg0] == 0.0f) {
        return 1;
    }
    return 0;
}
extern f32 D_800A72AC;
extern f32 D_800DDDD8[];
extern u8 D_800DDDE8[];

void func_15181D00(s32 arg0, s32 arg1) {
    Game1AC2F0Vector *vector;

    if (arg1 == 0) {
        D_800DDDC8[arg0] = 0.0f;
    } else {
        D_800DDDD8[arg0] = 0.0f;
        vector = (Game1AC2F0Vector *)(D_800DDDE8 + (arg0 * 8));
        D_800DDDC8[arg0] = D_800A72AC;
        vector->field_0 = 0.0f;
        vector->field_4 = 0.0f;
    }
    D_800DDE1C[arg0] = arg1;
}
extern f32 D_800A72B0;
extern f32 D_800DDDD8[];
extern f32 D_800DDDC8[];
extern u8 D_800DDDE8[];
extern u8 D_800DDE20[];

void func_15181D70(s32 arg0) {
    void *temp_v1;

    D_800DDDD8[arg0] = D_800A72B0;
    D_800DDDC8[arg0] = 0.0f;
    temp_v1 = D_800DDDE8 + (arg0 * 8);
    *(f32 *)temp_v1 = 0.0f;
    *(f32 *)((u8 *)temp_v1 + 4) = 0.0f;
    D_800DDE20[arg0] = 1;
}
extern f32 D_800DDDD8[];
extern u8 D_800DDDE8[];
extern u8 D_800DDE20[];

void func_15181DC8(s32 arg0) {
    f32 temp_ft0;
    f32 *pair;

    temp_ft0 = 0.0f;
    D_800DDDD8[arg0] = 0;
    D_800DDDC8[arg0] = temp_ft0;
    pair = (f32 *)(D_800DDDE8 + arg0 * 8);
    pair[0] = temp_ft0;
    pair[1] = temp_ft0;
    D_800DDE20[arg0] = 0;
}
extern f32 D_800A72B4;
extern u8 D_800BE616;
extern u8 D_800DDE3C[];

void func_15181E18(s32 arg0) {
    Game1AC2F0Color *temp_v0;
    void *temp_v0_2;

    if (D_800BE616 != 0) {
        temp_v0 = &D_800DDDA0[arg0];
        temp_v0->red = 0;
        temp_v0->green = 0;
        temp_v0->blue = 0;
        D_800DDE28[arg0] = 0x19;
        D_800DDDB0[arg0] = 0;
        D_800DDDAC[arg0] = 0;
        D_800DDDC0[arg0] = 0;
        return;
    }
    D_800DDE3C[arg0] = 1;
    D_800DDDC8[arg0] = 1.0f;
    temp_v0_2 = (arg0 * 8) + D_800DDDE8;
    *(f32 *)((u8 *)temp_v0_2 + 0) = 0.0f;
    *(f32 *)((u8 *)temp_v0_2 + 4) = 0.0f;
    D_800DDDD8[arg0] = D_800A72B4;
}
#if 0 /* CONKER_DEFERRED_CANDIDATE func_15181EE0 CURRENT (2372) */
extern s32 D_800902C8;
extern s32 D_800902CC;
extern f32 D_800A72B8;
extern f32 D_800A72BC;
extern f32 D_800A72C0;
extern f32 *D_800DDE18;
Gfx *func_15181EE0(Gfx *gdl) {
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
    s16 top;
    s16 left;
    s16 bottom;
    s16 right;
    s32 upper;
    s32 lower;
    s32 upperEnd;
    s32 lowerStart;
    s32 dsdx;
    f32 height;
    f32 height2;
    f32 alpha;

    if (D_800DDE18 == NULL) {
        return gdl;
    }
    alpha = *D_800DDE18;
    alpha *= D_800A72B8;
    alpha = (alpha < 0.0f) ? 0.0f : ((alpha > 1.0f) ? 1.0f : alpha);
    if (alpha == 0.0f) {
        return gdl;
    }
    gDPPipeSync(gdl++);
    gDPSetFillColor(gdl++, 0x10001);
    gSPClearGeometryMode(gdl++, G_ZBUFFER | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD);
    gSPSetGeometryMode(gdl++, G_SHADE | G_SHADING_SMOOTH);
    gDPSetOtherMode(gdl++, 0x302C0F, 4);
    top = GAME1AC2F0_VIEW(0)->offsetY;
    left = GAME1AC2F0_VIEW(0)->offsetX;
    bottom = GAME1AC2F0_VIEW(0)->bottom;
    right = GAME1AC2F0_VIEW(0)->right;
    height = GAME1AC2F0_VIEW(0)->unk_08 * D_800A72BC;
    height += 30.0f;
    height *= alpha;
    upper = (GAME1AC2F0_VIEW(0)->offsetY - 30.0f) + height;
    upperEnd = upper + 30;
    x1 = left;
    y1 = top;
    x2 = right;
    y2 = upper;
    gdl = func_1517F9F4(gdl, x1, y1, x2, y2, 0);
    height2 = GAME1AC2F0_VIEW(0)->unk_08 * (1.0f - D_800A72C0);
    height2 += 30.0f;
    height2 *= alpha;
    lower = (GAME1AC2F0_VIEW(0)->bottom + 30.0f) - height2;
    lowerStart = lower - 30;
    x1 = left;
    y1 = lower;
    x2 = right;
    y2 = bottom;
    gdl = func_1517F9F4(gdl, x1, y1, x2, y2, 0);
    gDPPipeSync(gdl++);
    gSPTexture(gdl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPSetOtherMode(gdl++, 0x2CFF, 0x5011C4);
    gDPSetCombine(gdl++, 0xFFFFFF, 0xFFFFF3F9);
    gDPSetTextureImage(gdl++, G_IM_FMT_I, G_IM_SIZ_16b, 1, func_1510D0EC(D_800902C8, NULL, 3, 0));
    gDPSetTile(gdl++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
    gDPLoadBlock(gdl++, G_TX_LOADTILE, 0, 0, 0x7FF, 0);
    gDPSetTile(gdl++, G_IM_FMT_I, G_IM_SIZ_4b, 8, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 7, G_TX_NOLOD, G_TX_CLAMP, 7, G_TX_NOLOD);
    gDPSetTileSize(gdl++, G_TX_RENDERTILE, 2, 2, 0x1FE, 0xFE);
    dsdx = (128.0f / GAME1AC2F0_VIEW(0)->unk_04) * 1024.0f;
    x1 = left;
    x2 = right;
    y1 = upper;
    y2 = upperEnd;
    gSPScisTextureRectangle(gdl++, x1 << 2, y1 << 2, x2 << 2, y2 << 2, G_TX_RENDERTILE, 0, 0, dsdx, 0x222);
    gDPSetTextureImage(gdl++, G_IM_FMT_I, G_IM_SIZ_16b, 1, func_1510D0EC(D_800902CC, NULL, 3, 0));
    gDPSetTile(gdl++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
    gDPLoadBlock(gdl++, G_TX_LOADTILE, 0, 0, 0x7FF, 0);
    gDPSetTile(gdl++, G_IM_FMT_I, G_IM_SIZ_4b, 8, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 7, G_TX_NOLOD, G_TX_CLAMP, 7, G_TX_NOLOD);
    gDPSetTileSize(gdl++, G_TX_RENDERTILE, 2, 2, 0x1FE, 0xFE);
    x2 = right;
    y1 = lowerStart;
    y2 = lower;
    gSPScisTextureRectangle(gdl++, left << 2, y1 << 2, x2 << 2, y2 << 2, G_TX_RENDERTILE, 0, 0, dsdx, 0x222);
    gSPSetGeometryMode(gdl++, G_ZBUFFER);
    return gdl;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15181EE0 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1AC2F0/func_15181EE0.s")
void *func_10022EC0(void *, const void *, u32);

void func_15182670(u8 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4,
                   u8 arg5, u8 arg6, s32 arg7) {
    void *result;
    struct {
        u8 value0;
        u8 value1;
        u8 value2;
        u8 value3;
        u8 value4;
        s16 quotient;
    } payload;

    if (arg4 <= 0) {
        return;
    }
    payload.value0 = arg0;
    payload.value1 = arg1;
    payload.value2 = arg2;
    payload.value3 = arg3;
    payload.value4 = arg5;
    payload.quotient = arg3 / arg4;
    result = func_15149130(arg4, -1, 0x39, 3, 1, 0, 8, arg6, arg7);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x28, &payload, 8);
    }
}
typedef struct Game1AC2F0Object {
    u8 pad0[0xE];
    s16 field_E;
    u8 pad10[0x1B];
    s8 field_2B;
    u8 pad2C[2];
    s16 field_2E;
} Game1AC2F0Object;

void func_15182748(Game1AC2F0Object *arg0) {
    arg0->field_2B = arg0->field_2E * arg0->field_E;
}
s32 func_1517F08C(s32, s32, s32, s32, s32, s32);  /* extern */

s32 func_15182768(s32 arg0, u8 *arg1, s16 arg2) {
    u8 *temp_v0;

    temp_v0 = (void *)(arg1 + 0x28);
    if (arg2 == *(u8 *)((u8 *)arg1 + 0x2C)) {
        arg0 = func_1517F08C(arg0, *(u8 *)((u8 *)temp_v0 + 3),
                                *(u8 *)temp_v0,
                                *(u8 *)((u8 *)temp_v0 + 1),
                                (s32)*(u8 *)((u8 *)temp_v0 + 2),
                                (s32)*(u8 *)((u8 *)temp_v0 + 4));
    }
    return arg0;
}

/*
 * This unit's complete .data section, 0x8008D010-0x8008D050.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 D_8008D010[][6] = {
    { 0xFF, 0x00, 0x00, 0xFF, 0xFF, 0x00 },
};

Gfx D_8008D018[] = {
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH),
    gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_OFF),
    gsDPPipeSync(),
    gsDPSetCombineLERP(0, 0, 0, SHADE, 0, 0, 0, SHADE,
                       0, 0, 0, SHADE, 0, 0, 0, SHADE),
    gsDPSetConvert(175, -33, 7, 222, 114, 42),
    gsSPEndDisplayList(),
};
