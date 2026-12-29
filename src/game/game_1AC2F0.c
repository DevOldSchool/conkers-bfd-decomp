#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include <PR/gbi.h>
#include "game_render_view.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1AC2F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_state_groups.md
 */

/* Two limits, by the last player number, of the screen effect level gWipeLevels that wipes_update steps through the death stages: the level where stage 3 stops and the level where stage 6 stops.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 D_800A7260[4] = { 0.8f, 0.9f, 0.9f, 0.9f };
const f32 D_800A7270[4] = { 0.965f, 0.965f, 0.965f, 0.965f };

void fade_start(s32 red, s32 green, s32 blue, s32 duration, s8 toOpaque, s32 view) {
    ColorRgb *color;
    s8 *direction;

    direction = &gFadeToOpaque[view];
    if ((toOpaque != *direction) || (gFadeTicks[view] < gFadeDurations[view]) || (gFadeOpacityOverrides[view] != 0)) {
        color = &gFadeColors[view];
        color->green = (u8)green;
        color->blue = (u8)blue;
        color->red = (u8)red;
        gFadeDurations[view] = duration;
        gFadeTicks[view] = 0;
        *direction = toOpaque;
        gFadeOpacityOverrides[view] = 0;
    }
}

s32 fade_get_opacity(s32 view) {
    s32 intensity;

    if (gFadeOpacityOverrides[view] != 0) {
        intensity = gFadeOpacityOverrides[view];
    } else {
        if (gFadeDurations[view] != 0) {
            intensity = (gFadeTicks[view] * 0xFF) / gFadeDurations[view];
            intensity = (intensity < 0x100) ? intensity : 0xFF;
        } else {
            intensity = 0xFF;
        }
        if (gFadeToOpaque[view] == 0) {
            intensity = 0xFF - intensity;
        }
    }
    return intensity;
}

s32 fade_get_opacity(s32);

s32 fade_is_opaque(s32 view) {
    if (fade_get_opacity(view) == 0xFF) {
        return 1;
    }
    return 0;
}

s32 fade_covers_all_views(void) {
    s32 lastView;
    s32 view;
    s32 coveredMinusOne;

    lastView = gViewLastIndex;
    coveredMinusOne = -1;
    view = 0;
    if (lastView >= 0) {
        do {
            if ((fade_get_opacity(view) > 0) || (gWipeLevels[view] > 0.0f)) {
                coveredMinusOne += 1;
            }
            view += 1;
        } while ((lastView = gViewLastIndex) >= view);
    }
    if (coveredMinusOne == lastView) {
        return 1;
    }
    return 0;
}
typedef struct Game1AC2F0FillCommand {
    u32 word0;
    u32 word1;
} Game1AC2F0FillCommand;


s32 fade_draw_rect(s32 gdl, s32 alpha, s32 red, s32 green, s32 blue, s32 view) {
    { Game1AC2F0FillCommand *command = (Game1AC2F0FillCommand *)gdl; gdl += sizeof(Game1AC2F0FillCommand); command->word0 = _SHIFTL(0xE7, 24, 8); command->word1 = 0; }
    { Game1AC2F0FillCommand *command = (Game1AC2F0FillCommand *)gdl; gdl += sizeof(Game1AC2F0FillCommand); command->word0 = 0xFCFFFFFF; command->word1 = 0xFFFDF6FB; }
    { Game1AC2F0FillCommand *command = (Game1AC2F0FillCommand *)gdl; gdl += sizeof(Game1AC2F0FillCommand); command->word0 = _SHIFTL(0xFA, 24, 8) | _SHIFTL(0, 8, 8) | _SHIFTL(0, 0, 8); command->word1 = _SHIFTL(red, 24, 8) | _SHIFTL(green, 16, 8) | _SHIFTL(blue, 8, 8) | _SHIFTL(alpha, 0, 8); }
    { Game1AC2F0FillCommand *command = (Game1AC2F0FillCommand *)gdl; gdl += sizeof(Game1AC2F0FillCommand); command->word0 = 0xEF002CFF; command->word1 = 0x00504344; }
    { Game1AC2F0FillCommand *command = (Game1AC2F0FillCommand *)gdl; gdl += sizeof(Game1AC2F0FillCommand); command->word0 = _SHIFTL(0xF6, 24, 8) | _SHIFTL(gViews[view].right, 14, 10) | _SHIFTL(gViews[view].bottom, 2, 10); command->word1 = _SHIFTL(gViews[view].left, 14, 10) | _SHIFTL(gViews[view].top, 2, 10); }
    return gdl;
}

s32 fade_draw_rect(s32, s32, s32, s32, s32, s32);

s32 fade_draw(s32 gdl, s32 view) {
    s32 intensity;
    ColorRgb *color;

    intensity = fade_get_opacity(view);
    if (intensity == 0) {
        return gdl;
    }
    color = &gFadeColors[view];
    return fade_draw_rect(gdl, intensity, color->red, color->green,
                          color->blue, view);
}

s32 fade_is_finished(s32 view) {
    if (gFadeTicks[view] >= gFadeDurations[view]) {
        return 1;
    }
    return 0;
}
void fade_update(s32 view) {
    if (gFadeTicks[view] != gFadeDurations[view]) {
        gFadeTicks[view] += gFrameTicks;
    }
}

void view_flash_start(s32 red, s32 green, s32 blue, s32 alpha, s32 duration, s32 view) {
    ColorRgb *color = &gViewFlashColors[view];

    color->red = red;
    color->green = green;
    color->blue = blue;
    gViewFlashAlphas[view] = alpha;
    gViewFlashTimers[view] = duration;
}
s32 view_flash_draw(s32 gdl, s32 view) {
    s32 alpha;
    u8 *color;
    u8 *entry = (u8 *)gViewFlashAlphas + view;

    if (gViewFlashTimers[view] == 0) {
        return gdl;
    }
    alpha = *entry;
    if (alpha == 0) {
        return gdl;
    }
    color = (u8 *)gViewFlashColors + (view * 3);
    return fade_draw_rect(gdl, (s32)alpha, color[0], color[1], color[2], view);
}

s32 screen_flash_draw(s32 gdl) {
    s32 intensity;
    u8 *colors;
    f32 scale;
    // RULE-EXCEPTION: uninitialised read, fraction is loaded from a slot never stored when gScreenFlashPulse is 0 (0x1517F5B4 lwc1 $fv1,0x20($sp)); initialising it scores 6224 (frame 0x20)
    f32 fraction;
    s32 red;
    s32 green;
    s32 blue;

    if ((u16)gScreenFlashTimer == 0) {
        return gdl;
    }
    if ((u8)gScreenFlashAlpha == 0) {
        return gdl;
    }
    if ((u8)gScreenFlashPulse != 0) {
        scale = (math_sin_byte(gScreenFlashPhase) + 1.0f) * 0.5f;
        intensity = (u8)gScreenFlashAlpha * scale;
        fraction = 0.0f;
    } else {
        intensity = (u8)gScreenFlashAlpha;
    }
    colors = gScreenFlashColorPairs[(u8)gScreenFlashPairIndex];
    red = colors[0] + (colors[3] - colors[0]) * fraction;
    green = colors[1] + (colors[4] - colors[1]) * fraction;
    blue = colors[2] + (colors[5] - colors[2]) * fraction;
    return fade_draw_rect(gdl, intensity, red, green, blue, 0);
}

void screen_flash_start(s32 pairIndex, s32 duration, s32 phaseStep, s32 alpha, s32 pulse) {
    gScreenFlashTimer = duration;
    gScreenFlashPhaseStep = phaseStep;
    gScreenFlashPhase = 0;
    gScreenFlashPairIndex = pairIndex;
    gScreenFlashAlpha = alpha;
    gScreenFlashPulse = (s8) pulse;
}

void view_flashes_update(void) {
    s32 i;

    for (i = 0; i <= gViewLastIndex; i++) {
        if (gFrameTicks < gViewFlashTimers[i]) {
            gViewFlashTimers[i] -= gFrameTicks;
        } else {
            gViewFlashTimers[i] = 0;
        }
    }
}
void screen_flash_update(void) {
    u32 remaining;
    s32 elapsed;

    if ((u16) gScreenFlashTimer != 0) {
        elapsed = gFrameTicks;
        remaining = (u16)gScreenFlashTimer;
        if (elapsed < (s32)remaining) {
            gScreenFlashTimer = (u32)(u16) gScreenFlashTimer - (u32)elapsed;
        } else {
            gScreenFlashTimer = 0;
        }
        gScreenFlashPhase = (u32)(u8) gScreenFlashPhase + ((u32)(u8) gScreenFlashPhaseStep * (u32)elapsed);
    }
}
void matrix_transform_point_w(void *, f32, f32, f32, f32 *, f32 *, f32 *, f32 *);

void wipe_set_center(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    f32 *output;

    if (arg0 == 0) {
        matrix_transform_point_w(gViewProjectionMatrices[arg4], arg1, arg2, arg3, &x, &y, &z, &w);
        if (w == 0.0f) {
            w = 1.0f;
        }
        x = (gViews[arg4].halfWidth * x) / w;
        y = (gViews[arg4].halfHeight * y) / w;
        x += gViews[arg4].halfWidth;
        y = gViews[arg4].halfHeight - y;
        x += gViews[arg4].left;
        y += gViews[arg4].top;
    } else {
        x = arg1;
        y = arg2;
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
    output = (f32 *)(gWipeCenters + arg4 * 8);
    output[0] = x - gViews[arg4].halfWidth;
    output[1] = y - gViews[arg4].halfHeight;
}

void *viewport_fill_rect(Game1AC2F0FillCommand *arg0, s32 x1, s32 y1, s32 x2, s32 y2, s32 viewport_index) {
    s32 left;
    s32 bottom;
    s32 top;
    s32 right;
    s32 clamped;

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
    left = (s32)gViews[viewport_index].left;
    top = (s32)gViews[viewport_index].top;
    right = (s32)gViews[viewport_index].right;
    bottom = (s32)gViews[viewport_index].bottom;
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
typedef struct Game1AC2F0Vector {
    f32 field_0;
    f32 field_4;
} Game1AC2F0Vector;

#define GAME1AC2F0_VIEW(index) (&gViews[index])
#define GAME1AC2F0_OFFSET(index) ((Game1AC2F0Vector *)(gWipeCenters + (index) * 8))

/* Texel step across a quad of the given size, in s5.10. */
#define GAME1AC2F0_TEXEL_STEP(texSize, size) ((f32)(texSize) / (size) * 1024.0f)
/* Fraction of a pixel, in the s10.5 texture coordinate format. */
#define GAME1AC2F0_SUBTEXEL(v) ((s32)((v) * 32.0f) & 0x1F)

