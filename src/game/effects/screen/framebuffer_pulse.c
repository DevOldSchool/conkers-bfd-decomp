#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/screen/framebuffer_pulse.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_composite_emitter_timed_groups.md
 */

typedef struct FramebufferPulseEffect {
    u8 unk_0[0x10];
    s32 timer;
    u8 drawCallback;            // row of gFramebufferPulseDrawCallbacks
    u8 red;
    u8 green;
    u8 blue;
    u8 rising;
    u8 eventCallback;
    u8 view;
} FramebufferPulseEffect;

FramebufferPulseEffect *framebuffer_pulse_create(s32 drawCallback, s32 lifetime, s32 red, s32 green,
                                s32 blue, s32 view, u8 eventCallback, s32 payloadSize) {
    FramebufferPulseEffect *effect;

    effect = effect_create(0x5A, 0, payloadSize + 0x20, 0, 0xFF, 1);
    if (effect == 0) {
        return 0;
    }
    effect->drawCallback = drawCallback;
    effect->timer = lifetime;
    effect->red = (s8)red;
    effect->green = (s8)green;
    effect->blue = blue;
    effect->eventCallback = eventCallback;
    effect->rising = 0;
    effect->view = (s8)view;
    return effect;
}
void sound_set_filter(s32, void *);

void framebuffer_pulse_update(FramebufferPulseEffect *effect) {
    s32 remaining;
    s32 step;
    s32 red;

    remaining = effect->timer;
    if (remaining != 0) {
        remaining -= gFrameTicks;
        if (remaining <= 0) {
            effect_destroy(effect);
            return;
        }
        effect->timer = remaining;
    }
    if (effect->eventCallback == 0) {
        sound_set_filter(2, effect);
    }
    red = effect->red;
    step = gFrameTicks << 1;
    if (effect->rising == 0) {
        red -= step;
        if (red < 0x90) {
            red = 0x90;
            effect->rising = 1;
        }
    } else {
        red += step;
        if (red >= 0x100) {
            red = 0xFF;
            effect->rising = 0;
        }
    }
    effect->red = (u8)red;
}
typedef void (*FramebufferPulseDrawCallback)(s32 arg0, void *arg1, s16 arg2, s32 arg3);

void framebuffer_pulse_draw(s32 gdl, FramebufferPulseEffect *effect, s16 player, s32 context) {
    gFramebufferPulseDrawCallbacks[effect->drawCallback](gdl, effect, player, context);
}

typedef struct FramebufferPulseCommand {
    u32 w0;
    u32 w1;
} FramebufferPulseCommand;

FramebufferPulseCommand *view_set_scissor(FramebufferPulseCommand *, s16, s32, s32, s32, s32);
FramebufferPulseCommand *render_set_other_mode(FramebufferPulseCommand *, s32, s32, u8 *);

