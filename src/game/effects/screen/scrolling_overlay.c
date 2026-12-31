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

    if (view != effect->viewId || effect->opacity == 0) return gdl;
    { ScrollingOverlayCommand *command = gdl++; command->word0 = 0xD7000002; command->word1 = -1; }
    { ScrollingOverlayCommand *command = gdl++; command->word0 = 0xE7000000; command->word1 = 0; }
    { ScrollingOverlayCommand *command = gdl++; command->word0 = 0xFC12D225; command->word1 = 0xFFA7FFFF; }
    { ScrollingOverlayCommand *command = gdl++; command->word0 = 0xEF002C3F; command->word1 = 0x00504244; }
    resource = flat_asset_load((s32)gScrollingOverlayTextureId, 0, 3, 0);
    { ScrollingOverlayCommand *command = gdl++; command->word0 = 0xFD700000; command->word1 = resource; }
    { ScrollingOverlayCommand *command = gdl++; command->word0 = 0xF5700000; command->word1 = 0x07018060; }
    { ScrollingOverlayCommand *command = gdl++; command->word0 = 0xE6000000; command->word1 = 0; }
    { ScrollingOverlayCommand *command = gdl++; command->word0 = 0xF3000000; command->word1 = 0x077FF000; }
    { ScrollingOverlayCommand *command = gdl++; command->word0 = 0xE7000000; command->word1 = 0; }
    { ScrollingOverlayCommand *command = gdl++; command->word0 = 0xF5681000; command->word1 = 0x00018060; }
    { ScrollingOverlayCommand *command = gdl++; command->word0 = 0xF2000000; command->word1 = 0x000FC0FC; }
    { ScrollingOverlayCommand *command = gdl++; command->word0 = 0xFB000000; command->word1 = (effect->opacity & 255) | 0x00FF0000; }
    { ScrollingOverlayCommand *command = gdl++; command->word0 = _SHIFTL(0xE4, 24, 8) | _SHIFTL(0x500, 12, 12) | _SHIFTL(0x3C0, 0, 12); command->word1 = _SHIFTL(0, 24, 3) | _SHIFTL(0, 12, 12) | _SHIFTL(0, 0, 12); }
    { ScrollingOverlayCommand *command = gdl++; command->word0 = _SHIFTL(0xE1, 24, 8); command->word1 = _SHIFTL(effect->phase << 3, 16, 16) | _SHIFTL(0x400, 0, 16); }
    { ScrollingOverlayCommand *command = gdl++; command->word0 = _SHIFTL(0xF1, 24, 8); command->word1 = _SHIFTL(0x400, 16, 16) | _SHIFTL(0x400, 0, 16); }
    { ScrollingOverlayCommand *command = gdl++; command->word0 = 0xE7000000; command->word1 = 0; }
    { ScrollingOverlayCommand *command = gdl++; command->word0 = 0xFB000000; command->word1 = ((effect->opacity >> 1) & 255) | 0xFF000000; }
    { ScrollingOverlayCommand *command = gdl++; command->word0 = _SHIFTL(0xE4, 24, 8) | _SHIFTL(0x500, 12, 12) | _SHIFTL(0x3C0, 0, 12); command->word1 = _SHIFTL(0, 24, 3) | _SHIFTL(0, 12, 12) | _SHIFTL(0, 0, 12); }
    { ScrollingOverlayCommand *command = gdl++; command->word0 = _SHIFTL(0xE1, 24, 8); command->word1 = _SHIFTL(effect->phase << 3, 16, 16) | _SHIFTL(0, 0, 16); }
    { ScrollingOverlayCommand *command = gdl++; command->word0 = _SHIFTL(0xF1, 24, 8); command->word1 = _SHIFTL(0x200, 16, 16) | _SHIFTL(0x200, 0, 16); }
    return gdl;
}
