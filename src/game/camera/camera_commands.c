#include "types.h"
#include <PR/os_cont.h>
#include "game_functions.h"
#include "game_vec.h"
#include "game_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/camera_commands.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

s32 event_script_query(s32, s32, s32, ...);
void camera_push_command(void *, s32, void *);
ViewCommand *camera_command_next(u8 *);
s32 camera_command_is_empty(void *);
void camera_shake_stop(Camera *);
void sight_remove(void *);
void sight_create_for_action(Camera *, s32);
void camera_leave_first_person(void *);
void camera_follow_actor(u8 *);
void camera_apply_zone(void *);
void zone_update_all(s32);
void zone_check_actor(void *);
void camera_update_angle_offsets(void *, f32 *, f32 *);
void camera_run_movement_mode(void *);
void camera_start_blend(void *, s32, f32);
f32 cosf(f32);
f32 sinf(f32);
f32 math_angle_difference(f32, f32);
void view_set_field_of_view(s32, f32, f32, f32, f32);
void view_update_light_direction(s32);
void collision_query_ground_in_range(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void camera_update_special_flags(u8 *);

/* This unit's complete .data section, 0x80089520-0x80089550. camera_setup also
 * writes gCameraIgnoredSceneEnds, gCameraSceneFirstPersonView and gCameraSceneAimState, and camera_point_views reads
 * gCameraIgnoredSceneEnds.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 gCameraIgnoredSceneEnds = 0;
s32 gCameraSceneFirstPersonView[] = { 0, 0, 0, 0 };
s32 gCameraSceneAimState[] = { 0, 0, 0, 0 };
Vec3f gCameraShotInitialOffset = { 0.0f, 0.0f, -400.0f };

void camera_process_commands(Camera *camera) {
    ViewCommand *command;

    camera->zoneCommandReceived = 0;
    if (camera->heldZone != 0 && camera_command_is_empty(camera) != 0) {
        if (event_script_query(1, camera->heldZone, 6, 0x9000) != 0 && camera->lastMagnitudesZone != 0) {
            camera_push_command(camera, 1, &gZones[camera->heldZone & 0xFFF]);
            camera->zoneIndex = camera->heldZone & 0xFFF;
        } else {
            camera->heldZone = 0;
            camera->lastMagnitudesZone = 0;
        }
    }
    if (camera_command_is_empty(camera) != 0) {
        if (camera->movementMode & 1) {
            camera_restore_mode(camera, CAMERA_SLOT_FIXED);
        }
    } else {
        while (camera_command_is_empty(camera) == 0) {
            command = camera_command_next((u8 *)camera);
            switch (command->type) {
            case 5:
                camera->actorContext = camera->actorExtension->currentAction;
                if (camera->actorContext == 0) {
                    camera_restore_mode(camera, CAMERA_SLOT_AIM);
                    camera->actorExtension->aimState = 0;
                    camera->actorExtension->firstPersonView = 0;
                    camera->sideHitsClear = 1;
                    camera->clearDepthFrames = 2;
                    camera->actorExtension->aimState = 0;
                    camera->aiming = 0;
                    camera_leave_first_person(camera);
                    gCameraSceneFirstPersonView[camera->viewIndex] = 0;
                    gCameraSceneAimState[camera->viewIndex] = 0;
                } else {
                    gCameraSceneFirstPersonView[camera->viewIndex] = camera->actorExtension->firstPersonView;
                    gCameraSceneAimState[camera->viewIndex] = camera->actorExtension->aimState;
                }
                camera_shake_stop(camera);
                if (camera->aimOnTarget != 0) {
                    sight_remove(camera);
                    camera->aimOnTarget = 0;
                }
                gCameraSceneBackups[command->data.index] = gCameras[camera->viewIndex];
                camera_save_mode(camera, 0x40000, 0, 0, CAMERA_SLOT_CUTSCENE);
                camera->specialFlags |= 4;
                camera->returnYaw = -1.0f;
                break;
            case 6:
                camera->actorContext = camera->actorExtension->currentAction;
                if (gCameraIgnoredSceneEnds != 0) {
                    gCameraIgnoredSceneEnds--;
                } else if (camera->movementMode == 0x40000) {
                    f32 angle;

                    angle = camera->returnYaw;
                    if (gCameraSceneReturnYaw != 999.0f) {
                        angle = gCameraSceneReturnYaw;
                        gCameraSceneReturnYaw = 999.0f;
                    }
                    camera_restore_mode(camera, CAMERA_SLOT_CUTSCENE);
                    if (gCutsceneWasSkipped != 0) {
                        camera->blend.endYaw = 999.0f;
                        camera->blend.duration = 0;
                        camera->blend.stage = 0;
                    }
                    if (camera->blend.duration == 0) {
                        gCameras[camera->viewIndex] = gCameraSceneBackups[command->data.index];
                        camera->controller = gPlayerControllers[camera->viewIndex];
                        camera->pressedButtons = gControllerPressed[camera->viewIndex];
                        camera->actorContext = camera->actorExtension->currentAction;
                        camera->snapUpdates = 1;
                        camera_apply_zone(camera);
                        if (gCameraSceneAimState[camera->viewIndex] != 0) {
                            camera->pressedButtons |= 0x10;
                            camera->controller->button |= 0x10;
                            angle = camera->unk_774;
                        } else if (gCameraSceneFirstPersonView[camera->viewIndex] != 0) {
                            if ((camera->actorContext == 0xC && camera->actor->animationId.uh != 0x76) ||
                                camera->actorContext == 0x1B || (camera->controller->button & 0x10)) {
                                camera->pressedButtons |= 0x10;
                                camera->controller->button |= 0x10;
                                camera->actorExtension->firstPersonView = gCameraSceneFirstPersonView[camera->viewIndex];
                                sight_create_for_action(camera, camera->actorContext);
                                angle = camera->unk_774;
                            } else {
                                camera->actorExtension->aimState = 0;
                                camera->aiming = 0;
                                gCameraSceneFirstPersonView[camera->viewIndex] = 0;
                                gCameraSceneAimState[camera->viewIndex] = 0;
                                camera_leave_first_person(camera);
                            }
                        } else {
                            camera->actorExtension->aimState = 0;
                            camera->aiming = 0;
                            camera_leave_first_person(camera);
                        }
                        camera_follow_actor((u8 *)camera);
                        if (camera->specialFlags & 2) {
                            angle = camera->actor->yaw - 180.0f;
                        }
                        camera->yaw = angle;
                        camera->yawRadians = angle * 0.017453292f;
                        camera->savedLookAt = camera->lookAt;
                        camera->savedPosition = camera->position;
                        camera->previousLookAt = camera->lookAt;
                        camera->previousPosition = camera->position;
                        zone_update_all(gFrameTicks);
                        zone_check_actor(&gActors[camera->viewIndex]);
                        camera_apply_zone(camera);
                        camera_update_angle_offsets(camera, NULL, NULL);
                        camera_run_movement_mode(camera);
                        camera_follow_actor((u8 *)camera);
                        camera->specialFlags |= 4;
                        camera->focusFollowFraction = 0.0f;
                        camera->focusFollowFractionVelocity = 0.0f;
                        camera->holdUntilActorMoves = 1;
                        camera->snapUpdates = 1;
                        camera->targetFocusFollowFraction = 1.0f;
                    } else {
                        camera->controller = gPlayerControllers[camera->viewIndex];
                        camera->pressedButtons = gControllerPressed[camera->viewIndex];
                        camera_start_blend(camera, gCutsceneBlendDuration, gCutsceneBlendYaw);
                        camera->snapUpdates = 0;
                    }
                }
                break;
            case 8: {
                CameraPacket *setting = command->data.packet;

                camera->returnYaw = setting->returnYaw;
            } break;
            case 9:
                camera->waterYOverride = *command->data.value;
                break;
            case 10: {
                CameraPacket *setting = command->data.packet;

                camera->blend.duration = setting->blendDuration;
                if (setting->returnYaw == 999.0f) {
                    camera->blend.endYaw = camera->actor->yaw - 180.0f;
                } else {
                    camera->blend.endYaw = setting->returnYaw;
                }
            } break;
            case 7: {
                CameraPacket *shot = command->data.packet;
                f32 surface;
                Vec3f offset;
                f32 angle;
                // RULE-EXCEPTION: frame/constant, the reference multiplies by 1.0 (lui/mtc1 0x3F800000, mul.s at 0x1512963C) and reserves its home; a 1.0f literal or no multiply scores 1133 (1085 with an unused scale declaration); an unused declaration with (f32)1 also scores 0
                f32 scale = 1.0f;
                f32 yaw;

                camera->position.x = shot->position.x;
                camera->position.y = shot->position.y;
                camera->position.z = shot->position.z;
                if (shot->unk_0 == 0 || shot->unk_0 == 2) {
                    camera->focus.x = shot->unk_20;
                    camera->focus.y = shot->unk_24;
                    camera->focus.z = shot->unk_28;
                    camera->fovOffsetX = shot->unk_30;
                    camera->fovOffsetY = shot->unk_34;
                    camera->targetFovOffsetX = shot->unk_30;
                    camera->targetFovOffsetY = shot->unk_34;
                    camera->lookAt = camera->focus;
                    camera->roll = shot->unk_2C;
                    camera->pitchOffset = 0.0f;
                    camera->yawOffset = 0.0f;
                    camera->addedPitch = 0.0f;
                } else {
                    offset = gCameraShotInitialOffset;
                    while (shot->unk_20 > 180.0f) {
                        shot->unk_20 -= 360.0f;
                    }
                    while (shot->unk_24 > 180.0f) {
                        shot->unk_24 -= 360.0f;
                    }
                    while (shot->unk_28 > 180.0f) {
                        shot->unk_28 -= 360.0f;
                    }
                    camera->roll = shot->unk_20;
                    angle = shot->unk_24 * 0.017453292f;
                    offset.y = sinf(angle) * -offset.z;
                    offset.z = cosf(angle) * offset.z;
                    if (gCameraSnapFrames[0] != 0) {
                        camera->yaw = shot->unk_28;
                        camera->viewYaw = shot->unk_28;
                        camera->yawRadians = camera->yaw * 0.017453292f;
                        camera->viewYawRadians = camera->viewYaw * 0.017453292f;
                    } else {
                        // RULE-EXCEPTION: interchangeable dead store, the else arm loads yaw (lwc1 $f12,0x37C($s1) at 0x15129620) for the join; no else arm scores 660; angle or scale as the target also scores 0
                        yaw = camera->yaw;
                    }
                    yaw = camera->yaw;
                    yaw += math_angle_difference(camera->yaw, shot->unk_28) * scale;
                    yaw *= 0.017453292f;
                    offset.x = sinf(yaw) * offset.z;
                    offset.z = cosf(yaw) * offset.z;
                    offset.x += shot->position.x;
                    offset.y += shot->position.y;
                    offset.z += shot->position.z;
                    camera->fovOffsetX = shot->unk_2C;
                    camera->fovOffsetY = shot->unk_30;
                    camera->targetFovOffsetX = shot->unk_2C;
                    camera->targetFovOffsetY = shot->unk_30;
                    camera->focus.x = offset.x;
                    camera->focus.y = offset.y;
                    camera->focus.z = offset.z;
                    camera->lookAt = camera->focus;
                    camera->pitchOffset = 0.0f;
                    camera->yawOffset = 0.0f;
                    camera->addedPitch = 0.0f;
                }
                if (gCutsceneState[shot->unk_4] == 1) {
                    gCutsceneFovOffset = shot->fovOffset;
                    view_set_field_of_view(camera->viewIndex, camera->fovOffsetX, camera->fovOffsetY, 1.0f, 0.0f);
                }
                if (gCameraSnapFrames[0] != 0) {
                    view_update_light_direction(0);
                }
                if (gPaused == 0) {
                    collision_query_ground_in_range((s32)&camera->floorTriangle, (s32)&camera->floorVertices, &surface,
                                 (s32)&camera->waterY, (s32)&camera->attributes, 0, camera->position.x,
                                 camera->position.y, camera->position.z, camera->position.y, 0, 0, -10000.0f,
                                 camera->position.y);
                    camera_update_special_flags((u8 *)camera);
                }
            } break;
            case 1:
                camera->zoneSubtype = command->data.point->subType;
                camera->unk_718 = command->data.point->unk_18.w;
                camera->unk_71C = command->data.point->unk_1C.w;
                camera->unk_704 = command->data.point->unk_20;
                camera->zoneX = command->data.point->x;
                camera->zoneY = command->data.point->y;
                camera->zoneZ = command->data.point->z;
                camera->zoneRadius = command->data.point->halfWidth;
                camera->unk_714 = command->data.point->height;
                camera->halfDepth = command->data.point->halfDepth;
                camera->zoneCosPitch = command->data.point->cosPitch;
                camera->zoneSinPitch = command->data.point->sinPitch;
                camera->zoneCosYaw = command->data.point->cosYaw;
                camera->zoneSinYaw = command->data.point->sinYaw;
                camera->zoneCommandReceived = 1;
                break;
            default:
                break;
            }
        }
    }
}