/* Draw the four mirrored corner quads at (+-dx, +-dy) around the viewport's fade centre. */
Game1AC2F0FillCommand *func_1517FB9C(Game1AC2F0FillCommand *gdl, s32 size, s32 texSize, f32 dx, f32 dy,
                                     s32 viewport_index) {
    f32 x = GAME1AC2F0_VIEW(viewport_index)->halfWidth + GAME1AC2F0_OFFSET(viewport_index)->field_0;
    // The reference frame has room for one pointer besides x and y; reading x through it as well gives it the $v0 of the view (0x1517FBC8)
    Game1AC2F0Vector *offset = GAME1AC2F0_OFFSET(viewport_index);
    f32 y = GAME1AC2F0_VIEW(viewport_index)->halfHeight + offset->field_4;
    f32 xl;
    f32 yl;
    f32 xh;
    f32 yh;
    u16 step;
    s32 s;
    s32 t;

    step = GAME1AC2F0_TEXEL_STEP(texSize, size);

    yl = y + dy;
    xl = x + dx;
    yh = y + dy + size;
    xh = x + dx + size;
    s = GAME1AC2F0_SUBTEXEL(xl);
    t = GAME1AC2F0_SUBTEXEL(yl);
    gSPScisTextureRectangle(gdl++, (s32)xl << 2, (s32)yl << 2, (s32)xh << 2, (s32)yh << 2, G_TX_RENDERTILE,
                            s + (texSize << 5), t + (texSize << 5), -step, -step);

    yl = y - dy - size;
    xl = x - dx - size;
    yh = y - dy;
    xh = x - dx;
    s = GAME1AC2F0_SUBTEXEL(xl);
    t = GAME1AC2F0_SUBTEXEL(yl);
    gSPScisTextureRectangle(gdl++, (s32)xl << 2, (s32)yl << 2, (s32)xh << 2, (s32)yh << 2, G_TX_RENDERTILE,
                            0x1F - s, 0x1F - t, step, step);

    yl = y - dy - size;
    xl = x + dx;
    yh = y - dy;
    xh = x + dx + size;
    s = GAME1AC2F0_SUBTEXEL(xl);
    t = GAME1AC2F0_SUBTEXEL(yl);
    gSPScisTextureRectangle(gdl++, (s32)xl << 2, (s32)yl << 2, (s32)xh << 2, (s32)yh << 2, G_TX_RENDERTILE,
                            s + (texSize << 5), 0x1F - t, -step, step);

    yl = y + dy;
    xl = x - dx - size;
    yh = y + dy + size;
    xh = x - dx;
    s = GAME1AC2F0_SUBTEXEL(xl);
    t = GAME1AC2F0_SUBTEXEL(yl);
    gSPScisTextureRectangle(gdl++, (s32)xl << 2, (s32)yl << 2, (s32)xh << 2, (s32)yh << 2, G_TX_RENDERTILE,
                            0x1F - s, t + (texSize << 5), step, -step);
    return gdl;
}

