#include "types.h"
#include "game_functions.h"
#include "game_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/camera_setup.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

s32 memory_alloc(s32 size, s32 pool, s32 flags, s32 alignment);
s32 asset_load(u32 *size, s32 count, ...);
void camera_init(Camera *view, u32 index, s16 resource, s32 mode);
void camera_init_depth_scan(void);
void camera_load_view_animations(void);

void cameras_init_level(s32 resource, s32 mode) {
    u32 index;
    u32 resource_size;
    s32 count;
    s32 matrix_bytes;

    gCameraPoints = (CameraPoint *)asset_load(&resource_size, 3, 0xC, resource, 8);
    gCameraPointCount = resource_size / 24U;
    count = gViewLastIndex + 1;
    gCameras = (Camera *)memory_alloc(count * 0x9A0, 1, 1, 0);
    matrix_bytes = count << 6;
    gViewCommandQueues = (ViewCommandQueue *)memory_alloc(count * 0xB0, 1, 0, 0);
    gViewMatrices[0] = (u8 *)memory_alloc(matrix_bytes, 1, 1, 0);
    gViewMatrices[1] = (u8 *)memory_alloc(matrix_bytes, 1, 1, 0);
    for (index = 0; index <= (u32)gViewLastIndex; index++) {
        Camera *view = &gCameras[index];

        gCameraRowDepths[index] = (u16 *)memory_alloc(gScreenWidth * 2, 1, 2, 0);
        camera_init(view, index, resource, mode);
        gCameraSnapFrames[index] = 0;
    }
    camera_init_depth_scan();
    camera_load_view_animations();
    gCameraFrameCount = 0;
    gCameraSceneBackups = (Camera *)memory_alloc(gViewLastIndex * 0x9A0 + 0x9A0, 1, 2, 0);
}

void bzero(void *, s32);
void camera_run_level_init(void *, s16);
void player_place_at_respawn(void *, s32, s32);
void camera_update_direction(void *);
void camera_apply_distance_preset(Camera *);
void camera_update_mode_index(void *);
void camera_update_swim_mode(Camera *);
void camera_clear_commands(void *);
void camera_shake_stop(Camera *);
void camera_init_point_state(Camera *, s32, void *);

void camera_init(Camera *view, u32 index, s16 resource, s32 mode) {
    Camera *state = view;
    u16 i;
    s32 actorIndex;
    Actor *actor;

    bzero(view, 0x9A0);
    state->snapUpdates = 1;
    state->viewIndex = index;
    for (i = 0; i < 0x15; i++) {
        camera_restore_mode(view, i);
        state->savedDistancePreset[i] = 0x3E7;
    }
    state->clampYTop = ((f32)gScreenHeight * 60.0f) / 216.0f;
    state->clampYBottom = ((f32)gScreenHeight * 40.0f) / 216.0f;
    actorIndex = state->viewIndex;
    actor = &gActors[actorIndex];
    state->movementMode = 1;
    state->motion = 0;
    state->actor = actor;
    state->distanceSpeedXZ = 1.0f;
    state->distanceSpeedY = 1.0f;
    state->actorIndex = actorIndex;
    actor->camera = view;
    state->angleOffsetPreset = 1;
    state->availableModes = 0xE;
    state->specialMoveFlags = 0;
    state->allowedPresets = 0xD;
    state->distancePreset = 3;
    state->controlYawFraction = 1.0f;
    state->pitchOffset = 0.0f;
    camera_apply_distance_preset(view);
    state->cameraPointIndex = -1;
    state->verticalHitsCounter = 1;
    state->collisionFree = 1;
    state->nearPlane = (f32)(u32)gSceneHeader->nearPlane;
    state->previousActorPosition.x = state->focus.x;
    state->previousActorPosition.y = state->focus.y;
    state->previousActorPosition.z = state->focus.z;
    state->controlYaw = 999.0f;
    state->specialFlags |= 0x80000000;
    camera_update_direction(view);
    camera_update_mode_index(view);
    state->clearDepthFrames = 0xA;
    state->slackenFactor = 1.0;
    camera_clear_commands(view);
    actorIndex = state->viewIndex;
    state->lastFrame = -1;
    state->actorIndex = actorIndex;
    state->controllerIndex = actorIndex;
    actor = &gActors[actorIndex];
    state->actor = actor;
    state->actorExtension = actor->extension;
    camera_init_point_state(view, resource, actor);
    state->forcedButtonDelay = 2;
    state->distanceBeforeCloseUp = -1.0f;
    state->heightBeforeCloseUp = -1.0f;
    state->centerBias = 999.0f;
    state->fixedZoneAngleRadians = state->viewYawRadians;
    state->actorExtension->unk_18C = 999.0f;
    camera_shake_stop(view);
    camera_update_swim_mode(view);
    state->targetFocusFollowFraction = 1.0f;
    player_place_at_respawn(state->actor, mode, 0);
    camera_run_level_init(view, resource);
    state->waterYOverride = -10000.0f;
    state->savedLookAt = state->lookAt;
    state->savedPosition = state->position;
    state->cameraRadius = 50.0f;
    state->pitchOverride = 999.0f;
    state->rowDepths = gCameraRowDepths[state->viewIndex];
    gCameraIgnoredSceneEnds = 0;
    gCutsceneIsGeneric = 0;
    gCameraSceneFirstPersonView[state->viewIndex] = 0;
    gCameraSceneAimState[state->viewIndex] = 0;
    state->blockedTicksLeft = 0x3C;
    state->snapUpdates = 1;
}


f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void collision_query_ground_in_range(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void camera_update_pitch(void *);
void camera_update_yaw(void *);
void camera_push_command(void *, s32, void *);
void camera_apply_distance_preset(Camera *);

void camera_place_at(Camera *view, Actor *actor, Vec3f *position) {
    f32 distance;

    view->snapUpdates = 1;
    view->position.x = position->x;
    view->position.y = position->y;
    view->position.z = position->z;
    view->unk_27C = view->position;
    view->previousPosition = view->position;
    collision_query_ground_in_range((s32)&view->floorTriangle, (s32)&view->floorVertices, &view->baseY,
                                    (s32)&view->waterY,
                  (s32)&view->attributes, 0, view->position.x, view->position.y, view->position.z,
                  view->position.y, 0, 0, -10000.0f, view->position.y);
    view->unk358 = view->baseY;
    view->unk35C = view->baseY;
    view->focus.x = actor->x_position;
    view->focus.y = actor->y_position;
    view->focus.z = actor->z_position;
    view->lookAt = view->focus;
    view->previousActorPosition = view->focus;
    distance = sqrtf((view->focus.x - view->position.x) * (view->focus.x - view->position.x) +
                     (view->focus.z - view->position.z) * (view->focus.z - view->position.z));
    view->defaultHeight = view->position.y - view->baseY;
    view->targetHeight = view->position.y - view->baseY;
    view->targetDistance = distance;
    view->savedLookAt = view->lookAt;
    view->savedPosition = view->position;
    camera_apply_distance_preset(view);
    camera_update_yaw(view);
    camera_update_pitch(view);
    camera_update_relative_yaw(view);
    view->specialFlags |= 4;
    if (gLevel != LEVEL_WFRONTEND_TABLE && gCutsceneState[0] != 1) {
        camera_push_command(view, 5, NULL);
        gCutsceneCameraPacket.returnYaw = view->yaw;
        camera_push_command(view, 8, &gCutsceneCameraPacket);
        camera_push_command(view, 6, NULL);
    }
}
