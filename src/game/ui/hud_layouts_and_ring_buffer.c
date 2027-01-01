#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/ui/hud_layouts_and_ring_buffer.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 * HUD layout naming evidence: docs/evidence/assets/naming/hud_layout_semantics.md
 */

typedef u8 *HudLayoutArgs;
#define HUD_VA_START(ap, last) ((ap) = (u8 *)&(last) + sizeof(last))
#define HUD_VA_ARG(ap, type) \
    (*(((type *)((ap) = (u8 *)((((s32)(ap) + 3) & ~3) + sizeof(type)))) - 1))
#define HUD_VA_END(ap) ((void)0)

typedef union Game70200Command {
    struct { u32 w0; u32 w1; } words;
    u64 alignment;
} Game70200Command;

Gfx *hud_draw_queued_layouts(Gfx *dl);
void *memcpy(void *, const void *, u32);

void hud_init_layouts(void) {
    gHudLayoutHead = 0;
    hud_draw_queued_layouts(0);
}
void hud_parse_and_queue_layout();

/* hud_set_layout_flags: set raw flags for subsequently queued layout nodes. */
void hud_set_layout_flags(u8 flagsRaw) {
    gHudLayoutFlags = flagsRaw;
}
/* hud_queue_layout_at: set position/flags and pass sixteen argument words to the parser. */
void hud_queue_layout_at(s32 x, s32 y, u8 flagsRaw, u8 *format, ...) {
    HudLayoutArgs args;
    s32 argumentWords[16];
    s32 argumentIndex;

    gHudLayoutFlags = flagsRaw;
    gHudLayoutX = x;
    gHudLayoutY = y;
    HUD_VA_START(args, format);
    for (argumentIndex = 0; argumentIndex < 16; argumentIndex++) {
        argumentWords[argumentIndex] = HUD_VA_ARG(args, s32);
    }
    HUD_VA_END(args);
    hud_parse_and_queue_layout(format, argumentWords);
}

/* hud_queue_layout_at_current_position: pass sixteen argument words to the parser. */
void hud_queue_layout_at_current_position(u8 *format, ...) {
    HudLayoutArgs args;
    s32 argumentWords[16];
    s32 argumentIndex;

    HUD_VA_START(args, format);
    for (argumentIndex = 0; argumentIndex < 16; argumentIndex++) {
        argumentWords[argumentIndex] = HUD_VA_ARG(args, s32);
    }
    HUD_VA_END(args);
    hud_parse_and_queue_layout(format, argumentWords);
}

typedef struct HudLayoutAnchor {
    u8 unk_0[0x14];
    f32 x;
    f32 y;
    f32 z;
} HudLayoutAnchor;

/* 0x5C-byte queued layout node; unk_12..unk_14 remain unresolved. */
typedef struct HudLayoutNode {
    HudLayoutAnchor *attachedObject;
    f32 scale;
    s16 x;
    s16 yOrVerticalOffset;
    u8 flagsRaw;
    u8 kindSelector;
    u8 primaryRed;
    u8 primaryGreen;
    u8 primaryBlue;
    u8 primaryAlpha;
    u8 unk_12;
    u8 unk_13;
    u8 unk_14;
    /* 0x15 */ u8 measureWidth;  // nonzero also measures text without centering
    u8 unk_16[2];
    struct HudLayoutNode *next;
    u8 text[0x40];
} HudLayoutNode;

void *memory_alloc(s32, s32, s32, s32);
s32 sprintf(u8 *, const u8 *, ...);
/* Eight-byte HUD selector metadata at gHudImageSelectors; scaleByte is divided by 128. */
typedef struct HudImageSelector {
    u8 tileColumns;
    u8 tileRows;
    u8 scaleByte;
    u8 flagsRaw;
    s32 flatAssetIndex;
} HudImageSelector;

