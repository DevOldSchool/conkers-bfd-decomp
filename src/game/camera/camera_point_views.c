#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/camera/camera_point_views.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_record_command_controller.md
 */

typedef struct GameC3E20Command {
    u8 state, actor, pose, unknown3;
    s16 timer;
    u8 unknown6[6];
    s32 flags;
    f32 duration;
    u8 unknown14[0xC];
    f32 finalSpeed;
} GameC3E20Command;

void bzero(void *arg0, s32 arg1);

void camera_point_views_clear(void) {
    bzero(&gCameraPointViews, 0x6C);
    gCameraPointViewActive = 0;
}

s32 camera_point_view_test_earlier(s32 index) {
    s32 i;

    for (i = 0; i < index; i++) {
        if (((GameC3E20Command *)&gCameraPointViews)[i].state != 0) {
            return 1;
        }
    }
    return 0;
}
void camera_push_command(void *, s32, void *);

s32 camera_point_view_update(s32 index) {
    CameraPoint *pose;

    switch (((GameC3E20Command *)&gCameraPointViews)[index].state) {
    case 1: {
        CameraPacket *packet = &gCutsceneCameraPacket;
        Camera *actor;

        actor = &gCameras[((GameC3E20Command *)&gCameraPointViews)[index].actor];
        pose = gCameraPoints;
        pose = &pose[((GameC3E20Command *)&gCameraPointViews)[index].pose & 0xFFF];
        gCameraPointViewLookAtY = actor->lookAt.y;
        gCameraPointViewActive = 1;
        gCameraSnapFrames[((GameC3E20Command *)&gCameraPointViews)[index].actor] = 3;
        packet->unk_0 = 1;
        packet->unk_4 = 0;
        packet->position.x = pose->x;
        packet->position.y = pose->y;
        packet->position.z = pose->z;
        packet->unk_20 = pose->roll;
        packet->unk_24 = pose->pitch;
        packet->unk_28 = pose->yaw;
        packet->fovOffset = 0.0f;
        camera_push_command(actor, 5, 0);
        camera_push_command(actor, 7, packet);
        if (!(((GameC3E20Command *)&gCameraPointViews)[index].flags & 1)) {
            actor->actor->opacity = 0;
            actor->actor->taskAttributes |= 0x200;
        }
        gCameraPointViewSpeeds[index] = ((GameC3E20Command *)&gCameraPointViews)[index].duration;
        ((GameC3E20Command *)&gCameraPointViews)[index].state = 2;
    }
        break;
    case 2: {
        Camera *actor;

        actor = &gCameras[((GameC3E20Command *)&gCameraPointViews)[index].actor];
        ((GameC3E20Command *)&gCameraPointViews)[index].timer -= gFrameSteps;
        if (actor->actor->health == 0) {
            ((GameC3E20Command *)&gCameraPointViews)[index].timer = 0;
        }
        if (((GameC3E20Command *)&gCameraPointViews)[index].timer <= 0) {
            actor->returnYaw = ((GameC3E20Command *)&gCameraPointViews)[index].finalSpeed;
            if (!(((GameC3E20Command *)&gCameraPointViews)[index].flags & 2)) {
                camera_push_command(actor, 6, 0);
            }
            gCameraPointViewActive = 0;
            if (!(((GameC3E20Command *)&gCameraPointViews)[index].flags & 1)) {
                actor->actor->taskAttributes &= ~0x200;
                actor->actor->opacity = 0xFF;
            }
            ((GameC3E20Command *)&gCameraPointViews)[index].timer = 0;
            ((GameC3E20Command *)&gCameraPointViews)[index].state = 0;
            actor->lookAt.y = gCameraPointViewLookAtY;
            return 0;
        }
        break;
    }
    }
    return 1;
}

s32 camera_point_view_update(s32);                             /* extern */

void camera_point_views_update(void) {
    s32 i;

    if (gCutsceneState[0] != 1) {
        for (i = 0; i < 3; i++) {
            if ((&gCameraPointViews)[i * 0x24] != 0 && camera_point_view_update(i) != 0) {
                return;
            }
        }
    }
}
s32 actor_slot_from_spawn_index(s32);
void camera_enter_aim(void *, s32);
void camera_set_second_actor(void *, s32);
void camera_update_floor(void *);
void camera_shake(Camera *, s32, s32);

