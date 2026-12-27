#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_196DB0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_radial_queue_render_groups.md
 */

typedef struct Game196DB0Effect {
    u8 pad0[0x10];
    u8 payload[0x3C];
} Game196DB0Effect;

void bcopy(void *, void *, s32);

Game196DB0Effect *func_15169900(void *arg0, s32 arg1) {
    Game196DB0Effect *effect;

    effect = effect_create(0x5E, 0, 0x4C, 0, arg1, 1);
    if (effect != 0) {
        bcopy(arg0, effect->payload, sizeof(effect->payload));
    }
    return effect;
}

void *func_15169968(void *arg0) {
    return func_15169900(arg0, 0xFF);
}

void func_15169988(Game196DB0RenderEffect *arg0) {
    s32 timer;
    s32 frame;
    s32 temp_t1;
    s8 callback;

    callback = arg0->callback;
    if (callback != 0) {
        gAnimatedEffectUpdateCallbacks[(s32)callback]();
    }
    frame = arg0->frame;
    frame += arg0->frameSpeed * (u32)gFrameTicks;
    temp_t1 = arg0->frameCount << 8;
    if (frame >= temp_t1) {
        frame -= temp_t1;
    } else if (frame < 0) {
        frame += temp_t1;
    }
    timer = arg0->timer;
    arg0->frame = frame;
    if (timer != 0) {
        timer -= gFrameTicks;
        if (timer <= 0) {
            effect_destroy(arg0);
            return;
        }
        arg0->timer = timer;
    }
}
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);
s32 texture_source_load();
Gfx *image_draw_tiled(Gfx *, void *, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);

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
    gdl = render_set_combine_mode(arg0, arg1->material, &state);
    gDPSetPrimColor(gdl++, 1, 0, arg1->red, arg1->green, arg1->blue, arg1->alpha);
    if (arg1->flags & 1) {
        if (arg1->flags & 2) {
            offset = (arg1->scale_s * 4) >> 5;
        } else {
            offset = 0;
        }
        gdl = (Gfx *)texture_source_load(gdl, arg1->palette, 0, 0, 0x100, 1, offset, 2, 3);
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
    renderMode = blend | gTextureLutMode | 0x2000 | 0xC00 | 0x80 | 0x20;
    gdl = render_set_other_mode(gdl, renderMode, gRenderModes[arg1->mode][0] | gRenderModes[arg1->mode][1] | 4, &state);
    return image_draw_tiled(gdl, arg1->image, arg1->width, arg1->height, arg1->x, arg1->y,
                         arg1->start_s, arg1->start_t, flags, arg1->scale_s, arg1->scale_t,
                         arg1->frame >> 8);
}
