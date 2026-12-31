#include "types.h"
#include <PR/os_cont.h>
#include "game_functions.h"
#include "game_render_view.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/camera/camera_camera.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_beta_camera_rope_bee.md
 */

/* Target distance and default height of each distance preset (Camera.distancePreset), which
 * camera_apply_distance_preset reads. The presets in use are 1 to 3. That function turns preset 0 into 4 and then
 * reads a fifth row, which is past this table: the two words there are the first two literals of
 * this unit.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 gCameraDistancePresets[4][2] = { { 267.0f, 100.0f }, { 247.0f, 100.0f }, { 370.0f, 185.0f }, { 530.0f, 400.0f } };

s32 player_get_stat(s16, s16);
void camera_update(Camera *);
void camera_update_zoom(Camera *);

void camera_build_view_matrix(void *);

void camera_update_all(void) {
    f32 scale = (f32)gFrameTicksUnscaled * 0.016666668f;
    s32 i;
    Camera *camera;

    for (i = 0; gViewLastIndex >= i; i = (s16)(i + 1)) {
        camera = &gCameras[i];
        if (player_get_stat((s16)i, 0) != 0 || i == 0) {
            camera->timeStep = scale;
            if (gPaused == 0 || gCutsceneState[0] != 0 || gCameraPointViewActive != 0) {
                camera_restore_mode(camera, CAMERA_SLOT_PAUSE);
                camera_update(camera);
            } else {
                camera_save_mode(camera, 0x2000, 0, camera->angleOffsetPreset, CAMERA_SLOT_PAUSE);
                camera_build_view_matrix(camera);
            }
        }
    }
    gCameraFrameCount++;
}
void camera_point_view_move_back(s32);
void view_set_field_of_view(s32, f32, f32, f32, f32);
void camera_store_pan_direction(Camera *);
void camera_update_mode_index(Camera *);
void camera_update_angles(Camera *);
void camera_update_sway(Camera *);
void camera_follow_actor(Camera *);
void camera_leave_first_person(Camera *);
void camera_run_movement_mode(Camera *);
s32 camera_run_exclusive_mode(Camera *);
void camera_before_aim_mode_noop(s32);
void camera_update_obstacle_scan(void *);
void camera_ease_control_yaw(void *);
void camera_before_swim_mode_noop(s32);
void camera_run_level_update(void *, void *);

void camera_update_angle_offsets(void *, void *, void *);
void camera_process_commands(void *);
void camera_resolve_collision(void *);
void camera_update_control_yaw(void *);
void camera_apply_keep_out(void *);
void camera_orbit_from_buttons(void *);
void camera_shake_update(Camera *);
void camera_apply_zone(void *);
void camera_update_front_view(Camera *);
void camera_filter_buttons(Camera *);
void camera_force_aim_button();
void camera_finish_update();
void camera_update_aim_mode(Camera *);
void camera_update_swim_mode(Camera *);

void camera_update(Camera *arg0) {
    f32 var_fv0;
    f32 blend;
    f32 x;
    f32 y;
    s32 flags;

    if (arg0->snapUpdates) {
        arg0->savedLookAt = arg0->lookAt;
        arg0->savedPosition = arg0->position;
    }
    if (arg0->actorExtension != NULL && arg0->aiming != 3 && (arg0->movementMode != 0x100 || arg0->aiming != 0)) {
        arg0->actorContext = arg0->actorExtension->currentAction;
    }
    if (gCameraSnapFrames[arg0->viewIndex] != 4) {
        arg0->specialFlags &= ~4;
    }
    if (!(arg0->movementMode & 0x400000)) {
        arg0->lookAt = arg0->savedLookAt;
        arg0->position = arg0->savedPosition;
    }
    arg0->controller = gPlayerControllers[arg0->viewIndex];
    arg0->pressedButtons = gControllerPressed[arg0->viewIndex];
    arg0->previousPosition = arg0->position;
    arg0->unk358 = arg0->unk35C;
    arg0->previousLookAt = arg0->lookAt;
    if (arg0->snapUpdates) {
        arg0->fovOffsetX = arg0->targetFovOffsetX;
        arg0->fovOffsetY = arg0->targetFovOffsetY;
    } else {
        x = arg0->fovOffsetX;
        y = arg0->fovOffsetY;
        blend = 0.1f;
        arg0->fovOffsetX += (arg0->targetFovOffsetX - x) * blend;
        arg0->fovOffsetY += (arg0->targetFovOffsetY - y) * blend;
    }
    if (arg0->movementMode & 0x100) {
        var_fv0 = 16.0f;
    } else {
        var_fv0 = 0.0f;
    }
    view_set_field_of_view(arg0->viewIndex, arg0->fovOffsetX, arg0->fovOffsetY,
                           gViews[arg0->viewIndex].projectionScale, var_fv0);
    camera_point_view_move_back(arg0->viewIndex);
    camera_update_front_view(arg0);
    camera_process_commands(arg0);
    camera_filter_buttons(arg0);
    if (arg0->actorExtension->deathStage != 0 && arg0->actorExtension->firstPersonView != 0) {
        camera_leave_first_person(arg0);
    }
    if (camera_run_exclusive_mode(arg0) == 0) {
        flags = arg0->availableModes;
        if ((flags & 0x08000000) && !(flags & 0x400)) {
            camera_apply_zone(arg0);
        }
        camera_run_level_update(arg0, (void *)gLevel);
        camera_follow_actor(arg0);
        camera_force_aim_button(arg0);
        camera_before_aim_mode_noop((s32)arg0);
        camera_update_aim_mode(arg0);
        camera_update_mode_index(arg0);
        flags = arg0->availableModes;
        if (!(flags & 0x08000000) && !(flags & 0x400)) {
            camera_apply_zone(arg0);
        }
        camera_update_zoom(arg0);
        camera_before_swim_mode_noop((s32)arg0);
        camera_update_swim_mode(arg0);
        camera_run_movement_mode(arg0);
        if (arg0->snapUpdates) {
            camera_update_angles(arg0);
            camera_update_relative_yaw(arg0);
            camera_run_movement_mode(arg0);
            camera_run_movement_mode(arg0);
        }
        camera_store_pan_direction(arg0);
        if ((arg0->availableModes & 2) && arg0->actorExtension->deathStage == 0) {
            camera_orbit_from_buttons(arg0);
        }
        camera_update_angles(arg0);
        camera_update_sway(arg0);
        camera_shake_update(arg0);
        camera_update_control_yaw(arg0);
        camera_update_obstacle_scan(arg0);
        camera_apply_keep_out(arg0);
        camera_resolve_collision(arg0);
        if (arg0->snapUpdates) {
            camera_update_control_yaw(arg0);
            camera_update_obstacle_scan(arg0);
            camera_apply_keep_out(arg0);
            camera_resolve_collision(arg0);
        }
        camera_update_angles(arg0);
        camera_update_relative_yaw(arg0);
        if (arg0->blend.stage == 0) {
            camera_update_angle_offsets(arg0, NULL, NULL);
        }
        camera_ease_control_yaw(arg0);
        camera_finish_update(arg0);
    }
}

void camera_update_relative_yaw(Camera *camera) {
    f32 relativeYaw;
    WorldVector direction;

    if ((camera->zoneCommandApplied != 0) && ((camera->zoneSubtype == 10) || (camera->zoneSubtype == 14))) {
        f32 hi = 360.0f;
        vector_subtract(&camera->facedPoint, &camera->focus, &direction);
        camera->relativeYaw = camera->yaw - vector_get_yaw_degrees(&direction.x);
    } else {
        relativeYaw = (camera->actor->yaw - camera->yaw) - 180.0f;
        if (relativeYaw < 0.0f) {
            do {
                relativeYaw += 360.0f;
            } while (relativeYaw < 0.0f);
        }
        camera->relativeYaw = relativeYaw;
    }
    if (camera->relativeYaw < -360.0f) {
        do {
            camera->relativeYaw += 360.0f;
        } while (camera->relativeYaw < -360.0f);
    }
}
void math_spring_to_target(f32 *, f32, f32 *, f32, f32, f32);
void camera_start_aim(void *);
s32 camera_test_actor_depth(void *);

void camera_update_aim_mode(Camera *camera) {
    Actor *target;
    ActorExtension *other;
    u16 *status;
    s32 first_flag;
    s32 second_flag;
    s32 special;
    s32 blocked;

    target = camera->actor;
    first_flag = camera->specialFlags & 0x100;
    second_flag = camera->specialFlags & 0x200;
    special = target->stunned != 0 && camera->actorContext != 9 && camera->actorContext != 0x38 && camera->actorContext != 0x39 &&
        camera->actorContext != 0x3B && camera->actorContext != 0x37 && camera->actorContext != 0x15 && camera->actorContext != 0x26 && camera->actorContext != 0x3A;
    blocked = (camera->movementMode & 0x80) != 0 ||
        (camera->availableModes & 0x1000000) != 0 ||
        (target->heightAboveGround != 0.0f && target->in_water == 0 &&
         camera->actorExtension->climbRope == NULL &&
         first_flag == 0 && second_flag == 0 && camera->actorContext != 3) ||
        (target->parentIndexPlusOne != 0 && first_flag == 0 && second_flag == 0) ||
        special != 0 || camera_test_actor_depth(camera) != 0 ||
        (target = camera->actor)->health == 0 ||
        (((other = camera->actorExtension)->transport & 0xF) == 1 && target->xz_velocity > 15.0f) ||
        other->onFire != 0;
    if ((camera->controller->button & 0x10) && blocked == 0) {
        if ((camera->pressedButtons & 0x10) &&
            camera_save_mode(camera, 0x100, 4, camera->angleOffsetPreset, CAMERA_SLOT_AIM) != 0) {
            camera_start_aim(camera);
        }
    } else {
        if (camera->movementMode == 0x100 && camera->aiming == 0) {
            camera_restore_mode(camera, CAMERA_SLOT_AIM);
            camera->actorExtension->aimState = 0;
            camera->actorExtension->firstPersonView = 0;
            status = &camera->controller->button;
            camera->sideHitsClear = 1;
            camera->clearDepthFrames = 2;
            camera->pressedButtons &= ~0x10;
            *status &= ~0x10;
        }
        if (camera->movementMode == 0x100 || camera->aiming != 0) {
            status = &camera->controller->button;
            camera->pressedButtons &= ~0x10;
            *status &= ~0x10;
        }
        camera->actorExtension->aimState = camera->aiming;
        if (camera->aiming != 0 || camera->aiming == 3) {
            math_spring_to_target(&camera->offsetX, 0.0f, &camera->offsetVelocityX,
                4.0f, 9.0f, camera->timeStep);
            math_spring_to_target(&camera->offsetZ, 0.0f, &camera->offsetVelocityZ,
                4.0f, 9.0f, camera->timeStep);
        }
        if (camera->movementMode != 0x100 && camera->aiming != 0) {
            camera->aiming = 0;
        }
    }
}
void camera_store_pan_direction(Camera *camera) {
    if (camera->availableModes & 2) {
        if ((camera->pressedButtons & 2) && (camera->unk698 == 0)) {
            camera->unk6B0 = -1;
        }
        if ((camera->pressedButtons & 1) && (camera->unk698 == 0)) {
            camera->unk6B0 = 1;
        }
    }
}
void camera_apply_distance_preset(Camera *);
void camera_set_zoom_speeds(f32 *);

void camera_update_zoom(Camera *camera) {
    if (camera->actorExtension->deathStage == 4 && camera->movementMode != 0x40 && camera->pathActive == 0) {
        camera->targetCenterBias = 999.0f;
        camera->distancePreset = 1;
        camera_apply_distance_preset(camera);
        camera->targetSideOffset = 0.0f;
        camera->targetVerticalOffset = 0.0f;
        return;
    }
    if (camera->distanceChangeTicks > 0) {
        camera->distanceChangeTicks -= gFrameTicks;
        if (camera->distanceChangeTicks < 0) {
            camera->distanceChangeTicks = 0;
        }
    } else if ((camera->availableModes & 4) && (camera->pressedButtons & 8) && camera->motion != 4 &&
               (camera->zoneCommandApplied == 0 || camera->zoneSubtype == 4) &&
               // RULE-EXCEPTION: redundant test, the reference tests distancePreset != 1 after the in_water test and again before the loop (0x15123650, 0x1512365C, 0x1512366C)
               (camera->actor->in_water != 1 || camera->distancePreset != 1)) {
        // RULE-EXCEPTION: once-used flag, register-only (tier B;
        // an inverted flag `atFirst = camera->distancePreset == 1; if (!atFirst)` also scores 0):
        // testing camera->distancePreset directly moves the constant 1 from $a1 to $v1 at 0x151235A8 (li a1,1)
        // and scores 230; a block-scoped index local scores 40
        s32 canCycle = camera->distancePreset != 1;

        if (canCycle) {
            do {
                camera->distancePreset -= 1;
                if (camera->distancePreset <= 0) {
                    camera->distancePreset = 3;
                }
            } while (!((1 << camera->distancePreset) & camera->allowedPresets));
            camera_apply_distance_preset(camera);
            camera_set_zoom_speeds((f32 *)camera);
            camera->distanceChangeTicks = 0x14;
        }
    }
}
void camera_water_stay_dry(s32);
void camera_water_stay(s16);
void camera_water_snap_dry(s32);
void camera_water_leave(s16);
void camera_water_enter_at_once(s16);
void camera_water_enter(s16);

void camera_update_special_flags(Camera *camera) {
    s32 wasUnderwater;
    ActorExtension *extension;

    extension = camera->actorExtension;
    wasUnderwater = camera->specialFlags & 1;
    if (extension != NULL) {
        if (extension->climbRope != 0 || (extension->climbZone != 0 && camera->actor->unk137 == 0)) {
            camera->specialFlags |= 0x40;
        } else {
            camera->specialFlags &= ~0x40;
        }
        if (camera->actor->heightAboveGround == 0.0f) {
            camera->specialFlags &= ~0x400;
        }
        extension = camera->actorExtension;
        if (extension->drunkenness != 0 && extension->hangover == 0) {
            camera->specialFlags |= 8;
        } else {
            camera->specialFlags &= ~8;
        }
        if (camera->actorExtension->transport == 2) {
            camera->specialFlags |= 0x80;
        } else {
            camera->specialFlags &= ~0x80;
        }
    }
    if (camera->position.y <= camera->waterY && camera->movementMode != 0x100) {
        camera->specialFlags |= 1;
    } else {
        camera->specialFlags &= ~1;
    }
    if (camera->snapUpdates != 0) {
        if (camera->specialFlags & 1) {
            camera_water_enter_at_once(camera->viewIndex);
            return;
        }
        camera_water_snap_dry(camera->viewIndex);
        camera->stretchPhase = 0.0f;
        return;
    }
    if (!wasUnderwater && (camera->specialFlags & 1)) {
        if ((camera->specialFlags & 4) || (camera->movementMode & 0x40000)) {
            camera_water_enter_at_once(camera->viewIndex);
            return;
        }
        camera_water_enter(camera->viewIndex);
        return;
    }
    if (wasUnderwater && !(camera->specialFlags & 1)) {
        if ((camera->specialFlags & 4) || (camera->movementMode & 0x40000)) {
            camera_water_snap_dry(camera->viewIndex);
            camera->stretchPhase = 0.0f;
            return;
        }
        camera_water_leave(camera->viewIndex);
        camera_apply_distance_preset(camera);
        return;
    }
    if (camera->specialFlags & 1) {
        camera_water_stay(camera->viewIndex);
        return;
    }
    camera_water_stay_dry(camera->viewIndex);
}
void camera_update_mode_index(Camera *);

s32 camera_save_mode(void *cameraData, s32 movementMode, s32 motion, s32 angleOffsetPreset, s32 slot) {
    Camera *camera = cameraData;

    if (camera->savedSlotUsed[slot] == 0) {
        camera->savedMovementModeIndex[slot] = camera->movementModeIndex;
        camera->savedMovementMode[slot] = camera->movementMode;
        camera->unk88[slot] = camera->availableModes;
        camera->unkE0[slot] = camera->motion;
        camera->savedAngleOffsetPreset[slot] = camera->angleOffsetPreset;
        camera->savedDistancePreset[slot] = camera->distancePreset;
        camera->savedAllowedPresets[slot] = camera->allowedPresets;
        camera->movementMode = movementMode;
        camera->motion = motion;
        camera->angleOffsetPreset = angleOffsetPreset;
        camera->savedSlotUsed[slot] = 1;
        camera_update_mode_index(camera);
        return 1;
    }
    return 0;
}
s32 camera_restore_mode(void *camera, s32 slot) {
    if (((Camera *)camera)->savedSlotUsed[slot] != 0) {
        ((Camera *)camera)->movementModeIndex = ((Camera *)camera)->savedMovementModeIndex[slot];
        ((Camera *)camera)->movementMode = ((Camera *)camera)->savedMovementMode[slot];
        ((Camera *)camera)->motion = ((Camera *)camera)->unkE0[slot];
        ((Camera *)camera)->availableModes = ((Camera *)camera)->unk88[slot];
        ((Camera *)camera)->angleOffsetPreset = ((Camera *)camera)->savedAngleOffsetPreset[slot];
        ((Camera *)camera)->distancePreset = ((Camera *)camera)->savedDistancePreset[slot];
        ((Camera *)camera)->allowedPresets = ((Camera *)camera)->savedAllowedPresets[slot];
        camera_apply_distance_preset(camera);
        ((Camera *)camera)->savedSlotUsed[slot] = 0;
        return 1;
    }
    return 0;
}
f32 cosf(f32);
f32 sinf(f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 fabsf(f32);
#pragma intrinsic(fabsf)
void vector_normalize_or_zero(void *, void *);
void math_spring_angle_to_target(void *, f32, void *, f32, f32, f32);
void vector_cross(f32 *, f32 *, f32 *);
f32 vector_dot(f32 *, f32 *);
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);

void camera_update_distance(Camera *camera) {
    f32 angle;
    f32 saved_distance;

    saved_distance = camera->targetDistance;
    camera->distanceBlocked = 0;
    camera->freeDistance = camera->targetDistance;
    if (gCutsceneIsGeneric == 0) {
        if (camera->maxDistance != 0.0f) {
            camera->targetDistance = (camera->maxDistance < camera->targetDistance)
                ? camera->maxDistance : camera->targetDistance;
        }
        if (camera->snapUpdates == 0) {
            if ((camera->specialFlags & 0x10) && (camera->controller->button & 0x10)) {
                camera->targetDistance = 130.0f;
            }
            if ((camera->aiming == 0) && (camera->specialFlags & 0x40)) {
                camera->targetDistance = 420.0f;
            }
            if (camera->movementMode & 0x403) {
                if (camera->pressedButtons & 4) {
                    camera->recenterHeldTicks = 1;
                    camera->recenterTicks = 0xB4;
                    camera->recenterYawVelocity = 0.0f;
                } else if ((camera->controller->button & 4) || camera->recenterHeldTicks) {
                    if (camera->recenterHeldTicks && (camera->controller->button & 4)) {
                        camera->recenterHeldTicks += gFrameTicksUnscaled;
                        camera->recenterHeldTicks = (camera->recenterHeldTicks >= 0x10) ?
                            0xF : camera->recenterHeldTicks;
                    }
                    if (camera->recenterHeldTicks == 0xF) {
                        camera->recenterDistanceSet = 1;
                        camera->distanceChangeTicks = 0x14;
                        camera->targetDistance = 300.0f;
                        camera->targetHeight = 150.0f;
                        math_spring_angle_to_target(&camera->yaw, camera->actor->yaw - 180.0f,
                                                    &camera->recenterYawVelocity, 1.5f, 2.0f, camera->timeStep);
                        if (!(camera->controller->button & 4)) {
                            camera->recenterHeldTicks = 0;
                        }
                    } else {
                        math_spring_angle_to_target(&camera->yaw, camera->actor->yaw - 180.0f,
                                                    &camera->recenterYawVelocity, 2.0f, 4.0f, camera->timeStep);
                    }
                    camera->yawRadians = camera->yaw * 0.017453292f;
                    if ((camera->recenterHeldTicks < 0xF) && !(camera->controller->button & 4)) {
                        if (camera->actorMoved == 0) {
                            camera->recenterTicks -= gFrameTicksUnscaled;
                            if (camera->recenterTicks <= 0) {
                                camera->recenterHeldTicks = 0;
                            } else if (fabsf(camera->yaw - (camera->actor->yaw - 180.0f)) <= 2.0f) {
                                camera->recenterHeldTicks = 0;
                            }
                        } else {
                            camera->recenterHeldTicks = 0;
                        }
                    }
                } else if (camera->recenterDistanceSet != 0) {
                    camera_apply_distance_preset(camera);
                    camera->recenterDistanceSet = 0;
                    camera->recenterHeldTicks = 0;
                }
            }
        } else {
            camera->yawRadians = camera->yaw * 0.017453292f;
        }
        angle = camera->yawRadians;
        if (gFrameTimeDivisor != 0) {
            // RULE-EXCEPTION: R17 `* 1`, the reference multiplies by 1.0f (15123D90 mul.s $ft1, $ft0, $ft2 with $ft0 = 0x3F800000)
            camera->yaw += 1 * camera->spinDirection * gFrameTicksUnscaled;
            angle = camera->yawRadians = camera->yaw * 0.017453292f;
        } else if (random_u32() & 1) {
            camera->spinDirection = -1.0f;
        } else {
            camera->spinDirection = 1.0f;
        }
        if ((camera->actorExtension->climbZone != 0) && (camera->specialFlags & 0x40)) {
            angle = camera->actor->yaw + 180.0f;
            math_spring_angle_to_target(&camera->yaw, angle, &camera->ladderYawVelocity, 2.0f, 4.0f, camera->timeStep);
            angle = camera->yawRadians = camera->yaw * 0.017453292f;
            camera->targetDistance = 530.0f;
        }
        if (camera->movementMode != 0x2000) {
            camera->distance = sqrtf((camera->position.x - camera->lookAt.x) *
                (camera->position.x - camera->lookAt.x) + (camera->position.z - camera->lookAt.z) *
                (camera->position.z - camera->lookAt.z));
            if ((camera->aiming != 0) || (camera->snapUpdates != 0) || (camera->actor->unk102 != 0) ||
                (!(camera->availableModes & 0x1000) && (camera->pathActive == 0) &&
                !(camera->availableModes & 0x40000) && !(camera->specialFlags & 0x80))) {
                f32 direction[3];
                s16 triangle[9];
                f32 hit_z;
                f32 hit_y;
                f32 hit_x;
                f32 hit_distance;
                f32 forward_z;
                s16 side_triangle[9];
                f32 offset_z;
                s32 mode;
                f32 offset_x;
                f32 edge_a[3];
                f32 edge_b[3];
                f32 normal[3];
                f32 side_hit_z;
                f32 side_hit_y;
                f32 side_hit_x;
                f32 side_hit_distance;
                f32 old_distance;
                f32 vertex_a[3];
                f32 vertex_b[3];
                f32 vertex_c[3];

                direction[0] = sinf(camera->yawRadians);
                direction[1] = 0.0f;
                forward_z = cosf(camera->yawRadians);
                direction[2] = forward_z;
                if ((collision_cast_ray(camera->focus.x, camera->focus.y + 140.0f, camera->focus.z, direction[0],
                    direction[1], forward_z, 0, triangle, &hit_x, &hit_y, &hit_z, &hit_distance, 0, 0,
                    camera->targetDistance + 30.0f) != 0) && (hit_distance < camera->targetDistance)) {
                    offset_x = camera->targetDistance * sinf(camera->yawRadians + 3.1415927f);
                    offset_z = camera->targetDistance * cosf(camera->yawRadians + 3.1415927f);
                    vertex_a[0] = triangle[0];
                    vertex_a[1] = triangle[1];
                    vertex_a[2] = triangle[2];
                    vertex_b[0] = triangle[3];
                    vertex_b[1] = triangle[4];
                    vertex_b[2] = triangle[5];
                    vertex_c[0] = triangle[6];
                    vertex_c[1] = triangle[7];
                    vertex_c[2] = triangle[8];
                    vector_subtract(vertex_a, vertex_b, edge_a);
                    vector_subtract(vertex_a, vertex_c, edge_b);
                    vector_cross(edge_b, edge_a, normal);
                    vector_normalize_or_zero(normal, normal);
                    if (0.325322f < vector_dot(direction, normal)) {
                        if (collision_cast_ray(camera->focus.x - offset_x, camera->focus.y + 140.0f,
                            camera->focus.z - offset_z, offset_x, 0.0f, offset_z, 0, side_triangle, &side_hit_x,
                            &side_hit_y, &side_hit_z, &side_hit_distance, 0, 0, camera->targetDistance + 30.0f) != 0) {
                            f32 hit_spread = sqrtf((side_hit_x - hit_x) * (side_hit_x - hit_x) + (side_hit_z - hit_z) * (side_hit_z - hit_z));
                            if ((hit_spread < 1.0f) || (camera->specialFlags & 0x10) ||
                                ((mode = camera->actorContext) == 0xC) || (mode == 9) || (mode == 0x38) ||
                                (mode == 0x39) || (mode == 0x37) || (mode == 0x3B) || (mode == 0x12) ||
                                (mode == 0x15) || (mode == 0x26) || (mode == 0x3A) || (camera->snapUpdates != 0)) {
                                old_distance = camera->targetDistance;
                                if (camera->aiming != 0) {
                                    hit_distance -= 16.0f;
                                } else {
                                    hit_distance -= 12.0f;
                                }
                                hit_distance = (hit_distance < 50.0f) ? 50.0f : hit_distance;
                                camera->targetDistance = (hit_distance < camera->targetDistance) ?
                                    hit_distance : camera->targetDistance;
                                if (camera->actorContext == 3) {
                                    camera->targetHeight = camera->targetHeight *
                                        (camera->targetDistance / old_distance);
                                    if (camera->specialFlags & 0x10) {
                                        camera->targetHeight = (camera->targetHeight < camera->lookAt.y -
                                            camera->baseY) ? camera->lookAt.y - camera->baseY : camera->targetHeight;
                                    }
                                }
                                camera->freeDistance = hit_distance;
                                camera->distanceBlocked = 1;
                            }
                        }
                    }
                }
            }
            if (camera->blend.stage != 0) {
                camera->targetDistance = gCameraBlendDistance;
            }
            if (camera->snapUpdates != 0) {
                camera->distance = camera->targetDistance;
                camera->distanceVelocity = 0.0f;
                if (camera->availableModes & 0x200000) {
                    if (camera->movementMode & 0x40) {
                        camera->targetFollowRate = 1.0f;
                        camera->easedFollowRate = 1.0f;
                        camera->targetFollowResponse = 2.0f;
                        camera->easedFollowResponse = 2.0f;
                    } else {
                        camera->targetFollowResponse = 8.0f;
                        camera->easedFollowResponse = 8.0f;
                        camera->targetFollowRate = 6.0f;
                        camera->easedFollowRate = 6.0f;
                    }
                    camera->followRateVelocity = 0.0f;
                    camera->followResponseVelocity = 0.0f;
                }
            } else {
                if ((camera->distanceChangeTicks != 0) || (camera->movementMode & 0x100) ||
                    ((camera->movementMode & 0x80) && (camera->controller->button & 0x10))) {
                    camera->followRate = 6.0f;
                    camera->followResponse = 10.0f;
                } else if ((gMultiplayer != 0) || (camera->availableModes & 0x200000)) {
                    if (camera->movementMode & 0x40) {
                        camera->targetFollowRate = 1.0f;
                        camera->targetFollowResponse = 2.0f;
                    } else {
                        camera->targetFollowRate = 6.0f;
                        camera->targetFollowResponse = 8.0f;
                    }
                    math_spring_to_target(&camera->easedFollowRate, camera->targetFollowRate,
                                          &camera->followRateVelocity, 1.0f, 2.0f, camera->timeStep);
                    math_spring_to_target(&camera->easedFollowResponse, camera->targetFollowResponse,
                                          &camera->followResponseVelocity, 1.0f, 2.0f, camera->timeStep);
                    camera->followRate = camera->easedFollowRate;
                    camera->followResponse = camera->easedFollowResponse;
                } else if ((camera->actor->unk102 != 0) || (camera->recenterDistanceSet != 0) ||
                    ((camera->pathActive != 0) && (camera->pathFlags & 0x40))) {
                    camera->followRate = 6.0f;
                    camera->followResponse = 8.0f;
                } else if ((camera->pressedButtons & 3) || (camera->movementMode & 0x40)) {
                    camera->followRate = 1.0f;
                    camera->followResponse = 2.0f;
                } else {
                    camera->followRate = 2.0f;
                    camera->followResponse = 3.0f;
                }
                if (gFrameTimeDivisor == 0) {
                    if (camera->distanceBlocked != 0) {
                        if ((camera->aiming != 0) || (gMultiplayer != 0)) {
                            math_spring_to_target(&camera->distance, camera->targetDistance, &camera->distanceVelocity,
                                                  8.0f, 10.0f, camera->timeStep);
                        } else {
                            math_spring_to_target(&camera->distance, camera->targetDistance, &camera->distanceVelocity,
                                                  6.0f, 8.0f, camera->timeStep);
                        }
                    } else {
                        math_spring_to_target(&camera->distance, camera->targetDistance, &camera->distanceVelocity,
                                              camera->followRate, camera->followResponse, camera->timeStep);
                    }
                } else if ((gCameraKeepOutDistance == 0.0f) && ((camera->collisionFree != 0) ||
                    (camera->actor->unk102 != 0))) {
                    math_spring_to_target(&camera->distance, 200.0f, &camera->distanceVelocity,
                                          4.0f, 8.0f, camera->timeStep);
                } else {
                    math_spring_to_target(&camera->distance, 200.0f, &camera->distanceVelocity,
                                          0.5f, 1.0f, camera->timeStep);
                }
            }
            camera->position.x = (sinf(angle) * camera->distance) + camera->lookAt.x;
            camera->position.z = cosf(angle) * camera->distance + camera->lookAt.z;
            camera->distance = sqrtf((camera->position.x - camera->lookAt.x) *
                (camera->position.x - camera->lookAt.x) + (camera->position.z - camera->lookAt.z) *
                (camera->position.z - camera->lookAt.z));
            if ((2.0f * camera->targetDistance) < camera->distance) {
                if ((camera->controller->button & 3) && (gMultiplayer == 0)) {
                    camera->controller->button &= 0xFFFC;
                    camera->pressedButtons &= 0xFFFC;
                }
            }
            camera->targetDistance = saved_distance;
        }
    }
}

void camera_set_second_actor(Camera *camera, s32 secondActorIndex) {
    if (secondActorIndex != 0) {
        camera->secondActorIndex = secondActorIndex;
        camera->secondActor = &gActors[secondActorIndex];
    } else {
        camera->secondActorIndex = 0;
        camera->secondActor = 0;
    }
}
f32 cosf(f32);
f32 sinf(f32);
void math_spring_to_target(f32 *, f32, f32 *, f32, f32, f32);
void camera_update_angles(Camera *);

void camera_update_focus(Camera *camera) {
    Actor *target;
    ActorExtension *extension;
    s32 state;
    f32 offset_x;
    f32 offset_z;

    if (camera->blend.stage == 0) {
        extension = camera->actorExtension;
        if (extension != NULL) {
            state = ((s32)extension->climbRope | extension->climbZone) & 0xFF;
        } else {
            state = 0;
        }
        if (state != 0) {
            camera->targetFocusFollowFraction = 0.25f;
        } else {
            camera->targetFocusFollowFraction = 1.0f;
        }
        if (camera->snapUpdates != 0) {
            camera->focusFollowFraction = camera->targetFocusFollowFraction;
            camera->focusFollowFractionVelocity = 0.0f;
        } else {
            math_spring_to_target(&camera->focusFollowFraction, camera->targetFocusFollowFraction,
                &camera->focusFollowFractionVelocity, camera->followRate * 0.25f,
                camera->followResponse * 0.25f, camera->timeStep);
        }
        if (camera->secondActorIndex != 0) {
            if (camera->snapUpdates != 0) {
                target = camera->actor;
                camera->focus.x = (target->x_position + camera->secondActor->x_position) * 0.5f;
                camera->focus.y = (target->y_position + camera->secondActor->y_position) * 0.5f;
                camera->focus.z = (target->z_position + camera->secondActor->z_position) * 0.5f;
            } else {
                target = camera->actor;
                camera->focus.x = camera->focus.x + ((target->x_position + camera->secondActor->x_position) * 0.5f - camera->focus.x) * camera->focusFollowFraction;
                camera->focus.y = (target->y_position + camera->secondActor->y_position) * 0.5f;
                camera->focus.z = camera->focus.z + ((target->z_position + camera->secondActor->z_position) * 0.5f - camera->focus.z) * camera->focusFollowFraction;
            }
        } else {
            if (camera->snapUpdates != 0) {
                target = camera->actor;
                camera->focus.x = target->x_position;
                camera->focus.z = target->z_position;
            } else {
                target = camera->actor;
                camera->focus.x = camera->focus.x + (target->x_position - camera->focus.x) * camera->focusFollowFraction;
                camera->focus.z = camera->focus.z + (target->z_position - camera->focus.z) * camera->focusFollowFraction;
            }
            camera->focus.y = target->y_position;
        }
        if (camera->focusSideOffset != 0 || camera->targetFocusSideOffset != 0) {
            if (camera->snapUpdates != 0) {
                camera->focusSideOffset = camera->targetFocusSideOffset;
                camera->focusSideOffsetVelocity = 0.0f;
            } else {
                math_spring_to_target(&camera->focusSideOffset, camera->targetFocusSideOffset, &camera->focusSideOffsetVelocity,
                    4.0f, 6.0f, camera->timeStep);
            }
            offset_x = camera->focusSideOffset * sinf(camera->yawRadians - 1.5707964f);
            offset_z = camera->focusSideOffset * cosf(camera->yawRadians - 1.5707964f);
            camera->focus.x += offset_x;
            camera->focus.z += offset_z;
        }
        camera->lookAt.x = camera->focus.x;
        camera->lookAt.z = camera->focus.z;
        camera_update_angles(camera);
    }
}
f32 cosf(f32);                             /* extern */
f32 sinf(f32);                             /* extern */