/*
 * This unit's .data from 0x800859E0: the 92 HUD selector records hud_draw_queued_layouts indexes
 * by kindSelector - 1, the conversion buffer of hud_parse_and_queue_layout whose first four bytes
 * "%s%s" prefix the copied conversion for floats, and (in hud_draw_queued_layouts) the frame counter.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
HudImageSelector gHudImageSelectors[] = {
    { 1, 1, 0x80, 0, 0x894 }, { 1, 1, 0x80, 0, 0x895 }, { 1, 1, 0x80, 0, 0x896 },
    { 1, 1, 0x80, 0, 0x897 }, { 1, 1, 0x80, 0, 0x87B }, { 1, 1, 0x80, 0, 0x876 },
    { 1, 1, 0x80, 0, 0x877 }, { 1, 1, 0x80, 0, 0x8A7 }, { 1, 1, 0x80, 0, 0x8A3 },
    { 1, 1, 0x80, 0, 0x8AC }, { 1, 1, 0x80, 0, 0x89B }, { 2, 1, 0x80, 0, 0x7D3 },
    { 2, 1, 0x80, 1, 0x7D5 }, { 2, 1, 0x80, 0, 0x7FC }, { 2, 1, 0x80, 1, 0x7FE },
    { 2, 1, 0x80, 0, 0x7CD }, { 1, 1, 0x80, 0, 0x7C4 }, { 1, 1, 0x80, 0, 0x7C5 },
    { 2, 1, 0x80, 0, 0x818 }, { 2, 1, 0x80, 0, 0x81A }, { 1, 1, 0x80, 0, 0x7ED },
    { 2, 1, 0x80, 0, 0x7F7 }, { 2, 1, 0x80, 1, 0x7F9 }, { 2, 1, 0x80, 0, 0x7D7 },
    { 2, 1, 0x80, 1, 0x7D9 }, { 1, 1, 0x80, 0, 0x7E7 }, { 2, 1, 0x80, 0, 0x812 },
    { 2, 1, 0x80, 1, 0x814 }, { 1, 1, 0x80, 0, 0x7F1 }, { 1, 1, 0x80, 1, 0x7F2 },
    { 1, 1, 0x80, 0, 0x82F }, { 1, 1, 0x80, 1, 0x830 }, { 2, 1, 0x80, 0, 0x80E },
    { 2, 1, 0x80, 1, 0x810 }, { 2, 1, 0x80, 0, 0x800 }, { 2, 1, 0x80, 1, 0x802 },
    { 2, 1, 0x80, 0, 0x804 }, { 2, 1, 0x80, 1, 0x806 }, { 2, 1, 0x80, 0, 0x81C },
    { 2, 1, 0x80, 1, 0x81E }, { 2, 1, 0x80, 0, 0x825 }, { 2, 1, 0x80, 1, 0x827 },
    { 2, 1, 0x80, 0, 0x7C0 }, { 2, 1, 0x80, 1, 0x7C2 }, { 2, 1, 0x80, 0, 0x7CF },
    { 2, 1, 0x80, 1, 0x7D1 }, { 2, 1, 0x80, 0, 0x7C6 }, { 2, 1, 0x80, 1, 0x7C8 },
    { 3, 1, 0x80, 0, 0x7EE }, { 2, 1, 0x80, 0, 0x810 }, { 2, 1, 0x80, 0, 0x7FE },
    { 1, 1, 0x80, 0, 0x87C }, { 1, 1, 0x80, 0, 0x88B }, { 1, 1, 0x80, 0, 0x88A },
    { 1, 1, 0x80, 0, 0x889 }, { 1, 1, 0x80, 0, 0x8AA }, { 1, 1, 0x80, 0, 0x89A },
    { 1, 1, 0x80, 0, 0x8A0 }, { 1, 1, 0x80, 2, 0x8B0 }, { 1, 1, 0x80, 2, 0x8B1 },
    { 1, 1, 0x80, 0, 0x8AE }, { 1, 1, 0x80, 0, 0x89D }, { 1, 1, 0x80, 0, 0x844 },
    { 1, 1, 0x80, 0, 0x842 }, { 1, 1, 0x80, 0, 0x865 }, { 3, 1, 0x80, 0, 0x83C },
    { 3, 1, 0x80, 0, 0x84E }, { 3, 1, 0x80, 0, 0x836 }, { 3, 1, 0x80, 0, 0x833 },
    { 3, 1, 0x80, 0, 0x845 }, { 3, 1, 0x80, 0, 0x84B }, { 3, 1, 0x80, 0, 0x848 },
    { 3, 1, 0x80, 0, 0x83F }, { 3, 1, 0x80, 0, 0x839 }, { 2, 1, 0x80, 0, 0x816 },
    { 2, 1, 0x80, 0, 0x863 }, { 2, 1, 0x80, 0, 0x851 }, { 3, 1, 0x80, 0, 0x858 },
    { 3, 1, 0x80, 0, 0x86F }, { 3, 1, 0x80, 0, 0x866 }, { 2, 1, 0x80, 0, 0x869 },
    { 2, 1, 0x80, 0, 0x872 }, { 2, 1, 0x80, 0, 0x86B }, { 3, 1, 0x80, 0, 0x860 },
    { 3, 1, 0x80, 0, 0x855 }, { 2, 1, 0x80, 0, 0x86D }, { 2, 1, 0x80, 0, 0x85B },
    { 2, 1, 0x80, 0, 0x853 }, { 2, 1, 0x55, 0, 0x863 }, { 2, 1, 0x55, 0, 0x851 },
    { 3, 1, 0x55, 0, 0x858 }, { 3, 1, 0x55, 0, 0x86F },
};
u8 gHudFloatFormat[] = "%s%s        ";
/* Record 25 of gHudImageSelectors and byte 4 of gHudFloatFormat, addressed by their own symbols. */
extern HudImageSelector gHudAnimatedSelector;
extern HudLayoutNode *gHudLayoutTail;

