#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/camera_update_volcano_race.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons.md
 */

s32 event_script_query(s32, s32, s32, ...);

typedef struct GameFE9E0Rider {
    u8 pad0[0x3C];
    f32 speed;
    u8 pad40[0x41];
    u8 grounded;
} GameFE9E0Rider;
typedef struct GameFE9E0Actor {
    u8 pad0[0x2C];
    s32 state;
    u8 pad30[0x54];
    s32 flags;
    u8 pad88[0xAC];
    s32 angleOffsetPreset;
    u8 pad138[0x58];
    f32 targetVerticalOffset;
    u8 pad194[0x10];
    f32 width;
    f32 height;
    u8 pad1AC[8];
    s16 distancePreset;
    u8 pad1B6[0x2A];
    s16 allowedPresets;
    u8 pad1E2[0x5A];
    u8 mirrored;
    u8 viewIndex;
    u8 pad23E[0x10A];
    f32 targetHeight;
    f32 defaultHeight;
    u8 pad350[0x24];
    f32 targetDistance;
    u8 pad378[0x58];
    GameFE9E0Rider *rider;
    u8 pad3D4[0x21C];
    s32 unk_5F0;
} GameFE9E0Actor;

void level_volcano_race_camera_update(GameFE9E0Actor *actor) {
    f32 fraction;

    if (actor->state != 0x40) {
        if (actor->unk_5F0 & 0x80) {
            s32 result;

            fraction = actor->rider->speed;
            fraction = (fraction < 0.0f) ? 0.0f : ((fraction > 170.0f) ? 170.0f : fraction);
            fraction *= 0.005882353f;
            if (camera_save_mode(actor, 8, 0, actor->angleOffsetPreset, CAMERA_SLOT_TRANSPORT)) {
                actor->flags |= 0x01300080;
                actor->flags &= ~6;
                actor->distancePreset = 1;
                actor->allowedPresets = 2;
            }
            actor->targetDistance = -194.0f * fraction + 280.0f;
            actor->defaultHeight = actor->targetHeight = 34.0f * fraction + 75.0f;
            if (gLevel == LEVEL_W1_VOLCANO_RACE) {
                result = event_script_query(4, actor->viewIndex | 0x2000, 0xAC, 0x4027, 0x4035, 0x4036, 0x4037);
            } else {
                result = event_script_query(5, actor->viewIndex | 0x2000, 0xAC, 0x400A, 0x400B, 0x400C, 0x400D, 0x400E);
            }
            if (result) {
                actor->flags |= 0x10000000;
            } else {
                if (actor->rider->grounded) {
                    actor->targetVerticalOffset = -30.0f;
                } else {
                    actor->targetVerticalOffset = 123.0f;
                }
                actor->flags &= 0xEFFFFFFF;
            }
            actor->width = actor->height = 24.599998f * fraction + 10.0f;
            if (actor->mirrored) {
                // rom-evidence: lwc1/swc1 reload and re-store of width at 0x150D1770
                actor->width = actor->width;
                // rom-evidence: lwc1/swc1 reload and re-store of height at 0x150D1770
                actor->height = actor->height;
            }
        } else if (camera_restore_mode(actor, CAMERA_SLOT_TRANSPORT)) {
            actor->height = 0.0f;
            actor->width = 0.0f;
            actor->targetVerticalOffset = 0.0f;
        }
        if (gLevel == LEVEL_W1_VOLCANO_RACE) {
            if (event_script_query(1, 0x4039, 6, 0x9000)) {
                actor->flags |= 0x1000;
                return;
            }
            actor->flags &= ~0x1000;
        }
    }
}