void camera_update_direction(Camera *camera) {
    camera->unk668 = -sinf(camera->pitchRadians);
    camera->unk66C = cosf(camera->pitchRadians);
    camera->unk664 = camera->unk66C * sinf(camera->yawRadians);
    camera->unk66C = camera->unk66C * cosf(camera->yawRadians);
}


void camera_apply_distance_preset(Camera *camera) {
    s32 mode80;

    if (camera->distancePreset == 0) {
        camera->distancePreset = 4;
    }
    mode80 = camera->movementMode & 0x80;
    if ((mode80 != 0) &&
        (camera->controller->button & 0x10)) {
        camera->targetHeight = 40.0f;
        camera->defaultHeight = 40.0f;
        camera->targetDistance = 150.0f;
        return;
    }
    if (mode80 != 0) {
        camera->targetHeight =
            camera->position.y - camera->baseY;
        return;
    }
    if ((mode80 != 0) &&
        (camera->actor->unk102 == 0) &&
        (gLevel != LEVEL_W1_DOG_FISH_NURSERY_PART1)) {
        camera->targetHeight = 40.0f;
        camera->defaultHeight = 40.0f;
        camera->targetDistance = 150.0f;
        return;
    }
    if (camera->actor->unk102 != 0) {
        camera->targetHeight = 40.0f;
        camera->defaultHeight = 40.0f;
        camera->targetDistance = 194.0f;
        return;
    }
    camera->targetDistance = gCameraDistancePresets[camera->distancePreset][0];
    camera->targetHeight = gCameraDistancePresets[camera->distancePreset][1];
    camera->defaultHeight = camera->targetHeight;
}
void actor_get_size(void *, s16 *, s16 *, s16 *);
void actor_get_camera_look_point(void *, f32 *, f32 *, f32 *);