/* hud_parse_and_queue_layout: append text or 1-based HUD sprite-selector nodes. */
void hud_parse_and_queue_layout(u8 *format, s32 *argumentWords) {
    struct {
        HudLayoutNode *node;
        s32 pad;
        s32 finished;
        s32 pad2;
    } local;
    HudLayoutNode *node;
    u8 *out;
    s32 argumentIndex;
    s32 conversionIndex;
    u8 ch;
    u8 flags;
    u8 *conversion;

    argumentIndex = 0;
    conversion = &gHudConversionFormat;
    while (*format != 0) {
        local.node = memory_alloc(sizeof(HudLayoutNode), 1, 0, 1);
        if (local.node == 0) {
            return;
        }
        local.node->next = 0;
        local.finished = 0;
        if (gHudLayoutTail == 0) {
            gHudLayoutHead = (s32)local.node;
        } else {
            gHudLayoutTail->next = local.node;
        }
        out = local.node->text;
        local.node->kindSelector = 0;
        do {
            ch = *format;
            if (ch == '%') {
                format++;
                *conversion = '%';
                for (conversionIndex = 1; conversionIndex != 0; conversionIndex++, format++) {
                    u8 *destination = &(&gHudConversionFormat)[conversionIndex];

                    destination[0] = *format;
                    destination[1] = 0;
                    switch (destination[0]) {
                    case 'X':
                    case 'd':
                    case 'x':
                        sprintf(out, &gHudConversionFormat,
                                     argumentWords[argumentIndex++]);
                        while (*out != 0) {
                            out++;
                        }
                        conversionIndex = -1;
                        break;
                    case 'F':
                    case 'f': {
                        f32 *number = (f32 *)argumentWords[argumentIndex++];
                        f32 value = *number;

                        sprintf(out, gHudFloatFormat, "", "",
                                     (f64)value);
                        while (*out != 0) {
                            out++;
                        }
                        conversionIndex = -1;
                        break;
                    }
                    case 's':
                        sprintf(out, &gHudConversionFormat,
                                     argumentWords[argumentIndex++]);
                        while (*out != 0) {
                            out++;
                        }
                        conversionIndex = -1;
                        break;
                    case '%':
                        *out++ = *format;
                        *out = 0;
                        conversionIndex = -1;
                        break;
                    default:
                        break;
                    }
                }
            } else if (ch == '#') {
                local.node->kindSelector = argumentWords[argumentIndex++];
                format += 2;
            } else if (ch == '\n') {
                format++;
                local.finished = 1;
            } else if (ch == 0) {
                local.finished = 1;
            } else {
                *out = ch;
                format++;
                out++;
                *out = 0;
            }
        } while (local.finished == 0);

        node = local.node;
        node->flagsRaw = gHudLayoutFlags;
        node->attachedObject = (HudLayoutAnchor *)gHudLayoutObject;
        if (node->attachedObject != 0) {
            node->yOrVerticalOffset = gHudLayoutVerticalOffset;
            flags = node->flagsRaw | 1;
            node->flagsRaw = (node->flagsRaw = flags);
            if (gPlayerCount >= 2) {
                node->scale = gHudLayoutScale + gHudLayoutScale;
            } else {
                node->scale = gHudLayoutScale;
            }
        } else {
            node->x = gHudLayoutX;
            node->yOrVerticalOffset = gHudLayoutY;
            node->scale = gHudLayoutScale;
        }
        node->primaryRed = gHudPrimaryRed;
        node->primaryGreen = gHudPrimaryGreen;
        node->primaryBlue = gHudPrimaryBlue;
        node->primaryAlpha = gHudPrimaryAlpha;
        node->unk_12 = gHudLayoutExtraByte0;
        node->unk_13 = gHudLayoutExtraByte1;
        node->unk_14 = gHudLayoutExtraByte2;
        node->measureWidth = gHudLayoutMeasureWidth;
        gHudLayoutTail = node;
        if (node->kindSelector != 0) {
            node->primaryRed = 0xFF;
            node->primaryGreen = 0xFF;
            node->primaryBlue = 0xFF;
        } else {
            gHudLayoutY += 0xB;
        }
    }
    gHudLayoutObject = 0;
}

