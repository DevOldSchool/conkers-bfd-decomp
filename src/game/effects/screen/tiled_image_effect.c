#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/screen/tiled_image_effect.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_radial_queue_render_groups.md
 */

typedef struct TiledImageEffectStorage {
    u8 pad0[0x10];
    u8 payload[0x3C];
} TiledImageEffectStorage;

void bcopy(void *, void *, s32);

TiledImageEffectStorage *tiled_image_effect_create(void *params, s32 key) {
    TiledImageEffectStorage *effect;

    effect = effect_create(0x5E, 0, 0x4C, 0, key, 1);
    if (effect != 0) {
        bcopy(params, effect->payload, sizeof(effect->payload));
    }
    return effect;
}

void *tiled_image_effect_create_default(void *params) {
    return tiled_image_effect_create(params, 0xFF);
}

void tiled_image_effect_update(TiledImageEffect *effect) {
    s32 timer;
    s32 frame;
    s32 frameLimit;
    s8 callback;

    callback = effect->callback;
    if (callback != 0) {
        gAnimatedEffectUpdateCallbacks[(s32)callback]();
    }
    frame = effect->frame;
    frame += effect->frameSpeed * (u32)gFrameTicks;
    frameLimit = effect->frameCount << 8;
    if (frame >= frameLimit) {
        frame -= frameLimit;
    } else if (frame < 0) {
        frame += frameLimit;
    }
    timer = effect->timer;
    effect->frame = frame;
    if (timer != 0) {
        timer -= gFrameTicks;
        if (timer <= 0) {
            effect_destroy(effect);
            return;
        }
        effect->timer = timer;
    }
}
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);
s32 texture_source_load();
Gfx *image_draw_tiled(Gfx *, void *, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);

Gfx *tiled_image_effect_draw(Gfx *displayList, TiledImageEffect *effect, s32 view) {
    Gfx *gdl;
    s32 flags;
    u8 state;
    s32 offset;
    s32 blend;
    s32 renderMode;

    if (effect->scaleX == 0 || effect->scaleY == 0) {
        return displayList;
    }
    state = 1;
    gdl = render_set_combine_mode(displayList, effect->material, &state);
    gDPSetPrimColor(gdl++, 1, 0, effect->red, effect->green, effect->blue, effect->alpha);
    if (effect->flags & 1) {
        if (effect->flags & 2) {
            offset = (effect->sOffset * 4) >> 5;
        } else {
            offset = 0;
        }
        gdl = (Gfx *)texture_source_load(gdl, effect->palette, 0, 0, 0x100, 1, offset, 2, 3);
    }
    flags = (effect->flags & 0x10) ? 1 : 0;
    if (effect->flags & 4) {
        flags |= 2;
    }
    if (effect->flags & 8) {
        flags |= 4;
    }
    if (effect->flags & 0x20) {
        gDPSetPrimDepth(gdl++, 0x795A, 0);
    }
    blend = (effect->blend == 2) ? 0x100000 : 0;
    renderMode = blend | gTextureLutMode | 0x2000 | 0xC00 | 0x80 | 0x20;
    gdl = render_set_other_mode(gdl, renderMode, gRenderModes[effect->mode][0] | gRenderModes[effect->mode][1] | 4,
                                &state);
    return image_draw_tiled(gdl, effect->image, effect->scaleX, effect->scaleY, effect->x, effect->y,
                         effect->imageWidth, effect->imageHeight, flags, effect->sOffset, effect->rightEdgeOffset,
                         effect->frame >> 8);
}
