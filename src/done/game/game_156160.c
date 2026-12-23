#include "types.h"
#include <PR/os_cont.h>
#include "game_functions.h"
#include "game_vec.h"
#include "game_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_156160.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

typedef struct Game156160Record {
    u8 pad0[2];
    s16 field_2;
    f32 field_4;
    f32 field_8;
    u8 padC[0x18];
} Game156160Record;

extern Game156160Record D_800DC028[];

s32 func_1509BE40(s32, s32, s32, ...);
void func_1512D560(void *, s32, void *);
ViewCommand *func_1512D604(u8 *);
s32 func_1512D6B0(void *);
void func_1512D6F0(struct108 *);
void func_151C9ED4(void *);
void func_151C9BA0(struct108 *, s32);
void func_15127EB8(void *);
void func_15126138(u8 *);
void func_1512E8E0(void *);
void func_150A09D0(s32);
void func_150A11C4(void *);
void func_151287E0(void *, f32 *, f32 *);
void func_151283B8(void *);
void func_15127FEC(void *, s32, f32);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
f32 func_15048A70(f32, f32);
void func_1510B128(s32, f32, f32, f32, f32);
void func_1501B320(s32);
void func_1510E7A4(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void func_151236D0(u8 *);

/* This unit's complete .data section, 0x80089520-0x80089552 plus end-of-object
 * padding to 0x80089560. game_32740 also writes D_80089520, D_80089524,
 * D_80089534 and D_80089550, and game_C3E20 reads D_80089520.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 D_80089520 = 0;
s32 D_80089524[] = { 0, 0, 0, 0 };
s32 D_80089534[] = { 0, 0, 0, 0 };
Vec3f D_80089544 = { 0.0f, 0.0f, -400.0f };
s16 D_80089550 = 0;

void func_15128CB0(struct108 *camera) {
    ViewCommand *command;

    camera->zoneCommandReceived = 0;
    if (camera->heldZone != 0 && func_1512D6B0(camera) != 0) {
        if (func_1509BE40(1, camera->heldZone, 6, 0x9000) != 0 && camera->unk_738 != 0) {
            func_1512D560(camera, 1, &D_800D3098[camera->heldZone & 0xFFF]);
            camera->zoneIndex = camera->heldZone & 0xFFF;
        } else {
            camera->heldZone = 0;
            camera->unk_738 = 0;
        }
    }
    if (func_1512D6B0(camera) != 0) {
        if (camera->movementMode & 1) {
            func_151239CC(camera, 0xC);
        }
    } else {
        while (func_1512D6B0(camera) == 0) {
            command = func_1512D604((u8 *)camera);
            switch (command->type) {
            case 5:
                camera->unk23E = camera->unk3D4->currentAction;
                if (camera->unk23E == 0) {
                    func_151239CC(camera, 1);
                    camera->unk3D4->unk198 = 0;
                    camera->unk3D4->firstPersonView = 0;
                    camera->unk_5F8 = 1;
                    camera->clearDepthFrames = 2;
                    camera->unk3D4->unk198 = 0;
                    camera->unk73C = 0;
                    func_15127EB8(camera);
                    D_80089524[camera->viewIndex] = 0;
                    D_80089534[camera->viewIndex] = 0;
                } else {
                    D_80089524[camera->viewIndex] = camera->unk3D4->firstPersonView;
                    D_80089534[camera->viewIndex] = camera->unk3D4->unk198;
                }
                func_1512D6F0(camera);
                if (camera->unk_84C != 0) {
                    func_151C9ED4(camera);
                    camera->unk_84C = 0;
                }
                D_800DC010[command->data.index] = D_800DBFF0[camera->viewIndex];
                func_15123934(camera, 0x40000, 0, 0, 0xA);
                camera->unk5F0 |= 4;
                camera->returnYaw = -1.0f;
                break;
            case 6:
                camera->unk23E = camera->unk3D4->currentAction;
                if (D_80089520 != 0) {
                    D_80089520--;
                } else if (camera->movementMode == 0x40000) {
                    f32 angle;

                    angle = camera->returnYaw;
                    if (D_800D2DB0 != 999.0f) {
                        angle = D_800D2DB0;
                        D_800D2DB0 = 999.0f;
                    }
                    func_151239CC(camera, 0xA);
                    if (D_800C3672 != 0) {
                        camera->blend.endYaw = 999.0f;
                        camera->blend.duration = 0;
                        camera->blend.stage = 0;
                    }
                    if (camera->blend.duration == 0) {
                        D_800DBFF0[camera->viewIndex] = D_800DC010[command->data.index];
                        camera->controller = D_800BE728[camera->viewIndex];
                        camera->pressedButtons = D_800BE710[camera->viewIndex];
                        camera->unk23E = camera->unk3D4->currentAction;
                        camera->snapUpdates = 1;
                        func_1512E8E0(camera);
                        if (D_80089534[camera->viewIndex] != 0) {
                            camera->pressedButtons |= 0x10;
                            camera->controller->button |= 0x10;
                            angle = camera->unk_774;
                        } else if (D_80089524[camera->viewIndex] != 0) {
                            if ((camera->unk23E == 0xC && camera->actor->animationId.uh != 0x76) ||
                                camera->unk23E == 0x1B || (camera->controller->button & 0x10)) {
                                camera->pressedButtons |= 0x10;
                                camera->controller->button |= 0x10;
                                camera->unk3D4->firstPersonView = D_80089524[camera->viewIndex];
                                func_151C9BA0(camera, camera->unk23E);
                                angle = camera->unk_774;
                            } else {
                                camera->unk3D4->unk198 = 0;
                                camera->unk73C = 0;
                                D_80089524[camera->viewIndex] = 0;
                                D_80089534[camera->viewIndex] = 0;
                                func_15127EB8(camera);
                            }
                        } else {
                            camera->unk3D4->unk198 = 0;
                            camera->unk73C = 0;
                            func_15127EB8(camera);
                        }
                        func_15126138((u8 *)camera);
                        if (camera->unk5F0 & 2) {
                            angle = camera->actor->yaw - 180.0f;
                        }
                        camera->yaw = angle;
                        camera->yawRadians = angle * 0.017453292f;
                        camera->savedLookAt = camera->lookAt;
                        camera->savedPosition = camera->position;
                        camera->previousLookAt = camera->lookAt;
                        camera->previousPosition = camera->position;
                        func_150A09D0(D_800BE9E4);
                        func_150A11C4(&D_800CC2D0[camera->viewIndex]);
                        func_1512E8E0(camera);
                        func_151287E0(camera, NULL, NULL);
                        func_151283B8(camera);
                        func_15126138((u8 *)camera);
                        camera->unk5F0 |= 4;
                        camera->focusFollowFraction = 0.0f;
                        camera->focusFollowFractionVelocity = 0.0f;
                        camera->unk8ED = 1;
                        camera->snapUpdates = 1;
                        camera->targetFocusFollowFraction = 1.0f;
                    } else {
                        camera->controller = D_800BE728[camera->viewIndex];
                        camera->pressedButtons = D_800BE710[camera->viewIndex];
                        func_15127FEC(camera, D_800C367C, D_800C3678);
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
                    camera->unk38C = 0.0f;
                } else {
                    offset = D_80089544;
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
                    offset.y = func_15047D60(angle) * -offset.z;
                    offset.z = func_15047C00(angle) * offset.z;
                    if (D_800DBFF4[0] != 0) {
                        camera->yaw = shot->unk_28;
                        camera->viewYaw = shot->unk_28;
                        camera->yawRadians = camera->yaw * 0.017453292f;
                        camera->viewYawRadians = camera->viewYaw * 0.017453292f;
                    } else {
                        // RULE-EXCEPTION: interchangeable dead store, the else arm loads yaw (lwc1 $f12,0x37C($s1) at 0x15129620) for the join; no else arm scores 660; angle or scale as the target also scores 0
                        yaw = camera->yaw;
                    }
                    yaw = camera->yaw;
                    yaw += func_15048A70(camera->yaw, shot->unk_28) * scale;
                    yaw *= 0.017453292f;
                    offset.x = func_15047D60(yaw) * offset.z;
                    offset.z = func_15047C00(yaw) * offset.z;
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
                    camera->unk38C = 0.0f;
                }
                if (D_800C35EA[shot->unk_4] == 1) {
                    D_800C3648 = shot->fovOffset;
                    func_1510B128(camera->viewIndex, camera->fovOffsetX, camera->fovOffsetY, 1.0f, 0.0f);
                }
                if (D_800DBFF4[0] != 0) {
                    func_1501B320(0);
                }
                if (D_800BEAC0 == 0) {
                    func_1510E7A4((s32)&camera->floorTriangle, (s32)&camera->floorVertices, &surface,
                                 (s32)&camera->waterY, (s32)&camera->unk_640, 0, camera->position.x,
                                 camera->position.y, camera->position.z, camera->position.y, 0, 0, -10000.0f,
                                 camera->position.y);
                    func_151236D0((u8 *)camera);
                }
            } break;
            case 1:
                camera->zoneSubtype = command->data.point->unk_17;
                camera->unk_718 = command->data.point->unk_18.w;
                camera->unk_71C = command->data.point->unk_1C.w;
                camera->unk_704 = command->data.point->unk_20;
                camera->zoneX = command->data.point->x;
                camera->zoneY = command->data.point->y;
                camera->zoneZ = command->data.point->z;
                camera->zoneRadius = command->data.point->halfWidth;
                camera->unk_714 = command->data.point->height;
                camera->unk_716 = command->data.point->halfDepth;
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

void func_151298C0(struct108 *arg0, s32 arg1) {
    if (D_80089550 != 0) {
        D_800DC028[arg0->viewIndex].field_2 = 0;
        D_800DC028[arg0->viewIndex].field_4 = -1.0f;
        D_800DC028[arg0->viewIndex].field_8 = D_800A3610;
    }
}
void func_15049148(void *, f32, void *);
void func_1504917C(void *, void *);
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
s32 func_150A3FC4(f32, f32, s32, void *, f32 *);
void func_1510E7A4(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void func_151236D0(u8 *);
void func_1512C150(void *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_15129934(u8 *actor) {
    f32 x;
    f32 direction[3];
    f32 z;
    f32 y;
    f32 distance;
    f32 surface;
    f32 dx;
    f32 dy;
    f32 dz;

    if (D_80089550 != 0 && *(s16 *)(actor + 0x73C) == 0) {
        *(f32 *)(actor + 0x27C) = *(f32 *)(actor + 0x288);
        *(f32 *)(actor + 0x280) = *(f32 *)(actor + 0x28C);
        *(f32 *)(actor + 0x284) = *(f32 *)(actor + 0x290);
        func_15048F90(actor + 0x27C, actor + 0x2BC, direction);
        func_1504917C(direction, direction);
        dx = *(f32 *)(actor + 0x2BC) - *(f32 *)(actor + 0x27C);
        dy = *(f32 *)(actor + 0x2C0) - *(f32 *)(actor + 0x280);
        dz = *(f32 *)(actor + 0x2C4) - *(f32 *)(actor + 0x284);
        distance = sqrtf(dx * dx + dy * dy + dz * dz);
        distance -= *(f32 *)(actor + 0x278);
        if (distance < 0.0f) distance = 0.0f;
        func_15049148(direction, distance, direction);
        x = direction[0] + *(f32 *)(actor + 0x27C);
        if (*(s32 *)(actor + 0x704) & 0xF) y = *(f32 *)(actor + 0x280);
        else y = direction[1] * 1.2f + *(f32 *)(actor + 0x280);
        z = direction[2] + *(f32 *)(actor + 0x284);
        if (actor[0x23C] != 0) {
            *(f32 *)(actor + 0x2F8) = x;
            *(f32 *)(actor + 0x304) = x;
            *(f32 *)(actor + 0x3C0) = 0;
        } else {
            func_150495B0((f32 *)(actor + 0x2F8), x, (f32 *)(actor + 0x3C0),
                         1.0f, 3.0f, *(f32 *)(actor + 0x7B4));
        }
        if (actor[0x23C] != 0) {
            *(f32 *)(actor + 0x2FC) = y;
            *(f32 *)(actor + 0x308) = y;
            *(f32 *)(actor + 0x3C4) = 0;
        } else {
            func_150495B0((f32 *)(actor + 0x2FC), y, (f32 *)(actor + 0x3C4),
                         1.0f, 2.0f, *(f32 *)(actor + 0x7B4));
        }
        if (actor[0x23C] != 0) {
            *(f32 *)(actor + 0x300) = z;
            *(f32 *)(actor + 0x30C) = z;
            *(f32 *)(actor + 0x3C8) = 0;
        } else {
            func_150495B0((f32 *)(actor + 0x300), z, (f32 *)(actor + 0x3C8),
                         1.0f, 3.0f, *(f32 *)(actor + 0x7B4));
        }
        func_1512C150(actor);
        if (actor[0x23C] != 0 || (*(u32 *)(actor + 0x84) & 0x400000U) != 0 ||
            func_150A3FC4(*(f32 *)(actor + 0x2F8), *(f32 *)(actor + 0x300),
                         *(s32 *)(actor + 0x644), actor + 0x648, (f32 *)(actor + 0x35C)) == 0) {
            func_1510E7A4(0, 0, &surface, (s32)(actor + 0x360), (s32)(actor + 0x640), 0,
                         *(f32 *)(actor + 0x2F8), *(f32 *)(actor + 0x2FC), *(f32 *)(actor + 0x300), *(f32 *)(actor + 0x2FC),
                         0, 0, -10000.0f, *(f32 *)(actor + 0x2FC));
            if (*(f32 *)(actor + 0x364) != -10000.0f) *(f32 *)(actor + 0x360) = *(f32 *)(actor + 0x364);
            func_151236D0(actor);
        }
        *(f32 *)(actor + 0x974) = 1.0f;
        *(f32 *)(actor + 0x964) = 1.0f;
        *(f32 *)(actor + 0x97C) = 1.0f;
        *(f32 *)(actor + 0x96C) = 1.0f;
        *(f32 *)(actor + 0x978) = 2.0f;
        *(f32 *)(actor + 0x968) = 2.0f;
        *(f32 *)(actor + 0x980) = 2.0f;
        *(f32 *)(actor + 0x970) = 2.0f;
    }
}