/* hud_set_layout_scale: set scale for subsequently queued layout nodes. */
void hud_set_layout_scale(f32 scale) {
    gHudLayoutScale = scale;
}

/* hud_attach_layout_to_object: set the object and pre-projection vertical offset. */
void hud_attach_layout_to_object(s32 attachedObject, s32 verticalOffset) {
    gHudLayoutFlags = (gHudLayoutFlags |= 1);
    gHudLayoutVerticalOffset = verticalOffset;
    gHudLayoutObject = attachedObject;
}
/* hud_set_layout_position: set X/Y for subsequently queued screen layout nodes. */
void hud_set_layout_position(s16 x, s16 y) {
    gHudLayoutX = x;
    gHudLayoutY = y;
}

/* hud_set_primary_rgba: set primary color bytes for subsequently queued nodes. */
void hud_set_primary_rgba(u8 red, u8 green, u8 blue, u8 alpha) {
    gHudPrimaryRed = red;
    gHudPrimaryGreen = green;
    gHudPrimaryBlue = blue;
    gHudPrimaryAlpha = alpha;
}
void memory_free(s32);
s32 strlen(const void *);
void *text_draw(void *, f32, f32, const void *, s32, s32, s32, s32, f32, f32, s32);
void text_measure(const void *, s32 *, s32 *, s32 *);
s32 sprite_project_point(f32, f32, f32, f32 *, f32 *, f32 *, f32 *, f32);
void *image_draw_blocks(void *, TextureSource *, s32, s32, s32, s32, f32, s32);