void framebuffer_pulse_draw_tiles(FramebufferPulseCommand *gdl, FramebufferPulseEffect *effect, s32 player) {
    s32 y;
    s32 pass;
    s32 left;
    s32 columns;
    s32 rows;
    s32 width;
    s32 height;
    u8 sync;

    { FramebufferPulseCommand *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
    { FramebufferPulseCommand *command = gdl++; command->w0 = 0xFC119623; command->w1 = 0xFF2FFFFF; }
    { FramebufferPulseCommand *command = gdl++; command->w0 = _SHIFTL(0xFA, 24, 8) | _SHIFTL(1, 8, 8) | _SHIFTL(0, 0, 8); command->w1 = _SHIFTL((u8)effect->red, 24, 8) | _SHIFTL((u8)effect->green, 16, 8) | _SHIFTL((u8)effect->blue, 8, 8) | _SHIFTL(0xFF, 0, 8); }
    view_set_scissor(gdl, player, 0, 0, 0, 3);
    sync = 0;
    gdl = render_set_other_mode(gdl, 0xC00, 0x0F0A4004, &sync);
    width = gViews[(u8)effect->view].width;
    height = gViews[(u8)effect->view].height;
    for (pass = 0; pass < 2; pass++) {
        if (pass == 0) {
            left = gViews[(u8)effect->view].left;
            rows = 8;
            columns = (width > 256) ? 256 : width;
        } else {
            if (width <= 256) {
                break;
            }
            columns = width - 256;
            rows = 0x36;
            left = gViews[(u8)effect->view].left + 256.0f;
        }
        y = gViews[(u8)effect->view].top;
        while (y < gViews[(u8)effect->view].top + height) {
            if (gViews[(u8)effect->view].top + height < y + rows) {
                rows = gViews[(u8)effect->view].top + height - y;
            }
            { FramebufferPulseCommand *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
            { FramebufferPulseCommand *command = gdl++; command->w0 = _SHIFTL(0xFD, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(gScreenWidth - 1, 0, 12); command->w1 = (u32)gFrameBuffers[gFrameBufferIndex]; }
            { FramebufferPulseCommand *command = gdl++; command->w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(((columns * 2) + 7) >> 3, 9, 9) | _SHIFTL(0, 0, 9); command->w1 = _SHIFTL(7, 24, 3) | _SHIFTL(0, 20, 4) | _SHIFTL(2, 18, 2) | _SHIFTL(0, 14, 4) | _SHIFTL(0, 10, 4) | _SHIFTL(2, 8, 2) | _SHIFTL(0, 4, 4) | _SHIFTL(0, 0, 4); }
            { FramebufferPulseCommand *command = gdl++; command->w0 = _SHIFTL(0xF4, 24, 8) | _SHIFTL(left << 2, 12, 12) | _SHIFTL(y << 2, 0, 12); command->w1 = _SHIFTL(7, 24, 3) | _SHIFTL((left + columns - 1) << 2, 12, 12) | _SHIFTL(((y + rows) - 1) << 2, 0, 12); }
            { FramebufferPulseCommand *command = gdl++; command->w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(((columns * 2) + 7) >> 3, 9, 9) | _SHIFTL(0, 0, 9); command->w1 = _SHIFTL(0, 24, 3) | _SHIFTL(0, 20, 4) | _SHIFTL(2, 18, 2) | _SHIFTL(0, 14, 4) | _SHIFTL(0, 10, 4) | _SHIFTL(2, 8, 2) | _SHIFTL(0, 4, 4) | _SHIFTL(0, 0, 4); }
            { FramebufferPulseCommand *command = gdl++; command->w0 = _SHIFTL(0xF2, 24, 8) | _SHIFTL(0, 12, 12) | _SHIFTL(0, 0, 12); command->w1 = _SHIFTL(0, 24, 3) | _SHIFTL(columns << 2, 12, 12) | _SHIFTL(rows << 2, 0, 12); }
            { FramebufferPulseCommand *command = gdl++; command->w0 = _SHIFTL(0xE4, 24, 8) | _SHIFTL((left + columns) << 2, 12, 12) | _SHIFTL((y + rows) << 2, 0, 12); command->w1 = _SHIFTL(0, 24, 3) | _SHIFTL(left << 2, 12, 12) | _SHIFTL(y << 2, 0, 12); }
            { FramebufferPulseCommand *command = gdl++; command->w0 = _SHIFTL(0xE1, 24, 8); command->w1 = _SHIFTL(0, 16, 16) | _SHIFTL(0, 0, 16); }
            { FramebufferPulseCommand *command = gdl++; command->w0 = _SHIFTL(0xF1, 24, 8); command->w1 = _SHIFTL(1 << 10, 16, 16) | _SHIFTL(1 << 10, 0, 16); }
            y += rows;
        }
    }
    { FramebufferPulseCommand *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
    render_set_other_mode(gdl, 0x2C00, 0x0F0A4004, &sync);
}

void framebuffer_pulse_event(FramebufferPulseEffect *effect, s32 event, u8 code) {
    void (*callback)(void *, s32, u8);

    callback = gFramebufferPulseEventCallbacks[effect->eventCallback];
    if (callback != 0) {
        callback(effect, event, code);
    }
}
extern void effect_send_event(s32 *arg0, s32 arg1, s32 arg2, u8 arg3);
typedef struct {
    s32 value;
} FramebufferPulseType;

/* One effect kind: framebuffer_pulse_send_event copies it to a local and passes that as a list of length 1 to effect_send_event.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const FramebufferPulseType gFramebufferPulseType = { 90 };

void framebuffer_pulse_send_event(s32 event, u8 code) {
    FramebufferPulseType type;

    type = gFramebufferPulseType;
    effect_send_event(&type.value, 1, event, code);
}

/*
 * This unit's complete .data section, 0x8008F900-0x8008F90C plus end-of-object
 * padding to 0x8008F910: the command callback table indexed by the byte at 0x14
 * and the message callback table indexed by the byte at 0x19.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*gFramebufferPulseDrawCallbacks[])(s32 arg0, void *arg1, s16 arg2,
      s32 arg3) = { (FramebufferPulseDrawCallback)framebuffer_pulse_draw_tiles };
void (*gFramebufferPulseEventCallbacks[])(void *, s32, u8) = {
    NULL,
    (void (*)(void *, s32, u8))sight_pulse_event,
};
