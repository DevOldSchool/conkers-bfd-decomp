#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_FD1D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_text_view_descriptor_groups.md
 */

u8 *caption_find_line_end(u8 *arg0) {
    while (*arg0 != 0xBD && *arg0 != 0) {
        arg0++;
    }
    return arg0;
}
u8 *caption_find_end(u8 *arg0) {
    if (*arg0 != 0) {
        do {
            arg0 += 1;
        } while (*arg0 != 0);
    }
    return arg0;
}
s32 caption_get_line_length(s32 arg0, s32 *arg1) {
    s32 temp_v0;

    temp_v0 = (s32)caption_find_line_end((u8 *)arg0);
    *arg1 = temp_v0;
    return temp_v0 - arg0;
}
s32 caption_get_longest_line(u8 *arg0) {
    s32 max;
    u8 *end;
    s32 next;

    max = 0;
    end = caption_find_end(arg0);
    while (arg0 < end) {
        s32 value = caption_get_line_length((s32)arg0, &next);

        if (max < value) {
            max = value;
        }
        arg0 = (u8 *)(next + 1);
    }
    return max;
}
void *memcpy(void *, const void *, u32);


typedef struct GameFD1D0State {
    u8 pad0[0xE];
    s16 field_0E;
    u8 pad10[0x18];
    GameFD1D0TextCursor text;
} GameFD1D0State;

void caption_copy_line(GameFD1D0State *arg0) {
    GameFD1D0TextCursor *text = &arg0->text;

    memcpy(text->buffers[text->page], (void *)text->field_C, text->width);
    text->buffers[text->page][text->width] = 0;
}
void caption_copy_line(GameFD1D0State *);

void caption_show_next_line(GameFD1D0State *arg0) {
    GameFD1D0TextCursor *text;

    text = &arg0->text;
    if (*text->cursor != 0) {
        text->field_C = (s32)(text->cursor + 1);
        text->width = caption_get_line_length(text->field_C, (s32 *)&text->cursor);
        text->page ^= 1;
        caption_copy_line(arg0);
        text->flags |= 1;
    }
}
s32 caption_get_longest_line(u8 *);
struct GameFD1D0Object;

typedef struct {
    u8 field_0;
    u8 pad_1[3];
    u8 *field_4;
    u8 field_8;
    u8 pad_9[3];
    u8 *field_C;
    s32 field_10;
    u8 field_14;
    u8 field_15;
    u8 pad_16[2];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s8 field_24;
    u8 field_25;
    u8 pad_26[2];
} GameFD1D0Packet;

struct GameFD1D0Object *caption_create(u8 arg0, u8 *arg1, s16 initialTimer, s32 arg3,
                                      s8 arg4, u8 arg5, u8 arg6, s32 group) {
    GameFD1D0Packet packet;
    GameFD1D0State *obj;
    s32 len1;
    GameFD1D0TextCursor *text;

    packet.field_25 = arg5;
    packet.field_24 = arg4;
    packet.field_15 = 0;
    packet.field_8 = 1;
    packet.field_4 = arg1;
    packet.field_C = arg1;
    packet.field_0 = arg0;
    packet.field_14 = caption_get_line_length((s32)arg1, &packet.field_10);
    packet.field_18 = 0;
    packet.field_1C = 0;
    packet.field_20 = 0;
    len1 = caption_get_longest_line(arg1) + 1;
    obj = timer_callback_object_create(initialTimer, -1, -1, 5, 3, 0x47, arg3 + 0x28 + len1 * 2, arg6, group);
    if (obj != NULL) {
        text = &obj->text;
        memcpy(text, &packet, 0x28);
        *(u8 **)(((u8 *)text) + 0x20) = ((u8 *)text) + 0x28;
        *(u8 **)(((u8 *)text) + 0x18) = *(u8 **)(((u8 *)text) + 0x20) + arg3;
        *(u8 **)(((u8 *)text) + 0x1C) = *(u8 **)(((u8 *)text) + 0x18) + len1;
        **(u8 **)(((u8 *)text) + 0x18) = 0;
        **(u8 **)(((u8 *)text) + 0x1C) = 0;
        caption_copy_line(obj);
    }
    return (struct GameFD1D0Object *)obj;
}
typedef s32 (*GameFD1D0EntryCallback)(GameFD1D0State *);

extern GameFD1D0EntryCallback gCaptionDrawCallbacks[];

s32 caption_draw(s32 arg0, GameFD1D0State *arg1, s32 arg2) {
    GameFD1D0TextCursor *text = &arg1->text;

    if ((text->handler != -1) && (gCaptionDrawCallbacks[text->handler](arg1) == 0)) {
        arg1->field_0E = -1;
        return arg0;
    }
    text->flags &= ~1;
    return arg0;
}

typedef void (*GameFD1D0Callback)(GameFD1D0State *);

void caption_show_next_line(GameFD1D0State *);
extern GameFD1D0Callback gCaptionEventCallbacks[];

void caption_event(GameFD1D0State *effect, u8 *payload, u8 eventId) {
    GameFD1D0Callback callback;

    if (eventId == 0x51) {
        if (*payload == effect->text.field_0) {
            caption_show_next_line(effect);
        }
    } else {
        callback = gCaptionEventCallbacks[effect->text.mode];
        if (callback != 0) {
            callback(effect);
        }
    }
}

