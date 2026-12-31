#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/ui/captions.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_text_view_descriptor_groups.md
 */

u8 *caption_find_line_end(u8 *cursor) {
    while (*cursor != 0xBD && *cursor != 0) {
        cursor++;
    }
    return cursor;
}
u8 *caption_find_end(u8 *cursor) {
    if (*cursor != 0) {
        do {
            cursor += 1;
        } while (*cursor != 0);
    }
    return cursor;
}
s32 caption_get_line_length(s32 lineStart, s32 *endOut) {
    s32 lineEnd;

    lineEnd = (s32)caption_find_line_end((u8 *)lineStart);
    *endOut = lineEnd;
    return lineEnd - lineStart;
}
s32 caption_get_longest_line(u8 *lineStart) {
    s32 longest;
    u8 *textEnd;
    s32 lineEnd;

    longest = 0;
    textEnd = caption_find_end(lineStart);
    while (lineStart < textEnd) {
        s32 lineLength = caption_get_line_length((s32)lineStart, &lineEnd);

        if (longest < lineLength) {
            longest = lineLength;
        }
        lineStart = (u8 *)(lineEnd + 1);
    }
    return longest;
}
void *memcpy(void *, const void *, u32);


typedef struct CaptionEffect {
    u8 unk_0[0xE];
    s16 timer;
    u8 pad10[0x18];
    CaptionTextCursor text;
} CaptionEffect;

void caption_copy_line(CaptionEffect *caption) {
    CaptionTextCursor *text = &caption->text;

    memcpy(text->buffers[text->page], (void *)text->lineStart, text->lineLength);
    text->buffers[text->page][text->lineLength] = 0;
}
void caption_copy_line(CaptionEffect *);

void caption_show_next_line(CaptionEffect *caption) {
    CaptionTextCursor *text;

    text = &caption->text;
    if (*text->cursor != 0) {
        text->lineStart = (s32)(text->cursor + 1);
        text->lineLength = caption_get_line_length(text->lineStart, (s32 *)&text->cursor);
        text->page ^= 1;
        caption_copy_line(caption);
        text->flags |= 1;
    }
}
s32 caption_get_longest_line(u8 *);
struct CaptionStyleView;

typedef struct {
    u8 captionId;
    u8 unk_1[3];
    u8 *initialText;
    u8 flags;
    u8 unk_9[3];
    u8 *lineStart;
    s32 cursor;
    u8 lineLength;
    u8 page;
    u8 unk_16[2];
    s32 firstBuffer;
    s32 secondBuffer;
    s32 state;
    s8 drawIndex;
    u8 eventIndex;
    u8 unk_26[2];
} CaptionInit;

struct CaptionStyleView *caption_create(u8 captionId, u8 *string, s16 initialTimer, s32 stateSize,
                                        s8 drawIndex, u8 eventIndex, u8 eventKey, s32 group) {
    CaptionInit packet;
    CaptionEffect *caption;
    s32 bufferSize;
    CaptionTextCursor *text;

    packet.eventIndex = eventIndex;
    packet.drawIndex = drawIndex;
    packet.page = 0;
    packet.flags = 1;
    packet.initialText = string;
    packet.lineStart = string;
    packet.captionId = captionId;
    packet.lineLength = caption_get_line_length((s32)string, &packet.cursor);
    packet.firstBuffer = 0;
    packet.secondBuffer = 0;
    packet.state = 0;
    bufferSize = caption_get_longest_line(string) + 1;
    caption = timer_callback_object_create(initialTimer, -1, -1, 5, 3, 0x47,
                                           stateSize + 0x28 + bufferSize * 2, eventKey, group);
    if (caption != NULL) {
        text = &caption->text;
        memcpy(text, &packet, 0x28);
        *(u8 **)(((u8 *)text) + 0x20) = ((u8 *)text) + 0x28;
        *(u8 **)(((u8 *)text) + 0x18) = *(u8 **)(((u8 *)text) + 0x20) + stateSize;
        *(u8 **)(((u8 *)text) + 0x1C) = *(u8 **)(((u8 *)text) + 0x18) + bufferSize;
        **(u8 **)(((u8 *)text) + 0x18) = 0;
        **(u8 **)(((u8 *)text) + 0x1C) = 0;
        caption_copy_line(caption);
    }
    return (struct CaptionStyleView *)caption;
}
typedef s32 (*CaptionDrawCallback)(CaptionEffect *);

extern CaptionDrawCallback gCaptionDrawCallbacks[];

s32 caption_draw(s32 displayList, CaptionEffect *caption, s32 view) {
    CaptionTextCursor *text = &caption->text;

    if ((text->drawIndex != -1) && (gCaptionDrawCallbacks[text->drawIndex](caption) == 0)) {
        caption->timer = -1;
        return displayList;
    }
    text->flags &= ~1;
    return displayList;
}

typedef void (*CaptionEventCallback)(CaptionEffect *);

