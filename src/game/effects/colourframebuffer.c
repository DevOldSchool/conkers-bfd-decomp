#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/colourframebuffer.c
 * Boundary evidence: docs/evidence/boundaries/effects/effects_colourframebuffer.md
 */

typedef struct ColourFramebufferPayload {
    u8 flags;
    s8 updateCallback;
    s8 applyCallback;
    u8 unk_03;
    s16 timer;              // counted down while bit 0 of flags is set
    u8 eventCallback;              // row of gColourFramebufferEventCallbacks
    u8 unk_07;
} ColourFramebufferPayload;

typedef struct ColourFramebufferEffect {
    EffectLink link;
    u8 unk_C[2];
    ColourFramebufferPayload payload;
    u8 unk_16[2];
} ColourFramebufferEffect;

s32 fade_get_opacity(s32);
s32 wipe_is_open(s32);

void colour_framebuffer_run_effects(s32 pixels) {
    u8 row;

    for (row = 0; row < 2; row++) {
        ColourFramebufferEffect *effect = (ColourFramebufferEffect *)gEffectLists[row][0x34];

        gEffectWalkDepth++;
        while (effect != NULL) {
            gEffectWalkNext[gEffectWalkDepth] = effect->link.next;
            if (effect->payload.flags & 4) {
                effect->payload.flags &= ~4;
            } else if (effect->payload.applyCallback != -1) {
                u8 enabled = 1;

                if ((effect->payload.flags & 2) && gCutsceneState[0] == 1) {
                    enabled = 0;
                }
                if ((effect->payload.flags & 8) && (wipe_is_open(0) == 0 || fade_get_opacity(0) != 0)) {
                    enabled = 0;
                }
                if (enabled) {
                    gColourFramebufferCallbacks[effect->payload.applyCallback](effect, pixels);
                }
            }
            effect = (ColourFramebufferEffect *)gEffectWalkNext[gEffectWalkDepth];
        }
        gEffectWalkDepth--;
    }
}

void *memcpy(void *, const void *, u32);

ColourFramebufferEffect *colour_framebuffer_create(void *descriptor, s32 payloadSize, u8 eventKey, s32 group) {
    ColourFramebufferEffect *effect;

    effect = effect_create(0x34, group, payloadSize + sizeof(ColourFramebufferEffect), 1, eventKey, 1);
    if (effect == 0) {
        return 0;
    }
    memcpy(&effect->payload, descriptor, sizeof(effect->payload));
    return effect;
}
typedef s32 (*ColourFramebufferCallback)(void *);

void colour_framebuffer_update(ColourFramebufferEffect *effect) {
    ColourFramebufferEffect *current = effect;
    u8 finished = 0;

    if (current->payload.flags & 1) {
        current->payload.timer -= gFrameTicks;
        if (current->payload.timer < 0) {
            finished = 1;
        }
    }
    if (finished == 0) {
        s8 callback = current->payload.updateCallback;
        if (callback != -1) {
            if (gColourFramebufferUpdateCallbacks[callback](effect) == 0) {
                finished = 1;
            }
        }
    }
    if (finished) {
        effect_destroy(effect);
    }
}

void colour_framebuffer_event(ColourFramebufferEffect *effect, s32 event, u8 code) {
    void (*callback)(void *, s32, u8);

    callback = gColourFramebufferEventCallbacks[effect->payload.eventCallback];
    if (callback != 0) {
        callback(effect, event, code);
    }
}

s32 colour_framebuffer_read_tuning(u8 *effect) {
    f32 *values;
    s32 value;
    s32 selector;

    selector = 0;
    values = (f32 *)((ColourFramebufferEffect *)effect + 1);
    value = tuning_value_get(selector++, "pos s", -0x7D0, 0x7D0, 0,
                             "../Effects/ColourFrameBuffer/colourframebuffer.c", 0x1C4);
    values[0] = (f32)value * 0.001f;
    value = tuning_value_get(selector++, "pos t", -0x7D0, 0x7D0, 0,
                             "../Effects/ColourFrameBuffer/colourframebuffer.c", 0x1C9);
    values[1] = (f32)value * 0.001f;
    value = tuning_value_get(selector++, "size s", 0, 0x7D0, 0x1F4,
                             "../Effects/ColourFrameBuffer/colourframebuffer.c", 0x1CE);
    values[2] = (f32)value * 0.001f;
    value = tuning_value_get(selector++, "size t", 0, 0x7D0, 0x1F4,
                             "../Effects/ColourFrameBuffer/colourframebuffer.c", 0x1D3);
    values[3] = (f32)value * 0.001f;
    *(s32 *)(values + 4) = tuning_value_get(selector, "pixelation", 0, 0x10000, 0x10000,
                             "../Effects/ColourFrameBuffer/colourframebuffer.c", 0x1D9);
    return 1;
}
typedef struct {
    s32 value;
} ColourFramebufferType;

/* The one-entry effect type list that color_framebuffer_send_event copies and passes to effect_send_event.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const ColourFramebufferType gColourFramebufferType = { 52 };

void effect_send_event(ColourFramebufferType *, s32, s32, u8);

void color_framebuffer_send_event(s32 event, u8 code) {
    ColourFramebufferType type;

    type = gColourFramebufferType;
    effect_send_event(&type, 1, event, code);
}

/*
 * This unit's complete .data section, 0x8008B0D0-0x8008B0F0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 colour_framebuffer_read_tuning(u8 *);
s32 actor_mosaic_project(void *);
void actor_mosaic_apply(void *, s32);
void sight_warp_apply(void *, void *);
void colour_framebuffer_grayscale_from_green(s32, s32);
void sight_framebuffer_event(void *, EffectEvent *, u8);
void actor_mosaic_event(void *, void *, u8);

s32 (*gColourFramebufferUpdateCallbacks[])(void *) = {
    (ColourFramebufferCallback)colour_framebuffer_read_tuning,
    actor_mosaic_project,
};
void (*gColourFramebufferCallbacks[])(ColourFramebufferEffect *, s32) = {
    (void (*)(ColourFramebufferEffect *, s32))actor_mosaic_apply,
    (void (*)(ColourFramebufferEffect *, s32))sight_warp_apply,
    (void (*)(ColourFramebufferEffect *, s32))colour_framebuffer_grayscale_from_green,
};
void (*gColourFramebufferEventCallbacks[])(void *, s32, u8) = {
    NULL,
    (void (*)(void *, s32, u8))sight_framebuffer_event,
    (void (*)(void *, s32, u8))actor_mosaic_event,
};
