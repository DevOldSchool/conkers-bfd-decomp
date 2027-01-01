#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/screen/scrolling_overlay.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_compact_display_resource_pairs.md
 */

/* Type 0x3C, in the list gScrollingOverlayList. */
typedef struct ScrollingOverlayEffect {
    EffectLink link;
    u8 unk_0C[2];
    s16 level;              // 0 to 300; the effect ends outside that range
    s16 viewId;
    s16 phase;
    s16 opacity;
    s8 step;                // added to level each tick, below 0 to fade out
    u8 unk_17;
} ScrollingOverlayEffect;

void scrolling_overlay_create(s16 viewId) {
    ScrollingOverlayEffect *effect;

    effect = effect_create(0x3C, 1, 0x18, 0, 0xFF, 1);
    effect->opacity = 0;
    effect->phase = 0;
    effect->level = 0;
    effect->step = 1;
    effect->viewId = viewId;
}

void scrolling_overlay_fade_out(s16 viewId) {
    ScrollingOverlayEffect *effect;

    effect = gScrollingOverlayList;
    if (effect != 0) {
        do {
            if (viewId == effect->viewId) {
                effect->step = -2;
            }
            effect = (ScrollingOverlayEffect *)effect->link.next;
        } while (effect != 0);
    }
}

void scrolling_overlay_update(void *data) {
    ScrollingOverlayEffect *effect = data;
    s8 step;
    u16 fadeRemaining; // stored as s16 either way, but s32 here changes register allocation

    effect->level += gFrameTicks * (step = effect->step);
    if (step > 0 && effect->level >= 0xED) {
        fadeRemaining = 0x128 - effect->level;
        effect->opacity = (s16)(fadeRemaining * 4);
        if (effect->opacity < 0) {
            effect->opacity = 0;
        }
    } else {
        effect->opacity = (s16)(effect->level * 2);
    }
    if (effect->opacity >= 0x80) {
        effect->opacity = 0x80;
    }
    effect->phase = (s16)(effect->phase + 1);
    if (effect->phase >= 0x100) {
        effect->phase = (s16)(effect->phase - 0x100);
    }
    if (effect->level >= 0x12D || effect->level < 0) {
        effect_destroy(data);
    }
}
typedef struct ScrollingOverlayCommand { u32 word0, word1; } ScrollingOverlayCommand;
s32 flat_asset_load(s32, s32 *, s32, s32);

void *scrolling_overlay_draw(ScrollingOverlayCommand *gdl, ScrollingOverlayEffect *effect, s16 view) {
    s32 resource;

    if (view != effect->viewId || effect->opacity == 0) {
        return gdl;
    }
    gSPTexture(gdl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPPipeSync(gdl++);
    gDPSetCombineLERP(gdl++, TEXEL0, 0, ENVIRONMENT, 0, ENVIRONMENT, 0, TEXEL0, 0,
                      TEXEL0, 0, ENVIRONMENT, 0, ENVIRONMENT, 0, TEXEL0, 0);
    gDPSetOtherMode(gdl++, 0x2C3F, 0x504244);
    resource = flat_asset_load((s32)gScrollingOverlayTextureId, 0, 3, 0);
    gDPLoadTextureBlockS(gdl++, resource, G_IM_FMT_IA, G_IM_SIZ_8b, 64, 64, 0,
                         G_TX_WRAP, G_TX_WRAP, 6, 6, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetEnvColor(gdl++, 0, 255, 0, effect->opacity);
    gSPTextureRectangle(gdl++, 0, 0, 320 << 2, 240 << 2, G_TX_RENDERTILE,
                        effect->phase << 3, 0x400, 0x400, 0x400);
    gDPPipeSync(gdl++);
    gDPSetEnvColor(gdl++, 255, 0, 0, effect->opacity >> 1);
    gSPTextureRectangle(gdl++, 0, 0, 320 << 2, 240 << 2, G_TX_RENDERTILE,
                        effect->phase << 3, 0, 0x200, 0x200);
    return gdl;
}