void camera_update_look_at_height(Camera *camera, f32 *targetOut) {
    f32 target;
    f32 factor;
    f32 height;

    if ((camera->blend.stage == 0) || (targetOut != 0)) {
        if (camera->actorExtension != NULL) {
            if ((camera->actorExtension->transport & 0xF) == 1) {
                if (camera->movementMode & 0x100) {
                    height = camera->actorExtension->height * 0.65f;
                } else {
                    height = camera->actorExtension->height * 0.55f;
                }
            } else if (camera->movementMode & 0x100) {
                if (camera->actorContext == 0) {
                    if (camera->unk_77C < -15.0f) {
                        height = camera->actor->rootOffsetY + camera->actorExtension->height * 0.9f;
                    } else {
                        height = camera->actor->rootOffsetY + camera->actorExtension->height * 0.75f;
                    }
                } else {
                    height = camera->actor->rootOffsetY + camera->actorExtension->height * 0.85f;
                }
            } else if ((camera->snapUpdates == 0) && (camera->distanceBlocked != 0)) {
                height = camera->actor->rootOffsetY + (f32)camera->actorExtension->height;
            } else {
                height = camera->actor->rootOffsetY + camera->actorExtension->height * 0.75f;
            }
            if (camera->specialFlags & 0x100) {
                height += 50.0f;
            } else if (camera->specialFlags & 0x200) {
                height += 150.0f;
            } else if (camera->specialFlags & 0x800) {
                height = 135.0f;
            }
        } else {
            s16 actorHeight;
            s16 actorWidth;
            s16 actorDepth;

            actor_get_size(camera->actor, &actorHeight, &actorWidth, &actorDepth);
            height = actorHeight;
        }
        if (camera->actorExtension->deathStage != 0) {
            f32 lookZ;
            f32 lookY;
            f32 lookX;

            actor_get_camera_look_point(camera->actor, &lookX, &lookY, &lookZ);
            math_spring_to_target(&camera->lookAt.y, lookY, &camera->lookAtVelocityY, 4.0f, 8.0f,
                          camera->timeStep);
            return;
        }
        {
            f32 speed;
            f32 limit;

            if (((camera->actorContext == 0xC) || (camera->actorContext == 9) || (camera->actorContext == 0x38) ||
                 (camera->actorContext == 0x39) || (camera->actorContext == 0x37) || (camera->actorContext == 0x3B) ||
                 (camera->actorContext == 0x12) || (camera->actorContext == 0x15) || (camera->actorContext == 0x26) ||
                 (camera->actorContext == 0x3A)) &&
                (camera->movementMode & 0x100)) {
                height += 30.0f;
            }
            if ((camera->movementMode & 0x80) || (camera_test_actor_depth(camera) != 0)) {
                target = camera->actor->y_position + height * 0.25f;
            } else if (camera->availableModes & 0x20000000) {
                target = camera->actor->groundY + height;
            } else if ((gCutsceneIsGeneric != 0) || (camera->actor->unk137 != 0) ||
                       (camera->actor->animationId.uh == 0x194) ||
                       (camera->actor->in_water == 1)) {
                target = camera->actor->y_position + height;
            } else if ((-10000.0f == camera->waterY) && !(camera->availableModes & 0x20000000) &&
                       !(camera->availableModes & 0x200000) &&
                       (camera->actor->heightAboveGround < 170.0f) &&
                       (300.0f < camera->distance)) {
                target = camera->actor->groundY + height;
            } else {
                factor = camera->actor->heightAboveGround * 0.0033333334f;
                factor = (factor < 0.0f) ? 0.0f : ((1.0f < factor) ? 1.0f : factor);
                target = camera->actor->groundY + camera->actor->heightAboveGround * factor + height;
            }
            if (camera->actor->unk102 != 0) {
                if (camera->distance < 100.0f) {
                    if (camera->position.y < camera->actor->y_position) {
                        target = camera->actor->y_position - 10.0f;
                    } else {
                        target = camera->actor->y_position + 10.0f;
                    }
                } else {
                    target = camera->actor->y_position;
                }
            }
            if (targetOut != 0) {
                *targetOut = target;
                return;
            }
            if (camera->snapUpdates != 0) {
                camera->lookAt.y = target;
                camera->lookAtVelocityY = 0.0f;
                return;
            }
            if (camera->specialFlags & 0x80) {
                speed = 5.0f;
                limit = 8.0f;
            } else if (camera->movementMode & 0x100) {
                speed = 5.0f;
                limit = 9.0f;
            } else if (camera->actor->unk102 != 0) {
                speed = 7.0f;
                limit = 9.0f;
            } else {
                speed = 4.0f;
                limit = 8.0f;
            }
            if ((camera->availableModes & 0x200000) && (target < camera->previousLookAt.y)) {
                speed += speed;
                limit += limit;
            }
            math_spring_to_target(&camera->lookAt.y, target, &camera->lookAtVelocityY, speed, limit,
                          camera->timeStep);
        }
    }
}

