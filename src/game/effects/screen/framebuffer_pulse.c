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

    gDPPipeSync(gdl++);
    gDPSetCombineMode(gdl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetPrimColor(gdl++, 1, 0, (u8)effect->red, (u8)effect->green, (u8)effect->blue, 0xFF);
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
            gDPPipeSync(gdl++);
            gDPSetTextureImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, gScreenWidth, gFrameBuffers[gFrameBufferIndex]);
            gDPSetTile(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, (columns * 2 + 7) >> 3, 0, G_TX_LOADTILE, 0,
                       G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
            gDPLoadTile(gdl++, G_TX_LOADTILE, left << 2, y << 2, (left + columns - 1) << 2, (y + rows - 1) << 2);
            gDPSetTile(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, (columns * 2 + 7) >> 3, 0, G_TX_RENDERTILE, 0,
                       G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
            gDPSetTileSize(gdl++, G_TX_RENDERTILE, 0, 0, columns << 2, rows << 2);
            gSPTextureRectangle(gdl++, left << 2, y << 2, (left + columns) << 2, (y + rows) << 2,
                                G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
            y += rows;
        }
    }
    gDPPipeSync(gdl++);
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