Gfx *hud_draw_queued_layouts(Gfx *dl) {
    /* The unit's last .data word, 0x80085CD0 (evidence: docs/evidence/data-layout/game_unit_data.md). */
    static s32 frameCounter = 0;
    s32 width;
    s32 unused1;
    s32 unused2;
    HudLayoutNode *text;
    HudImageSelector *effect;
    s32 visible;
    s32 extra_pass;
    f32 scale;
    s32 pulse;
    s32 index;
    f32 projected_x;
    f32 projected_y;
    f32 projected_z;
    f32 projected_w;
    s32 base;
    HudLayoutNode *next;

    text = (HudLayoutNode *)gHudLayoutHead;
    frameCounter++;
    if (text != NULL) {
        gSPDisplayList(dl++, gTextDrawSetupDL);
        gDPSetOtherMode(dl++, 0x002C3F, 0x00504240);
        while (text != NULL) {
            if (text->kindSelector == 0) {
                if (text->flagsRaw & 0x40) {
                    text->flagsRaw &= ~0x40;
                } else {
                    text->x = (f32)text->x * gHudScaleX;
                    text->yOrVerticalOffset = (f32)text->yOrVerticalOffset * gHudScaleY;
                }
                if (text->flagsRaw & 0x80) {
                    extra_pass = 1;
                    text->flagsRaw &= ~0x80;
                } else {
                    extra_pass = 0;
                }
                visible = 1;
                // RULE-EXCEPTION: reuse, pulse holds the attached anchor here, the summed alpha and the animation frame below; a separate s32 local for any one of them makes the frame 0xF0 not 0xE8 (0x15043384 addiu sp,sp,-232) and scores 110 (anchor), 145 (alpha) or 85 (frame); all three separate 0xF8 and 134
                pulse = (s32)text->attachedObject;
                if (pulse != 0) {
                    gViewCurrent = 0;
                    visible = sprite_project_point(((HudLayoutAnchor *)pulse)->x,
                        ((HudLayoutAnchor *)pulse)->y + (f32)text->yOrVerticalOffset, ((HudLayoutAnchor *)pulse)->z,
                        &projected_x, &projected_y,
                                            &projected_z, &projected_w, 30000.0f);
                    if (visible != 0) {
                        text->x = projected_x;
                        text->yOrVerticalOffset = projected_y;
                    }
                }
                if (text->flagsRaw == 1 || text->measureWidth != 0) {
                    text_measure(text->text, &width, &unused1, &unused2);
                    width = (f32)width * text->scale;
                }
                if (text->flagsRaw == 1) {
                    text->x -= width >> 1;
                }
                if (visible != 0) {
                    scale = text->scale * 4096.0f;
                    if (extra_pass != 0) {
                        dl = text_draw(dl, text->x + 1, text->yOrVerticalOffset + 1, text->text, 0, 0, 0,
                                           text->primaryAlpha, scale, scale, strlen(text->text));
                    }
                    dl = text_draw(dl, text->x, text->yOrVerticalOffset, text->text, text->primaryRed,
                                       text->primaryGreen, text->primaryBlue, text->primaryAlpha, scale, scale,
                                       strlen(text->text));
                }
                gDPPipeSync(dl++);
            } else {
                index = text->kindSelector - 1;
                effect = &gHudImageSelectors[index];
                scale = (f32)effect->scaleByte * 0.0078125f;
                gDPSetCombine(dl++, 0x12D225, 0xFFA7FFFF);
                if (effect->flagsRaw & 2) {
                    gHudImage.width = 0x10;
                    gHudImage.height = 0x10;
                }
                if (effect->flagsRaw & 1) {
                    gDPPipeSync(dl++);
                    gDPSetEnvColor(dl++, text->primaryRed, text->primaryGreen, text->primaryBlue, text->primaryAlpha);
                    gHudImage.image.id = gHudImageSelectors[index - 1].flatAssetIndex;
                    dl = image_draw_blocks(dl, &gHudImage, text->x, text->yOrVerticalOffset,
                                           gHudImageSelectors[index - 1].tileColumns,
                                       gHudImageSelectors[index - 1].tileRows, scale, 0);
                    pulse = (gDisplayTicks * 2) & 0x7F;
                    if (pulse >= 0x40) {
                        pulse = 0x7F - pulse;
                    }
                    pulse = (s32)(text->primaryAlpha * (pulse + pulse + pulse + 0x3F)) >> 8;
                    if (pulse >= 0x100) {
                        pulse = 0xFF;
                    }
                    text->primaryAlpha = pulse;
                }
                gDPPipeSync(dl++);
                gDPSetEnvColor(dl++, text->primaryRed, text->primaryGreen, text->primaryBlue, text->primaryAlpha);
                base = effect->flatAssetIndex;
                gHudImage.image.id = base;
                if (effect == &gHudAnimatedSelector) {
                    pulse = (frameCounter >> 1) % 10;
                    if (pulse >= 6) {
                        pulse = 10 - pulse;
                    }
                    gHudImage.image.id = base + pulse;
                }
                dl = image_draw_blocks(dl, &gHudImage, text->x, text->yOrVerticalOffset, effect->tileColumns,
                                   effect->tileRows, scale, 0);
                gSPDisplayList(dl++, gTextDrawSetupDL);
                gDPSetOtherMode(dl++, 0x002C3F, 0x00504240);
                if (effect->flagsRaw & 2) {
                    gHudImage.width = 0x20;
                    gHudImage.height = 0x20;
                }
            }
            next = text->next;
            memory_free((s32)text);
            text = next;
        }
        gDPPipeSync(dl++);
    }
    gHudPrimaryRed = 0xFF;
    gHudPrimaryGreen = 0xFF;
    gHudPrimaryBlue = 0xFF;
    gHudPrimaryAlpha = 0xFF;
    gHudLayoutExtraByte0 = 0;
    gHudLayoutExtraByte1 = 0;
    gHudLayoutExtraByte2 = 0;
    gHudLayoutMeasureWidth = 0x80;
    gHudLayoutX = 10;
    gHudLayoutY = 10;
    gHudLayoutScale = 1.0f;
    gHudLayoutFlags = 0;
    gHudLayoutHead = 0;
    gHudLayoutTail = 0;
    gHudLayoutObject = 0;
    return dl;
}
typedef struct RingBuffer {
    s32 storage;
    s32 capacity;
    s32 readPosition;
    s32 writePosition;
} RingBuffer;