s32 flat_asset_load(s32, s32 *, s32, s32);

#define GAME1AC2F0_COMMAND(gdl, w0, w1)                     \
    {                                                       \
        Game1AC2F0FillCommand *command = (gdl)++;           \
        command->word0 = (w0);                              \
        command->word1 = (w1);                              \
    }

Game1AC2F0FillCommand *wipe_draw(Game1AC2F0FillCommand *gdl, s32 arg1) {
    f32 alpha;
    s32 i;
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;

    if (D_800DDE40 != 0) {
        if (gCutsceneState[0] == 1) {
            // RULE-EXCEPTION: R17 merged variables, one axis local holds x then y scale: 0x15180658 and 0x15180680 both write mul.s $fv0
            f32 axis;

            alpha = *D_800DDE44 * 0.01f;
            if (alpha > 1.0f) {
                alpha = 1.0f;
            } else if (alpha < 0.0f) {
                alpha = 0.0f;
            }
            axis = *D_800DDE48 * 0.01f;
            GAME1AC2F0_OFFSET(arg1)->field_0 = GAME1AC2F0_VIEW(0)->width * axis;
            axis = -(*D_800DDE4C * 0.01f);
            GAME1AC2F0_OFFSET(arg1)->field_4 = GAME1AC2F0_VIEW(0)->height * axis;
        } else {
            alpha = 1.0f;
        }
    } else {
        alpha = gWipeLevels[arg1];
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

        top = GAME1AC2F0_VIEW(arg1)->top;
        left = GAME1AC2F0_VIEW(arg1)->left;
        bottom = GAME1AC2F0_VIEW(arg1)->bottom;
        right = GAME1AC2F0_VIEW(arg1)->right;
        radius = -399.0f * alpha + 400.0f;
        x1 = left;
        y1 = top;
        x2 = right;
        y2 = GAME1AC2F0_VIEW(arg1)->halfHeight + GAME1AC2F0_OFFSET(arg1)->field_4 - radius;
        gdl = viewport_fill_rect(gdl, x1, y1, x2, y2, arg1);
        x1 = left;
        y1 = GAME1AC2F0_VIEW(arg1)->halfHeight + GAME1AC2F0_OFFSET(arg1)->field_4 + radius;
        x2 = right;
        y2 = bottom;
        gdl = viewport_fill_rect(gdl, x1, y1, x2, y2, arg1);
        x1 = left;
        y1 = GAME1AC2F0_VIEW(arg1)->halfHeight + GAME1AC2F0_OFFSET(arg1)->field_4 - radius;
        y2 = GAME1AC2F0_VIEW(arg1)->halfHeight + GAME1AC2F0_OFFSET(arg1)->field_4 + radius;
        x2 = GAME1AC2F0_VIEW(arg1)->halfWidth + GAME1AC2F0_OFFSET(arg1)->field_0 - radius;
        gdl = viewport_fill_rect(gdl, x1, y1, x2, y2, arg1);
        y1 = GAME1AC2F0_VIEW(arg1)->halfHeight + GAME1AC2F0_OFFSET(arg1)->field_4 - radius;
        x1 = GAME1AC2F0_VIEW(arg1)->halfWidth + GAME1AC2F0_OFFSET(arg1)->field_0 + radius;
        y2 = GAME1AC2F0_VIEW(arg1)->halfHeight + GAME1AC2F0_OFFSET(arg1)->field_4 + radius;
        x2 = right;
        gdl = viewport_fill_rect(gdl, x1, y1, x2, y2, arg1);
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
                gdl = viewport_fill_rect(gdl, x1 - i, y1 - i, x2 + i, y2 + i, arg1);
                x1 = GAME1AC2F0_VIEW(arg1)->halfWidth - 1;
                y1 = top;
                x2 = GAME1AC2F0_VIEW(arg1)->halfWidth + 1;
                y2 = bottom;
                gdl = viewport_fill_rect(gdl, x1 - i, y1 - i, x2 + i, y2 + i, arg1);
                if (D_800DDE1C[arg1] == 1) {
                    s32 center[2];

                    center[0] = GAME1AC2F0_VIEW(arg1)->halfWidth + GAME1AC2F0_OFFSET(arg1)->field_0;
                    center[1] = GAME1AC2F0_VIEW(arg1)->halfHeight + GAME1AC2F0_OFFSET(arg1)->field_4;

                    y1 = center[1] - 60;
                    x1 = center[0] - 60;
                    y2 = center[1] - 58;
                    x2 = center[0] - 30;
                    gdl = viewport_fill_rect(gdl, x1 - i, y1 - i, x2 + i, y2 + i, arg1);
                    y1 = center[1] - 60;
                    x1 = center[0] - 60;
                    y2 = center[1] - 30;
                    x2 = center[0] - 58;
                    gdl = viewport_fill_rect(gdl, x1 - i, y1 - i, x2 + i, y2 + i, arg1);
                    y1 = center[1] - 30;
                    x1 = center[0] + 58;
                    y2 = center[1] - 60;
                    x2 = center[0] + 60;
                    gdl = viewport_fill_rect(gdl, x1 - i, y1 - i, x2 + i, y2 + i, arg1);
                    y1 = center[1] - 58;
                    x1 = center[0] + 30;
                    y2 = center[1] - 60;
                    x2 = center[0] + 60;
                    gdl = viewport_fill_rect(gdl, x1 - i, y1 - i, x2 + i, y2 + i, arg1);
                    y1 = center[1] + 60;
                    x1 = center[0] + 60;
                    y2 = center[1] + 30;
                    x2 = center[0] + 58;
                    gdl = viewport_fill_rect(gdl, x1 - i, y1 - i, x2 + i, y2 + i, arg1);
                    y1 = center[1] + 60;
                    x1 = center[0] + 60;
                    y2 = center[1] + 58;
                    x2 = center[0] + 30;
                    gdl = viewport_fill_rect(gdl, x1 - i, y1 - i, x2 + i, y2 + i, arg1);
                    y1 = center[1] + 60;
                    x1 = center[0] - 60;
                    y2 = center[1] + 30;
                    x2 = center[0] - 58;
                    gdl = viewport_fill_rect(gdl, x1 - i, y1 - i, x2 + i, y2 + i, arg1);
                    y1 = center[1] + 60;
                    x1 = center[0] - 60;
                    y2 = center[1] + 58;
                    x2 = center[0] - 30;
                    gdl = viewport_fill_rect(gdl, x1 - i, y1 - i, x2 + i, y2 + i, arg1);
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
        GAME1AC2F0_COMMAND(gdl, 0xFD900000, flat_asset_load(gSharedTextureIds[1], NULL, 3, 0));
        GAME1AC2F0_COMMAND(gdl, 0xF5900000, 0x07000000);
        GAME1AC2F0_COMMAND(gdl, 0xF3000000, 0x077FF000);
        GAME1AC2F0_COMMAND(gdl, 0xF5881000, 0x00098260);
        GAME1AC2F0_COMMAND(gdl, 0xF2002002, 0x000FE0FE);
        GAME1AC2F0_COMMAND(gdl, 0xEF002CFF, 0x005011C4);
        // RULE-EXCEPTION: int 0 for f32 args, both share one zeroed $fs0 (0x15181020 mtc1 $zero, $fs0; 0x15181030 mfc1 $a3, $fs0)
        gdl = func_1517FB9C(gdl, radius, 0x40, 0, 0, arg1);
        if (D_800DDE1C[arg1] != 0) {
            GAME1AC2F0_COMMAND(gdl, 0xE7000000, 0);
            GAME1AC2F0_COMMAND(gdl, 0xFD700000, flat_asset_load(gSharedTextureIds[2], NULL, 3, 0));
            GAME1AC2F0_COMMAND(gdl, 0xF5700000, 0x07000000);
            GAME1AC2F0_COMMAND(gdl, 0xF3000000, 0x077FF000);
            GAME1AC2F0_COMMAND(gdl, 0xF5681000, 0x00098260);
            // RULE-EXCEPTION: int 0 for f32 args, reuses the zeroed $fs0 (0x151810D4 mfc1 $a3, $fs0; 0x151810F4 swc1 $fs0)
            gdl = func_1517FB9C(gdl, radius / 2, 0x40, 0, 0, arg1);
            if (D_800DDE1C[arg1] == 2) {
                GAME1AC2F0_COMMAND(gdl, 0xFCFFFFFF, 0xFFFCF279);
                GAME1AC2F0_COMMAND(gdl, 0xFD100000, flat_asset_load(gSharedTextureIds[D_800DDD78[arg1] + 3], NULL,
                                   3, 0));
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
                           _SHIFTL(GAME1AC2F0_VIEW(arg1)->left, 14, 10) | _SHIFTL(GAME1AC2F0_VIEW(arg1)->top, 2, 10));
    }
    GAME1AC2F0_COMMAND(gdl, 0xD9FFFFFF, 1);
    return gdl;
}

void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void wipes_update(void) {
    s32 i;
    Actor *player;

    for (i = 0; i <= gViewLastIndex; i++) {
        if (gWipesActive[i] != 0) {

            player = &gActors[i];
            gWipeLevels[i] += gWipeSpeeds[i] * gFrameTicks;
            if (player->extension == NULL) {
                gWipeLevels[i] = 1.0f;
            } else if (player->extension->deathStage == 3) {
                if (D_800A7260[gViewLastIndex] <= gWipeLevels[i]) {
                    gWipeLevels[i] = D_800A7260[gViewLastIndex];
                    player->extension->deathStage = 4;
                    D_800DDD70[i] = 30;
                    D_800DDD74[i] = 0;
                }
            } else if (player->extension->deathStage == 4) {
                if (D_800DDD70[i]) {
                    f32 scale;

                    if (D_800DDD70[i] >= gFrameTicks) {
                        D_800DDD70[i] -= gFrameTicks;
                    } else {
                        D_800DDD70[i] = 0;
                    }
                    D_800DDD74[i] += gFrameTicks * 20;
                    if (D_800DDD70[i] < 30) {
                        scale = (D_800DDD70[i] * 0.01f) / 30.0f;
                    } else {
                        scale = 0.01f;
                    }
                    gWipeLevels[i] = D_800A7260[gViewLastIndex] + scale * math_sin_byte(D_800DDD74[i]);
                } else {
                    gWipeLevels[i] = D_800A7260[gViewLastIndex];
                    player->extension->deathStage = 5;
                }
            } else if (player->extension->deathStage == 5) {
                gWipeLevels[i] = D_800A7260[gViewLastIndex];
            } else if (player->extension->deathStage == 6) {
                gWipeSpeeds[i] = 0.009f;
                if (D_800A7270[gViewLastIndex] <= gWipeLevels[i]) {
                    gWipeLevels[i] = D_800A7270[gViewLastIndex];
                    player->extension->deathStage = 7;
                    player->extension->deathStageTicks = 30;
                    gWipeSpeeds[i] = 0.0f;
                }
            } else if (player->extension->deathStage == 8) {
                gWipeSpeeds[i] = 0.004f;
                if (gWipeLevels[i] >= 1.0f) {
                    gWipeLevels[i] = 1.0f;
                    player->extension->deathStage = 9;
                }
            }
        } else if (D_800DDE3C[i] != 0) {
            Actor *actor;
            f32 x;
            f32 y;
            f32 z;
            f32 prevX;
            f32 prevY;
            f32 rate;
            f32 diff;
            f32 step;
            s32 sign;

            actor = &gActors[i];
            gWipeLevels[i] += gWipeSpeeds[i] * gFrameTicks;
            if (actor->jointMatrices != NULL) {
                f32 (*model)[4][4];
                f32 height;

                model = actor->jointMatrices;
                if (actor->interaction_state == 1) {
                    model += 12;
                }
                height = actor->y_scale * 40.0f;
                matrix_transform_point(model, 0.0f, height, 0.0f, &x, &y, &z);
            } else {
                x = actor->x_position;
                y = actor->y_position;
                z = actor->z_position;
            }
            prevX = ((f32 *)(gWipeCenters + i * 8))[0];
            prevY = ((f32 *)(gWipeCenters + i * 8))[1];
            wipe_set_center(0, x, y, z, i);
            x = ((f32 *)(gWipeCenters + i * 8))[0];
            y = ((f32 *)(gWipeCenters + i * 8))[1];
            if (gLevelStartKind != 0) {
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
            ((f32 *)(gWipeCenters + i * 8))[0] = prevX;
            ((f32 *)(gWipeCenters + i * 8))[1] = prevY;
            if (D_800DDE3C[i] == 1) {
                if (gWipeLevels[i] <= 0.9f) {
                    D_800DDD70[i] = 30;
                    gWipeLevels[i] = 0.9f;
                    gWipeSpeeds[i] = 0.0f;
                    D_800DDE3C[i] = 2;
                }
            } else if (D_800DDE3C[i] == 2) {
                if (D_800DDD70[i]) {
                    f32 scale;

                    if (D_800DDD70[i] >= gFrameTicks) {
                        D_800DDD70[i] -= gFrameTicks;
                    } else {
                        D_800DDD70[i] = 0;
                    }
                    D_800DDD74[i] -= gFrameTicks * 20;
                    if (D_800DDD70[i] < 30) {
                        scale = (D_800DDD70[i] * 0.01f) / 30.0f;
                    } else {
                        scale = 0.01f;
                    }
                    gWipeLevels[i] = math_sin_byte(D_800DDD74[i]) * scale + 0.9f;
                } else {
                    gWipeLevels[i] = 0.9f;
                    D_800DDE3C[i] = 3;
                    D_800DDD80[i] = 60;
                }
            } else if (D_800DDE3C[i] == 3) {
                if (gFrameTicks < D_800DDD80[i]) {
                    D_800DDD80[i] -= gFrameTicks;
                } else {
                    D_800DDE3C[i] = 4;
                    gWipeSpeeds[i] = -0.009f;
                }
            } else if (gWipeLevels[i] <= 0.0f) {
                D_800DDE3C[i] = 0;
                gWipeLevels[i] = 0.0f;
            }
        } else if (gWipeSpeeds[i] != 0.0f) {
            f32 speed;

            speed = gWipeSpeeds[i];
            if (speed > 0.0f) {
                if (gWipeLevels[i] >= 1.0f) {
                    gWipeSpeeds[i] = 0.0f;
                    gWipeLevels[i] = 1.0f;
                }
            } else if (gWipeLevels[i] <= 0.0f) {
                gWipeSpeeds[i] = 0.0f;
                gWipeLevels[i] = 0.0f;
            }
            gWipeLevels[i] += gWipeSpeeds[i] * gFrameTicks;
        }
    }
}

s32 wipe_is_open(s32 arg0) {
    if (gWipeLevels[arg0] == 0.0f) {
        return 1;
    }
    return 0;
}

void func_15181D00(s32 arg0, s32 arg1) {
    Game1AC2F0Vector *vector;

    if (arg1 == 0) {
        gWipeLevels[arg0] = 0.0f;
    } else {
        gWipeSpeeds[arg0] = 0.0f;
        vector = (Game1AC2F0Vector *)(gWipeCenters + (arg0 * 8));
        gWipeLevels[arg0] = 0.73f;
        vector->field_0 = 0.0f;
        vector->field_4 = 0.0f;
    }
    D_800DDE1C[arg0] = arg1;
}

void wipe_start_closing(s32 arg0) {
    f32 *temp_v1;

    gWipeSpeeds[arg0] = 0.01f;
    gWipeLevels[arg0] = 0.0f;
    temp_v1 = (f32 *)(gWipeCenters + (arg0 * 8));
    temp_v1[0] = 0.0f;
    temp_v1[1] = 0.0f;
    gWipesActive[arg0] = 1;
}

void wipe_reset(s32 arg0) {
    f32 temp_ft0;
    f32 *pair;

    temp_ft0 = 0.0f;
    gWipeSpeeds[arg0] = 0;
    gWipeLevels[arg0] = temp_ft0;
    pair = (f32 *)(gWipeCenters + arg0 * 8);
    pair[0] = temp_ft0;
    pair[1] = temp_ft0;
    gWipesActive[arg0] = 0;
}

void wipe_start_opening(s32 arg0) {
    ColorRgb *temp_v0;
    f32 *temp_v0_2;

    if (gMultiplayer != 0) {
        temp_v0 = &gFadeColors[arg0];
        temp_v0->red = 0;
        temp_v0->green = 0;
        temp_v0->blue = 0;
        gFadeDurations[arg0] = 0x19;
        gFadeTicks[arg0] = 0;
        gFadeToOpaque[arg0] = 0;
        gFadeOpacityOverrides[arg0] = 0;
        return;
    }
    D_800DDE3C[arg0] = 1;
    gWipeLevels[arg0] = 1.0f;
    temp_v0_2 = (f32 *)((arg0 * 8) + gWipeCenters);
    temp_v0_2[0] = 0.0f;
    temp_v0_2[1] = 0.0f;
    gWipeSpeeds[arg0] = -0.004f;
}
Gfx *cutscene_draw_closing_bands(Gfx *gdl) {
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
    f32 upperHeight;
    f32 lowerHeight;
    s32 dsdx;
    s32 dtdy;
    f32 scale;
    f32 progress;

    if (gCutsceneBandPercent == NULL) {
        return gdl;
    }
    progress = *gCutsceneBandPercent;
    progress *= 0.01f;
    progress = (progress < 0.0f) ? 0.0f : ((progress > 1.0f) ? 1.0f : progress);
    if (progress == 0.0f) {
        return gdl;
    }
    gDPPipeSync(gdl++);
    gDPSetFillColor(gdl++, 0x10001);
    gSPClearGeometryMode(gdl++, G_ZBUFFER | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD);
    gSPSetGeometryMode(gdl++, G_SHADE | G_SHADING_SMOOTH);
    gDPSetOtherMode(gdl++, 0x302C0F, 4);
    top = GAME1AC2F0_VIEW(0)->top;
    left = GAME1AC2F0_VIEW(0)->left;
    bottom = GAME1AC2F0_VIEW(0)->bottom;
    right = GAME1AC2F0_VIEW(0)->right;
    scale = 0.7f;
    upperHeight = GAME1AC2F0_VIEW(0)->height * scale;
    upperHeight += 30.0f;
    upperHeight *= progress;
    upper = (GAME1AC2F0_VIEW(0)->top - 30.0f) + upperHeight;
    x1 = left;
    y1 = top;
    x2 = right;
    y2 = upper;
    gdl = viewport_fill_rect((Game1AC2F0FillCommand *)gdl, x1, y1, x2, y2, 0);
    lowerHeight = GAME1AC2F0_VIEW(0)->height * (1.0f - scale);
    lowerHeight += 30.0f;
    lowerHeight *= progress;
    lower = (GAME1AC2F0_VIEW(0)->bottom + 30.0f) - lowerHeight;
    x1 = left;
    y1 = lower;
    x2 = right;
    y2 = bottom;
    gdl = viewport_fill_rect((Game1AC2F0FillCommand *)gdl, x1, y1, x2, y2, 0);
    gDPPipeSync(gdl++);
    gSPTexture(gdl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPSetOtherMode(gdl++, 0x2CFF, 0x5011C4);
    gDPSetCombine(gdl++, 0xFFFFFF, 0xFFFFF3F9);
    gDPSetTextureImage(gdl++, G_IM_FMT_I, G_IM_SIZ_16b, 1, flat_asset_load(gSharedTextureIds[12], NULL, 3, 0));
    gDPSetTile(gdl++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
    gDPLoadBlock(gdl++, G_TX_LOADTILE, 0, 0, 0x7FF, 0);
    gDPSetTile(gdl++, G_IM_FMT_I, G_IM_SIZ_4b, 8, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 7, G_TX_NOLOD, G_TX_CLAMP, 7, G_TX_NOLOD);
    gDPSetTileSize(gdl++, G_TX_RENDERTILE, 2, 2, 0x1FE, 0xFE);
    dsdx = (128.0f / GAME1AC2F0_VIEW(0)->width) * 1024.0f;
    // A local, not a literal in the macro calls: the ROM frame is 0x100, and the literal gives 0xF0
    // because the compiler then folds the macro's sign test on dtdy.
    dtdy = 0x222;
    x1 = left;
    y1 = upper;
    x2 = right;
    y2 = upper + 30;
    gSPScisTextureRectangle(gdl++, x1 << 2, y1 << 2, x2 << 2, y2 << 2, G_TX_RENDERTILE, 0, 0, dsdx, dtdy);
    gDPSetTextureImage(gdl++, G_IM_FMT_I, G_IM_SIZ_16b, 1, flat_asset_load(gSharedTextureIds[13], NULL, 3, 0));
    gDPSetTile(gdl++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
    gDPLoadBlock(gdl++, G_TX_LOADTILE, 0, 0, 0x7FF, 0);
    gDPSetTile(gdl++, G_IM_FMT_I, G_IM_SIZ_4b, 8, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 7, G_TX_NOLOD, G_TX_CLAMP, 7, G_TX_NOLOD);
    gDPSetTileSize(gdl++, G_TX_RENDERTILE, 2, 2, 0x1FE, 0xFE);
    x1 = left;
    y1 = lower - 30;
    x2 = right;
    y2 = lower;
    gSPScisTextureRectangle(gdl++, x1 << 2, y1 << 2, x2 << 2, y2 << 2, G_TX_RENDERTILE, 0, 0, dsdx, dtdy);
    gSPSetGeometryMode(gdl++, G_ZBUFFER);
    return gdl;
}
void *memcpy(void *, const void *, u32);

void view_color_flash_create(u8 red, u8 green, u8 blue, u8 alpha, s16 initialTimer,
                   u8 view, u8 eventKey, s32 group) {
    TimedEffect *result;
    struct {
        u8 red;
        u8 green;
        u8 blue;
        u8 alpha;
        u8 view;
        s16 alphaStep;
    } payload;

    if (initialTimer <= 0) {
        return;
    }
    payload.red = red;
    payload.green = green;
    payload.blue = blue;
    payload.alpha = alpha;
    payload.view = view;
    payload.alphaStep = alpha / initialTimer;
    result = timer_callback_object_create(initialTimer, -1, 0x39, 3, 1, 0, 8, eventKey, group);
    if (result != 0) {
        memcpy(result + 1, &payload, 8);
    }
}
typedef struct TimedViewFlash {
    u8 unk_0[0xE];
    s16 timer;
    u8 unk_10[0x1B];
    s8 alpha;
    u8 unk_2C[2];
    s16 alphaStep;
} TimedViewFlash;

void view_color_flash_update(TimedViewFlash *flash) {
    flash->alpha = flash->alphaStep * flash->timer;
}
s32 fade_draw_rect(s32, s32, s32, s32, s32, s32);  /* extern */

typedef struct TimedViewFlashColor {
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u8 view;                // drawn in this view only
} TimedViewFlashColor;

s32 view_color_flash_draw(s32 gdl, u8 *effect, s16 view) {
    TimedViewFlashColor *color;

    color = (TimedViewFlashColor *)((TimedEffect *)effect + 1);
    if (view == ((TimedViewFlashColor *)((TimedEffect *)effect + 1))->view) {
        gdl = fade_draw_rect(gdl, color->alpha,
                                color->red,
                                color->green,
                                (s32)color->blue,
                                (s32)color->view);
    }
    return gdl;
}

/*
 * This unit's complete .data section, 0x8008D010-0x8008D050.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 gScreenFlashColorPairs[][6] = {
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