f32 math_atan2(f32, f32);                        /* extern */

void camera_update_pitch(Camera *camera) {
    f32 dz;
    f32 distanceXZ;
    f32 dx;
    f32 pitch;
    f32 absDistance;

    dx = camera->lookAt.x - camera->position.x;
    dz = camera->lookAt.z - camera->position.z;
    distanceXZ = sqrtf((dx * dx) + (dz * dz));
    if (distanceXZ < 0.0f) {
        absDistance = -distanceXZ;
    } else {
        absDistance = distanceXZ;
    }
    pitch = math_atan2(camera->position.y - camera->lookAt.y, absDistance) * 57.295776f;
    camera->pitch = pitch;
    if (pitch > 180.0f) {
        camera->pitch = camera->pitch - 360.0f;
    }
    camera->pitch = -camera->pitch;
    camera->pitch = camera->pitch - camera->pitchOffset;
    camera->pitch = camera->pitch + camera->addedPitch;
    camera->pitchRadians = camera->pitch * 0.017453292f;
}

void camera_update_yaw(Camera *camera) {
    f32 vector[3];
    f32 yaw;

    vector[0] = camera->lookAt.x - camera->position.x;
    vector[1] = 0.0f;
    vector[2] = camera->lookAt.z - camera->position.z;
    yaw = vector_get_yaw_degrees(vector);
    camera->yaw = yaw;
    camera->yawRadians = yaw * 0.017453292f;
}
void camera_update_mode_index(Camera *camera) {
    s32 modeIndex;
    s32 movementMode;
    s32 mask;

    modeIndex = 0;
    movementMode = camera->movementMode;
    if (!(movementMode & 1)) {
        do {
            modeIndex += 1;
            mask = 1 << modeIndex;
        } while (!(movementMode & mask));
    }
    camera->movementModeIndex = modeIndex;
}
void camera_update_direction(Camera *);
void camera_update_pitch(Camera *);
void camera_update_yaw(Camera *);
void camera_leave_first_person(Camera *);
void camera_build_view_matrix(void *);

s32 camera_update_scene_view(Camera *camera) {
    f32 value;
    f32 scale;

    if (camera->movementMode & 0x40000) {
        camera->availableModes &= ~0x4F;
        camera->availableModes |= 0x2680;
        value = 0.0f;
        camera->pitchOffset = value;
        camera->yawOffset = value;
        camera->addedPitch = value;
        camera_update_yaw(camera);
        camera_update_pitch(camera);
        scale = 0.017453292f;
        value = camera->yaw;
        camera->viewYaw = value;
        camera->viewYawRadians = value * scale;
        camera->pitchRadians = camera->pitch * scale;
        camera_update_direction(camera);
        if (camera->actorExtension->firstPersonView != 0) {
            camera_leave_first_person(camera);
        }
        camera_build_view_matrix(camera);
        return 1;
    }
    return 0;
}


s32 camera_test_actor_depth(void *camera) {
    typedef struct {
        u8 pad0[0x18];
        f32 unk18;
        u8 pad1C[0x91];
        u8 unkAD;
        u8 padAE[0x6A];
        f32 unk118;
    } Obj15125490;
    typedef struct {
        u8 pad0[0x3D0];
        Obj15125490 *unk3D0;
    } Local15125490;
    Local15125490 *a;
    Obj15125490 *v0;
    s32 v1;

    a = camera;
    v0 = a->unk3D0;
    if (v0->unkAD == 1) {
        v1 = (s32)fabsf(v0->unk18 - v0->unk118);
        if (v1 < 0x64) {
            return 0;
        }
        if (v1 >= 0x12D) {
            return 1;
        }
    } else {
        v0 = 0;
    }
    if ((v0 && 0) && 0) {
        return (s32)0;
    }
}

void camera_enter_aim(Camera *camera, s32 actorIndex) {
    f32 scale;

    scale = 0.01745329238474369f;
    camera->viewYawRadians = camera->viewYaw * scale;
    camera->pitchRadians = camera->pitch * scale;
    camera_update_direction(camera);
    camera_restore_mode(camera, CAMERA_SLOT_AIM);
    camera->actorExtension->aimState = 0;
    camera->aiming = 0;
    camera->actor = &gActors[(u32)actorIndex];
    camera->focusFollowFraction = 0.0f;
}

void camera_update_angles(Camera *camera) {
    f32 yaw;
    f32 yawOffset;

    camera_update_pitch(camera);
    camera_update_yaw(camera);
    yaw = camera->yaw;
    yawOffset = camera->yawOffset;
    camera->viewYaw = yaw - yawOffset;
    if (yaw < yawOffset) {
        camera->viewYaw = camera->viewYaw + 360.0f;
    }
    camera->viewYawRadians = camera->viewYaw * 0.017453292f;
    camera_update_direction(camera);
}
void camera_set_zoom_speeds(f32 *arg0) {
    arg0[0x93] = 3.0f;
    arg0[0x94] = 2.5f;
}

void cameras_update_snap_frames(void) {
    u8 frames;
    u8 *view0 = gCameraSnapFrames;
    u8 *view1 = &gCameraSnapFramesView1;
    u8 *view2 = gCameraSnapFramesViews2And3;
    u8 *view3 = &gCameraSnapFramesViews2And3[1];

    frames = *view0;
    if (frames != 0) {
        *view0 = frames - 1;
    }
    frames = *view1;
    if (frames != 0) {
        *view1 = frames - 1;
    }
    frames = *view2;
    if (frames != 0) {
        *view2 = frames - 1;
    }
    frames = *view3;
    if (frames != 0) {
        *view3 = frames - 1;
    }
}

