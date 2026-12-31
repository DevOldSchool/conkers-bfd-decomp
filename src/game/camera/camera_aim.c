#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/camera_aim.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 * Every source-unit function has a C body.
 */

typedef struct Game14D110Model {
    u8 pad0[0x1A2];
    u16 unk_1A2;
} Game14D110Model;

typedef struct Game14D110Pad {
    u16 buttons;
    s8 stickX;
    s8 stickY;
} Game14D110Pad;

typedef struct {
    u8 pad0[0x40];
    f32 angle;
    u8 pad44[0x36];
    u16 unk_7A;
    u8 pad7C[0x104];
    f32 unk_180;
    u8 pad184[0x198];
    struct Game14D110Model *model;
} Game14D110Target;

typedef struct {
    u8 pad0[0x12];
    s16 unk_12;
    u8 pad14[0x11C];
    Vec3f unk_130;
    Vec3f unk_13C;
    Vec3f unk_148;
    u8 pad154[0x18];
    f32 angle;
    f32 unk_170;
    u8 pad174[0x24];
    u8 unk_198;
} Game14D110Player;

typedef struct {
    Vec3f eye;
    f32 unk_0C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 angleOffsetPreset;
    f32 unk_30;
    f32 angle;
    f32 unk_38;
    f32 unk_3C;
    f32 unk_40;
    f32 unk_44;
    f32 unk_48;
    u8 field4C;
    u8 unk_4D;
    s8 unk_4E;
    u8 pad4F;
    f32 unk_50;
    f32 unk_54;
    f32 unk_58;
    f32 unk_5C;
    f32 unk_60;
    s32 unk_64;
} Game14D110State;

typedef struct Game14D110Camera {
    u8 pad0[0x34];
    s32 unk_34;
    u8 pad38[0x4C];
    s32 unk_84;
    u8 pad88[0xAC];
    s32 angleOffsetPreset;
    u8 pad138[4];
    s32 unk_13C;
    u8 pad140[0x4C];
    f32 verticalOffset;
    f32 targetVerticalOffset;
    f32 sideOffset;
    f32 targetSideOffset;
    u8 pad19C[0xA0];
    u8 snapUpdates;
    u8 viewIndex;
    u8 unk_23E;
    u8 pad23F[0x7D];
    Vec3f lookAt;
    u8 pad2C8[0x30];
    Vec3f position;
    Vec3f previousPosition;
    u8 pad310[0x34];
    f32 height;
    f32 targetHeight;
    u8 pad34C[8];
    f32 baseY;
    u8 pad358[4];
    f32 unk_35C;
    f32 waterY;
    u8 pad364[8];
    struct Game14D110Pad *pad;
    f32 distance;
    f32 targetDistance;
    u8 pad378[4];
    f32 yaw;
    u8 pad380[0x1C];
    f32 yawRadians;
    u8 pad3A0[0x30];
    Game14D110Target *actor;
    Game14D110Player *unk_3D4;
    u8 pad3D8[0x10];
    u8 collisionFree;
    u8 pad3E9[0x207];
    s32 unk_5F0;
    u8 pad5F4[0xC];
    u8 distanceBlocked;
    u8 pad601[3];
    f32 freeDistance;
    u8 pad608[0x134];
    s16 unk_73C;
    u8 pad73E[2];
    Game14D110State turn;
    u8 pad7A8[0xC];
    f32 timeStep;
    u8 pad7B8[0x18];
    f32 sideOffsetVelocity;
    f32 verticalOffsetVelocity;
    u8 pad7D8[0x72];
    s16 unk_84A;
    u8 unk_84C;
    u8 pad84D[0x67];
    f32 lastGunRecoil;
    u8 pad8B8[0x74];
    u8 pathActive;
} Game14D110Camera;

#define CAMERA_KIND_IS_SPECIAL(kind) \
    ((kind) == 9 || (kind) == 0x38 || (kind) == 0x39 || (kind) == 0x37 || (kind) == 0x3B || \
     (kind) == 0x15 || (kind) == 0x26 || (kind) == 0x3A)

