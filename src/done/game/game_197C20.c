#include "types.h"
#include "game_functions.h"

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
                *(u8 *)((u8 *)arg0 + 0) = 0;
                var_v1 += 1;
            }
            var_v0 = *(u8 *)((u8 *)arg0 + 1);
            arg0 += 1;
        } while (var_v0 != 0);
    }
    return var_v1;
}
/* Descriptor fields and eight-byte bank entries follow the raw loads. */
typedef struct Game197C20Descriptor {
    u32 flags;
    u8 *text;
    u8 count;
    u8 actorIndex;
    u8 fieldA;
    u8 padB[0x1B];
    u16 size;
    u8 pad28[4];
    s32 field2C;
} Game197C20Descriptor;

typedef struct Game197C20BankEntry {
    Game197C20Descriptor *descriptor;
    u32 field4;
} Game197C20BankEntry;

typedef struct Game197C20Object {
    u8 pad0[0xD];
    u8 mode;
    u8 state;
    u8 kind;
    Game197C20Descriptor *descriptor;
    u8 supplied;
    u8 active;
    u16 size;
    s16 field18;
    u8 field1A;
    u8 pad1B[4];
    u8 field1F;
    u8 field20;
    u8 pad21[3];
    u8 *data;
    f32 field28;
    u8 pad2C[0xC];
    f32 width;
    f32 height;
} Game197C20Object;

void func_150428D4(void *, s32 *, s32 *, s32 *);
u8 *func_1516C878(void *, s32, s16);
s32 func_1516A770(u8 *);
extern f32 D_800A6CD0;
extern f32 D_800A6CD4;
extern u8 D_800CC4B3[];
extern Game197C20BankEntry *D_800DD254;
extern Game197C20BankEntry *D_800DD258;

void *func_1516A7B0(u32 arg0, s32 arg1, s32 arg2, s32 arg3, Game197C20Descriptor *arg4, s32 arg5) {
    Game197C20Object *object;

    object = func_15167A68(0x51, 0, 0x74, 0, arg5, 2);
    if (object != NULL) {
        Game197C20Descriptor *descriptor;
        s32 i;
        f32 margin;

        if (arg4 == NULL) {
            if (arg0 >= 0x100) {
                descriptor = D_800DD258[arg0 - 0x100].descriptor;
            } else {
                descriptor = D_800DD254[arg0].descriptor;
            }
        } else {
            descriptor = arg4;
        }
        if (arg4 != NULL) {
            object->mode = 2;
        } else if (arg0 >= 0x100) {
            object->mode = 1;
        } else {
            object->mode = 0;
        }
        descriptor->actorIndex = arg1;
        descriptor->fieldA = arg2;
        descriptor->field2C = arg3;
        object->kind = descriptor->flags & 0xF;
        object->descriptor = descriptor;
        object->active = 1;
        object->field1F = 0;
        if (arg4 != NULL) {
            object->supplied = 1;
            object->size = arg4->size;
        } else {
            object->supplied = 0;
            object->size = descriptor->size >> 1;
        }
        object->field18 = 0;
        object->field1A = 0;
        object->field28 = 0.0f;
        object->width = 0.0f;
        object->height = 0.0f;
        // RULE-EXCEPTION: single-case switch, the extra case block keeps width/height/baseline homed; the if form scores 3886 (frame 0x60)
        switch (object->mode) {
        case 2:
            descriptor->count = func_1516A770(descriptor->text);
            break;
        }
        for (i = 0; i < descriptor->count; i++) {
            u8 *text;
            s32 width;
            s32 height;
            s32 baseline;

            text = func_1516C878(descriptor, i, object->mode);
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
        object->width = (object->width + margin * 0.5f) * D_800A6CD0;
        object->height = (object->height + margin) * D_800A6CD4;
        object->data = func_1516C878(descriptor, 0, object->mode);
        object->field20 = 0;
        descriptor->flags &= ~0x7000;
        D_800CC4B3[descriptor->actorIndex * 0x32C] = 1;
        object->state = 0;
    }
    return object;
}