void camera_set_snap_frames(Camera *camera, s32 frames) {
    u8 *remaining;

    remaining = &gCameraSnapFrames[camera->viewIndex];
    if ((s32) *remaining < frames) {
        *remaining = (u8) frames;
    }
}
void vector_rotate_about_point(f32 *, f32 *, f32, f32 *);

void camera_update_sway(Camera *camera) {
    f32 bound;
    f32 factor;
    f32 first_scale;
    f32 second_scale;
    u32 random_bits;
    s32 flags;
    f32 *first;
    f32 *second;

    flags = camera->movementMode;
    if ((flags & 0x80000) || ((camera->specialFlags & 8) && !(flags & 0x40000))) {
        random_bits = random_u32() % 3U;
        bound = 6.2831855f;
        camera->swayPhase += ((f32)random_bits + (f32)random_bits) * 0.017453292f * gFrameTimeStep;
        while (bound < camera->swayPhase) {
            camera->swayPhase -= bound;
        }
        camera->roll += ((sinf(camera->swayPhase) * 4.0f - camera->roll) * 0.04f);
        factor = camera->roll * 0.05f;
        if (camera->movementMode & 0x80000) {
            first_scale = 4.0f;
            second_scale = 4.0f;
        } else {
            first_scale = 1.0f;
            second_scale = 20.0f;
        }
        first = &camera->position.x;
        second = &camera->lookAt.x;
        vector_rotate_about_point(first, second, factor * first_scale, first);
        vector_rotate_about_point(second, first, factor * second_scale, second);
        return;
    }
    if (camera->swayPhase != 0.0f) {
        camera->swayPhase = camera->swayPhase - camera->swayPhase * 0.08f;
        first = &camera->position.x;
        second = &camera->lookAt.x;
        camera->roll += ((sinf(camera->swayPhase) * 4.0f - camera->roll) * 0.04f);
        factor = camera->roll * 0.05f;
        vector_rotate_about_point(first, second, factor, first);
        vector_rotate_about_point(second, first, factor * 20.0f, second);
    }
}

void camera_update_swim_mode(Camera *camera) {
    s32 type;
    s32 value;
    ActorExtension *target;

    target = camera->actorExtension;
    if (target != 0) {
        type = target->transport;
        value = (s32)target->waterRiseSpeed;
    } else {
        value = 0;
        type = 0;
    }
    if (!(camera->movementMode & 0x40) &&
        ((camera->availableModes & 0x4000) ||
         camera->actor->unk102 != 0)) {
        if ((camera_test_actor_depth(camera) != 0) &&
            (type == 0) && (value == 0)) {
            if ((camera_save_mode(camera, 0x80, 1, 1, CAMERA_SLOT_SFLY) != 0) &&
                (camera->zoneCommandApplied == 0)) {
                camera_apply_distance_preset(camera);
                camera->specialFlags |= 0x1000;
            }
        } else {
            s32 flags;
            f32 difference;

            if (camera->movementMode & 0x80) {
                camera_restore_mode(camera, CAMERA_SLOT_SFLY);
                camera->targetVerticalOffset = 0.0f;
            }
            flags = camera->specialFlags;
            if (flags & 0x1000) {
                difference = camera->position.y - camera->baseY;
                camera->specialFlags = flags & ~0x1000;
                camera->height = difference;
                camera->targetHeight = difference;
            }
        }
    }
}

void camera_push_command(void *, s32, void *);

void camera_update_front_view(Camera *camera) {
    u8 mode;
    f32 offsetCos;
    f32 offsetSin;
    f32 yaw;
    f32 angle;
    f32 offsetAngle;
    f32 trig;

    mode = camera->actorContext;
    if (mode == 0x2A) {
        yaw = camera->actor->yaw;
        if (camera->movementMode != 0x40000) {
            camera_push_command(camera, 5, NULL);
            camera->placedViewActive = 1U;
        }
        *gCameraSnapFrames = 3;
        gCutsceneCameraPacket.unk_0 = 1;
        gCutsceneCameraPacket.unk_4 = 0;
        angle = yaw * 0.017453292f;
        trig = sinf(angle);
        offsetAngle = (yaw - 90.0f) * 0.017453292f;
        offsetSin = sinf(offsetAngle);
        gCutsceneCameraPositionX = (offsetSin * 46.0f) + (camera->actor->x_position + (138.0f * trig));
        gCutsceneCameraPositionY = camera->actor->y_position + 96.0f;
        trig = cosf(angle);
        offsetCos = cosf(offsetAngle);
        gCutsceneCameraPositionZ = (offsetCos * 46.0f) + (camera->actor->z_position + (138.0f * trig));
        gCutsceneCameraPacket.unk_20 = 0.0f;
        gCutsceneCameraPitch = -180.0f;
        gCutsceneCameraPacket.fovOffset = 0.0f;
        gCutsceneCameraPacket.unk_28 = yaw - 180.0f;
        gCutsceneEvent13Values[0] = 0;
        camera_push_command(camera, 7, &gCutsceneCameraPacket);
        return;
    }
    if (camera->placedViewActive != 0) {
        camera_push_command(camera, 6, NULL);
        camera->placedViewActive = 0U;
    }
}

s32 event_script_command(s32, s32, s32, ...);

void camera_force_aim_button(Camera *camera) {
    s32 isSpecial;
    s32 isActive;
    s32 mode;

    mode = camera->actorContext;
    isSpecial = gActionDialogueId == 0x42 && mode == 0x1A;
    isActive = mode == 3 || mode == 0x1A || isSpecial;
    camera->forcedButtonDelay--;
    if (isActive != 0) {
        if (camera->forcedButtonDelay == 0) {
            if (isSpecial != 0) {
                event_script_command(3, 0x9000, 0x18,
                              (s32)camera->actor->yaw, 0, 0xFA);
            } else if (mode == 0x1A) {
                event_script_command(3, 0x9000, 0x18, 0, 0, 0xFA);
            }
            camera->specialFlags |= 2;
            camera->controller->button |= 0x10;
            camera->pressedButtons |= 0x10;
            camera->forcedButtonDelay = 1;
        }
    } else {
        if ((camera->specialFlags & 2) && (isActive == 0)) {
            event_script_command(1, 0x9000, 0x10, 0);
            event_script_command(1, 0x9000, 0xF, 0);
            camera->specialFlags &= ~2;
        }
        camera->forcedButtonDelay = 2;
    }
}

void camera_filter_buttons(Camera *camera) {
    s32 mode;

    mode = camera->actorContext;
    if (camera->actorExtension->deathStage != 0 || gViewDrawDisabled != 0) {
        camera->pressedButtons = 0;
        camera->controller->button &= ~0x1F;
        return;
    }
    if (mode != 0) {
        if (mode == 2 || mode == 0x12 || mode == 0x13 || mode == 0xA || mode == 0x34 || mode == 0x10 || mode == 0xF) {
            if (mode == 0xF) {
                event_script_command(3, 0x9000, 0x18, 0x25, 0x13, 0x1E0);
            }
            camera->controller->button |= 0x10;
            camera->pressedButtons |= 0x10;
            camera->controller->button &= ~0xF;
        } else {
            camera->pressedButtons = gControllerPressed[camera->controllerIndex];
        }
        if (mode == 3 || mode == 0xD || mode == 0x1A || mode == 0x2A) {
            camera->pressedButtons &= ~0xF;
            camera->controller->button &= ~0xF;
        }
        if (mode == 0x29) {
            camera->controller->button |= 0x10;
            camera->pressedButtons |= 0x10;
        }
    } else if (camera->movementMode & 0x100) {
        camera->pressedButtons &= ~0xF;
        camera->controller->button &= ~0xF;
    }
    if (camera->actor->in_water == 1 && (camera->movementMode & 0x80)) {
        camera->pressedButtons &= ~0x1C;
        camera->controller->button &= ~0xC;
    }
    if (camera->availableModes & 0x200000) {
        camera->pressedButtons &= ~0xF;
    }
    if (gCutsceneIsGeneric != 0 || (camera->specialFlags & 0x80)) {
        camera->pressedButtons &= ~0x1F;
        camera->controller->button &= ~0x1F;
    }
    if (camera->actorExtension->matrix_physics != 0 || camera->actorExtension->onFire != 0 ||
        camera->actorExtension->jumpOnActor != 0) {
        camera->pressedButtons &= ~0x10;
        camera->controller->button &= ~0x10;
    }
    if (camera->actorExtension->climbZone != 0 || (camera->clearDepthFrames != 0 &&
        camera->actorExtension->strafing != 0)) {
        camera->pressedButtons &= ~0x1F;
        camera->controller->button &= ~0x1F;
    }
    if (((camera->movementMode & 0x100) && camera->aiming == 0) || camera->aiming == 3) {
        camera->pressedButtons &= ~0x10;
        camera->controller->button &= ~0x10;
    }
    if (camera->movementMode & 0x40) {
        if (camera->aimTimeouts != 0) {
            camera->aimTimeouts -= gFrameTicks;
            camera->pressedButtons &= ~0x10;
            camera->controller->button &= ~0x10;
            if (camera->aimTimeouts <= 0) {
                camera->aimTimeouts = 0;
            }
        }
    }
}
void camera_move_follow_current_yaw(void *);
void camera_update_focus(Camera *);
void camera_update_look_at_height(Camera *, f32 *);

void camera_follow_actor(Camera *camera) {
    Actor *target;

    camera_update_focus(camera);
    target = camera->actor;
    if (((target->x_position != camera->previousActorPosition.x) ||
         (target->y_position != camera->previousActorPosition.y) ||
         (target->z_position != camera->previousActorPosition.z)) &&
        (camera->movementMode & ~0x100)) {
        camera->actorMoved = 1;
        camera->alignBehindCounter = 0x3C;
        camera->holdUntilActorMoves = 0;
    } else {
        camera->actorMoved = 0;
    }
    if (camera->availableModes & 0x200000) {
        target = camera->actor;
        if ((target->interaction_state != 0x1E) &&
            (target->unk102 == 0) &&
            (camera->controller->button & 0xF) &&
            !(camera->movementMode & 0x40)) {
            camera_move_follow_current_yaw(camera);
        }
    }
    camera_update_look_at_height(camera, 0);
}

void matrix_transform_offset(const f32 *, f32 *, s32);

void camera_get_first_person_eye(Actor *actor, ActorExtension *extension, s32 contextOrMatrix, f32 *eyeX, f32 *eyeY,
                   f32 *eyeZ, s32 useJoint3) {
    s32 saved_result;
    Vec3f input;
    Vec3f output;
    s32 mode;
    s32 result;

    result = 1;
    if (actor->jointMatrices != 0) {
        result = 0;
        if (useJoint3 != 0) {
            mode = 3;
            input.x = 0.0f;
            input.z = 0.0f;
            input.y = 20.0f;
        } else if (contextOrMatrix == 0x1B) {
            mode = 4;
            input.y = 116.0f;
            input.x = 0.0f;
            input.z = 130.0f;
        } else {
            result = 1;
        }
        if (result == 0) {
            // RULE-EXCEPTION: byte offset, the reference loads the field into $a2 and adds to it there (0x151262D0 lw $a2,0x1D4($s0); 0x151262EC addu $a2,$a2,$t1); &jointMatrices[mode] in one step loads it into $t0
            contextOrMatrix = (s32)actor->jointMatrices;
            contextOrMatrix += mode << 6;
            matrix_transform_offset(&input.x, &output.x, (saved_result = result, contextOrMatrix));
            result = saved_result;
            *eyeX = output.x;
            *eyeY = output.y;
            *eyeZ = output.z;
        }
    }
    if (result != 0) {
        *eyeX = actor->x_position;
        *eyeY = actor->y_position + ((f32)extension->height * 0.75f);
        *eyeZ = actor->z_position;
    }
}
void math_wrap_degrees_in_place(f32 *);
void actor_update_pose_flags(void *);
void view_set_field_of_view_twice(s32, f32, f32, f32);
void sight_create_for_action(Camera *, s32);
s32 camera_update_zoom_sound(SoundSource *, s32, s32, s32, s32, s32, u16 *);
s32 camera_update_turn_sound(SoundSource *, s32, s32, s32, s32, s32, u16 *);