s32 event_command_camera(s32 viewIndex, s32 command, s32 *args) {
    Camera *view;

    view = &gCameras[viewIndex];
    if (gViewLastIndex < viewIndex) {
        return 0;
    }
    switch (command) {
    case 12:
        ((GameC3E20Command *)&gCameraPointViews)[args[2]].finalSpeed = view->yaw;
        ((GameC3E20Command *)&gCameraPointViews)[args[2]].actor = viewIndex;
        ((GameC3E20Command *)&gCameraPointViews)[args[2]].pose = args[3];
        ((GameC3E20Command *)&gCameraPointViews)[args[2]].timer = args[4];
        ((GameC3E20Command *)&gCameraPointViews)[args[2]].state = 1;
        if (gEventArgumentCount >= 6) {
            ((GameC3E20Command *)&gCameraPointViews)[args[2]].flags = args[5];
        } else {
            ((GameC3E20Command *)&gCameraPointViews)[args[2]].flags = 0;
        }
        if (gEventArgumentCount >= 7) {
            ((GameC3E20Command *)&gCameraPointViews)[args[2]].duration = (f32)args[6] * (1.0f / 65536.0f);
        } else {
            ((GameC3E20Command *)&gCameraPointViews)[args[2]].duration = 1.0f;
        }
        if (camera_point_view_test_earlier(args[2]) == 0) {
            camera_point_view_update(args[2]);
        }
        break;
    case 13:
        break;
    case 4:
        camera_save_mode(view, args[2], args[3], args[4], CAMERA_SLOT_TASK);
        return 1;
    case 5:
        camera_restore_mode(view, CAMERA_SLOT_TASK);
        return 1;
    case 6:
        if (args[2] != 0) {
            view->availableModes |= args[3];
        } else {
            view->availableModes &= ~args[3];
        }
        return 1;
    case 8:
        if (view->actorExtension->deathStage == 0) {
            view->targetDistance = args[2];
            view->defaultHeight = args[3];
            view->targetHeight = args[3];
        }
        return 1;
    case 7:
        view->allowedPresets = args[2];
        view->distancePreset = args[3];
        return 1;
    case 9:
        view->angleOffsetPreset = args[2];
        return 1;
    case 10: {
        CameraPacket *packet = &gCutsceneCameraPacket;
        CameraPoint *pose = gCameraPoints;
        pose = &pose[args[2] & 0xFFF];
        gCameraPointViewActive = 1;
        gCameraSnapFrames[viewIndex] = 3;
        packet->unk_0 = 1;
        packet->unk_4 = 0;
        packet->position.x = (f32)pose->x;
        packet->position.y = (f32)pose->y;
        packet->position.z = (f32)pose->z;
        packet->unk_20 = pose->roll;
        packet->unk_24 = pose->pitch;
        packet->unk_28 = pose->yaw;
        packet->fovOffset = 0.0f;
        gCutsceneEvent13Values[0] = 0;
        camera_push_command(view, 5, 0);
        camera_push_command(view, 7, packet);
        gActors[0].taskAttributes |= 0x200;
    }
        break;
    case 11:
        camera_push_command(view, 6, 0);
        gCameraPointViewActive = 0;
        gActors[0].taskAttributes &= ~0x200;
        break;
    case 14:
        view->focus.x = args[2];
        view->focus.y = args[3];
        view->focus.z = args[4];
        view->lookAt.x = args[2];
        view->lookAt.y = args[3];
        view->lookAt.z = args[4];
        view->position.x = args[5];
        view->position.y = args[6];
        view->position.z = args[7];
        view->unk358 = view->position.y;
        camera_update_floor(view);
        break;
    case 2:
        view->position.x = args[2];
        view->position.y = args[3];
        view->position.z = args[4];
        view->unk358 = view->position.y;
        camera_update_floor(view);
        break;
    case 3:
        view->focus.x = args[2];
        view->focus.y = args[3];
        view->focus.z = args[4];
        break;
    case 15:
        view->targetSideOffset = args[2];
        if (gEventArgumentCount == 4) {
            view->sideOffset = args[3];
        }
        break;
    case 16:
        view->targetVerticalOffset = args[2];
        if (gEventArgumentCount == 4) {
            view->verticalOffset = args[3];
        }
        break;
    case 17:
        if (gEventArgumentCount == 5 && args[4] != 0) {
            camera_shake(view, args[2], args[3]);
            return 1;
        }
        if (gCameraShakeStateWords[viewIndex][0] == 5) {
            camera_shake(view, args[2], args[3]);
            return 1;
        }
        return 0;
    case 18:
        camera_enter_aim(view, actor_slot_from_spawn_index(args[2] & 0xFFF));
        break;
    case 19:
        camera_set_second_actor(view, actor_slot_from_spawn_index(args[2] & 0xFFF));
        break;
    case 20:
        view->targetFovOffsetX = (f32)args[2] * (1.0f / 65536.0f);
        view->targetFovOffsetY = (f32)args[3] * (1.0f / 65536.0f);
        if (gEventArgumentCount == 5 && args[4] != 0) {
            view->fovOffsetX = view->targetFovOffsetX;
            view->fovOffsetY = view->targetFovOffsetY;
        }
        break;
    case 21: {
        CameraPoint *pose = gCameraPoints;
        pose = &pose[args[2] & 0xFFF];
        pose->x = args[3];
        pose->y = args[4];
        pose->z = args[5];
    }
        break;
    case 22:
        view->snapUpdates = 1;
        break;
    case 23:
        view->targetCenterBias = (f32)args[2] * (1.0f / 65536.0f);
        break;
    case 24:
        if (gEventArgumentCount == 5) {
            view->unk_78C = 1;
            view->unk_794 = args[2];
            view->unk_790 = args[3];
            view->unk_798 = args[4];
        } else {
            view->unk_78C = 0;
        }
        break;
    case 25:
        view->returnYaw = (f32)args[2] * (1.0f / 65536.0f);
        gCameraSceneReturnYaw = view->returnYaw;
        break;
    case 26:
        camera_reset_to_player(view);
        break;
    case 27:
        gCameraIgnoredSceneEnds = args[2] - 1;
        break;
    default:
        return 0;
    }
    return 0;
}

