#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/camera/camera_init_safe_and_nursery.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_compact_multi_function_units.md
 */

typedef struct SafeAndNurseryCamera {
    u8 unk_0[0x84];
    s32 availableModes;
    u8 unk_88[0x104];
    f32 verticalOffset;
    f32 targetVerticalOffset;
    u8 unk_194[0x20];
    s16 distancePreset;
    u8 unk_1B6[0x2A];
    s16 allowedPresets;
    u8 unk_1E2[0x5C];
    u8 actorContext;
    u8 unk_23F[0x109];
    f32 targetHeight;
    f32 defaultHeight;
    u8 unk_350[0x24];
    f32 targetDistance;
    u8 unk_378[0x58];
    struct SafeCameraActor *actor;
} SafeAndNurseryCamera;

typedef struct SafeCameraActor {
    u8 unk_0[0x102];
    u8 unk_102;
} SafeCameraActor;

void camera_apply_distance_preset(void *);

void level_w1_inside_safe_camera_init(SafeAndNurseryCamera *camera) {
    if (camera->actor->unk_102 != 0) {
        if (camera_save_mode(camera, 8, 0, 0, CAMERA_SLOT_NORMAL) != 0) {
            camera->availableModes |= 0x100000;
            camera->availableModes &= ~4;
            camera->distancePreset = 1;
            camera->allowedPresets = 3;
            camera_apply_distance_preset(camera);
        }
        camera->targetHeight = 143.0f;
        camera->defaultHeight = 143.0f;
        camera->targetDistance = 150.0f;
        camera->targetVerticalOffset = -38.0f;
        return;
    }

    if (camera->actorContext == 0x3B) {
        if (camera_save_mode(camera, 8, 0, 0, CAMERA_SLOT_NORMAL) != 0) {
            camera->availableModes |= 0x100000;
            camera->availableModes &= ~4;
            camera->targetHeight = 155.0f;
            camera->defaultHeight = 155.0f;
            camera->targetVerticalOffset = 30.0f;
            camera->verticalOffset = 30.0f;
            camera->targetDistance = 178.0f;
        }
    } else {
        camera_restore_mode(camera, CAMERA_SLOT_NORMAL);
    }
}

void level_w1_dog_fish_nursery_part1_camera_init(SafeAndNurseryCamera *camera) {
    camera->allowedPresets = 5;
    camera->distancePreset = 2;
    camera_apply_distance_preset(camera);
}
