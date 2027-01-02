#include "types.h"
#include "game_functions.h"
#include "game_vec.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/actors/tank_controls_and_immune_states.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_resource_helpers.md
 */

/* Call context: math_wrap_degrees: unique active project prototype */
f32 math_wrap_degrees(f32);

f32 tank_angle_delta(f32 fromDegrees, f32 toDegrees) {
    f32 wrapped;
    f32 delta;

    fromDegrees = math_wrap_degrees(fromDegrees);
    wrapped = math_wrap_degrees(math_wrap_degrees(toDegrees) - fromDegrees);
    delta = wrapped;
    if (wrapped > 180.0f) {
        delta = -360.0f + wrapped;
    }
    return delta;
}

u16 math_heading(f32, f32, s32);

f32 tank_relative_yaw(Actor *tank, Actor *target) {
    return tank_angle_delta((f32)(math_heading(target->x_position - tank->x_position,
                                            tank->z_position - target->z_position, 0) + 0x4000) * 0.005493164f,
                         tank->yaw);
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 cosf(f32);
f32 sinf(f32);
f32 math_asin_clamped(f32);
f32 math_atan2(f32, f32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void guMtxL2F(f32 [4][4], Mtx *);

f32 tank_pitch_correction(Actor *tank, f32 pitch, f32 targetX, f32 targetY, f32 targetZ, f32 rangeOffset) {
    f32 (*transform)[4][4];
    f32 dx;
    f32 discriminant;
    f32 x;
    f32 y;
    f32 z;
    f32 secondTime;
    f32 speedY;
    f32 speedX;
    f32 root;
    f32 height;
    f32 distance;
    f32 dz;
    f32 result;
    f32 time;
    f32 matrix[4][4];
    // RULE-EXCEPTION: constant local, one mtc1 at 0x150ED448 feeds the mul/div at 0x150ED468-0x150ED52C from $f18; literals score 860
    f32 gravity = -2.5f;

    if (tank->jointMatrices != 0) {
        // RULE-EXCEPTION: reread, the reference keeps the field in $v1 with $v0 unused (0x150ED2AC lw $v1,0x1D4($a0)); copying before the test, or using the field directly, scores 15
        transform = tank->jointMatrices;
        guMtxL2F(matrix, (Mtx *)&transform[3]);
        matrix_transform_point(matrix, 0.0f, 0.0f, 1.0f, &x, &y, &z);
        x -= matrix[3][0];
        y -= matrix[3][1];
        z -= matrix[3][2];
        pitch = math_atan2(y, sqrtf(x * x + z * z)) * 57.295776f;
        if (pitch > 180.0f) {
            pitch -= 360.0f;
        }
        x = matrix[3][0];
        y = matrix[3][1];
        z = matrix[3][2];
    } else {
        x = tank->x_position;
        y = tank->y_position;
        z = tank->z_position;
    }
    dx = targetX - x;
    height = targetY - y;
    dz = targetZ - z;
    distance = sqrtf(dx * dx + dz * dz) - rangeOffset;
    if (distance < 100.0f) {
        distance = 100.0f;
    }
    result = 5000.0f;
    speedX = cosf(pitch * 0.017453292f) * 148.25f;
    speedY = sinf(pitch * 0.017453292f) * 148.25f;
    // RULE-EXCEPTION: integer 2, the reference multiplies by 2.0 (mul.s at 0x150ED470); 2.0f scores 1055
    discriminant = speedY * speedY + 2 * (height * gravity);
    if (discriminant > 0.0f) {
        root = sqrtf(discriminant);
        time = (-speedY - root) / gravity;
        if (time > 0.0f) {
            secondTime = (-speedY + root) / gravity;
            if (secondTime > 0.0f && time < secondTime) {
                time = secondTime;
            }
        }
        if (time > 0.0f) {
            // RULE-EXCEPTION: in-place update, mul.s $f2,$f2,$f10 at 0x150ED504; a separate product scores 635
            time *= speedX;
            result = distance - time;
        }
    } else {
        result = (math_asin_clamped(sqrtf(-2.0f * height * gravity) * 0.0067453627f) * 57.295776f - pitch) * 1000.0f;
    }
    return result;
}

void tank_hide_in_first_person(Actor *tank) {
    u8 playerIndex;
    ActorExtension *extension;
    Camera *camera;
    Actor *player;

    extension = tank->extension;
    if ((extension != 0) && (extension->computerControlled == 0)) {
        if (gMultiplayer != 0) {
            playerIndex = tank->playerIndex;
        } else {
            playerIndex = tank->owner;
        }
        if ((gPlayerControllers[playerIndex]->button & 0x10) != 0) {
            player = &gActors[playerIndex];
            if (player->extension->firstPersonView != 0) {
                camera = player->camera;
                if (camera != 0) {
                    tank->forcedHiddenViews |= (1 << camera->viewIndex);
                }
            }
        }
    }
}
void actor_scroll_texture(void *, s32, s32, s32, s32, s32, s32, s32);

void tank_scroll_tracks(Actor *tank, s32 left, s32 right) {
    s32 temp;
    s32 width;

    left = (left < -0x2D) ? -0x2D : (left > 0x2D) ? 0x2D : left;
    right = (right < -0x2D) ? -0x2D : (right > 0x2D) ? 0x2D : right;
    if (tank->id == 0x28) {
        width = 0x7C;
    } else {
        temp = left;
        left = right;
        width = 0x1C;
        right = temp;
    }
    actor_scroll_texture(tank, 0, 0, 0x800, 0x800, width, -right * 7, 0);
    actor_scroll_texture(tank, 1, width, 0x800, 0x800, width, -left * 7, 0);
}

s32 match_item_drop(s32, s32);
s32 actor_find_script_command(s32, s32);
s32 actor_catch_owner(Actor *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
void actor_launch_owner(Actor *, f32, f32, s32, s32);
s32 actor_control_attached_effects(Actor *, s16, s32, s32);
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
s32 ray_intersect_sphere(void *, void *, Vec3f *, f32, Vec3f *, Vec3f *, f32 *, f32 *);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void tank_update(Actor *tank) {
    s32 playerIndex;
    s8 aimViewPlusOne;
    s32 active;
    u8 hasPad;
    u8 driverIndex;
    u16 yaw;

    active = 1;
    if (gMultiplayer) {
        playerIndex = tank->playerIndex;
    } else {
        playerIndex = 0;
    }
    tank->forcedHiddenViews = 0;
    tank->owner = 0;
    hasPad = 0;
    driverIndex = tank->owner;
    yaw = tank->facingAngle;
    tank->acceleration = 0x10;
    tank->deceleration = 8;
    if (!gMultiplayer) {
        if (tank->carriedActor) {
            hasPad = 1;
            if (fabsf(tank->xz_velocity) > 5.0f) {
                tank->attackMoveIndexPlusOne = 1;
                tank->attackMoveTimeLeft = 2.0f;
                if (tank->xz_velocity < 0.0f) {
                    tank->attackMoveIndexPlusOne = 2;
                }
            }
        }
    } else {
        driverIndex = tank->playerIndex;
        if (tank->playerIndex != 0xFF) {
            if (!gActors[tank->playerIndex].extension->computerControlled) {
                hasPad = 1;
            }
            if (gActors[driverIndex].health) {
                if (gActors[driverIndex].extension->matchItemFlags & 0x80) {
                    if (gActors[driverIndex].extension->matchItemCharge) {
                        tank->immune = 0xFF;
                        if (gFrameTicks < gActors[driverIndex].extension->matchItemCharge) {
                            gActors[driverIndex].extension->matchItemCharge -= gFrameTicks;
                        } else {
                            gActors[driverIndex].extension->matchItemCharge = 0;
                            match_item_drop(driverIndex, 0);
                            tank->immune = 0;
                        }
                    }
                } else if ((gActors[driverIndex].extension->matchItemFlags & 0x10) &&
                           !gActors[driverIndex].extension->matchItemCharge) {
                    match_item_drop(driverIndex, 0);
                }
            }
        }
    }
    if (hasPad) {
        Actor *driver;
        OSContPad *pad;
        s32 action;
        u16 buttons;
        f32 speed;
        s8 steer;
        u8 itemFlags;
        s16 scale;
        s32 fireSlot;

        driver = &gActors[driverIndex];
        active = driver->health;
        speed = 0.0f;
        action = 0;
        if (active) {
            pad = &gControllerPads[driverIndex];
            steer = pad->stick_x;
            tank->acceleration = 0x32;
            tank->deceleration = 0x32;
            speed = 0.64f;
            itemFlags = driver->extension->matchItemFlags;
            if ((itemFlags & 1) && (gPlayerControllers[driverIndex]->button & 0x8000) &&
                driver->extension->matchItemCharge) {
                tank->acceleration = 0x1C;
                tank->deceleration = 0x1C;
                pad->stick_y = 0x50;
                speed *= 2.0f;
                if (gFrameTicks < driver->extension->matchItemCharge) {
                    driver->extension->matchItemCharge -= gFrameTicks;
                } else {
                    driver->extension->matchItemCharge = 0;
                    match_item_drop(driverIndex, 0);
                }
            }
            scale = 18.0f - tank->xz_velocity * (0.32f / speed);
            scale = (scale * 0.5f + 9.0f) * gFrameTimeStep;
            buttons = gPlayerControllers[driverIndex]->button;
            if (scale < 10) {
                scale = 10;
            }
            if ((buttons & 0x10) && ((driver->extension->matchItemFlags & 2) || (!gMultiplayer))) {
                speed = 0.0f;
                action = 0x1F;
                steer = 0;
                tank->unk22B = 0;
                tank->xz_velocity = 0.0f;
            }
            tank->unk22B += (steer - tank->unk22B) / 4;
            if (gMultiplayer) {
                tank->unk22B = steer;
            }
            if ((!steer) && (tank->unk22B >= -4) && (tank->unk22B < 5)) {
                tank->unk22B = 0;
            }
            tank->targetAngle = tank->facingAngle - tank->unk22B * scale;
            tank->movementControl |= 0x40;
            fireSlot = driverIndex;
            if ((gMultiplayer) && (driverIndex < 2) && (gMatchPartnerSlots[driverIndex])) {
                fireSlot = gMatchPartnerSlots[driverIndex];
            }
            if (gControllerPressed[fireSlot] & 0x2000) {
                tank->scriptTimer = 0;
                tank->scriptCommand = (ActorScriptCommand *)actor_find_script_command(0, 2);
            }
        }
        if (tank->disable_run) {
            speed = 0.0f;
            tank->disable_run--;
        }
        tank->stickSpeed = gControllerPads[driverIndex].stick_y * speed;
        driver->extension->availableAction = action;
        driver->extension->currentAction = action;
    } else if (gDebugActorIndex < gPlayerCountWithBots) {
        player_update_stored_buttons((struct PlayerTimerActor *)tank);
        if ((driverIndex < 4) && (gPlayerControllers[driverIndex]->button & 0x2000)) {
            gActorButtonsPressed = 0x2000;
        }
        if (gActorButtonsPressed & 0x2000) {
            tank->wantedAnimation = 1;
        }
    }
    tank->acceleration = 0x32;
    tank->deceleration = 0x32;
    if ((!gMultiplayer) || (gDebugActorIndex >= gPlayerCountWithBots) || (!tank->extension->deathStage)) {
        actor_update_scripted_movement(tank);
    }
    if (!tank->interaction_state) {
        return;
    }
    if (tank->scriptKey == 0xD) {
        actor_catch_owner(tank, 180.0f, 5, 0x44, 1, 0x10, 0xFF, 0, 0, 0);
    } else if ((!gMultiplayer) && (gActorTouchMask & 1)) {
        if ((!gActors[tank->owner].parentIndexPlusOne) && (!gActors[tank->owner].extension->currentAction) &&
             (tank->taskAttributes & 0x400)) {
            if ((gActors[tank->owner].stickSpeed > 15.0f) && (gActors[tank->owner].y_velocity > 10.0f)) {
                actor_launch_owner(tank, 68.0f, 4.0f, 0xD, 5);
            } else if ((!gActors[tank->owner].disable_run) && (gActors[tank->owner].heightAboveGround > 70.0f) &&
                       (!gActors[tank->owner].stunned) &&
                       (actor_distance_xz(&gActors[tank->owner], tank) < 100.0f)) {
                actor_catch_owner(tank, 180.0f, 5, 0x44, 1, 0x10, 0xFF, 0, 1, 0);
            }
        }
    }
    {
        s32 left;
        s32 right;

        right = 0;

        if (tank->health) {
            f32 turn;
            f32 drive;
            // RULE-EXCEPTION: constant local (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM loads 1.0f and multiplies by it at 0x150EDFB8-0x150EDFC4; a folded literal drops the mul.s and scores 2974.
            f32 gain = 1.0f;
            s16 delta;

            turn = tank->stickSpeed;
            drive = tank->xz_velocity;
            delta = (s16)(tank->facingAngle - yaw) / 70;
            if (fabsf(turn) > 4.0f) {
                drive = drive * 0.6f + turn * (0.4f * gain);
            }
            left = (s32)drive + delta;
            right = (s32)drive - delta;
        } else {
            left = 0;
        }
        tank_scroll_tracks(tank, left, right);
    }
    if ((tank->id == 0x77) || (tank->id == 0x28)) {
        s32 braking;

        if ((tank->xz_velocity > 5.0f) && (tank->stickSpeed <= 0.0f)) {
            braking = 1;
        } else if ((tank->xz_velocity < -5.0f) && (tank->stickSpeed >= 0.0f)) {
            braking = 1;
        } else {
            braking = 0;
        }
        if (braking) {
            actor_control_attached_effects(tank, 0x19, 0xD, 0);
        } else {
            actor_control_attached_effects(tank, 0x19, 0xE, 0);
        }
        // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): braking holds the test and then the animation base; the ROM keeps both in $v1 (test at 0x150EE0A8 and 0x150EE0EC, results at 0x150EE0F8 and 0x150EE0FC); an inline ternary scores 93, a separate local 410.
        braking = braking ? 0xC : 0xF;
        tank->blinkCode[0] = braking + 0xA;
        tank->blinkCode[1] = 0x13;
    }
    if (gActors[playerIndex].extension->computerControlled) {
        if (tank->extension->targetIndex >= 0) {
            f32 distance;
            f32 leadTime;
            Actor *target;
            f32 radius;
            f32 angle;
            f32 offsetX;
            f32 offsetZ;
            f32 tilt;
            f32 heading;
            f32 lead;
            f32 pitch;
            f32 yaw;

            target = &gActors[tank->extension->targetIndex];
            distance = sqrtf((target->x_position - tank->x_position) * (target->x_position - tank->x_position) +
                             (target->z_position - tank->z_position) * (target->z_position - tank->z_position));
            leadTime = distance / 200.0f;
            lead = target->xz_velocity * leadTime;
            angle = target->yaw * 0.017453292f;
            offsetX = sinf(angle) * lead;
            offsetZ = cosf(angle) * lead;
            target->x_position += offsetX;
            target->z_position += offsetZ;
            heading = tank_relative_yaw(tank, target) * 0.017453292f;
            pitch = sinf(heading) * cosf(tank->roll * 0.017453292f);
            yaw = cosf(heading) * cosf(tank->pitch * 0.017453292f);
            tilt = math_atan2(pitch * 1000.0f, yaw * 1000.0f);
            radius = tank->extension->aimError * 400.0f;
            tank->extension->turretYaw -=
                tank_angle_delta(tilt * 57.295776f + tank->extension->aimError * 10.0f,
                                 tank->extension->turretYaw) * 0.125f;
            tank->extension->turretPitch +=
                tank_pitch_correction(tank, tank->extension->turretPitch - tank->pitch,
                              target->x_position, target->y_position, target->z_position, radius) * 0.001f;
            target->x_position -= offsetX;
            target->z_position -= offsetZ;
        } else {
            tank->extension->turretYaw *= 0.9f;
            tank->extension->turretPitch *= 0.9f;
        }
    } else if (hasPad && active) {
        f32 step;
        f32 dz;
        f32 limit;
        Actor *target;
        f32 best;
        s32 i;
        s32 bestIndex;
        s32 count;

        best = 0.0f;
        step = 3.0f * gFrameTimeStep;
        bestIndex = -1;
        aimViewPlusOne = 0;
        count = gPlayerCountWithBots;
        if ((gMultiplayer) && (playerIndex < 2) && (gMatchPartnerSlots[playerIndex])) {
            aimViewPlusOne = gMatchPartnerSlots[playerIndex] + 1;
        } else {
            if (gControllerPads[playerIndex].button & 1) {
                tank->extension->turretYaw += step;
            }
            if (gControllerPads[playerIndex].button & 2) {
                tank->extension->turretYaw -= step;
            }
        }
        if (gActors[driverIndex].extension->firstPersonView) {
            aimViewPlusOne = playerIndex + 1;
        }
        if (!gMultiplayer) {
            count = 25;
        }
        if (!aimViewPlusOne) {
            for (i = 0; i < count; i++) {
                f32 weight;

                if (i != playerIndex) {
                    if (!gMultiplayer && !(gActors[i].noShoveFlags & 0x40)) {
                        continue;
                    }
                    weight = tank_angle_delta(tank_relative_yaw(tank, &gActors[i]), tank->extension->turretYaw);
                    if (weight < 0.0f) {
                        weight = -weight;
                    }
                    weight = 35.0f - weight;
                    if (weight < 0.0f) {
                        weight = 0.0f;
                    }
                    if (weight > 0.0f) {
                        f32 dx;

                        dx = tank->x_position - gActors[i].x_position;
                        dz = tank->z_position - gActors[i].z_position;
                        // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): dx holds the x offset and then the distance; the ROM's mov.s $f2,$f0 at 0x150EE610 writes the distance over dx; a separate local adds instructions.
                        dx = sqrtf(dx * dx + dz * dz);
                        if (dx < 7000.0f) {
                            if (dx < 1.0f) {
                                dx = 1.0f;
                            }
                            weight /= dx;
                            if (best < weight) {
                                best = weight;
                                bestIndex = i;
                            }
                        }
                    }
                }
            }
            if (bestIndex != -1) {
                f32 turn;

                target = &gActors[bestIndex];
                // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): limit holds the aim height and then the clamp limit; the ROM keeps the height (0x150EE6D8, 0x150EE710) and the limit (0x150EE74C) in $f14; a separate height gets $f0 and scores 330.
                if (gMultiplayer) {
                    limit = target->y_position + 40.0f;
                } else {
                    limit = target->boxTopY;
                }
                turn = tank_pitch_correction(tank, 0.0f, target->x_position, limit, target->z_position, 0.0f) * 0.001f;
                limit = 4.0f * gFrameTimeStep;
                if (turn > limit) {
                    turn = limit;
                }
                if (turn < -limit) {
                    turn = -limit;
                }
                tank->extension->turretPitch += turn;
            } else {
                tank->extension->turretPitch *= 0.9f;
            }
        } else {
            s32 j;
            s32 result;
            f32 hitX;
            f32 hitY;
            f32 hitZ;
            Vec3f dir;
            f32 inv;
            f32 range;
            Vec3f point;
            Vec3f normal;
            f32 hitDist;
            f32 hitTime;
            Camera *cam;
            ActorExtension *state;

            cam = &gCameras[aimViewPlusOne - 1];
            state = cam->actorExtension;
            if (cam->actorExtension->firstPersonView) {
                f32 pitch;
                f32 turn;
                f32 fullTurn = 360.0f;

                pitch = -state->viewPitch;
                turn = state->viewYaw;
                pitch -= tank->pitch;
                turn = tank->yaw - 90.0f - turn;
                while (pitch > 180.0f) {
                    pitch -= fullTurn;
                }
                while (pitch < -180.0f) {
                    pitch += fullTurn;
                }
                while (turn > 180.0f) {
                    turn -= fullTurn;
                }
                if (!(turn < -180.0f)) {
                    goto applyView;
                }
                do {
                    turn += fullTurn;
                } while (turn < -180.0f);
            applyView:
                tank->extension->turretPitch = pitch;
                tank->extension->turretYaw = turn;
            } else {
                dir.x = cam->lookAt.x - cam->position.x;
                dir.y = cam->lookAt.y - cam->position.y;
                dir.z = cam->lookAt.z - cam->position.z;
                inv = 1.0f / sqrtf(dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y));
                dir.x *= inv;
                dir.y *= inv;
                dir.z *= inv;
                range = 100000.0f;
                result = collision_cast_ray(cam->position.x, cam->position.y, cam->position.z, dir.x, dir.y, dir.z, NULL,
                                       NULL, &hitX, &hitY, &hitZ, &range, NULL, NULL, 0.0f);
                if (result) {
                    result = 1;
                }
                for (j = 0; j < gPlayerCountWithBots; j++) {
                    if (tank->team != gActors[j].team) {
                        hitX = gActors[j].x_position - cam->position.x;
                        hitZ = gActors[j].z_position - cam->position.z;
                        if (sqrtf(hitX * hitX + hitZ * hitZ) + 200.0f < range) {
                            if (ray_intersect_sphere(&cam->position, &dir, (Vec3f *)&gActors[j].x_position, 150.0f, &point, &normal,
                                              &hitDist, &hitTime) &&
                                (hitDist < range)) {
                                range = hitDist;
                                result = 2;
                            }
                        }
                    }
                }
                state->matchItemFlags &= ~0x40;
                if (result) {
                    if (result == 2) {
                        state->matchItemFlags |= 0x40;
                    }
                    hitX = dir.x * range + cam->position.x;
                    hitY = dir.y * range + cam->position.y;
                    hitZ = dir.z * range + cam->position.z;
                    tank->extension->turretPitch += tank_pitch_correction(tank, 0.0f, hitX, hitY, hitZ, 0.0f) * 0.001f;
                } else {
                    tank->extension->turretPitch *= 0.9f;
                }
            }
        }
    }
    if (tank->extension->turretPitch < -20.0f) {
        tank->extension->turretPitch = -20.0f;
    }
    if (tank->extension->turretPitch > 80.0f) {
        tank->extension->turretPitch = 80.0f;
    }
    if (tank->extension->turretYaw > 360.0f) {
        tank->extension->turretYaw -= 360.0f;
    }
    if (tank->extension->turretYaw < 0.0f) {
        tank->extension->turretYaw += 360.0f;
    }
    tank->unk2E4.h[0] = tank->extension->turretYaw * 50.0f;
    tank->unk2E4.h[1] = -(s16)(tank->extension->turretPitch * 50.0f);
}
void camera_enter_aim(void *, s32);
void view_flash_start(s32, s32, s32, s32, s32, s32);

void actor_update_immune_aim_view(Actor *actor) {
    u8 *player;
    Camera *camera;
    s32 playerIndex;
    actor->drawType = 3;
    actor->collisionRadius = 0;
    actor->immune = 0xFF;
    actor->teamPlusOne = 0;
    if (actor->camera != NULL) {
        camera = actor->camera;
        playerIndex = 0;
        if (camera->viewIndex == 3) {
            playerIndex = 1;
        }
        camera_enter_aim(camera, playerIndex);
        actor->extension->currentAction = 0x29;
        gControllerPads[playerIndex].button &= 0xFFEF;
        player = (u8 *)&gActors[playerIndex];
        player[0x2FC] |= 1 << camera->viewIndex;
        if (player[0x10A] != 0) {
            view_flash_start(0xFF, 0, 0, 0xB4, 0x14, camera->viewIndex);
            player[0x10A] = 0;
        }
    }
}
void actor_draw_type_3_entry_noop(s32, s32, s32);

void actor_update_immune_scripted_movement(Actor *actor) {
    if (actor->drawType != 3) {
        actor_draw_type_3_entry_noop((s32)actor, 0xF, 0x437A0000);
        actor->drawType = 3;
        actor->collisionRadius = 0;
        actor->immune = 0xFF;
    }
    actor_update_scripted_movement(actor);
}
