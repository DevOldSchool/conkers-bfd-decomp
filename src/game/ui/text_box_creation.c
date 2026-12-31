#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/ui/text_box_creation.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_helper_pairs.md
 */

s32 text_box_split_messages(u8 *text) {
    s32 messageCount;
    s32 value;
    s32 delimiter;

    value = *text;
    messageCount = 1;
    delimiter = 0xBD;
    if (value != 0) {
        do {
            if (delimiter == value) {
                text[0] = 0;
                messageCount += 1;
            }
            value = text[1];
            text += 1;
        } while (value != 0);
    }
    return messageCount;
}
void text_measure(const void *, s32 *, s32 *, s32 *);
u8 *text_box_get_message(TextDescriptor *, s32, s16);
s32 text_box_split_messages(u8 *);

void *text_box_create(u32 descriptorIndex, s32 actorIndex, s32 arg2, TextCallback callback,
                      TextDescriptor *suppliedDescriptor, s32 eventKey) {
    TextBoxEffect *object;

    object = effect_create(0x51, 0, 0x74, 0, eventKey, 2);
    if (object != NULL) {
        TextDescriptor *descriptor;
        s32 i;
        f32 margin;

        if (suppliedDescriptor == NULL) {
            if (descriptorIndex >= 0x100) {
                descriptor = gTextBoxSecondaryBank[descriptorIndex - 0x100].data.descriptor;
            } else {
                descriptor = gTextBoxPrimaryBank[descriptorIndex].data.descriptor;
            }
        } else {
            descriptor = suppliedDescriptor;
        }
        if (suppliedDescriptor != NULL) {
            object->textSource = 2;
        } else if (descriptorIndex >= 0x100) {
            object->textSource = 1;
        } else {
            object->textSource = 0;
        }
        descriptor->actorIndex = actorIndex;
        descriptor->unk_0A = arg2;
        descriptor->callback = callback;
        object->initialStyleFlags = descriptor->flags & 0xF;
        object->config = descriptor;
        object->state = 1;
        object->initialised = 0;
        if (suppliedDescriptor != NULL) {
            object->blockButtonAdvance = 1;
            object->countdownStart = suppliedDescriptor->countdownStart;
        } else {
            object->blockButtonAdvance = 0;
            object->countdownStart = descriptor->countdownStart >> 1;
        }
        object->fadeTicks = 0;
        object->alpha = 0;
        object->scale = 0.0f;
        object->width = 0.0f;
        object->height = 0.0f;
        // RULE-EXCEPTION: single-case switch, the extra case block keeps width/height/baseline homed; the if form scores 3886 (frame 0x60)
        switch (object->textSource) {
        case 2:
            descriptor->count = text_box_split_messages(descriptor->text.string);
            break;
        }
        for (i = 0; i < descriptor->count; i++) {
            u8 *text;
            s32 width;
            s32 height;
            s32 baseline;

            text = text_box_get_message(descriptor, i, object->textSource);
            text_measure(text, &width, &height, &baseline);
            if (object->width < width) {
                object->width = width;
            }
            if (object->height < height) {
                object->height = height;
            }
        }
        if (descriptor->flags & 2) {
            margin = 25.0f;
        } else {
            margin = 18.0f;
        }
        object->width = (object->width + margin * 0.5f) * 1.15f;
        object->height = (object->height + margin) * 1.04f;
        object->text = text_box_get_message(descriptor, 0, object->textSource);
        object->messageIndex = 0;
        descriptor->flags &= ~0x7000;
        gFirstActorTextBoxActive[descriptor->actorIndex * 0x32C] = 1;
        object->drawEnabled = 0;
    }
    return object;
}
