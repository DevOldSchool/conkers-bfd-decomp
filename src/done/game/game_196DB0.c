#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_196DB0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_radial_queue_render_groups.md
 */

typedef struct Game196DB0Effect {
    u8 pad0[0x10];
    u8 payload[0x3C];
} Game196DB0Effect;

void func_10023A10(void *, void *, s32);

Game196DB0Effect *func_15169900(void *arg0, s32 arg1) {
    Game196DB0Effect *effect;

    effect = func_15167A68(0x5E, 0, 0x4C, 0, arg1, 1);
    if (effect != 0) {
        func_10023A10(arg0, effect->payload, sizeof(effect->payload));
    }
    return effect;
}

void *func_15169968(void *arg0) {
    return func_15169900(arg0, 0xFF);
}

typedef struct Game196DB0RenderEffect {
    u8 pad0[0x10];
    void *image;
    void *palette;
    u8 pad18[0xC];
    s16 timer;              // 0: no limit
    s16 frame;              // in 1/256 of a frame
    s16 frameSpeed;
    u8 pad2A[2];
    f32 x;
    f32 y;
    s16 scale_s;
    s16 scale_t;
    s16 width;
    s16 height;
    u16 start_s;
    u16 start_t;
    s8 callback;            // row of D_8008CA20, 0 for none
    u8 frameCount;
    u8 red, green, blue, alpha;
    u8 mode, material, blend, flags;
} Game196DB0RenderEffect;

void func_15169988(Game196DB0RenderEffect *arg0) {
    s32 temp_v1;
    s32 var_v0;
    s32 temp_t1;
    s8 temp_v0;

    temp_v0 = arg0->callback;
    if (temp_v0 != 0) {
        D_8008CA20[(s32)temp_v0]();
    }
    var_v0 = arg0->frame;
    var_v0 += arg0->frameSpeed * (u32)D_800BE9E4;
    temp_t1 = arg0->frameCount << 8;
    if (var_v0 >= temp_t1) {
        var_v0 -= temp_t1;
    } else if (var_v0 < 0) {
        var_v0 += temp_t1;
    }
    temp_v1 = arg0->timer;
    arg0->frame = var_v0;
    if (temp_v1 != 0) {
        temp_v1 -= D_800BE9E4;
        if (temp_v1 <= 0) {
            func_1516972C(arg0);
            return;
        }
        arg0->timer = temp_v1;
    }
}
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, s32, s32, u8 *);
s32 func_15094F70();
Gfx *func_1509629C(Gfx *, void *, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);

Gfx *func_15169A48(Gfx *arg0, Game196DB0RenderEffect *arg1, s32 arg2) {
    Gfx *gdl;
    s32 flags;
    u8 state;
    s32 offset;
    s32 blend;
    s32 renderMode;

    if (arg1->width == 0 || arg1->height == 0) {
        return arg0;
    }
    state = 1;
    gdl = func_1513F4E4(arg0, arg1->material, &state);
    gDPSetPrimColor(gdl++, 1, 0, arg1->red, arg1->green, arg1->blue, arg1->alpha);
    if (arg1->flags & 1) {
        if (arg1->flags & 2) {
            offset = (arg1->scale_s * 4) >> 5;
        } else {
            offset = 0;
        }
        gdl = (Gfx *)func_15094F70(gdl, arg1->palette, 0, 0, 0x100, 1, offset, 2, 3);
    }
    flags = (arg1->flags & 0x10) ? 1 : 0;
    if (arg1->flags & 4) {
        flags |= 2;
    }
    if (arg1->flags & 8) {
        flags |= 4;
    }
    if (arg1->flags & 0x20) {
        gDPSetPrimDepth(gdl++, 0x795A, 0);
    }
    blend = (arg1->blend == 2) ? 0x100000 : 0;
    renderMode = blend | D_800D2C9C | 0x2000 | 0xC00 | 0x80 | 0x20;
    gdl = func_15142FBC(gdl, renderMode, D_800A4AC8[arg1->mode][0] | D_800A4AC8[arg1->mode][1] | 4, &state);
    return func_1509629C(gdl, arg1->image, arg1->width, arg1->height, arg1->x, arg1->y,
                         arg1->start_s, arg1->start_t, flags, arg1->scale_s, arg1->scale_t,
                         arg1->frame >> 8);
}