s32 camera_update_first_person(Camera *camera) {
    ActorExtension *state;
    Actor *player;
    f32 ratio;
    f32 aspect;
    f32 min_zoom;
    f32 zoom_step;
    s32 mode;
    f32 dy;
    f32 angle;
    s32 status;
    f32 radians;
    s32 active;
    f32 sound;
    s32 buttons;
    Vec3f dir;
    f32 x;
    f32 t; // RULE-EXCEPTION: reuse, t holds the zoom fraction and later the stick scale; a separate local scores 56 (0x15126620 sw v0,0x58(sp) becomes 0x54(sp)), reusing lo 120, hi 155
    f32 lo; // RULE-EXCEPTION: reuse, lo later holds the clamp limit; a separate limit local scores 56 (0x15126620 sw v0,0x58(sp) becomes 0x54(sp)); reusing hi, t or dx also scores 0
    f32 hi;
    f32 dx;

    state = camera->actorExtension;
    aspect = gViews[camera->viewIndex].baseFovY / gViews[camera->viewIndex].baseFovX;
    min_zoom = -(gViews[camera->viewIndex].baseFovX - 5.0f);
    zoom_step = gViews[camera->viewIndex].baseFovX * 0.02f;
    mode = camera->actorContext;
    if ((mode == 0xC && camera->actor->animationId.uh != 0x76) || mode == 0x1B) {
        camera->pressedButtons |= 0x10;
        camera->controller->button |= 0x10;
    }
    if (state->firstPersonView == 0 &&
        (camera->controller->stick_x != 0 || camera->controller->stick_y != 0)) {
        state->resetViewAngles = 1;
    }
    if (camera->actor->parentIndexPlusOne != 0) {
        player = &gActors[camera->actor->parentIndexPlusOne - 1];
    } else {
        player = camera->actor;
    }
    active = state->actionStage == 2 || mode == 0x1B || mode == 0x1F || mode == 0x29;
    if ((mode == 0x23 || mode == 0x24 || mode == 0x16 || mode == 0x18 || mode == 0x41 || mode == 0xC ||
         mode == 0x14 || mode == 0x3F || mode == 0x1B || mode == 0x1F || mode == 0x29) &&
        (camera->controller->button & 0x10) && active &&
        ((s32)camera->actor->heightAboveGround == 0 || (s32)player->heightAboveGround == 0) &&
        camera->actor->stunned == 0 && state->firstPersonView == 0) {
        // RULE-EXCEPTION: frame and block local, the reference reserves a home at sp+0x74 that no instruction touches and loads mode (lw a2,0xB4(sp)) at 0x15126B90 after the status load; inlined into the angle expression the frame is 0xc8 not 0xd0 (score 3357), declared at function top 60, inside the inner if 325
        f32 offset;

        // RULE-EXCEPTION: reload, the reference reloads camera->actorExtension (lw t8,0x3D4(s0)) at 0x15126598; state here scores 1935
        camera->actorExtension->aimState = 0;
        camera->aiming = 0;
        if ((mode == 0x1F || mode == 0x29) && !(camera->specialFlags & 4)) {
            offset = player->unk2E4.h[0] * 0.02f;
            angle = (player->yaw - 90.0f) - offset;
            state->resetViewAngles = 1;
        } else {
            angle = camera->actor->yaw - 90.0f;
        }
        math_wrap_degrees_in_place(&angle);
        radians = angle * 0.017453292f;
        camera_restore_mode(camera, CAMERA_SLOT_AIM);
        state->firstPersonView = 2;
        sight_create_for_action(camera, mode);
        // RULE-EXCEPTION: reload, the reference reloads camera->actorExtension (lw a1,0x3D4(s0)) at 0x15126668 and 0x15126BCC; state in both calls scores 10514
        camera_get_first_person_eye(player, camera->actorExtension, mode, &camera->position.x, &camera->position.y, &camera->position.z,
                      camera->specialFlags & 0x10);
        camera->lookAt.x = camera->position.x + sinf(radians) * 100.0f;
        // RULE-EXCEPTION: reload, the reference reloads camera->actorExtension (lw t8,0x3D4(s0)) at 0x151266B0; state here scores 1160
        camera->lookAt.y = camera->actor->y_position + camera->actorExtension->height * 0.75f;
        camera->lookAt.z = camera->position.z + cosf(radians) * 100.0f;
        state->viewOrigin = camera->position;
        state->unk_18C = camera->yaw;
        state->unk_160 = camera->position;
        if (mode != state->viewZoomAction) {
            if (mode == 0x1B) {
                t = 1.0f;
            } else if (mode == 0x16) {
                t = 0.75f;
            } else {
                t = 0.5f;
            }
            if (mode == 0x18 || mode == 0x41 || mode == 0x3F || mode == 0x14 || mode == 0x12) {
                // RULE-EXCEPTION: always-false test, the reference compares t < 0.0f (c.lt.s) at 0x151267CC; clamping only the upper bound scores 2680
                t = (t < 0.0f) ? 0.0f : ((t > 0.6f) ? 0.6f : t);
            }
            state->viewZoomX = (0.0f - min_zoom) * t + min_zoom;
            state->resetViewAngles = 1;
            state->viewZoomAction = mode;
        }
        if (state->resetViewAngles != 0) {
            state->viewYawTarget = angle;
            state->viewPitchTarget = 0.0f;
            state->viewPitch = 0.0f;
            state->viewYawSpeed = 0.0f;
            state->viewPitchSpeed = 0.0f;
            state->resetViewAngles = 0;
            state->viewYaw = state->viewYawTarget;
        }
        state->viewZoomY = state->viewZoomX * aspect;
        camera->fovOffsetX = state->viewZoomX;
        camera->fovOffsetY = state->viewZoomY;
        camera->targetFovOffsetX = state->viewZoomX;
        camera->targetFovOffsetY = state->viewZoomY;
        view_set_field_of_view_twice(camera->viewIndex, camera->fovOffsetX, camera->fovOffsetY, 1.0f);
        gViews[camera->viewIndex].projectionScale = 1.0f;
        actor_update_pose_flags(camera->actor);
        gCameraSnapFrames[camera->viewIndex] = 2;
        if (mode == 0x24 || mode == 0x23) {
            sound_start_dynamic(0x605, 0, 0, 0, 0x6590, 0x12C, 0x12B, camera_update_zoom_sound, (s32)camera,
                          (u32)(-camera->targetFovOffsetX * 10000.0f), 0, 0);
        } else if (mode == 0x1B || mode == 0x1F || mode == 0x29) {
            sound = state->viewYawTarget * state->viewPitchTarget;
            sound_start_dynamic(0x622, 0, 0, 0, 0x6590, 0x12C, 0x12B, camera_update_zoom_sound, (s32)camera,
                          (u32)(-camera->targetFovOffsetX * 10000.0f) | 0x80000000, 0x100, 0);
            sound_start_dynamic(0x622, 0, 0, 0, 0x3E80, 0x12C, 0x12B, camera_update_turn_sound, (s32)camera,
                          *(s32 *)&sound, 0x100, 0);
        }
        player->forcedHiddenViews |= 1 << camera->viewIndex;
        player->hiddenViews |= 1 << camera->viewIndex;
    }
    status = state->firstPersonView;
    if (status == 0) {
        return 0;
    }
    if (status == 2) {
        buttons = camera->controller->button;
        camera_get_first_person_eye(player, camera->actorExtension, mode, &camera->position.x, &camera->position.y, &camera->position.z,
                      camera->specialFlags & 0x10);
        ratio = camera->fovOffsetX / min_zoom;
        ratio = (ratio < 0.0f) ? 0.0f : ((ratio > 1.0f) ? 1.0f : ratio);
        if (!(buttons & 0x10) || mode == 0 || state->onFire != 0 ||
            (camera->actor->health == 0 && mode != 0x29) ||
            (camera->actor->stunned != 0 && camera->actor->parentIndexPlusOne == 0 && (s32)camera->actor->heightAboveGround != 0 && mode != 0x1F &&
             mode != 0x29)) {
            camera_leave_first_person(camera);
            return 0;
        }
        if (mode == 0x1B) {
            lo = 19.0f;
            hi = 31.0f;
        } else {
            lo = 25.0f;
            hi = 90.0f;
        }
        t = 1.0f / ((hi - lo) * ratio + lo);
        dx = (f32)camera->controller->stick_x * camera->controller->stick_x * (t * t) * ((camera->controller->stick_x < 0) ? -1 : 1);
        dy = (f32)camera->controller->stick_y * camera->controller->stick_y * (t * t) * ((camera->controller->stick_y < 0) ? -1 : 1);
        if (mode == 0x1B) {
            dx *= 0.25f;
            dy *= 0.5f;
            dx = (dx < -3.0f) ? -3.0f : ((dx > 3.0f) ? 3.0f : dx);
            dy = (dy < -3.0f) ? -3.0f : ((dy > 3.0f) ? 3.0f : dy);
        } else if (mode == 0xC) {
            dx *= 1.5f;
            dy *= 1.5f;
        }
        state->viewYawTarget -= dx;
        state->viewPitchTarget += dy;
        math_wrap_degrees_in_place(&state->viewYawTarget);
        if (mode == 0x1F || mode == 0x29) {
            state->viewPitchTarget = (state->viewPitchTarget < -80.0f) ? -80.0f
                : ((state->viewPitchTarget > 30.0f) ? 30.0f : state->viewPitchTarget);
        } else if (mode == 0x1B) {
            state->viewPitchTarget = (state->viewPitchTarget < -60.0f) ? -60.0f
                : ((state->viewPitchTarget > 50.0f) ? 50.0f : state->viewPitchTarget);
        } else {
            state->viewPitchTarget = (state->viewPitchTarget < -80.0f) ? -80.0f
                : ((state->viewPitchTarget > 80.0f) ? 80.0f : state->viewPitchTarget);
        }
        math_spring_angle_to_target(&state->viewYaw, state->viewYawTarget, &state->viewYawSpeed, 6.0f, 8.0f, camera->timeStep);
        math_spring_angle_to_target(&state->viewPitch, state->viewPitchTarget, &state->viewPitchSpeed, 6.0f, 8.0f, camera->timeStep);
        // RULE-EXCEPTION: always-true test, the reference compares mode with 0x29 at 0x15127060 and 0x1F at 0x1512706C before reading gMultiplayer; without the test 3999
        if (mode != 0x16 && mode != 0xC && (mode != 0x29 || mode != 0x1F || gMultiplayer != 0) &&
            (buttons & 0xC) != 0xC) {
            // RULE-EXCEPTION: redundant test, the reference re-tests mode == 0xC (beq t1,v0) at 0x151270A4; without it 535
            if ((buttons & 8) && min_zoom < camera->targetFovOffsetX && mode != 0xC) {
                camera->targetFovOffsetX -= zoom_step;
                camera->targetFovOffsetY -= zoom_step * aspect;
            } else if ((buttons & 4) && camera->targetFovOffsetX < 0.0f) {
                camera->targetFovOffsetX += zoom_step;
                camera->targetFovOffsetY += zoom_step * aspect;
            }
        }
        if (mode == 0x24) {
            camera->targetFovOffsetX = (camera->targetFovOffsetX < min_zoom) ? min_zoom
                : ((camera->targetFovOffsetX > 0.0f) ? 0.0f : camera->targetFovOffsetX);
            camera->targetFovOffsetY = (camera->targetFovOffsetY < min_zoom * aspect) ? min_zoom * aspect
                : ((camera->targetFovOffsetY > 0.0f) ? 0.0f : camera->targetFovOffsetY);
        } else if (mode == 0x1B) {
            lo = min_zoom * 0.5f;
            camera->targetFovOffsetX = (camera->targetFovOffsetX < lo) ? lo
                : ((camera->targetFovOffsetX > 0.0f) ? 0.0f : camera->targetFovOffsetX);
            camera->targetFovOffsetY = (camera->targetFovOffsetY < lo * aspect) ? lo * aspect
                : ((camera->targetFovOffsetY > 0.0f) ? 0.0f : camera->targetFovOffsetY);
        } else {
            lo = min_zoom * 0.75f;
            camera->targetFovOffsetX = (camera->targetFovOffsetX < lo) ? lo
                : ((camera->targetFovOffsetX > 0.0f) ? 0.0f : camera->targetFovOffsetX);
            camera->targetFovOffsetY = (camera->targetFovOffsetY < lo * aspect) ? lo * aspect
                : ((camera->targetFovOffsetY > 0.0f) ? 0.0f : camera->targetFovOffsetY);
        }
        camera->fovOffsetX = camera->targetFovOffsetX;
        camera->fovOffsetY = camera->targetFovOffsetY;
        state->viewZoomX = camera->targetFovOffsetX;
        state->viewZoomY = camera->targetFovOffsetY;
        dir.x = 1.0f;
        x = cosf(state->viewPitch * -0.017453292f) * dir.x;
        dir.y = sinf(state->viewPitch * -0.017453292f) * dir.x;
        dir.x = x;
        x = cosf(state->viewYaw * -0.017453292f) * dir.x;
        dir.z = sinf(state->viewYaw * -0.017453292f) * dir.x;
        dir.x = x;
        camera->lookAt.x = camera->position.x + dir.x;
        camera->lookAt.y = camera->position.y + dir.y;
        camera->lookAt.z = camera->position.z + dir.z;
        camera->focus.x = camera->actor->x_position;
        camera->focus.y = camera->actor->y_position;
        camera->focus.z = camera->actor->z_position;
        state->viewTarget = camera->lookAt;
        state->viewOrigin = camera->position;
        state->viewDirection = dir;
        vector_subtract(&state->viewOrigin, &state->viewTarget, &state->viewDirection);
        gViews[camera->viewIndex].projectionScale = -0.94f * ratio + 1.0f;
        view_set_field_of_view(camera->viewIndex, camera->fovOffsetX, camera->fovOffsetY,
                      gViews[camera->viewIndex].projectionScale, 71.0f * ratio + 54.0f);
        return 1;
    }
    // RULE-EXCEPTION: fall-off end, the reference leaves status in v0 (or v0,a0 at 0x15126B98) when status is neither 0 nor 2; return status scores 605
}
void sound_stop(u16);
void sound_play_with_pan(s32, s32, s32, s32, s32);
void sight_flash_zoom_bar(s32);
/* This unit's complete .data section, two three-id rows at
 * 0x800894E0-0x800894EC plus end-of-object padding to 0x800894F0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u16 gCameraZoomSounds[][3] = {
    { 0x0603, 0x0604, 0x0605 },
    { 0x0620, 0x0621, 0x0622 },
};

s32 camera_update_zoom_sound(SoundSource *source, s32 activeAddr, s32 volumeAddr, s32 panAddr, s32 centsAddr,
                             s32 mixAddr, u16 *soundId) {
    u32 previous;
    Camera *state;
    u32 index;
    s32 flags;
    s32 changed;
    f32 amount;

    state = source->owner;
    index = source->key >> 31;
    previous = source->key & 0xFFFFFF;
    amount = state->targetFovOffsetX * -10000.0f;
    changed = 0;
    if (*soundId == gCameraZoomSounds[index][2]) {
        *soundId = 0;
    }
    source->x = (s32)state->actor->x_position;
    source->y = (s32)state->actor->y_position;
    source->z = (s32)state->actor->z_position;
    if (state->actorExtension->firstPersonView == 2) {
        if (previous != (u32)amount) {
            changed = 1;
            source->key = (index << 31) | (u32)amount;
        }
        if (changed != 0) {
            if (*soundId != gCameraZoomSounds[index][0]) {
                if (source->handle != 0) {
                    sound_stop(source->handle);
                }
                source->handle = 0;
                source->flags &= ~0x80;
                *soundId = gCameraZoomSounds[index][0];
            }
            flags = source->flags;
        } else if (*soundId == gCameraZoomSounds[index][0]) {
            if (source->handle != 0) {
                sound_stop(source->handle);
            }
            source->handle = 0;
            *soundId = gCameraZoomSounds[index][1];
            sound_play_with_pan(gCameraZoomSounds[index][1], 0x4E20, 0x40, 0, 0);
            source->flags &= ~0x80;
            flags = source->flags;
        } else {
            flags = source->flags;
            if (flags & 0x80) {
                sight_flash_zoom_bar((s32)state);
                sound_play_with_pan(gCameraZoomSounds[index][2], 0x4E20, 0x40, 0, 0);
                flags = source->flags;
            }
        }
    } else {
        return 1;
    }
    source->flags = flags & ~0x80;
    return 0;
}
void sound_stop(u16);

s32 camera_update_turn_sound(SoundSource *source, s32 activeAddr, s32 volumeAddr, s32 panAddr,
                   s32 centsAddr, s32 mixAddr, u16 *soundId) {
    u32 previous;
    Camera *owner;
    u32 timer;
    u32 current;
    s32 changed;
    union { f32 value; u32 bits; } product;

    owner = source->owner;
    changed = 0;
    previous = source->key & 0xFFFFFF;
    timer = source->key >> 24;
    product.value = owner->actorExtension->viewYawTarget * owner->actorExtension->viewPitchTarget;
    current = product.bits & 0xFFFFFF;
    if (*soundId == 0x622) {
        *soundId = 0;
    }
    source->x = owner->actor->x_position;
    source->y = owner->actor->y_position;
    source->z = owner->actor->z_position;
    if (owner->actorExtension->firstPersonView == 2) {
        if (previous != current) {
            if (timer < 10U) {
                // RULE-EXCEPTION: interchangeable, abs of an unsigned difference (IDO drops the always-false
                // < 0 test) keeps it in v0 for subu v0,t0,t2 at 0x15127880; the bare difference scores 280
                // and an ABS macro or other folded ternary wrappers also score 0
                if ((previous - current < 0 ? -(previous - current) : previous - current) > 100) {
                    timer += gFrameTicks;
                }
            } else {
                changed = 1;
            }
        } else {
            timer = 0;
        }
        source->key = (timer << 24) | current;
        if (changed != 0) {
            if (*soundId != 0x61C) {
                if (source->handle != 0) {
                    sound_stop(source->handle);
                }
                source->handle = 0;
                source->flags &= ~0x80;
                *soundId = 0x61C;
            }
        } else if (*soundId == 0x61C) {
            if (source->handle != 0) {
                sound_stop(source->handle);
            }
            source->handle = 0;
            *soundId = 0x61D;
            source->flags &= ~0x80;
        }
    } else {
        return 1;
    }
    if (source->handle == 0 && *soundId == 0) {
        source->flags &= ~0x80;
    }
    return 0;
}
void math_wrap_degrees_in_place(f32 *);
void math_spring_angle_to_target(void *, f32, void *, f32, f32, f32);
void actor_update_pose_flags(void *);

s32 player_update_first_person(Actor *arg0, OSContPad *arg1) {
    ActorExtension *target;
    s32 mode;
    Vec3f point;
    Vec3f origin;
    f32 scale;
    Vec3f direction;
    f32 horizontal;
    s32 state;
    s32 buttons;
    f32 angle;

    target = arg0->extension;
    mode = target->currentAction;
    scale = (f32)gFrameTicks * 0.016666668f;
    if (mode == 0xC || mode == 0x1B) {
        arg1->button |= 0x10;
    }
    if ((mode == 0x23 || mode == 0x24 || mode == 0x16 || mode == 0x12 ||
         mode == 0x18 || mode == 0x41 || mode == 0xC || mode == 0x14 ||
         mode == 0x3F || mode == 0x1B || mode == 0x1F || mode == 0x29) &&
        (arg1->button & 0x10) && target->firstPersonView == 0) {
        target->firstPersonView = 2;
        // RULE-EXCEPTION: uninitialised read, the reference copies origin's home before any store on this path (0x15127A70 addiu $t3,$sp,0x58; 0x15127A80 lw $at,0x0($t3); 0x15127A88 sw $at,0x13C($s0)); dropping the copy scores 3161 with frame 0x70
        target->viewOrigin = origin;
        target->viewYawTarget = arg0->yaw - 90.0f;
        target->viewPitchTarget = 0.0f;
        target->viewPitch = 0.0f;
        target->viewYawSpeed = 0.0f;
        target->viewPitchSpeed = 0.0f;
        target->viewYaw = target->viewYawTarget;
        actor_update_pose_flags(arg0);
    }
    state = target->firstPersonView;
    if (state == 0) {
        return 0;
    }
    if (state == 2) {
        buttons = arg1->button;
        angle = (arg0->yaw - 90.0f) * 0.017453292f;
        point.x = arg0->x_position;
        point.y = arg0->y_position + (f32)target->height * 0.75f;
        point.z = arg0->z_position;
        origin = point;
        // RULE-EXCEPTION: reuse and dead stores, point's home holds the eye and then these two values, overwritten before any read (0x15127B20 swc1 $ft0,0x64($sp); 0x15127BAC swc1 $ft4,0x64($sp); 0x15127BDC swc1 $ft3,0x6C($sp)); a separate eye Vec3f scores 328 with frame 0x80
        point.x = sinf(angle) * 100.0f + origin.x;
        point.z = cosf(angle) * 100.0f + origin.z;
        origin.y += arg0->y_position - arg0->old_y_position;
        if (!(buttons & 0x10) || mode == 0) {
            target->firstPersonView = 0;
            actor_update_pose_flags(arg0);
            return 0;
        }
        target->viewYawTarget -= (f32)arg1->stick_x * 0.025f;
        target->viewPitchTarget += (f32)arg1->stick_y * 0.025f;
        math_wrap_degrees_in_place(&target->viewYawTarget);
        if (mode == 0x1F || mode == 0x29) {
            target->viewPitchTarget = target->viewPitchTarget < -20.0f ? -20.0f : target->viewPitchTarget > 80.0f ? 80.0f : target->viewPitchTarget;
        } else {
            target->viewPitchTarget = target->viewPitchTarget < -80.0f ? -80.0f : target->viewPitchTarget > 80.0f ? 80.0f : target->viewPitchTarget;
        }
        math_spring_angle_to_target(&target->viewYaw, target->viewYawTarget, &target->viewYawSpeed, 6.0f, 8.0f, scale);
        math_spring_angle_to_target(&target->viewPitch, target->viewPitchTarget, &target->viewPitchSpeed, 6.0f, 8.0f, scale);
        // RULE-EXCEPTION: in-place update, direction.x holds 1.0f and is then rotated in place (0x15127D80 swc1 $ft3,0x48($sp); 0x15127D94 lwc1 $ft5,0x48($sp); 0x15127DC8 swc1 $fv1,0x48($sp)); the 1.0f literal form scores 2029
        direction.x = 1.0f;
        horizontal = cosf(target->viewPitch * -0.017453292f) * direction.x;
        direction.y = sinf(target->viewPitch * -0.017453292f) * direction.x;
        direction.x = horizontal;
        horizontal = cosf(target->viewYaw * -0.017453292f) * direction.x;
        direction.z = sinf(target->viewYaw * -0.017453292f) * direction.x;
        direction.x = horizontal;
        point.x = origin.x + horizontal;
        point.y = origin.y + direction.y;
        point.z = origin.z + direction.z;
        target->viewTarget = point;
        target->viewOrigin = origin;
        target->viewDirection = direction;
        return 1;
    }
    // RULE-EXCEPTION: falling off the end, the reference leaves $v0 unset when the state is neither 0 nor 2 (0x15127AFC bnel $v1,$at,.L15127EA8 to the epilogue); return mode scores 770, return 0 or return state 605
}

void actor_update_pose_flags(void *);
void view_set_field_of_view_twice(s32, f32, f32, f32);
void sight_remove(void *);

void camera_leave_first_person(Camera *camera)
{
  Actor *v0;
  Actor *v1;
  u8 index;
  camera_restore_mode(camera, CAMERA_SLOT_AIM);
  camera->actorExtension->firstPersonView = 0;
  sight_remove(camera);
  camera->fovOffsetX = 0.0f;
  camera->fovOffsetY = 0.0f;
  camera->targetFovOffsetX = 0.0f;
  camera->targetFovOffsetY = 0.0f;
  view_set_field_of_view_twice(camera->viewIndex, 0.0f, 0.0f, 1.0f);
  gViews[camera->viewIndex].projectionScale = 1.0f;
  actor_update_pose_flags(camera->actor);
  gCameraSnapFrames[camera->viewIndex] = 2;
  v1 = camera->actor;
  index = v1->parentIndexPlusOne;
  if (index)
  {
    v0 = &gActors[index - 1];
  }
  else
  {
    v0 = v1;
  }
  v0->forcedHiddenViews &= ~(1 << camera->viewIndex);
  v0->hiddenViews &= ~(1 << camera->viewIndex);
  camera->snapUpdates = 1;
}
extern void camera_update_floor(void);

void camera_start_blend(Camera *camera, s32 duration, f32 yaw) {
    camera->blend.stage = 1;
    camera->blend.startLookAt.x = camera->focus.x;
    camera->blend.startLookAt.y = camera->focus.y;
    camera->blend.startLookAt.z = camera->focus.z;
    camera_update_floor();
}
f32 math_lerp_degrees(f32, f32, f32);
void camera_update_look_at_height(Camera *, f32 *);
void camera_update_angles(Camera *);
void camera_update_angle_offsets(void *, void *, void *);

s32 camera_update_blend(Camera *camera) {
    CameraBlend *state;
    s32 done;
    f32 dx;
    f32 dz;

    state = &camera->blend;
    if (camera->snapUpdates) {
        // RULE-EXCEPTION: camera-based reset beside state, the reference stores these through $s0
        // (0x15128060 sh $zero,0x834($s0); 0x15128064 sh $zero,0x7F4($s0));
        // state-> stores score 820
        camera->blend.endYaw = 999.0f;
        camera->blend.duration = 0;
        camera->blend.stage = 0;
        return 0;
    }
    switch (state->stage) {
    case 0:
        return 0;
    case 1:
        dx = camera->position.x - camera->actor->x_position;
        dz = camera->position.z - camera->actor->z_position;
        state->startDistance = sqrtf(dx * dx + dz * dz);
        camera->yawOffset = 0.0f;
        camera->yawOffsetVelocity = 0.0f;
        camera->pitchOffset = 0.0f;
        camera->pitchOffsetVelocity = 0.0f;
        camera->blendStartHeight = camera->position.y - camera->unk35C;
        camera_update_angles(camera);
        state->startYaw = camera->yaw;
        camera_update_angle_offsets(camera, &state->endYawOffset, &state->endPitchOffset);
        camera->blendTicksLeft = state->duration;
        state->fraction = 0.0f;
        state->stage = 2;
    case 2: {
        f32 angle;

        done = camera->blendTicksLeft == 0;
        if (camera->snapUpdates) {
            done = 1;
            state->fraction = 1.0f;
            camera->blendTicksLeft = 0;
        } else {
            state->fraction = 1.0f - (f32)camera->blendTicksLeft / state->duration;
        }
        camera_update_zoom(camera);
        state->endDistance = camera->targetDistance;
        camera->blendEndHeight = camera->targetHeight;
        state->endLookAt.x = camera->actor->x_position;
        camera_update_look_at_height(camera, &state->endLookAt.y);
        state->endLookAt.z = camera->actor->z_position;
        angle = state->endYaw;
        while (angle < 0.0f) {
            angle += 360.0f;
        }
        camera->focus.x = camera->actor->x_position;
        camera->focus.y = camera->actor->y_position;
        camera->focus.z = camera->actor->z_position;
        camera->relativeYaw = angle;
        while (camera->relativeYaw < -360.0f) {
            camera->relativeYaw += 360.0f;
        }
        camera->lookAt.x = state->startLookAt.x + (state->endLookAt.x - state->startLookAt.x) * state->fraction;
        camera->lookAt.y = state->startLookAt.y + (state->endLookAt.y - state->startLookAt.y) * state->fraction;
        camera->lookAt.z = state->startLookAt.z + (state->endLookAt.z - state->startLookAt.z) * state->fraction;
        if (camera->movementMode != 0x40) {
            camera->yaw = math_lerp_degrees(state->fraction, state->startYaw, state->endYaw);
            camera->yawRadians = camera->yaw * 0.017453292f;
        }
        gCameraBlendDistance = state->startDistance + (state->endDistance - state->startDistance) * state->fraction;
        gCameraBlendHeight = camera->blendStartHeight +
            (camera->blendEndHeight - camera->blendStartHeight) * state->fraction;
        camera->yawOffset = math_lerp_degrees(state->fraction, 0.0f, state->endYawOffset);
        camera->pitchOffset = math_lerp_degrees(state->fraction, 0.0f, state->endPitchOffset);
        if (done) {
            camera->blend.endYaw = 999.0f;
            camera->blend.duration = 0;
            camera->blend.stage = 0;
            camera->availableModes |= 8;
            break;
        }
        camera->blendTicksLeft -= gFrameTicks;
        if (camera->blendTicksLeft < 0) {
            camera->blendTicksLeft = 0;
        }
        return 1;
    }
    }
    // RULE-EXCEPTION: falling off the end, the reference leaves $v0 unset on the finished blend and for other states (0x15128374 b .L151283A0; 0x15128090 b .L151283A4); return 0 scores 675
}
void camera_move_aim(Camera *);
void camera_move_face_point();
void camera_move_swim(Camera *);
void camera_move_follow(Camera *);
void camera_move_fixed();
void camera_move_along_line();

void camera_run_movement_mode(Camera *camera) {
    switch (camera->movementMode) {
        case 0x80:
            camera_move_swim(camera);
            return;
        case 0x40:
            camera_move_fixed(camera);
            return;
        case 1:
            camera_move_follow(camera);
            return;
        case 8:
            camera_move_behind_actor((struct Game14F130Camera *)camera, 0.0f);
            return;
        case 2:
            camera_move_follow_current_yaw(camera);
            return;
        case 0x400:
            camera_move_face_point(camera);
            return;
        case 0x800:
            camera_move_follow(camera);
            return;
        case 0x100:
            camera_move_aim(camera);
            return;
        case 0x800000:
            camera_move_along_line(camera);
            break;
        case 0x2000:
            return;
    }
}

void camera_finish_update(Camera *camera) {
    u8 snapUpdates;
    Actor *target;

    camera_build_view_matrix(camera);
    target = camera->actor;
    snapUpdates = camera->snapUpdates;
    camera->previousActorPosition.x = target->x_position;
    camera->previousActorPosition.y = target->y_position;
    camera->previousActorPosition.z = target->z_position;
    if (snapUpdates != 0) {
        camera->snapUpdates = snapUpdates - 1;
    }
    if ((camera->availableModes & 8) && (camera->blockedTicksLeft <= 0)) {
        camera->blockedTicksLeft = 0x3C;
        camera_place_on_actor(camera, camera->actor);
    }
}
s32 camera_update_scene_view(Camera *);
s32 camera_update_blend(Camera *);
void camera_update_menu_view(void *);
void camera_update_sway(Camera *);
void camera_update_special_flags(Camera *);
void camera_update_close_view(u8 *);
void camera_update_overview(u8 *);
void camera_mode_400000_noop(s32);
s32 camera_update_first_person(Camera *);

s32 camera_run_exclusive_mode(Camera *camera) {
    s32 movementMode;

    if (camera_update_scene_view(camera) != 0) {
        return 1;
    }
    if (camera_update_blend(camera) != 0) {
        return 0;
    }
    movementMode = camera->movementMode;
    if (movementMode & 0x80000) {
        camera_update_menu_view(camera);
        camera->lookAt = camera->focus;
        camera_update_sway(camera);
        camera_update_special_flags(camera);
        camera_finish_update(camera);
        return 1;
    }
    if (movementMode & 0x100000) {
        camera_update_close_view((u8 *)camera);
        camera_update_special_flags(camera);
        camera_finish_update(camera);
        return 1;
    }
    if (movementMode & 0x200000) {
        camera_update_overview((u8 *)camera);
        camera_update_special_flags(camera);
        camera_finish_update(camera);
        return 1;
    }
    if (movementMode & 0x400000) {
        camera_mode_400000_noop((s32)camera);
        camera_update_special_flags(camera);
        camera_finish_update(camera);
        return 1;
    }
    if (camera_update_first_person(camera) != 0) {
        camera_finish_update(camera);
        return 1;
    }
    return 0;
}
void camera_before_aim_mode_noop(s32 camera) {

}
void camera_reset_to_player(Camera *camera) {
    s32 slot;
    s32 view;
    Actor *player;

    for (slot = 0; slot < 0x15; slot++) {
        camera->savedSlotUsed[slot] = 0;
    }
    camera->movementMode = 1;
    camera->motion = 0;
    camera->angleOffsetPreset = 1;
    camera->availableModes = 0xE;
    camera->distancePreset = 3;
    camera_apply_distance_preset(camera);
    view = camera->viewIndex;
    player = &gActors[view];
    camera->actor = player;
    camera->actorIndex = (s16) view;
    camera->controllerIndex = (s16) view;
    camera->actorExtension = player->extension;
    camera->targetVerticalOffset = 0.0f;
    camera->targetSideOffset = 0.0f;
    camera->verticalOffset = 0.0f;
    camera->sideOffset = 0.0f;
    camera->targetFocusFollowFraction = 1.0f;
    camera->actorExtension->aimState = 0;
    camera->aiming = 0;
}

void camera_place_on_actor(Camera *targetCamera, Actor *actor) {
    Camera *camera = targetCamera;
    Actor *object = actor;
    f32 coordinate;

    camera->unk35C = object->groundY;
    coordinate = object->x_position;
    camera->position.x = coordinate;
    camera->previousPosition.x = coordinate;
    coordinate = object->y_position;
    camera->position.y = coordinate;
    camera->previousPosition.y = coordinate;
    coordinate = object->z_position;
    camera->position.z = coordinate;
    camera->previousPosition.z = coordinate;
    camera->yaw =
        camera->actor->yaw - 180.0f;
    camera->actorExtension->unk_18C = 999.0f;
    camera->snapUpdates = 1;
}