void caption_show_next_line(CaptionEffect *);
extern CaptionEventCallback gCaptionEventCallbacks[];

void caption_event(CaptionEffect *effect, u8 *payload, u8 eventId) {
    CaptionEventCallback callback;

    if (eventId == 0x51) {
        if (*payload == effect->text.captionId) {
            caption_show_next_line(effect);
        }
    } else {
        callback = gCaptionEventCallbacks[effect->text.eventIndex];
        if (callback != 0) {
            callback(effect);
        }
    }
}

typedef struct CaptionStyleView {
    u8 unk_0[0x48];
    void *state;
} CaptionStyleView;

typedef struct SubtitleFadeInit {
    u8 unk_0[8];
    u8 fadeTicks;
} SubtitleFadeInit;

typedef struct WhiteCaptionFadeInit {
    u8 unk_0[4];
    u8 fadeTicks;
    u8 unk_5[4];
} WhiteCaptionFadeInit;

CaptionStyleView *caption_create(u8, u8 *, s16, s32, s8, u8, u8, s32);

void caption_create_subtitle(u8 captionId, u8 *string, s16 initialTimer, u8 eventKey, s32 group) {
    CaptionStyleView *object;
    SubtitleFadeInit slot;

    slot.fadeTicks = 0;
    object = caption_create(captionId, string, initialTimer, 8, 0, 0, eventKey, group);
    if (object != 0) {
        memcpy(object->state, &slot.fadeTicks, 1);
    }
}

s32 caption_draw_subtitle(CaptionEffect *caption) {
    CaptionTextCursor *text = &caption->text;
    s8 *fadeTicks = text->state;
    u8 alpha;
    u8 fade;

    if (text->flags & 1) {
        *fadeTicks = 8;
    }
    if (*fadeTicks > 0) {
        fade = *fadeTicks * 31;
        alpha = 0xFF - fade;
        *fadeTicks -= gFrameTicks;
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
    f32 fraction;
    s16 visibleLength;
    u8 unk_6[2];
} TypedCaptionState;

void caption_create_typed(u8 captionId, u8 *string, s16 initialTimer, u8 eventKey, s32 group) {
    CaptionStyleView *object;
    TypedCaptionState packet;

    packet.visibleLength = 0;
    packet.fraction = 0.0f;
    object = caption_create(captionId, string, initialTimer, 8, 1, 0, eventKey, group);
    if (object != 0) {
        memcpy(object->state, &packet, sizeof(packet));
    }
}

s32 caption_draw_typed(CaptionEffect *caption) {
    CaptionTextCursor *cursor;
    TypedCaptionState *state;
    u8 text[0x50];
    u8 prompt[] = "C:> ";

    cursor = &caption->text;
    state = cursor->state;
    if (cursor->flags & 1) {
        state->visibleLength = 0;
        state->fraction = 0.0f;
    }
    if (state->fraction < cursor->lineLength) {
        state->fraction += 0.437f * gFrameTimeStep;
        while (state->fraction > 1.0f) {
            state->visibleLength++;
            if (cursor->lineLength < state->visibleLength) {
                state->visibleLength = cursor->lineLength;
            }
            state->fraction -= 1.0f;
        }
    }
    memcpy(text, prompt, 4);
    memcpy(text + 4, cursor->buffers[cursor->page], state->visibleLength);
    text[4 + state->visibleLength] = 0x20;
    text[5 + state->visibleLength] = 0xBB;
    text[6 + state->visibleLength] = 0;
    hud_set_primary_rgba(0, 0xFF, 0, 0x96);
    hud_queue_layout_at(0xF, 0xBE, 0x80, text);
    return 1;
}
void caption_create_white(u8 captionId, u8 *string, s16 initialTimer, u8 eventKey, s32 group) {
    WhiteCaptionFadeInit slot;
    CaptionStyleView *object;

    slot.fadeTicks = 0;
    object = caption_create(captionId, string, initialTimer, 8, 2, 0, eventKey, group);
    if (object != 0) {
        memcpy(object->state, &slot.fadeTicks, 1);
    }
}
s32 caption_draw_white(CaptionEffect *caption) {
    CaptionTextCursor *text = &caption->text;
    s8 *fadeTicks = text->state;
    u8 alpha;
    u8 fade;

    if (text->flags & 1) {
        *fadeTicks = 20;
    }
    if (*fadeTicks > 0) {
        fade = *fadeTicks * 12;
        alpha = 0xFF - fade;
        *fadeTicks -= gFrameTicks;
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
s32 caption_draw_subtitle(CaptionEffect *);
s32 caption_draw_white(CaptionEffect *);

CaptionDrawCallback gCaptionDrawCallbacks[] = {
    caption_draw_subtitle,
    caption_draw_typed,
    caption_draw_white,
    (CaptionDrawCallback)caption_draw_money,
};
CaptionEventCallback gCaptionEventCallbacks[] = { NULL, (CaptionEventCallback)caption_follow_owner_event };
