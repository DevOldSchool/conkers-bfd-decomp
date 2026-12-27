#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_334C0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_compact_multi_function_units.md
 */

typedef struct Game334C0State {
    u8 pad0[0x84];
    s32 flags;
    u8 pad1[0x104];
    f32 verticalOffset;
    f32 targetVerticalOffset;
    u8 pad2[0x20];
    s16 distancePreset;
    u8 pad3[0x2A];
    s16 allowedPresets;
    u8 pad4[0x5C];
    u8 unk23E;
    u8 pad5[0x109];
    f32 targetHeight;
    f32 defaultHeight;
    u8 pad6[0x24];
    f32 targetDistance;
    u8 pad7[0x58];
    struct Game334C0Child *child3D0;
} Game334C0State;

typedef struct Game334C0Child {
    u8 pad0[0x102];
    u8 unk102;
} Game334C0Child;

void camera_apply_distance_preset(void *);

void level_w1_inside_safe_camera_init(Game334C0State *arg0) {
    if (arg0->child3D0->unk102 != 0) {
        if (camera_save_mode(arg0, 8, 0, 0, CAMERA_SLOT_NORMAL) != 0) {
            arg0->flags |= 0x100000;
            arg0->flags &= ~4;
            arg0->distancePreset = 1;
            arg0->allowedPresets = 3;
            camera_apply_distance_preset(arg0);
        }
        arg0->targetHeight = 143.0f;
        arg0->defaultHeight = 143.0f;
        arg0->targetDistance = 150.0f;
        arg0->targetVerticalOffset = -38.0f;
        return;
    }

    if (arg0->unk23E == 0x3B) {
        if (camera_save_mode(arg0, 8, 0, 0, CAMERA_SLOT_NORMAL) != 0) {
            arg0->flags |= 0x100000;
            arg0->flags &= ~4;
            arg0->targetHeight = 155.0f;
            arg0->defaultHeight = 155.0f;
            arg0->targetVerticalOffset = 30.0f;
            arg0->verticalOffset = 30.0f;
            arg0->targetDistance = 178.0f;
        }
    } else {
        camera_restore_mode(arg0, CAMERA_SLOT_NORMAL);
    }
}

void level_w1_dog_fish_nursery_part1_camera_init(Game334C0State *arg0) {
    arg0->allowedPresets = 5;
    arg0->distancePreset = 2;
    camera_apply_distance_preset(arg0);
}
