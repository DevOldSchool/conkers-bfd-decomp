#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_197C20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_helper_pairs.md
 */

s32 func_1516A770(u8 *arg0) {
    s32 var_v1;
    s32 var_v0;
    s32 delimiter;

    var_v0 = *arg0;
    var_v1 = 1;
    delimiter = 0xBD;
    if (var_v0 != 0) {
        do {
            if (delimiter == var_v0) {
                arg0[0] = 0;
                var_v1 += 1;
            }
            var_v0 = arg0[1];
            arg0 += 1;
        } while (var_v0 != 0);
    }
    return var_v1;
}
void func_150428D4(const void *, s32 *, s32 *, s32 *);
u8 *func_1516C878(TextDescriptor *, s32, s16);
s32 func_1516A770(u8 *);

void *func_1516A7B0(u32 arg0, s32 actorIndex, s32 arg2, TextCallback callback, TextDescriptor *arg4, s32 arg5) {
    TextBoxEffect *object;

    object = effect_create(0x51, 0, 0x74, 0, arg5, 2);
    if (object != NULL) {
        TextDescriptor *descriptor;
        s32 i;
        f32 margin;

        if (arg4 == NULL) {
            if (arg0 >= 0x100) {
                descriptor = D_800DD258[arg0 - 0x100].data.descriptor;
            } else {
                descriptor = D_800DD254[arg0].data.descriptor;
            }
        } else {
            descriptor = arg4;
        }
        if (arg4 != NULL) {
            object->unk_D = 2;
        } else if (arg0 >= 0x100) {
            object->unk_D = 1;
        } else {
            object->unk_D = 0;
        }
        descriptor->actorIndex = actorIndex;
        descriptor->unk_0A = arg2;
        descriptor->callback = callback;
        object->unk_F = descriptor->flags & 0xF;
        object->config = descriptor;
        object->state = 1;
        object->initialised = 0;
        if (arg4 != NULL) {
            object->unk_14 = 1;
            object->countdownStart = arg4->countdownStart;
        } else {
            object->unk_14 = 0;
            object->countdownStart = descriptor->countdownStart >> 1;
        }
        object->unk_18 = 0;
        object->unk_1A = 0;
        object->unk_28 = 0.0f;
        object->width = 0.0f;
        object->height = 0.0f;
        // RULE-EXCEPTION: single-case switch, the extra case block keeps width/height/baseline homed; the if form scores 3886 (frame 0x60)
        switch (object->unk_D) {
        case 2:
            descriptor->count = func_1516A770(descriptor->text.string);
            break;
        }
        for (i = 0; i < descriptor->count; i++) {
            u8 *text;
            s32 width;
            s32 height;
            s32 baseline;

            text = func_1516C878(descriptor, i, object->unk_D);
            func_150428D4(text, &width, &height, &baseline);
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
        object->text = func_1516C878(descriptor, 0, object->unk_D);
        object->unk_20 = 0;
        descriptor->flags &= ~0x7000;
        D_800CC4B3[descriptor->actorIndex * 0x32C] = 1;
        object->unk_E = 0;
    }
    return object;
}