void math_wrap_degrees_in_place(f32 *);
void camera_set_aim_offsets(Camera *);
void sight_create_for_action(Camera *, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void camera_start_aim(Game14D110Camera *camera) {
    Game14D110State *turn = &camera->turn;
    s32 kind;

    kind = camera->unk_23E;
    camera->unk_84A = 0x3C;
    // RULE-EXCEPTION: two spellings, the reference tests the loaded unk_23E ($v0) and keeps kind as its copy ($a1, move at 0x1511FC84); kind here scores 355 / 885
    if ((camera->unk_5F0 & 2) || camera->unk_23E == 9 || camera->unk_23E == 0x38 || camera->unk_23E == 0x39 ||
        camera->unk_23E == 0x37 || camera->unk_23E == 0x3B) {
        // RULE-EXCEPTION: dead store, the reference stores 0 and then 1 (0x1511FCB8 sb $zero,0x4D($v1) before 0x1511FCC4 sb $t9,0x4D($v1)); without the if/else the 0x5F0/0x23E test chain at 0x1511FC6C-0x1511FCAC disappears (5380)
        turn->unk_4D = 0;
    } else {
        turn->unk_4D = 1;
    }
    turn->unk_4D = 1;
    camera->unk_84C = 0;
    if (camera->unk_34 == 0x40) {
        turn->angle = camera->yaw;
    } else if (turn->unk_4D != 0) {
        if (CAMERA_KIND_IS_SPECIAL(camera->unk_23E)) {
            turn->angle = (f32)((camera->actor->unk_7A - camera->unk_3D4->unk_12) + 0xC000) * 0.005493164f;
        } else if (gActionDialogueId == 0x42 && kind == 0x1A) {
            turn->angle = camera->actor->angle;
        } else {
            turn->angle = camera->actor->angle - 180.0f;
        }
    } else {
        turn->angle = camera->yaw;
        camera->unk_84 &= ~0x280;
    }
    if (CAMERA_KIND_IS_SPECIAL(kind)) {
        turn->unk_38 = 0.0f;
        turn->unk_3C = 0.0f;
        sight_create_for_action((Camera *)camera, kind);
        camera->unk_84C = 1;
    } else if (kind == 2 || kind == 0x13) {
        turn->unk_38 = 0.0f;
        turn->unk_3C = 0.0f;
    } else if (kind != 0x1C) {
        if (kind == 0x34) {
            turn->unk_38 = 0.0f;
            turn->unk_3C = 0.0f;
        } else if (kind == 0xF) {
            turn->unk_38 = 27.0f;
            turn->unk_3C = 27.0f;
            turn->angle = camera->actor->angle + 225.0f;
        } else {
            turn->unk_38 = 0.0f;
            turn->unk_3C = 0.0f;
        }
    }
    camera_set_aim_offsets((Camera *)camera);
    math_wrap_degrees_in_place(&turn->angle);
    if (turn->field4C != 0) {
        turn->unk_38 = turn->unk_50;
        turn->unk_3C = turn->unk_50;
        turn->unk_44 = turn->unk_58;
        turn->angle += turn->unk_54;
    }
    turn->unk_20 = camera->yaw;
    turn->angleOffsetPreset = camera->angleOffsetPreset;
    if (camera->pathActive != 0) {
        turn->unk_24 = sqrtf((camera->lookAt.x - camera->position.x) * (camera->lookAt.x - camera->position.x) +
                             (camera->lookAt.z - camera->position.z) * (camera->lookAt.z - camera->position.z));
        turn->unk_28 = camera->height;
        turn->unk_30 = camera->baseY;
    } else {
        turn->unk_24 = camera->targetDistance;
        turn->unk_28 = camera->targetHeight;
        turn->unk_30 = camera->baseY;
    }
    camera->unk_35C = camera->lookAt.y;
    camera->baseY = camera->lookAt.y;
    turn->unk_44 = 110.0f;
    camera->targetHeight = 30.0f;
    camera->unk_3D4->angle = turn->angle;
    if (kind == 0 || kind == 0xC || CAMERA_KIND_IS_SPECIAL(kind)) {
        camera->targetHeight += 30.0f;
    }
    turn->unk_64 = 0;
    camera->unk_73C = 1;
    if (camera->snapUpdates != 0) {
        turn->angle = camera->actor->angle - 180.0f;
        camera->yaw = turn->angle;
        camera->yawRadians = camera->yaw * 0.017453292f;
        camera->sideOffset = camera->targetSideOffset;
        camera->verticalOffset = camera->targetVerticalOffset;
    }
    if (turn->unk_44 < camera->distance) {
        turn->unk_48 = turn->unk_44 * 1.2f;
        turn->unk_4E = -1;
    } else {
        turn->unk_48 = turn->unk_44 * 0.666666f;
        turn->unk_4E = 1;
    }
    if (kind == 0xA || kind == 2 || kind == 0x12 || kind == 3 || kind == 0x34) {
        turn->unk_48 = camera->targetDistance;
        turn->unk_4E = -1;
    }
    camera->unk_84 &= ~0x280;
    camera->targetDistance = turn->unk_44;
}

void math_wrap_degrees_in_place(f32 *);
f32 math_angle_difference(f32, f32);
void vector_get_direction(void *, void *, void *);
void math_spring_to_target(f32 *, f32, f32 *, f32, f32, f32);
void math_spring_angle_to_target(f32 *, f32, f32 *, f32, f32, f32);
void actor_fade(Actor *, u8, u8, u8, u8);
void collision_query_ground_in_range(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void camera_check_aim_release(Camera *);
void camera_update_distance(void *);
void camera_update_angles(void *);
void camera_update_height(void *);
void sight_remove(void *);
f32 cosf(f32);
f32 sinf(f32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void camera_move_aim(Camera *camera) {
    Game14D110State *turn = &((Game14D110Camera *)camera)->turn;
    f32 height;
    f32 distance;
    s32 kind;
    s32 special;

    kind = camera->actorContext;
    special = gActionDialogueId == 0x42 && kind == 0x1A;
    collision_query_ground_in_range(0, 0, &height, (s32)&camera->waterY, 0, 0, camera->position.x, camera->position.y,
                  camera->position.z, camera->position.y, 0, 0, -10000.0f, camera->position.y);
    camera->actorExtension->aimState = camera->aiming;
    camera->distance = sqrtf((camera->position.x - camera->lookAt.x) * (camera->position.x - camera->lookAt.x) +
                          (camera->position.z - camera->lookAt.z) * (camera->position.z - camera->lookAt.z));
    if (camera->snapUpdates != 0) {
        turn->unk_30 = height;
    }
    if (kind != 0x2A && camera->aiming != 3) {
        if (kind == 0xD) {
            camera->targetVerticalOffset = 100.0f;
        } else if (kind == 3) {
            turn->unk_38 = 15.0f;
            camera->targetSideOffset = 0.0f;
            turn->unk_44 = 350.0f;
            if (camera->distanceBlocked != 0) {
                turn->unk_3C *= camera->freeDistance * 0.0028571428f;
                turn->unk_3C = turn->unk_3C < 0.0f ? 0.0f : turn->unk_3C;
            }
        } else if (special) {
            camera->targetVerticalOffset = 18.0f;
            camera->targetSideOffset = 60.0f;
            turn->unk_44 = 250.0f;
            turn->angle = camera->actor->yaw;
        } else if (kind == 0x1A) {
            camera->targetVerticalOffset = 35.0f;
            camera->targetSideOffset = 100.0f;
            turn->unk_44 = 250.0f;
        } else {
            camera->targetVerticalOffset = 20.0f;
            camera->targetSideOffset = 0.0f;
            camera_set_aim_offsets(camera);
        }
    }
    camera->unk35C = camera->baseY = camera->lookAt.y;
    actor_fade(camera->actor, 2, 0xFF, 0x20, camera->viewIndex);
    distance = turn->unk_44;
    if (camera->aiming == 1) {
        s32 inside;
        s32 cosine;
        s32 sine;

        if (camera->aimTimeouts != 0) {
            camera->aimTimeouts -= gFrameTicks;
            if (camera->aimTimeouts <= 0) {
                camera->actorExtension->aimState = 1;
                camera->aiming = 2;
                turn->angle = camera->yaw;
                return;
            }
        }
        camera->angleOffsetPreset = 1;
        cosine = cosf(turn->unk_3C * 0.017453292f) * distance;
        sine = sinf(turn->unk_3C * 0.017453292f) * distance;
        camera->targetDistance = cosine;
        camera->targetHeight = sine;
        if (camera->snapUpdates != 0) {
            if (special) {
                turn->angle = camera->actor->yaw;
            } else {
                turn->angle = camera->actor->yaw - 180.0f;
            }
            camera->yaw = turn->angle;
            camera->yawRadians = camera->yaw * 0.017453292f;
            camera->sideOffset = camera->targetSideOffset;
            camera->verticalOffset = camera->targetVerticalOffset;
        }
        if (turn->unk_4D != 0) {
            // 0x15120524 calls math_angle_difference. The ROM takes its absolute value at 0x15120534.
            // rom-evidence: 0x1512053C c.lt.s, then 0x15120544 bc1fl and 0x1512054C b both reach 0x15120570.
            if (fabsf(math_angle_difference(camera->yaw, turn->angle)) < 0.01f) {
            }
        } else {
            camera->actorExtension->aimState = 1;
            camera->aiming = 2;
            goto finishTurn;
        }
        if (turn->unk_4E == -1) {
            inside = camera->distance < turn->unk_48;
        } else {
            inside = turn->unk_48 < camera->distance;
        }
        // RULE-EXCEPTION: redundant mask, takes the temporary $t9 that the reference skips between 0x1512056C (lb $t8)
        // and 0x151205CC (lbu $t2); without it the score is 820. `(turn->unk_4E ^ -1) == 0` above and no mask gives
        // the same bytes.
        if (inside || (turn->field4C & 0xFF)) {
            if (camera->distanceBlocked != 0) {
                math_spring_angle_to_target(&camera->yaw, turn->angle, &turn->unk_18, 10.0f, 18.0f, camera->timeStep);
            } else {
                math_spring_angle_to_target(&camera->yaw, turn->angle, &turn->unk_18, 5.0f, 9.0f, camera->timeStep);
            }
            math_spring_to_target(&camera->sideOffset, camera->targetSideOffset, &camera->sideOffsetVelocity,
                                  5.0f, 9.0f, camera->timeStep);
            math_spring_to_target(&camera->verticalOffset, camera->targetVerticalOffset,
                                  &camera->verticalOffsetVelocity, 5.0f, 9.0f, camera->timeStep);
            camera->yawRadians = camera->yaw * 0.017453292f;
        }
    finishTurn:;
    } else if (camera->aiming == 2) {
        s32 free;
        f32 reach;
        f32 rise;
        f32 speed;
        f32 offset;

        if (kind != 0) {
            speed = 0.0128f;
        } else {
            speed = 0.025f;
        }
        if (camera->snapUpdates != 0) {
            if (special) {
                turn->angle = camera->actor->yaw;
            } else {
                turn->angle = camera->actor->yaw - 180.0f;
            }
            camera->yaw = turn->angle;
            camera->yawRadians = camera->yaw * 0.017453292f;
            camera->sideOffset = camera->targetSideOffset;
            camera->verticalOffset = camera->targetVerticalOffset;
        }
        if (CAMERA_KIND_IS_SPECIAL(kind)) {
            if (camera->aimOnTarget == 0) {
                sight_create_for_action(camera, kind);
                camera->aimOnTarget = 1;
            }
        } else if (camera->aimOnTarget != 0) {
            sight_remove(camera);
            camera->aimOnTarget = 0;
        }
        if (kind != 0xD) {
            free = !camera->collisionFree;
            if (turn->unk_4D == 0) {
                if (!free) {
                    turn->unk_64 = 0;
                } else {
                    s32 stickX;

                    if (turn->unk_64 == 0) {
                        stickX = camera->controller->stick_x;
                        turn->unk_64 |= stickX > 0 ? 1 : stickX < 0 ? 2 : 0;
                    }
                    camera->position = camera->previousPosition;
                    if (turn->unk_64 & 1) {
                        stickX = camera->controller->stick_x;
                        camera->controller->stick_x = stickX > 0 ? 0 : stickX;
                    } else if (turn->unk_64 & 2) {
                        stickX = camera->controller->stick_x;
                        camera->controller->stick_x = stickX < 0 ? 0 : stickX;
                    }
                }
            }
            if (CAMERA_KIND_IS_SPECIAL(kind)) {
                turn->angle =
                    (camera->actor->facingAngle - camera->actorExtension->aimYawOffset + 0xC000) * 0.005493164f;
            } else if (special) {
                turn->angle = camera->actor->yaw;
            } else if (kind != 0xF) {
                if (camera->specialFlags & 2) {
                    turn->angle = (camera->actor->facingAngle - camera->actorExtension->aimYawOffset * 0.35f +
                        49152.0f) * 0.005493164f;
                } else {
                    if (kind == 0x34) {
                        turn->angle -= camera->controller->stick_x * speed * gFrameTicks;
                    }
                    turn->angle -= camera->controller->stick_x * speed * gFrameTicks;
                }
            }
            if (kind != 3 && kind != 0x1A && !special && kind != 0xF) {
                turn->unk_38 += camera->controller->stick_y * speed * gFrameTicks;
            }
            if (kind == 0x38) {
                if (camera->controller->button & 0x2000) {
                    offset = camera->lastGunRecoil -
                        (((Game14D110Model *)camera->actor->extension)->unk_1A2 >> 8) * 1.0986328f;
                } else {
                    offset = 0.0f;
                }
                turn->unk_38 += offset;
                camera->lastGunRecoil = (((Game14D110Model *)camera->actor->extension)->unk_1A2 >> 8) * 1.0986328f;
            }
            math_wrap_degrees_in_place(&turn->angle);
            if (kind == 0x34) {
                turn->unk_38 = turn->unk_38 < -5.0f ? -5.0f : turn->unk_38 > 15.0f ? 15.0f : turn->unk_38;
            } else if (kind == 0x12) {
                turn->unk_38 = turn->unk_38 < -40.0f ? -40.0f : turn->unk_38 > 15.0f ? 15.0f : turn->unk_38;
            } else if (kind == 2 || kind == 0xA || kind == 0x13) {
                turn->unk_38 = turn->unk_38 < -37.0f ? -37.0f : turn->unk_38 > 30.0f ? 30.0f : turn->unk_38;
            } else {
                turn->unk_38 = turn->unk_38 < -45.0f ? -45.0f : turn->unk_38 > 80.0f ? 80.0f : turn->unk_38;
            }
            if (gMultiplayer == 0 && CAMERA_KIND_IS_SPECIAL(kind)) {
                turn->unk_38 = turn->unk_38 < -20.0f ? -20.0f : turn->unk_38;
            }
            if (camera->snapUpdates != 0) {
                camera->yaw = turn->angle;
                turn->unk_3C = turn->unk_38;
                camera->sideOffset = camera->targetSideOffset;
                camera->verticalOffset = camera->targetVerticalOffset;
            } else if (kind != 0 || special) {
                math_spring_angle_to_target(&camera->yaw, turn->angle, &turn->unk_18, 3.91f, 8.21f, camera->timeStep);
                math_spring_angle_to_target(&turn->unk_3C, turn->unk_38, &turn->unk_1C, 3.91f, 8.21f, camera->timeStep);
                math_spring_to_target(&camera->sideOffset, camera->targetSideOffset, &camera->sideOffsetVelocity,
                                      3.91f, 8.21f, camera->timeStep);
                math_spring_to_target(&camera->verticalOffset, camera->targetVerticalOffset,
                                      &camera->verticalOffsetVelocity, 3.91f, 8.21f, camera->timeStep);
            } else {
                math_spring_angle_to_target(&camera->yaw, turn->angle, &turn->unk_18, 4.3f, 7.3f, camera->timeStep);
                math_spring_angle_to_target(&turn->unk_3C, turn->unk_38, &turn->unk_1C, 4.3f, 7.3f, camera->timeStep);
            }
        }
        camera->actorExtension->viewYaw = camera->yaw;
        camera->actorExtension->viewPitch = turn->unk_3C;
        camera->actorExtension->viewTarget = camera->lookAt;
        camera->actorExtension->viewOrigin = camera->position;
        while (camera->actorExtension->viewPitch > 180.0f) {
            camera->actorExtension->viewPitch -= 360.0f;
        }
        while (camera->actorExtension->viewPitch < -180.0f) {
            camera->actorExtension->viewPitch += 360.0f;
        }
        reach = cosf(turn->unk_3C * 0.017453292f) * distance;
        rise = sinf(turn->unk_3C * 0.017453292f) * distance;
        camera->targetDistance = reach;
        camera->targetHeight = rise;
        turn->eye.x = sinf(camera->yaw * 0.017453292f + 3.1415927f) * distance + camera->lookAt.x;
        turn->eye.y = sinf(turn->unk_3C * 0.017453292f + 3.1415927f) * distance + camera->lookAt.y;
        turn->eye.z = cosf(camera->yaw * 0.017453292f + 3.1415927f) * distance + camera->lookAt.z;
        if (turn->unk_3C >= 180.0f) {
            turn->unk_40 = turn->unk_3C - 360.0f;
        } else {
            turn->unk_40 = turn->unk_3C;
        }
        camera_check_aim_release(camera);
    } else if (camera->aiming == 3) {
        f32 difference;

        difference = fabsf(math_angle_difference(camera->yaw, turn->unk_20));
        camera->angleOffsetPreset = camera->savedAngleOffsetPreset[CAMERA_SLOT_AIM];
        if (camera->aimTimeouts != 0) {
            camera->aimTimeouts -= gFrameTicks;
            if (camera->aimTimeouts <= 0) {
                camera->actorExtension->aimState = 0;
                camera->aiming = 0;
                return;
            }
        }
        if ((camera->availableModes & 0x200000) || camera->actorContext == 9 || camera->actorContext == 0x38 ||
            camera->actorContext == 0x39 ||
            camera->actorContext == 0x37 || camera->actorContext == 0x3B || camera->actorContext == 0x15 ||
                camera->actorContext == 0x26 ||
            camera->actorContext == 0x3A) {
            turn->unk_4D = 0;
        }
        if (turn->unk_4D == 0 || difference < 45.0f) {
            camera->targetDistance = turn->unk_24;
            camera->targetHeight = turn->unk_28;
            if ((camera->specialFlags & 0x40) || camera->waterY != 0.0f) {
                camera->unk35C = turn->unk_30;
                camera->baseY = turn->unk_30;
            } else {
                camera->unk35C = camera->actor->groundY;
                camera->baseY = camera->actor->groundY;
            }
        }
        if (turn->unk_4D == 0 || difference < 0.05f) {
            camera->actorExtension->aimState = 0;
            camera->aiming = 0;
        } else {
            math_spring_angle_to_target(&camera->yaw, turn->unk_20, &turn->unk_18, 5.0f, 9.0f, camera->timeStep);
        }
    }
    camera->yawRadians = camera->yaw * 0.017453292f;
    if ((kind == 2 || kind == 0x13 || kind == 0x12 || kind == 0xA || kind == 0x34) && kind != 0xD) {
        Vec3f shift;
        f32 pitch;

        if (camera->specialFlags & 2) {
            pitch = turn->angle * -3.0f;
        } else {
            pitch = -35.0f;
        }
        shift.x = sinf(camera->yawRadians - 1.5707964f) * pitch;
        shift.z = cosf(camera->yawRadians - 1.5707964f) * pitch;
        if (camera->snapUpdates != 0) {
            turn->unk_0C = shift.x;
            turn->unk_14 = shift.z;
            turn->unk_5C = 0.0f;
        } else {
            math_spring_to_target(&turn->unk_0C, shift.x, &turn->unk_5C, 4.0f, 9.0f, camera->timeStep);
            math_spring_to_target(&turn->unk_14, shift.z, &turn->unk_60, 4.0f, 9.0f, camera->timeStep);
        }
    } else {
        math_spring_to_target(&turn->unk_0C, 0.0f, &turn->unk_5C, 4.0f, 9.0f, camera->timeStep);
        math_spring_to_target(&turn->unk_14, 0.0f, &turn->unk_60, 4.0f, 9.0f, camera->timeStep);
    }
    camera->actorExtension->viewTarget.x += turn->unk_0C;
    camera->actorExtension->viewTarget.z += turn->unk_14;
    camera->actorExtension->viewOrigin.x += turn->unk_0C;
    camera->actorExtension->viewOrigin.z += turn->unk_14;
    vector_get_direction(&camera->actorExtension->viewOrigin, &camera->actorExtension->viewTarget,
                         &camera->actorExtension->viewDirection);
    camera_update_distance(camera);
    camera_update_height(camera);
    camera_update_angles(camera);
}

f32 sinf(f32);
f32 cosf(f32);

void player_update_aim_view(Actor *arg0, OSContPad *arg1) {
    ActorExtension *aim;
    s32 kind;
    Vec3f destination;
    Vec3f origin;
    f32 angle;
    Vec3f direction;
    f32 intermediate;

    arg0->extension->aimState = 0;
    if (arg1->button & R_TRIG) {
        kind = arg0->extension->currentAction;
        if (kind == 9 || kind == 0x38 || kind == 0x39 || kind == 0x37 ||
            kind == 0x3B || kind == 0x15 || kind == 0x26 || kind == 0x3A) {
            aim = arg0->extension;
            angle = (arg0->yaw - 90.0f) * 0.017453292f;
            destination.x = arg0->x_position;
            destination.y = arg0->y_position + (f32)aim->height * 0.75f;
            destination.z = arg0->z_position;
            origin = destination;
            destination.x = sinf(angle) * 100.0f + origin.x;
            destination.y = origin.y;
            destination.z = cosf(angle) * 100.0f + origin.z;
            origin.y += arg0->y_position - arg0->old_y_position;
            aim->viewOrigin = origin;
            aim->viewTarget = destination;
            aim->aimState = 1;
            direction.x = 1.0f;
            intermediate = cosf(aim->viewPitch * -0.017453292f) * direction.x;
            direction.y = sinf(aim->viewPitch * -0.017453292f) * direction.x;
            direction.x = intermediate;
            intermediate = cosf(aim->viewYaw * -0.017453292f) * direction.x;
            direction.z = sinf(aim->viewYaw * -0.017453292f) * direction.x;
            direction.x = intermediate;
            aim->viewDirection = direction;
        }
    }
}

void camera_set_aim_offsets(Camera *camera) {
    s32 context;

    context = camera->actorContext;
    if (context != 0) {
        if (context == 0x34) {
            camera->targetVerticalOffset = 80.0f;
            camera->unk_784 = 350.0f;
            return;
        }
        if ((context == 0x3B) && ((gLevel == LEVEL_W3_HORROR_INTRO) || (gLevel == LEVEL_W3_HAUNTED_HOUSE))) {
            camera->targetVerticalOffset = -12.0f;
            camera->targetFocusSideOffset = -28.0f;
            camera->unk_784 = 106.0f;
            return;
        }
        if ((context == 2) || (context == 0xA) || (context == 0x13)) {
            camera->targetVerticalOffset = 10.0f;
            camera->availableModes = (camera->availableModes | 0x80);
            camera->unk_784 = 135.0f;
            camera->targetFocusSideOffset = 0.0f;
            return;
        }
        if ((context == 0x12) && (gLevel == LEVEL_W3_HAUNTED_HOUSE)) {
            camera->targetVerticalOffset = 10.0f;
            camera->unk_784 = 180.0f;
            camera->targetFocusSideOffset = 0.0f;
            return;
        }
        if (context == 0xF) {
            camera->targetVerticalOffset = 10.0f;
            camera->unk_784 = 480.0f;
            camera->targetFocusSideOffset = 0.0f;
            return;
        }
        if (context == 0x38) {
            camera->unk_784 = 110.0f;
            camera->targetVerticalOffset = 5.0f;
            camera->targetFocusSideOffset = 0.0f;
            return;
        }
        if (context == 0x15) {
            camera->unk_784 = 110.0f;
            camera->targetVerticalOffset = 25.0f;
            camera->targetFocusSideOffset = 0.0f;
            return;
        }
        camera->targetVerticalOffset = 5.0f;
        camera->unk_784 = 75.0f;
        camera->targetFocusSideOffset = 0.0f;
        return;
    }
    camera->unk_784 = 90.0f;
    camera->targetVerticalOffset = 25.0f;
    camera->targetFocusSideOffset = 0.0f;
}
void actor_fade(Actor *, u8, u8, u8, u8);
void sight_remove(void *);

void camera_check_aim_release(Camera *camera) {
    Game14D110State *turn = &((Game14D110Camera *)camera)->turn;

    if (camera->controller->button & 0x10) {
        return;
    }
    if (camera->savedMovementMode[1] == 0x40) {
        if (camera->zoneSubtype == 0xF) {
            camera->lineFollowRate = 0.0f;
            camera->lineFollowResponse = 0.0f;
        }
        camera->actorExtension->aimState = 0;
        camera->aiming = 0;
        camera->aimTimeouts = 0x3C;
    } else {
        camera->aimTimeouts = 0x3C;
        camera->aiming = 3;
    }
    camera->targetDistance = 200.0f;
    camera->targetHeight = 100.0f;
    camera->angleOffsetPreset = (s32)turn->angleOffsetPreset;
    turn->field4C = 0;
    camera->targetVerticalOffset = 0.0f;
    camera->targetFocusSideOffset = 0.0f;
    camera->targetSideOffset = 0.0f;
    actor_fade(camera->actor, 2, 0xFF, 0x20,
                  camera->viewIndex);
    if (camera->aimOnTarget != 0) {
        sight_remove(camera);
        camera->aimOnTarget = 0;
    }
}