void ring_buffer_init(RingBuffer *buffer, s32 storage, s32 capacity) {
    if (buffer) {
        buffer->storage = storage;
        buffer->capacity = capacity;
        buffer->writePosition = 0;
        buffer->readPosition = 0;
    }
}
s32 ring_buffer_write_bytes(s32 storage, s32 capacity, s32 position, s32 *source, s32 size) {
    s32 count;

    if (size != 0) {
        do {
            if (capacity < position + size) {
                count = capacity - position;
            } else {
                count = size;
            }
            memcpy((u8 *)storage + position, source, count);
            position += count;
            source = (s32 *)((u8 *)source + count);
            size -= count;
            if (position >= capacity) {
                position = 0;
            }
        } while (size != 0);
    }
    return position;
}
s32 ring_buffer_read_bytes(s32 storage, s32 capacity, s32 position, s32 *destination, s32 size) {
    s32 count;

    if (size != 0) {
        do {
            if (capacity < position + size) {
                count = capacity - position;
            } else {
                count = size;
            }
            memcpy(destination, (u8 *)storage + position, count);
            position += count;
            destination = (s32 *)((u8 *)destination + count);
            size -= count;
            if (position >= capacity) {
                position = 0;
            }
        } while (size != 0);
    }
    return position;
}
s32 ring_buffer_skip_bytes(s32 storage, s32 capacity, s32 position, s32 size) {
    s32 count;

    if (size != 0) {
        do {
            if (capacity < (position + size)) {
                count = capacity - position;
            } else {
                count = size;
            }
            position += count;
            size -= count;
            if (position >= capacity) {
                position = 0;
            }
        } while (size != 0);
    }
    return position;
}
s32 ring_buffer_write_bytes(s32, s32, s32, s32 *, s32);       /* extern */

s32 ring_buffer_write(RingBuffer *buffer, s32 *source, s32 size) {
    s32 position;
    s32 limit;

    if (size != 0 && source != 0) {
        size += 4;
        size = (size + 3) & ~3;
        position = buffer->writePosition;
        limit = buffer->readPosition;
        if (position < limit) {
            if (position + size >= limit) {
                return 1;
            }
        } else if (position + size - buffer->capacity >= limit) {
            return 1;
        }
        size -= 4;
        buffer->writePosition = ring_buffer_write_bytes(buffer->storage, buffer->capacity,
            ring_buffer_write_bytes(buffer->storage, buffer->capacity, position, &size, 4),
            source, size);
    }
    return 0;
}
s32 ring_buffer_read_bytes(s32, s32, s32, s32 *, s32);       /* extern */

s32 ring_buffer_read(RingBuffer *buffer, u8 *destination, s32 capacity) {
    s32 length[2];
    s32 position;
    s32 nextPosition;

    length[0] = 0;
    position = buffer->readPosition;
    if (position == buffer->writePosition) {
        return 0;
    }
    nextPosition = ring_buffer_read_bytes(buffer->storage, buffer->capacity, position, length, 4);
    if (capacity < length[0]) {
        capacity -= 1;
        nextPosition = ring_buffer_read_bytes(buffer->storage, buffer->capacity, nextPosition, (s32 *)destination,
            capacity);
        destination[capacity] = 0;
        nextPosition = ring_buffer_skip_bytes(buffer->storage, buffer->capacity, nextPosition, length[0] - capacity);
    } else if (length[0] != 0) {
        nextPosition = ring_buffer_read_bytes(buffer->storage, buffer->capacity, nextPosition, (s32 *)destination,
            length[0]);
    }
    buffer->readPosition = nextPosition;
    return length[0];
}