f32 sinf(f32);
f32 cosf(f32);
f32 vector_dot(f32 *, f32 *);
u8 *actor_find_by_spawn_index(s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

s32 event_query_camera(s32 viewIndex, s32 query, s32 *args) {
    Camera *view;
    s32 result;
    f32 direction[3];
    f32 offset[3];
    f32 angle;
    u8 *actor;
    f32 dx;
    f32 dz;
    CameraPoint *pose;

    view = &gCameras[viewIndex];
    if (gViewLastIndex < viewIndex) {
        return 0;
    }
    switch (query) {
    case 31:
        return (s32)(view->relativeYaw * 65536.0f);
    case 30:
        return (s32)(view->yaw * 65536.0f);
    case 29:
        return (&gCameraPointViews)[args[2] * 0x24];
    case 32:
        pose = gCameraPoints;
        pose = &pose[args[2] & 0xFFF];
        dx = view->position.x - pose->x;
        dz = view->position.z - pose->z;
        return (s32)sqrtf(dx * dx + dz * dz);
    case 33:
        actor = actor_find_by_spawn_index(args[2] & 0xFFF);
        if (actor == 0) return -1;
        angle = view->yawRadians + 1.5707964f;
        direction[0] = sinf(angle);
        direction[1] = 0.0f;
        direction[2] = cosf(angle);
        vector_subtract(&view->position, actor + 0x14, offset);
        offset[1] = 0.0f;
        if (vector_dot(direction, offset) >= 0.0f) {
            result = -1;
        } else {
            result = 1;
        }
        return result;
    default:
        goto fail;
    }
fail:
    return 0;
}



void vector_normalize_or_zero(void *, void *);

void camera_point_view_move_back(s32 viewIndex) {
    Camera *view;
    f32 direction[5];

    view = &gCameras[viewIndex];
    if (gCameraPointViewActive != 0) {
        vector_subtract(&view->focus, &view->position, direction + 2);
        vector_normalize_or_zero(direction + 2, direction + 2);
        view->focus.x += direction[2] * -2.5f * (f32)gCameraPointViewSpeeds[viewIndex];
        view->focus.y += direction[3] * -2.0f * (f32)gCameraPointViewSpeeds[viewIndex];
        view->focus.z += direction[4] * -2.5f * (f32)gCameraPointViewSpeeds[viewIndex];
        view->position.x += direction[2] * -2.5f * (f32)gCameraPointViewSpeeds[viewIndex];
        view->position.y += direction[3] * -2.0f * (f32)gCameraPointViewSpeeds[viewIndex];
        view->position.z += direction[4] * -2.5f * (f32)gCameraPointViewSpeeds[viewIndex];
    }
}