typedef struct GameFD1D0Object {
    u8 pad0[0x48];
    void *field_48;
} GameFD1D0Object;

typedef struct GameFD1D0ByteSlot {
    u8 pad0[8];
    u8 value;
} GameFD1D0ByteSlot;

typedef struct GameFD1D0SmallByteSlot {
    u8 pad0[4];
    u8 value;
    u8 pad5[4];
} GameFD1D0SmallByteSlot;

GameFD1D0Object *caption_create(u8, u8 *, s16, s32, s8, u8, u8, s32);

void caption_create_subtitle(u8 arg0, u8 *arg1, s16 initialTimer, u8 arg3, s32 group) {
    GameFD1D0Object *object;
    GameFD1D0ByteSlot slot;

    slot.value = 0;
    object = caption_create(arg0, arg1, initialTimer, 8, 0, 0, arg3, group);
    if (object != 0) {
        memcpy(object->field_48, &slot.value, 1);
    }
}

s32 caption_draw_subtitle(GameFD1D0State *arg0) {
    GameFD1D0TextCursor *text = &arg0->text;
    s8 *state = text->state;
    u8 alpha;
    u8 fade;

    if (text->flags & 1) {
        *state = 8;
    }
    if (*state > 0) {
        fade = *state * 31;
        alpha = 0xFF - fade;
        *state -= gFrameTicks;
    } else {
        alpha = 0xFF;
        fade = 0;
    }
    if (alpha) {
        hud_set_primary_rgba(0xCE, 0xC4, 0x61, alpha);
        hud_queue_layout_at(0x92, 0xBE, 0x81, text->buffers[text->page]);
    }
    if (fade) {
        hud_set_primary_rgba(0xCE, 0xC4, 0x61, fade);
        hud_queue_layout_at(0x92, 0xBE, 0x81, text->buffers[text->page ^ 1]);
    }
    return 1;
}
typedef struct {
    f32 value;
    s16 width;
    u8 pad6[2];
} GameFD1D0ValuePacket;

void caption_create_typed(u8 arg0, u8 *arg1, s16 initialTimer, u8 arg3, s32 group) {
    GameFD1D0Object *object;
    GameFD1D0ValuePacket packet;

    packet.width = 0;
    packet.value = 0.0f;
    object = caption_create(arg0, arg1, initialTimer, 8, 1, 0, arg3, group);
    if (object != 0) {
        memcpy(object->field_48, &packet, sizeof(packet));
    }
}

s32 caption_draw_typed(GameFD1D0State *arg0) {
    GameFD1D0TextCursor *view;
    GameFD1D0ValuePacket *state;
    u8 text[0x50];
    u8 prompt[] = "C:> ";

    view = &arg0->text;
    state = view->state;
    if (view->flags & 1) {
        state->width = 0;
        state->value = 0.0f;
    }
    if (state->value < view->width) {
        state->value += 0.437f * gFrameTimeStep;
        while (state->value > 1.0f) {
            state->width++;
            if (view->width < state->width) {
                state->width = view->width;
            }
            state->value -= 1.0f;
        }
    }
    memcpy(text, prompt, 4);
    memcpy(text + 4, view->buffers[view->page], state->width);
    text[4 + state->width] = 0x20;
    text[5 + state->width] = 0xBB;
    text[6 + state->width] = 0;
    hud_set_primary_rgba(0, 0xFF, 0, 0x96);
    hud_queue_layout_at(0xF, 0xBE, 0x80, text);
    return 1;
}
void caption_create_white(u8 arg0, u8 *arg1, s16 initialTimer, u8 arg3, s32 group) {
    GameFD1D0SmallByteSlot slot;
    GameFD1D0Object *object;

    slot.value = 0;
    object = caption_create(arg0, arg1, initialTimer, 8, 2, 0, arg3, group);
    if (object != 0) {
        memcpy(object->field_48, &slot.value, 1);
    }
}
s32 caption_draw_white(GameFD1D0State *arg0) {
    GameFD1D0TextCursor *text = &arg0->text;
    s8 *state = text->state;
    u8 alpha;
    u8 fade;

    if (text->flags & 1) {
        *state = 20;
    }
    if (*state > 0) {
        fade = *state * 12;
        alpha = 0xFF - fade;
        *state -= gFrameTicks;
    } else {
        alpha = 0xFF;
        fade = 0;
    }
    if (alpha) {
        hud_set_primary_rgba(0xFF, 0xFF, 0xFF, alpha);
        hud_queue_layout_at(0x14, 0x14, 0x80, text->buffers[text->page]);
    }
    if (fade) {
        hud_set_primary_rgba(0xFF, 0xFF, 0xFF, fade);
        hud_queue_layout_at(0x14, 0x14, 0x80, text->buffers[text->page ^ 1]);
    }
    return 1;
}

/*
 * This unit's complete .data section, 0x800888A0-0x800888B8 plus end-of-object padding to 0x800888C0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 caption_draw_subtitle(GameFD1D0State *);
s32 caption_draw_white(GameFD1D0State *);

GameFD1D0EntryCallback gCaptionDrawCallbacks[] = {
    caption_draw_subtitle,
    caption_draw_typed,
    caption_draw_white,
    (GameFD1D0EntryCallback)caption_draw_money,
};
GameFD1D0Callback gCaptionEventCallbacks[] = { NULL, (GameFD1D0Callback)caption_follow_owner_event };
