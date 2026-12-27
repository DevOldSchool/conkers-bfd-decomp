#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_14D110.c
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
void func_151216F8(Camera *);
void func_151C9BA0(Camera *, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_1511FC60(Game14D110Camera *camera) {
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
        } else if (D_800D1940 == 0x42 && kind == 0x1A) {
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
        func_151C9BA0((Camera *)camera, kind);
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
    func_151216F8((Camera *)camera);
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
void func_150491EC(void *, void *, void *);
void math_spring_to_target(f32 *, f32, f32 *, f32, f32, f32);
void math_spring_angle_to_target(f32 *, f32, f32 *, f32, f32, f32);
void actor_fade(Actor *, u8, u8, u8, u8);
void func_1510E7A4(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void func_151218C4(Camera *);
void func_15123A54(void *);
void func_15125594(void *);
void func_1512E140(void *);
void func_151C9ED4(void *);
f32 cosf(f32);
f32 sinf(f32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void func_15120158(Camera *arg0) {
    Game14D110State *turn = &((Game14D110Camera *)arg0)->turn;
    f32 height;
    f32 distance;
    s32 kind;
    s32 special;

    kind = arg0->actorContext;
    special = D_800D1940 == 0x42 && kind == 0x1A;
    func_1510E7A4(0, 0, &height, (s32)&arg0->waterY, 0, 0, arg0->position.x, arg0->position.y,
                  arg0->position.z, arg0->position.y, 0, 0, -10000.0f, arg0->position.y);
    arg0->actorExtension->aimState = arg0->aiming;
    arg0->distance = sqrtf((arg0->position.x - arg0->lookAt.x) * (arg0->position.x - arg0->lookAt.x) +
                          (arg0->position.z - arg0->lookAt.z) * (arg0->position.z - arg0->lookAt.z));
    if (arg0->snapUpdates != 0) {
        turn->unk_30 = height;
    }
    if (kind != 0x2A && arg0->aiming != 3) {
        if (kind == 0xD) {
            arg0->targetVerticalOffset = 100.0f;
        } else if (kind == 3) {
            turn->unk_38 = 15.0f;
            arg0->targetSideOffset = 0.0f;
            turn->unk_44 = 350.0f;
            if (arg0->distanceBlocked != 0) {
                turn->unk_3C *= arg0->freeDistance * 0.0028571428f;
                turn->unk_3C = turn->unk_3C < 0.0f ? 0.0f : turn->unk_3C;
            }
        } else if (special) {
            arg0->targetVerticalOffset = 18.0f;
            arg0->targetSideOffset = 60.0f;
            turn->unk_44 = 250.0f;
            turn->angle = arg0->actor->yaw;
        } else if (kind == 0x1A) {
            arg0->targetVerticalOffset = 35.0f;
            arg0->targetSideOffset = 100.0f;
            turn->unk_44 = 250.0f;
        } else {
            arg0->targetVerticalOffset = 20.0f;
            arg0->targetSideOffset = 0.0f;
            func_151216F8(arg0);
        }
    }
    arg0->unk35C = arg0->baseY = arg0->lookAt.y;
    actor_fade(arg0->actor, 2, 0xFF, 0x20, arg0->viewIndex);
    distance = turn->unk_44;
    if (arg0->aiming == 1) {
        s32 inside;
        s32 cosine;
        s32 sine;

        if (arg0->aimTimeouts != 0) {
            arg0->aimTimeouts -= gFrameTicks;
            if (arg0->aimTimeouts <= 0) {
                arg0->actorExtension->aimState = 1;
                arg0->aiming = 2;
                turn->angle = arg0->yaw;
                return;
            }
        }
        arg0->angleOffsetPreset = 1;
        cosine = cosf(turn->unk_3C * 0.017453292f) * distance;
        sine = sinf(turn->unk_3C * 0.017453292f) * distance;
        arg0->targetDistance = cosine;
        arg0->targetHeight = sine;
        if (arg0->snapUpdates != 0) {
            if (special) {
                turn->angle = arg0->actor->yaw;
            } else {
                turn->angle = arg0->actor->yaw - 180.0f;
            }
            arg0->yaw = turn->angle;
            arg0->yawRadians = arg0->yaw * 0.017453292f;
            arg0->sideOffset = arg0->targetSideOffset;
            arg0->verticalOffset = arg0->targetVerticalOffset;
        }
        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test
        // here after the angle compare, whose two edges both go to 0x15120570 (0x15120544 bc1fl, 0x1512054C b), so
        // the wording and position of the false operand are a guess; a local holding FALSE gives the same bytes.
        // Without it the branch at 0x1512054C and its delay slot disappear (score 400). The rules checker flags
        // this form only through this note; an empty `if` around the compare does not give the same bytes.
        // The debug build has a second operand here too (0x151268AC lbu $t3,0xAD($t2), a byte of arg0->actor), but joined
        // with ||, so it does not give the retail wording.
        if (turn->unk_4D == 0 || (fabsf(math_angle_difference(arg0->yaw, turn->angle)) < 0.01f && FALSE)) {
            arg0->actorExtension->aimState = 1;
            arg0->aiming = 2;
        } else {
            if (turn->unk_4E == -1) {
                inside = arg0->distance < turn->unk_48;
            } else {
                inside = turn->unk_48 < arg0->distance;
            }
            // RULE-EXCEPTION: redundant mask, takes the temporary $t9 that the reference skips between 0x1512056C (lb $t8)
            // and 0x151205CC (lbu $t2); without it the score is 820. `(turn->unk_4E ^ -1) == 0` above and no mask gives
            // the same bytes.
            if (inside || (turn->field4C & 0xFF)) {
                if (arg0->distanceBlocked != 0) {
                    math_spring_angle_to_target(&arg0->yaw, turn->angle, &turn->unk_18, 10.0f, 18.0f, arg0->timeStep);
                } else {
                    math_spring_angle_to_target(&arg0->yaw, turn->angle, &turn->unk_18, 5.0f, 9.0f, arg0->timeStep);
                }
                math_spring_to_target(&arg0->sideOffset, arg0->targetSideOffset, &arg0->sideOffsetVelocity, 5.0f, 9.0f, arg0->timeStep);
                math_spring_to_target(&arg0->verticalOffset, arg0->targetVerticalOffset, &arg0->verticalOffsetVelocity, 5.0f, 9.0f, arg0->timeStep);
                arg0->yawRadians = arg0->yaw * 0.017453292f;
            }
        }
    } else if (arg0->aiming == 2) {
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
        if (arg0->snapUpdates != 0) {
            if (special) {
                turn->angle = arg0->actor->yaw;
            } else {
                turn->angle = arg0->actor->yaw - 180.0f;
            }
            arg0->yaw = turn->angle;
            arg0->yawRadians = arg0->yaw * 0.017453292f;
            arg0->sideOffset = arg0->targetSideOffset;
            arg0->verticalOffset = arg0->targetVerticalOffset;
        }
        if (CAMERA_KIND_IS_SPECIAL(kind)) {
            if (arg0->aimOnTarget == 0) {
                func_151C9BA0(arg0, kind);
                arg0->aimOnTarget = 1;
            }
        } else if (arg0->aimOnTarget != 0) {
            func_151C9ED4(arg0);
            arg0->aimOnTarget = 0;
        }
        if (kind != 0xD) {
            free = !arg0->collisionFree;
            if (turn->unk_4D == 0) {
                if (!free) {
                    turn->unk_64 = 0;
                } else {
                    s32 stickX;

                    if (turn->unk_64 == 0) {
                        stickX = arg0->controller->stick_x;
                        turn->unk_64 |= stickX > 0 ? 1 : stickX < 0 ? 2 : 0;
                    }
                    arg0->position = arg0->previousPosition;
                    if (turn->unk_64 & 1) {
                        stickX = arg0->controller->stick_x;
                        arg0->controller->stick_x = stickX > 0 ? 0 : stickX;
                    } else if (turn->unk_64 & 2) {
                        stickX = arg0->controller->stick_x;
                        arg0->controller->stick_x = stickX < 0 ? 0 : stickX;
                    }
                }
            }
            if (CAMERA_KIND_IS_SPECIAL(kind)) {
                turn->angle = (arg0->actor->facingAngle - arg0->actorExtension->aimYawOffset + 0xC000) * 0.005493164f;
            } else if (special) {
                turn->angle = arg0->actor->yaw;
            } else if (kind != 0xF) {
                if (arg0->specialFlags & 2) {
                    turn->angle = (arg0->actor->facingAngle - arg0->actorExtension->aimYawOffset * 0.35f + 49152.0f) * 0.005493164f;
                } else {
                    if (kind == 0x34) {
                        turn->angle -= arg0->controller->stick_x * speed * gFrameTicks;
                    }
                    turn->angle -= arg0->controller->stick_x * speed * gFrameTicks;
                }
            }
            if (kind != 3 && kind != 0x1A && !special && kind != 0xF) {
                turn->unk_38 += arg0->controller->stick_y * speed * gFrameTicks;
            }
            if (kind == 0x38) {
                if (arg0->controller->button & 0x2000) {
                    offset = arg0->lastGunRecoil - (((Game14D110Model *)arg0->actor->extension)->unk_1A2 >> 8) * 1.0986328f;
                } else {
                    offset = 0.0f;
                }
                turn->unk_38 += offset;
                arg0->lastGunRecoil = (((Game14D110Model *)arg0->actor->extension)->unk_1A2 >> 8) * 1.0986328f;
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
            if (arg0->snapUpdates != 0) {
                arg0->yaw = turn->angle;
                turn->unk_3C = turn->unk_38;
                arg0->sideOffset = arg0->targetSideOffset;
                arg0->verticalOffset = arg0->targetVerticalOffset;
            } else if (kind != 0 || special) {
                math_spring_angle_to_target(&arg0->yaw, turn->angle, &turn->unk_18, 3.91f, 8.21f, arg0->timeStep);
                math_spring_angle_to_target(&turn->unk_3C, turn->unk_38, &turn->unk_1C, 3.91f, 8.21f, arg0->timeStep);
                math_spring_to_target(&arg0->sideOffset, arg0->targetSideOffset, &arg0->sideOffsetVelocity, 3.91f, 8.21f, arg0->timeStep);
                math_spring_to_target(&arg0->verticalOffset, arg0->targetVerticalOffset, &arg0->verticalOffsetVelocity, 3.91f, 8.21f, arg0->timeStep);
            } else {
                math_spring_angle_to_target(&arg0->yaw, turn->angle, &turn->unk_18, 4.3f, 7.3f, arg0->timeStep);
                math_spring_angle_to_target(&turn->unk_3C, turn->unk_38, &turn->unk_1C, 4.3f, 7.3f, arg0->timeStep);
            }
        }
        arg0->actorExtension->viewYaw = arg0->yaw;
        arg0->actorExtension->viewPitch = turn->unk_3C;
        arg0->actorExtension->viewTarget = arg0->lookAt;
        arg0->actorExtension->viewOrigin = arg0->position;
        while (arg0->actorExtension->viewPitch > 180.0f) {
            arg0->actorExtension->viewPitch -= 360.0f;
        }
        while (arg0->actorExtension->viewPitch < -180.0f) {
            arg0->actorExtension->viewPitch += 360.0f;
        }
        reach = cosf(turn->unk_3C * 0.017453292f) * distance;
        rise = sinf(turn->unk_3C * 0.017453292f) * distance;
        arg0->targetDistance = reach;
        arg0->targetHeight = rise;
        turn->eye.x = sinf(arg0->yaw * 0.017453292f + 3.1415927f) * distance + arg0->lookAt.x;
        turn->eye.y = sinf(turn->unk_3C * 0.017453292f + 3.1415927f) * distance + arg0->lookAt.y;
        turn->eye.z = cosf(arg0->yaw * 0.017453292f + 3.1415927f) * distance + arg0->lookAt.z;
        if (turn->unk_3C >= 180.0f) {
            turn->unk_40 = turn->unk_3C - 360.0f;
        } else {
            turn->unk_40 = turn->unk_3C;
        }
        func_151218C4(arg0);
    } else if (arg0->aiming == 3) {
        f32 difference;

        difference = fabsf(math_angle_difference(arg0->yaw, turn->unk_20));
        arg0->angleOffsetPreset = arg0->savedAngleOffsetPreset[CAMERA_SLOT_AIM];
        if (arg0->aimTimeouts != 0) {
            arg0->aimTimeouts -= gFrameTicks;
            if (arg0->aimTimeouts <= 0) {
                arg0->actorExtension->aimState = 0;
                arg0->aiming = 0;
                return;
            }
        }
        if ((arg0->availableModes & 0x200000) || arg0->actorContext == 9 || arg0->actorContext == 0x38 || arg0->actorContext == 0x39 ||
            arg0->actorContext == 0x37 || arg0->actorContext == 0x3B || arg0->actorContext == 0x15 || arg0->actorContext == 0x26 ||
            arg0->actorContext == 0x3A) {
            turn->unk_4D = 0;
        }
        if (turn->unk_4D == 0 || difference < 45.0f) {
            arg0->targetDistance = turn->unk_24;
            arg0->targetHeight = turn->unk_28;
            if ((arg0->specialFlags & 0x40) || arg0->waterY != 0.0f) {
                arg0->unk35C = turn->unk_30;
                arg0->baseY = turn->unk_30;
            } else {
                arg0->unk35C = arg0->actor->groundY;
                arg0->baseY = arg0->actor->groundY;
            }
        }
        if (turn->unk_4D == 0 || difference < 0.05f) {
            arg0->actorExtension->aimState = 0;
            arg0->aiming = 0;
        } else {
            math_spring_angle_to_target(&arg0->yaw, turn->unk_20, &turn->unk_18, 5.0f, 9.0f, arg0->timeStep);
        }
    }
    arg0->yawRadians = arg0->yaw * 0.017453292f;
    if ((kind == 2 || kind == 0x13 || kind == 0x12 || kind == 0xA || kind == 0x34) && kind != 0xD) {
        Vec3f shift;
        f32 pitch;

        if (arg0->specialFlags & 2) {
            pitch = turn->angle * -3.0f;
        } else {
            pitch = -35.0f;
        }
        shift.x = sinf(arg0->yawRadians - 1.5707964f) * pitch;
        shift.z = cosf(arg0->yawRadians - 1.5707964f) * pitch;
        if (arg0->snapUpdates != 0) {
            turn->unk_0C = shift.x;
            turn->unk_14 = shift.z;
            turn->unk_5C = 0.0f;
        } else {
            math_spring_to_target(&turn->unk_0C, shift.x, &turn->unk_5C, 4.0f, 9.0f, arg0->timeStep);
            math_spring_to_target(&turn->unk_14, shift.z, &turn->unk_60, 4.0f, 9.0f, arg0->timeStep);
        }
    } else {
        math_spring_to_target(&turn->unk_0C, 0.0f, &turn->unk_5C, 4.0f, 9.0f, arg0->timeStep);
        math_spring_to_target(&turn->unk_14, 0.0f, &turn->unk_60, 4.0f, 9.0f, arg0->timeStep);
    }
    arg0->actorExtension->viewTarget.x += turn->unk_0C;
    arg0->actorExtension->viewTarget.z += turn->unk_14;
    arg0->actorExtension->viewOrigin.x += turn->unk_0C;
    arg0->actorExtension->viewOrigin.z += turn->unk_14;
    func_150491EC(&arg0->actorExtension->viewOrigin, &arg0->actorExtension->viewTarget, &arg0->actorExtension->viewDirection);
    func_15123A54(arg0);
    func_1512E140(arg0);
    func_15125594(arg0);
}

typedef struct {
    u8 pad0[0x78];
    u8 kind;
    u8 pad79[0x9B];
    s16 height;
    u8 pad116[0x1A];
    Vec3f direction, origin, destination;
    u8 pad154[0x18];
    f32 pitch, yaw;
    u8 pad174[0x24];
    u8 active;
} Game14D110Aim;

typedef struct Game14D110Actor {
    u8 pad0[0x14];
    Vec3f position;
    u8 pad20[0x10];
    f32 groundY;
    u8 pad34[0xC];
    f32 angle;
    u8 pad44[0x2D8];
    Game14D110Aim *aim;
} Game14D110Actor;

f32 sinf(f32);
f32 cosf(f32);

void func_15121490(Game14D110Actor *arg0, u16 *arg1) {
    Game14D110Aim *aim;
    s32 kind;
    Vec3f destination;
    Vec3f origin;
    f32 angle;
    Vec3f direction;
    f32 intermediate;

    arg0->aim->active = 0;
    if (*arg1 & 0x10) {
        kind = arg0->aim->kind;
        if (kind == 9 || kind == 0x38 || kind == 0x39 || kind == 0x37 ||
            kind == 0x3B || kind == 0x15 || kind == 0x26 || kind == 0x3A) {
            aim = arg0->aim;
            angle = (arg0->angle - 90.0f) * 0.017453292f;
            destination.x = arg0->position.x;
            destination.y = arg0->position.y + (f32)aim->height * 0.75f;
            destination.z = arg0->position.z;
            origin = destination;
            destination.x = sinf(angle) * 100.0f + origin.x;
            destination.y = origin.y;
            destination.z = cosf(angle) * 100.0f + origin.z;
            origin.y += arg0->position.y - arg0->groundY;
            aim->origin = origin;
            aim->destination = destination;
            aim->active = 1;
            direction.x = 1.0f;
            intermediate = cosf(aim->yaw * -0.017453292f) * direction.x;
            direction.y = sinf(aim->yaw * -0.017453292f) * direction.x;
            direction.x = intermediate;
            intermediate = cosf(aim->pitch * -0.017453292f) * direction.x;
            direction.z = sinf(aim->pitch * -0.017453292f) * direction.x;
            direction.x = intermediate;
            aim->direction = direction;
        }
    }
}

void func_151216F8(Camera *arg0) {
    s32 temp_v0;

    temp_v0 = arg0->actorContext;
    if (temp_v0 != 0) {
        if (temp_v0 == 0x34) {
            arg0->targetVerticalOffset = 80.0f;
            arg0->unk_784 = 350.0f;
            return;
        }
        if ((temp_v0 == 0x3B) && ((gLevel == LEVEL_W3_HORROR_INTRO) || (gLevel == LEVEL_W3_HAUNTED_HOUSE))) {
            arg0->targetVerticalOffset = -12.0f;
            arg0->targetFocusSideOffset = -28.0f;
            arg0->unk_784 = 106.0f;
            return;
        }
        if ((temp_v0 == 2) || (temp_v0 == 0xA) || (temp_v0 == 0x13)) {
            arg0->targetVerticalOffset = 10.0f;
            arg0->availableModes = (arg0->availableModes | 0x80);
            arg0->unk_784 = 135.0f;
            arg0->targetFocusSideOffset = 0.0f;
            return;
        }
        if ((temp_v0 == 0x12) && (gLevel == LEVEL_W3_HAUNTED_HOUSE)) {
            arg0->targetVerticalOffset = 10.0f;
            arg0->unk_784 = 180.0f;
            arg0->targetFocusSideOffset = 0.0f;
            return;
        }
        if (temp_v0 == 0xF) {
            arg0->targetVerticalOffset = 10.0f;
            arg0->unk_784 = 480.0f;
            arg0->targetFocusSideOffset = 0.0f;
            return;
        }
        if (temp_v0 == 0x38) {
            arg0->unk_784 = 110.0f;
            arg0->targetVerticalOffset = 5.0f;
            arg0->targetFocusSideOffset = 0.0f;
            return;
        }
        if (temp_v0 == 0x15) {
            arg0->unk_784 = 110.0f;
            arg0->targetVerticalOffset = 25.0f;
            arg0->targetFocusSideOffset = 0.0f;
            return;
        }
        arg0->targetVerticalOffset = 5.0f;
        arg0->unk_784 = 75.0f;
        arg0->targetFocusSideOffset = 0.0f;
        return;
    }
    arg0->unk_784 = 90.0f;
    arg0->targetVerticalOffset = 25.0f;
    arg0->targetFocusSideOffset = 0.0f;
}
void actor_fade(Actor *, u8, u8, u8, u8);
void func_151C9ED4(void *);

void func_151218C4(Camera *arg0) {
    Game14D110State *turn = &((Game14D110Camera *)arg0)->turn;

    if (arg0->controller->button & 0x10) {
        return;
    }
    if (arg0->savedMovementMode[1] == 0x40) {
        if (arg0->zoneSubtype == 0xF) {
            arg0->lineFollowRate = 0.0f;
            arg0->lineFollowResponse = 0.0f;
        }
        arg0->actorExtension->aimState = 0;
        arg0->aiming = 0;
        arg0->aimTimeouts = 0x3C;
    } else {
        arg0->aimTimeouts = 0x3C;
        arg0->aiming = 3;
    }
    arg0->targetDistance = 200.0f;
    arg0->targetHeight = 100.0f;
    arg0->angleOffsetPreset = (s32)turn->angleOffsetPreset;
    turn->field4C = 0;
    arg0->targetVerticalOffset = 0.0f;
    arg0->targetFocusSideOffset = 0.0f;
    arg0->targetSideOffset = 0.0f;
    actor_fade(arg0->actor, 2, 0xFF, 0x20,
                  arg0->viewIndex);
    if (arg0->aimOnTarget != 0) {
        func_151C9ED4(arg0);
        arg0->aimOnTarget = 0;
    }
}
