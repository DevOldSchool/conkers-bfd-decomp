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
 * func_15124B18 reads. The presets in use are 1 to 3. That function turns preset 0 into 4 and then
 * reads a fifth row, which is past this table: the two words there are the first two literals of
 * this unit.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 D_800A34B0[4][2] = { { 267.0f, 100.0f }, { 247.0f, 100.0f }, { 370.0f, 185.0f }, { 530.0f, 400.0f } };

s32 func_150859AC(s16, s16);
void func_15122C5C(struct108 *);
void func_15123568(struct108 *);

void func_1512C490(void *);

void func_15122AE0(void) {
    f32 scale = (f32)D_800BEA08 * D_800A34D0;
    s32 i;
    struct108 *camera;

    for (i = 0; D_80082FA0 >= i; i = (s16)(i + 1)) {
        camera = &D_800DBFF0[i];
        if (func_150859AC((s16)i, 0) != 0 || i == 0) {
            camera->timeStep = scale;
            if (D_800BEAC0 == 0 || D_800C35EA[0] != 0 || D_800D2DB4 != 0) {
                func_151239CC(camera, 5);
                func_15122C5C(camera);
            } else {
                func_15123934(camera, 0x2000, 0, camera->angleOffsetPreset, 5);
                func_1512C490(camera);
            }
        }
    }
    D_800894B0++;
}
void func_15097798(s32);
void func_1510B128(s32, f32, f32, f32, f32);
void func_15123508(struct108 *);
void func_15125394(struct108 *);
void func_15125594(void *);
void func_151256BC(u8 *);
void func_15126138(u8 *);
void func_15127EB8(struct108 *);
void func_151283B8(struct108 *);
s32 func_15128540(u8 *);
void func_15128680(s32);
void func_1512B100(void *);
void func_1512C150(void *);
void func_1512C200(s32);
void func_15130230(void *, void *);

void func_151287E0(void *, void *, void *);
void func_15128CB0(void *);
void func_1512BB10(void *);
void func_1512C068(void *);
void func_1512C20C(void *);
void func_1512D390(void *);
void func_1512D980(struct108 *);
void func_1512E8E0(void *);
void func_15125A6C(struct108 *);
void func_15125DB4(struct108 *);
void func_15125C40();
void func_151284C4();
void func_1512317C(u8 *);
void func_15125924(struct108 *);

void func_15122C5C(struct108 *arg0) {
    f32 var_fv0;
    f32 blend;
    f32 x;
    f32 y;
    s32 flags;

    if (arg0->snapUpdates) {
        arg0->savedLookAt = arg0->lookAt;
        arg0->savedPosition = arg0->position;
    }
    if (arg0->unk3D4 != NULL && arg0->unk73C != 3 && (arg0->movementMode != 0x100 || arg0->unk73C != 0)) {
        arg0->unk23E = arg0->unk3D4->currentAction;
    }
    if (D_800DBFF4[arg0->viewIndex] != 4) {
        arg0->unk5F0 &= ~4;
    }
    if (!(arg0->movementMode & 0x400000)) {
        arg0->lookAt = arg0->savedLookAt;
        arg0->position = arg0->savedPosition;
    }
    arg0->controller = D_800BE728[arg0->viewIndex];
    arg0->pressedButtons = D_800BE710[arg0->viewIndex];
    arg0->previousPosition = arg0->position;
    arg0->unk358 = arg0->unk35C;
    arg0->previousLookAt = arg0->lookAt;
    if (arg0->snapUpdates) {
        arg0->fovOffsetX = arg0->targetFovOffsetX;
        arg0->fovOffsetY = arg0->targetFovOffsetY;
    } else {
        x = arg0->fovOffsetX;
        y = arg0->fovOffsetY;
        blend = D_800A34D4;
        arg0->fovOffsetX += (arg0->targetFovOffsetX - x) * blend;
        arg0->fovOffsetY += (arg0->targetFovOffsetY - y) * blend;
    }
    if (arg0->movementMode & 0x100) {
        var_fv0 = 16.0f;
    } else {
        var_fv0 = 0.0f;
    }
    func_1510B128(arg0->viewIndex, arg0->fovOffsetX, arg0->fovOffsetY, D_800BE628[arg0->viewIndex].field84, var_fv0);
    func_15097798(arg0->viewIndex);
    func_15125A6C(arg0);
    func_15128CB0(arg0);
    func_15125DB4(arg0);
    if (arg0->unk3D4->deathStage != 0 && arg0->unk3D4->firstPersonView != 0) {
        func_15127EB8(arg0);
    }
    if (func_15128540((u8 *)arg0) == 0) {
        flags = arg0->unk84;
        if ((flags & 0x08000000) && !(flags & 0x400)) {
            func_1512E8E0(arg0);
        }
        func_15130230(arg0, (void *)D_800BE9F0);
        func_15126138((u8 *)arg0);
        func_15125C40(arg0);
        func_15128680((s32)arg0);
        func_1512317C((u8 *)arg0);
        func_15125394(arg0);
        flags = arg0->unk84;
        if (!(flags & 0x08000000) && !(flags & 0x400)) {
            func_1512E8E0(arg0);
        }
        func_15123568(arg0);
        func_1512C200((s32)arg0);
        func_15125924(arg0);
        func_151283B8(arg0);
        if (arg0->snapUpdates) {
            func_15125594(arg0);
            func_15123070(arg0);
            func_151283B8(arg0);
            func_151283B8(arg0);
        }
        func_15123508(arg0);
        if ((arg0->unk84 & 2) && arg0->unk3D4->deathStage == 0) {
            func_1512D390(arg0);
        }
        func_15125594(arg0);
        func_151256BC((u8 *)arg0);
        func_1512D980(arg0);
        func_1512C068(arg0);
        func_1512B100(arg0);
        func_1512C20C(arg0);
        func_1512BB10(arg0);
        if (arg0->snapUpdates) {
            func_1512C068(arg0);
            func_1512B100(arg0);
            func_1512C20C(arg0);
            func_1512BB10(arg0);
        }
        func_15125594(arg0);
        func_15123070(arg0);
        if (arg0->blend.stage == 0) {
            func_151287E0(arg0, NULL, NULL);
        }
        func_1512C150(arg0);
        func_151284C4(arg0);
    }
}

void func_15123070(struct108 *arg0) {
    f32 temp_f0;
    struct17 tmp;

    if ((arg0->zoneCommandApplied != 0) && ((arg0->zoneSubtype == 10) || (arg0->zoneSubtype == 14))) {
        f32 hi = 360.0f;
        func_15048F90(&arg0->facedPoint, &arg0->focus, &tmp);
        arg0->relativeYaw = arg0->yaw - func_15048FC8(&tmp.unk0);
    } else {
        temp_f0 = (arg0->actor->yaw - arg0->yaw) - 180.0f;
        if (temp_f0 < 0.0f) {
            do {
                temp_f0 += 360.0f;
            } while (temp_f0 < 0.0f);
        }
        arg0->relativeYaw = temp_f0;
    }
    if (arg0->relativeYaw < -360.0f) {
        do {
            arg0->relativeYaw += 360.0f;
        } while (arg0->relativeYaw < -360.0f);
    }
}
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
void func_1511FC60(void *);
s32 func_15125490(void *);

void func_1512317C(u8 *arg0) {
    u8 *target;
    u8 *other;
    u16 *status;
    s32 first_flag;
    s32 second_flag;
    s32 special;
    s32 blocked;

    target = *(u8 **)(arg0 + 0x3D0);
    first_flag = *(s32 *)(arg0 + 0x5F0) & 0x100;
    second_flag = *(s32 *)(arg0 + 0x5F0) & 0x200;
    special = target[0x104] != 0 && arg0[0x23E] != 9 && arg0[0x23E] != 0x38 && arg0[0x23E] != 0x39 &&
        arg0[0x23E] != 0x3B && arg0[0x23E] != 0x37 && arg0[0x23E] != 0x15 && arg0[0x23E] != 0x26 && arg0[0x23E] != 0x3A;
    blocked = (*(s32 *)(arg0 + 0x2C) & 0x80) != 0 ||
        (*(s32 *)(arg0 + 0x84) & 0x1000000) != 0 ||
        (*(f32 *)(target + 0x28) != 0.0f && target[0xAD] == 0 &&
         *(s32 *)(*(u8 **)(arg0 + 0x3D4) + 0x9C) == 0 &&
         first_flag == 0 && second_flag == 0 && arg0[0x23E] != 3) ||
        (target[0x65] != 0 && first_flag == 0 && second_flag == 0) ||
        special != 0 || func_15125490(arg0) != 0 ||
        (target = *(u8 **)(arg0 + 0x3D0))[0x1CA] == 0 ||
        (((other = *(u8 **)(arg0 + 0x3D4))[0x4E] & 0xF) == 1 && *(f32 *)(target + 0x3C) > 15.0f) ||
        other[0x1AC] != 0;
    if ((**(u16 **)(arg0 + 0x36C) & 0x10) && blocked == 0) {
        if ((*(u16 *)(arg0 + 0x36A) & 0x10) &&
            func_15123934(arg0, 0x100, 4, *(s32 *)(arg0 + 0x134), 1) != 0) {
            func_1511FC60(arg0);
        }
    } else {
        if (*(s32 *)(arg0 + 0x2C) == 0x100 && *(s16 *)(arg0 + 0x73C) == 0) {
            func_151239CC(arg0, 1);
            (*(u8 **)(arg0 + 0x3D4))[0x198] = 0;
            (*(u8 **)(arg0 + 0x3D4))[0x197] = 0;
            status = *(u16 **)(arg0 + 0x36C);
            *(s16 *)(arg0 + 0x5F8) = 1;
            *(s16 *)(arg0 + 0x5FC) = 2;
            *(u16 *)(arg0 + 0x36A) &= ~0x10;
            *status &= ~0x10;
        }
        if (*(s32 *)(arg0 + 0x2C) == 0x100 || *(s16 *)(arg0 + 0x73C) != 0) {
            status = *(u16 **)(arg0 + 0x36C);
            *(u16 *)(arg0 + 0x36A) &= ~0x10;
            *status &= ~0x10;
        }
        (*(u8 **)(arg0 + 0x3D4))[0x198] = *(s16 *)(arg0 + 0x73C);
        if (*(s16 *)(arg0 + 0x73C) != 0 || *(s16 *)(arg0 + 0x73C) == 3) {
            func_150495B0((f32 *)(arg0 + 0x74C), 0.0f, (f32 *)(arg0 + 0x79C),
                4.0f, 9.0f, *(f32 *)(arg0 + 0x7B4));
            func_150495B0((f32 *)(arg0 + 0x754), 0.0f, (f32 *)(arg0 + 0x7A0),
                4.0f, 9.0f, *(f32 *)(arg0 + 0x7B4));
        }
        if (*(s32 *)(arg0 + 0x2C) != 0x100 && *(s16 *)(arg0 + 0x73C) != 0) {
            *(s16 *)(arg0 + 0x73C) = 0;
        }
    }
}
void func_15123508(struct108 *arg0) {
    if (arg0->unk84 & 2) {
        if ((arg0->pressedButtons & 2) && (arg0->unk698 == 0)) {
            arg0->unk6B0 = -1;
        }
        if ((arg0->pressedButtons & 1) && (arg0->unk698 == 0)) {
            arg0->unk6B0 = 1;
        }
    }
}
void func_15124B18(u8 *);
void func_15125608(f32 *);

void func_15123568(struct108 *arg0) {
    if (arg0->unk3D4->deathStage == 4 && arg0->movementMode != 0x40 && arg0->pathActive == 0) {
        arg0->unk_7C0 = D_800A34D8;
        arg0->distancePreset = 1;
        func_15124B18((u8 *)arg0);
        arg0->targetSideOffset = 0.0f;
        arg0->targetVerticalOffset = 0.0f;
        return;
    }
    if (arg0->distanceChangeTicks > 0) {
        arg0->distanceChangeTicks -= D_800BE9E4;
        if (arg0->distanceChangeTicks < 0) {
            arg0->distanceChangeTicks = 0;
        }
    } else if ((arg0->unk84 & 4) && (arg0->pressedButtons & 8) && arg0->unkDC != 4 &&
               (arg0->zoneCommandApplied == 0 || arg0->zoneSubtype == 4) &&
               // RULE-EXCEPTION: redundant test, the reference tests distancePreset != 1 after the in_water test and again before the loop (0x15123650, 0x1512365C, 0x1512366C)
               (arg0->actor->in_water != 1 || arg0->distancePreset != 1)) {
        // RULE-EXCEPTION: once-used flag, register-only (tier B; an inverted flag `atFirst = arg0->distancePreset == 1; if (!atFirst)` also scores 0): testing arg0->distancePreset directly moves the constant 1 from $a1 to $v1 at 0x151235A8 (li a1,1) and scores 230; a block-scoped index local scores 40
        s32 canCycle = arg0->distancePreset != 1;

        if (canCycle) {
            do {
                arg0->distancePreset -= 1;
                if (arg0->distancePreset <= 0) {
                    arg0->distancePreset = 3;
                }
            } while (!((1 << arg0->distancePreset) & arg0->allowedPresets));
            func_15124B18((u8 *)arg0);
            func_15125608((f32 *)arg0);
            arg0->distanceChangeTicks = 0x14;
        }
    }
}
void func_1515BA10(s32);
void func_1515BA1C(s16);
void func_1515BA48(s32);
void func_1515BA54(s16);
void func_1515BA80(s16);
void func_1515BAAC(s16);

void func_151236D0(u8 *arg0) {
    s32 isSet;
    void *ptr;

    ptr = *(void **)(arg0 + 0x3D4);
    isSet = *(s32 *)(arg0 + 0x5F0) & 1;
    if (ptr != NULL) {
        if (*(s32 *)((u8 *)ptr + 0x9C) != 0 || (*(u8 *)((u8 *)ptr + 0x95) != 0 && *(u8 *)(*(u8 **)(arg0 + 0x3D0) + 0x137) == 0)) {
            *(s32 *)(arg0 + 0x5F0) |= 0x40;
        } else {
            *(s32 *)(arg0 + 0x5F0) &= ~0x40;
        }
        if (*(f32 *)(*(u8 **)(arg0 + 0x3D0) + 0x28) == 0.0f) {
            *(s32 *)(arg0 + 0x5F0) &= ~0x400;
        }
        ptr = *(void **)(arg0 + 0x3D4);
        if (*(s16 *)((u8 *)ptr + 8) != 0 && *(u8 *)((u8 *)ptr + 0x16) == 0) {
            *(s32 *)(arg0 + 0x5F0) |= 8;
        } else {
            *(s32 *)(arg0 + 0x5F0) &= ~8;
        }
        if (*(u8 *)(*(u8 **)(arg0 + 0x3D4) + 0x4E) == 2) {
            *(s32 *)(arg0 + 0x5F0) |= 0x80;
        } else {
            *(s32 *)(arg0 + 0x5F0) &= ~0x80;
        }
    }
    if (*(f32 *)(arg0 + 0x2FC) <= *(f32 *)(arg0 + 0x360) && *(s32 *)(arg0 + 0x2C) != 0x100) {
        *(s32 *)(arg0 + 0x5F0) |= 1;
    } else {
        *(s32 *)(arg0 + 0x5F0) &= ~1;
    }
    if (*(u8 *)(arg0 + 0x23C) != 0) {
        if (*(s32 *)(arg0 + 0x5F0) & 1) {
            func_1515BA80(*(u8 *)(arg0 + 0x23D));
            return;
        }
        func_1515BA48(*(u8 *)(arg0 + 0x23D));
        *(f32 *)(arg0 + 0x7B0) = 0.0f;
        return;
    }
    if (!isSet && (*(s32 *)(arg0 + 0x5F0) & 1)) {
        if ((*(s32 *)(arg0 + 0x5F0) & 4) || (*(s32 *)(arg0 + 0x2C) & 0x40000)) {
            func_1515BA80(*(u8 *)(arg0 + 0x23D));
            return;
        }
        func_1515BAAC(*(u8 *)(arg0 + 0x23D));
        return;
    }
    if (isSet && !(*(s32 *)(arg0 + 0x5F0) & 1)) {
        if ((*(s32 *)(arg0 + 0x5F0) & 4) || (*(s32 *)(arg0 + 0x2C) & 0x40000)) {
            func_1515BA48(*(u8 *)(arg0 + 0x23D));
            *(f32 *)(arg0 + 0x7B0) = 0.0f;
            return;
        }
        func_1515BA54(*(u8 *)(arg0 + 0x23D));
        func_15124B18(arg0);
        return;
    }
    if (*(s32 *)(arg0 + 0x5F0) & 1) {
        func_1515BA1C(*(u8 *)(arg0 + 0x23D));
        return;
    }
    func_1515BA10(*(u8 *)(arg0 + 0x23D));
}
void func_15125394(struct108 *);

s32 func_15123934(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 *temp_v0;
    u8 *temp_v1;

    temp_v1 = (u8 *)arg0 + (arg4 * 2);
    if (*(s16 *)(temp_v1 + 0x20C) == 0) {
        *(u16 *)(temp_v1 + 2) = *(u16 *)arg0;
        temp_v0 = (u8 *)arg0 + (arg4 * 4);
        *(s32 *)(temp_v0 + 0x30) = *(s32 *)((u8 *)arg0 + 0x2C);
        *(s32 *)(temp_v0 + 0x88) = *(s32 *)((u8 *)arg0 + 0x84);
        *(s32 *)(temp_v0 + 0xE0) = *(s32 *)((u8 *)arg0 + 0xDC);
        *(s32 *)(temp_v0 + 0x138) = *(s32 *)((u8 *)arg0 + 0x134);
        *(s16 *)(temp_v1 + 0x1B6) = *(s16 *)((u8 *)arg0 + 0x1B4);
        *(s16 *)(temp_v1 + 0x1E2) = *(s16 *)((u8 *)arg0 + 0x1E0);
        *(s32 *)((u8 *)arg0 + 0x2C) = arg1;
        *(s32 *)((u8 *)arg0 + 0xDC) = arg2;
        *(s32 *)((u8 *)arg0 + 0x134) = arg3;
        *(s16 *)(temp_v1 + 0x20C) = 1;
        func_15125394(arg0);
        return 1;
    }
    return 0;
}
s32 func_151239CC(void *arg0, s32 arg1) {
    if (*(s16 *)((u8 *)arg0 + (arg1 * 2) + 0x20C) != 0) {
        *(u16 *)arg0 = *(u16 *)((u8 *)arg0 + (arg1 * 2) + 2);
        *(s32 *)((u8 *)arg0 + 0x2C) = *(s32 *)((u8 *)arg0 + (arg1 * 4) + 0x30);
        *(s32 *)((u8 *)arg0 + 0xDC) = *(s32 *)((u8 *)arg0 + (arg1 * 4) + 0xE0);
        *(s32 *)((u8 *)arg0 + 0x84) = *(s32 *)((u8 *)arg0 + (arg1 * 4) + 0x88);
        *(s32 *)((u8 *)arg0 + 0x134) = *(s32 *)((u8 *)arg0 + (arg1 * 4) + 0x138);
        *(s16 *)((u8 *)arg0 + 0x1B4) = *(s16 *)((u8 *)arg0 + (arg1 * 2) + 0x1B6);
        *(s16 *)((u8 *)arg0 + 0x1E0) = *(s16 *)((u8 *)arg0 + (arg1 * 2) + 0x1E2);
        func_15124B18(arg0);
        *(s16 *)((u8 *)arg0 + (arg1 * 2) + 0x20C) = 0;
        return 1;
    }
    return 0;
}
f32 func_15047C00(f32);
f32 func_15047D60(f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 fabsf(f32);
#pragma intrinsic(fabsf)
void func_1504917C(void *, void *);
void func_15049688(void *, f32, void *, f32, f32, f32);
void func_150AD8B0(f32 *, f32 *, f32 *);
f32 func_150AD900(f32 *, f32 *);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);

void func_15123A54(struct108 *arg0) {
    f32 angle;
    f32 saved_distance;

    saved_distance = arg0->targetDistance;
    arg0->distanceBlocked = 0;
    arg0->freeDistance = arg0->targetDistance;
    if (D_800C3671 == 0) {
        if (arg0->maxDistance != 0.0f) {
            arg0->targetDistance = (arg0->maxDistance < arg0->targetDistance) ? arg0->maxDistance : arg0->targetDistance;
        }
        if (arg0->snapUpdates == 0) {
            if ((arg0->unk5F0 & 0x10) && (arg0->controller->button & 0x10)) {
                arg0->targetDistance = 130.0f;
            }
            if ((arg0->unk73C == 0) && (arg0->unk5F0 & 0x40)) {
                arg0->targetDistance = 420.0f;
            }
            if (arg0->movementMode & 0x403) {
                if (arg0->pressedButtons & 4) {
                    arg0->recenterHeldTicks = 1;
                    arg0->recenterTicks = 0xB4;
                    arg0->recenterYawVelocity = 0.0f;
                } else if ((arg0->controller->button & 4) || arg0->recenterHeldTicks) {
                    if (arg0->recenterHeldTicks && (arg0->controller->button & 4)) {
                        arg0->recenterHeldTicks += D_800BEA08;
                        arg0->recenterHeldTicks = (arg0->recenterHeldTicks >= 0x10) ? 0xF : arg0->recenterHeldTicks;
                    }
                    if (arg0->recenterHeldTicks == 0xF) {
                        arg0->recenterDistanceSet = 1;
                        arg0->distanceChangeTicks = 0x14;
                        arg0->targetDistance = 300.0f;
                        arg0->targetHeight = 150.0f;
                        func_15049688(&arg0->yaw, arg0->actor->yaw - 180.0f, &arg0->recenterYawVelocity, 1.5f, 2.0f, arg0->timeStep);
                        if (!(arg0->controller->button & 4)) {
                            arg0->recenterHeldTicks = 0;
                        }
                    } else {
                        func_15049688(&arg0->yaw, arg0->actor->yaw - 180.0f, &arg0->recenterYawVelocity, 2.0f, 4.0f, arg0->timeStep);
                    }
                    arg0->yawRadians = arg0->yaw * D_800A34DC;
                    if ((arg0->recenterHeldTicks < 0xF) && !(arg0->controller->button & 4)) {
                        if (arg0->actorMoved == 0) {
                            arg0->recenterTicks -= D_800BEA08;
                            if (arg0->recenterTicks <= 0) {
                                arg0->recenterHeldTicks = 0;
                            } else if (fabsf(arg0->yaw - (arg0->actor->yaw - 180.0f)) <= 2.0f) {
                                arg0->recenterHeldTicks = 0;
                            }
                        } else {
                            arg0->recenterHeldTicks = 0;
                        }
                    }
                } else if (arg0->recenterDistanceSet != 0) {
                    func_15124B18((u8 *)arg0);
                    arg0->recenterDistanceSet = 0;
                    arg0->recenterHeldTicks = 0;
                }
            }
        } else {
            arg0->yawRadians = arg0->yaw * D_800A34E0;
        }
        angle = arg0->yawRadians;
        if (D_800BEA0C != 0) {
            // RULE-EXCEPTION: R17 `* 1`, the reference multiplies by 1.0f (15123D90 mul.s $ft1, $ft0, $ft2 with $ft0 = 0x3F800000)
            arg0->yaw += 1 * arg0->spinDirection * D_800BEA08;
            angle = arg0->yawRadians = arg0->yaw * D_800A34E4;
        } else if (func_150ADA20() & 1) {
            arg0->spinDirection = -1.0f;
        } else {
            arg0->spinDirection = 1.0f;
        }
        if ((arg0->unk3D4->climbZone != 0) && (arg0->unk5F0 & 0x40)) {
            angle = arg0->actor->yaw + 180.0f;
            func_15049688(&arg0->yaw, angle, &arg0->unk_844, 2.0f, 4.0f, arg0->timeStep);
            angle = arg0->yawRadians = arg0->yaw * D_800A34E8;
            arg0->targetDistance = D_800A34EC;
        }
        if (arg0->movementMode != 0x2000) {
            arg0->distance = sqrtf((arg0->position.x - arg0->lookAt.x) * (arg0->position.x - arg0->lookAt.x) + (arg0->position.z - arg0->lookAt.z) * (arg0->position.z - arg0->lookAt.z));
            if ((arg0->unk73C != 0) || (arg0->snapUpdates != 0) || (arg0->actor->unk102 != 0) || (!(arg0->unk84 & 0x1000) && (arg0->pathActive == 0) && !(arg0->unk84 & 0x40000) && !(arg0->unk5F0 & 0x80))) {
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

                direction[0] = func_15047D60(arg0->yawRadians);
                direction[1] = 0.0f;
                forward_z = func_15047C00(arg0->yawRadians);
                direction[2] = forward_z;
                if ((func_150AC9C0(arg0->focus.x, arg0->focus.y + 140.0f, arg0->focus.z, direction[0], direction[1], forward_z, 0, triangle, &hit_x, &hit_y, &hit_z, &hit_distance, 0, 0, arg0->targetDistance + 30.0f) != 0) && (hit_distance < arg0->targetDistance)) {
                    offset_x = arg0->targetDistance * func_15047D60(arg0->yawRadians + D_800A34F0);
                    offset_z = arg0->targetDistance * func_15047C00(arg0->yawRadians + D_800A34F4);
                    vertex_a[0] = triangle[0];
                    vertex_a[1] = triangle[1];
                    vertex_a[2] = triangle[2];
                    vertex_b[0] = triangle[3];
                    vertex_b[1] = triangle[4];
                    vertex_b[2] = triangle[5];
                    vertex_c[0] = triangle[6];
                    vertex_c[1] = triangle[7];
                    vertex_c[2] = triangle[8];
                    func_15048F90(vertex_a, vertex_b, edge_a);
                    func_15048F90(vertex_a, vertex_c, edge_b);
                    func_150AD8B0(edge_b, edge_a, normal);
                    func_1504917C(normal, normal);
                    if (D_800A34F8 < func_150AD900(direction, normal)) {
                        if (func_150AC9C0(arg0->focus.x - offset_x, arg0->focus.y + 140.0f, arg0->focus.z - offset_z, offset_x, 0.0f, offset_z, 0, side_triangle, &side_hit_x, &side_hit_y, &side_hit_z, &side_hit_distance, 0, 0, arg0->targetDistance + 30.0f) != 0) {
                            f32 hit_spread = sqrtf((side_hit_x - hit_x) * (side_hit_x - hit_x) + (side_hit_z - hit_z) * (side_hit_z - hit_z));
                            if ((hit_spread < 1.0f) || (arg0->unk5F0 & 0x10) || ((mode = arg0->unk23E) == 0xC) || (mode == 9) || (mode == 0x38) || (mode == 0x39) || (mode == 0x37) || (mode == 0x3B) || (mode == 0x12) || (mode == 0x15) || (mode == 0x26) || (mode == 0x3A) || (arg0->snapUpdates != 0)) {
                                old_distance = arg0->targetDistance;
                                if (arg0->unk73C != 0) {
                                    hit_distance -= 16.0f;
                                } else {
                                    hit_distance -= 12.0f;
                                }
                                hit_distance = (hit_distance < 50.0f) ? 50.0f : hit_distance;
                                arg0->targetDistance = (hit_distance < arg0->targetDistance) ? hit_distance : arg0->targetDistance;
                                if (arg0->unk23E == 3) {
                                    arg0->targetHeight = arg0->targetHeight * (arg0->targetDistance / old_distance);
                                    if (arg0->unk5F0 & 0x10) {
                                        arg0->targetHeight = (arg0->targetHeight < arg0->lookAt.y - arg0->baseY) ? arg0->lookAt.y - arg0->baseY : arg0->targetHeight;
                                    }
                                }
                                arg0->freeDistance = hit_distance;
                                arg0->distanceBlocked = 1;
                            }
                        }
                    }
                }
            }
            if (arg0->blend.stage != 0) {
                arg0->targetDistance = D_800DC000;
            }
            if (arg0->snapUpdates != 0) {
                arg0->distance = arg0->targetDistance;
                arg0->distanceVelocity = 0.0f;
                if (arg0->unk84 & 0x200000) {
                    if (arg0->movementMode & 0x40) {
                        arg0->targetFollowRate = 1.0f;
                        arg0->easedFollowRate = 1.0f;
                        arg0->targetFollowResponse = 2.0f;
                        arg0->easedFollowResponse = 2.0f;
                    } else {
                        arg0->targetFollowResponse = 8.0f;
                        arg0->easedFollowResponse = 8.0f;
                        arg0->targetFollowRate = 6.0f;
                        arg0->easedFollowRate = 6.0f;
                    }
                    arg0->followRateVelocity = 0.0f;
                    arg0->followResponseVelocity = 0.0f;
                }
            } else {
                if ((arg0->distanceChangeTicks != 0) || (arg0->movementMode & 0x100) || ((arg0->movementMode & 0x80) && (arg0->controller->button & 0x10))) {
                    arg0->followRate = 6.0f;
                    arg0->followResponse = 10.0f;
                } else if ((D_800BE616 != 0) || (arg0->unk84 & 0x200000)) {
                    if (arg0->movementMode & 0x40) {
                        arg0->targetFollowRate = 1.0f;
                        arg0->targetFollowResponse = 2.0f;
                    } else {
                        arg0->targetFollowRate = 6.0f;
                        arg0->targetFollowResponse = 8.0f;
                    }
                    func_150495B0(&arg0->easedFollowRate, arg0->targetFollowRate, &arg0->followRateVelocity, 1.0f, 2.0f, arg0->timeStep);
                    func_150495B0(&arg0->easedFollowResponse, arg0->targetFollowResponse, &arg0->followResponseVelocity, 1.0f, 2.0f, arg0->timeStep);
                    arg0->followRate = arg0->easedFollowRate;
                    arg0->followResponse = arg0->easedFollowResponse;
                } else if ((arg0->actor->unk102 != 0) || (arg0->recenterDistanceSet != 0) || ((arg0->pathActive != 0) && (arg0->pathFlags & 0x40))) {
                    arg0->followRate = 6.0f;
                    arg0->followResponse = 8.0f;
                } else if ((arg0->pressedButtons & 3) || (arg0->movementMode & 0x40)) {
                    arg0->followRate = 1.0f;
                    arg0->followResponse = 2.0f;
                } else {
                    arg0->followRate = 2.0f;
                    arg0->followResponse = 3.0f;
                }
                if (D_800BEA0C == 0) {
                    if (arg0->distanceBlocked != 0) {
                        if ((arg0->unk73C != 0) || (D_800BE616 != 0)) {
                            func_150495B0(&arg0->distance, arg0->targetDistance, &arg0->distanceVelocity, 8.0f, 10.0f, arg0->timeStep);
                        } else {
                            func_150495B0(&arg0->distance, arg0->targetDistance, &arg0->distanceVelocity, 6.0f, 8.0f, arg0->timeStep);
                        }
                    } else {
                        func_150495B0(&arg0->distance, arg0->targetDistance, &arg0->distanceVelocity, arg0->followRate, arg0->followResponse, arg0->timeStep);
                    }
                } else if ((D_800895B0 == 0.0f) && ((arg0->collisionFree != 0) || (arg0->actor->unk102 != 0))) {
                    func_150495B0(&arg0->distance, 200.0f, &arg0->distanceVelocity, 4.0f, 8.0f, arg0->timeStep);
                } else {
                    func_150495B0(&arg0->distance, 200.0f, &arg0->distanceVelocity, 0.5f, 1.0f, arg0->timeStep);
                }
            }
            arg0->position.x = (func_15047D60(angle) * arg0->distance) + arg0->lookAt.x;
            arg0->position.z = func_15047C00(angle) * arg0->distance + arg0->lookAt.z;
            arg0->distance = sqrtf((arg0->position.x - arg0->lookAt.x) * (arg0->position.x - arg0->lookAt.x) + (arg0->position.z - arg0->lookAt.z) * (arg0->position.z - arg0->lookAt.z));
            if ((2.0f * arg0->targetDistance) < arg0->distance) {
                if ((arg0->controller->button & 3) && (D_800BE616 == 0)) {
                    arg0->controller->button &= 0xFFFC;
                    arg0->pressedButtons &= 0xFFFC;
                }
            }
            arg0->targetDistance = saved_distance;
        }
    }
}

void func_15124770(struct108 *arg0, s32 arg1) {
    if (arg1 != 0) {
        arg0->secondActorIndex = arg1;
        arg0->secondActor = &D_800CC2D0[arg1];
    } else {
        arg0->secondActorIndex = 0;
        arg0->secondActor = 0;
    }
}
f32 func_15047C00(f32);
f32 func_15047D60(f32);
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
void func_15125594(void *);

void func_151247C0(void *arg0) {
    u8 *camera = arg0;
    u8 *target;
    s32 state;
    f32 offset_x;
    f32 offset_z;

    if (*(u16 *)(camera + 0x7F4) == 0) {
        target = *(u8 **)(camera + 0x3D4);
        if (target != 0) {
            state = (target[0x95] | *(s32 *)(target + 0x9C)) & 0xFF;
        } else {
            state = 0;
        }
        if (state != 0) {
            *(f32 *)(camera + 0x674) = 0.25f;
        } else {
            *(f32 *)(camera + 0x674) = 1.0f;
        }
        if (camera[0x23C] != 0) {
            *(f32 *)(camera + 0x670) = *(f32 *)(camera + 0x674);
            *(f32 *)(camera + 0x678) = 0.0f;
        } else {
            func_150495B0((f32 *)(camera + 0x670), *(f32 *)(camera + 0x674),
                (f32 *)(camera + 0x678), *(f32 *)(camera + 0x3B4) * 0.25f,
                *(f32 *)(camera + 0x3B8) * 0.25f, *(f32 *)(camera + 0x7B4));
        }
        if (*(s16 *)(camera + 0x244) != 0) {
            if (camera[0x23C] != 0) {
                target = *(u8 **)(camera + 0x3D0);
                *(f32 *)(camera + 0x2A4) = (*(f32 *)(*(u8 **)(camera + 0x248) + 0x14) + *(f32 *)(target + 0x14)) * 0.5f;
                *(f32 *)(camera + 0x2A8) = (*(f32 *)(*(u8 **)(camera + 0x248) + 0x18) + *(f32 *)(target + 0x18)) * 0.5f;
                *(f32 *)(camera + 0x2AC) = (*(f32 *)(*(u8 **)(camera + 0x248) + 0x1C) + *(f32 *)(target + 0x1C)) * 0.5f;
            } else {
                target = *(u8 **)(camera + 0x3D0);
                *(f32 *)(camera + 0x2A4) = ((*(f32 *)(target + 0x14) + *(f32 *)(*(u8 **)(camera + 0x248) + 0x14)) * 0.5f - *(f32 *)(camera + 0x2A4)) * *(f32 *)(camera + 0x670) + *(f32 *)(camera + 0x2A4);
                *(f32 *)(camera + 0x2A8) = (*(f32 *)(*(u8 **)(camera + 0x248) + 0x18) + *(f32 *)(target + 0x18)) * 0.5f;
                *(f32 *)(camera + 0x2AC) = ((*(f32 *)(target + 0x1C) + *(f32 *)(*(u8 **)(camera + 0x248) + 0x1C)) * 0.5f - *(f32 *)(camera + 0x2AC)) * *(f32 *)(camera + 0x670) + *(f32 *)(camera + 0x2AC);
            }
        } else {
            if (camera[0x23C] != 0) {
                target = *(u8 **)(camera + 0x3D0);
                *(f32 *)(camera + 0x2A4) = *(f32 *)(target + 0x14);
                *(f32 *)(camera + 0x2AC) = *(f32 *)(target + 0x1C);
            } else {
                target = *(u8 **)(camera + 0x3D0);
                *(f32 *)(camera + 0x2A4) = (*(f32 *)(target + 0x14) - *(f32 *)(camera + 0x2A4)) * *(f32 *)(camera + 0x670) + *(f32 *)(camera + 0x2A4);
                *(f32 *)(camera + 0x2AC) = (*(f32 *)(target + 0x1C) - *(f32 *)(camera + 0x2AC)) * *(f32 *)(camera + 0x670) + *(f32 *)(camera + 0x2AC);
            }
            *(f32 *)(camera + 0x2A8) = *(f32 *)(target + 0x18);
        }
        if (*(f32 *)(camera + 0x994) != 0 || *(f32 *)(camera + 0x99C) != 0) {
            if (camera[0x23C] != 0) {
                *(f32 *)(camera + 0x994) = *(f32 *)(camera + 0x99C);
                *(f32 *)(camera + 0x998) = 0.0f;
            } else {
                func_150495B0((f32 *)(camera + 0x994), *(f32 *)(camera + 0x99C), (f32 *)(camera + 0x998),
                    4.0f, 6.0f, *(f32 *)(camera + 0x7B4));
            }
            offset_x = *(f32 *)(camera + 0x994) * func_15047D60(*(f32 *)(camera + 0x39C) - D_800A34FC);
            offset_z = *(f32 *)(camera + 0x994) * func_15047C00(*(f32 *)(camera + 0x39C) - D_800A3500);
            *(f32 *)(camera + 0x2A4) += offset_x;
            *(f32 *)(camera + 0x2AC) += offset_z;
        }
        *(f32 *)(camera + 0x2BC) = *(f32 *)(camera + 0x2A4);
        *(f32 *)(camera + 0x2C4) = *(f32 *)(camera + 0x2AC);
        func_15125594(camera);
    }
}
f32 func_15047C00(f32);                             /* extern */
f32 func_15047D60(f32);                             /* extern */

void func_15124AB4(void *arg0) {
    *(f32 *)((u8 *)arg0 + 0x668) = (f32) -func_15047D60(*(f32 *)((u8 *)arg0 + 0x398));
    *(f32 *)((u8 *)arg0 + 0x66C) = func_15047C00(*(f32 *)((u8 *)arg0 + 0x398));
    *(f32 *)((u8 *)arg0 + 0x664) = (f32) (*(f32 *)((u8 *)arg0 + 0x66C) * func_15047D60(*(f32 *)((u8 *)arg0 + 0x39C)));
    *(f32 *)((u8 *)arg0 + 0x66C) = (f32) (*(f32 *)((u8 *)arg0 + 0x66C) * func_15047C00(*(f32 *)((u8 *)arg0 + 0x39C)));
}


void func_15124B18(u8 *arg0) {
    s32 temp_t8;

    if (*(s16 *)(arg0 + 0x1B4) == 0) {
        *(s16 *)(arg0 + 0x1B4) = 4;
    }
    temp_t8 = *(s32 *)(arg0 + 0x2C) & 0x80;
    if ((temp_t8 != 0) &&
        (**(u16 **)(arg0 + 0x36C) & 0x10)) {
        *(f32 *)(arg0 + 0x348) = 40.0f;
        *(f32 *)(arg0 + 0x34C) = 40.0f;
        *(f32 *)(arg0 + 0x374) = 150.0f;
        return;
    }
    if (temp_t8 != 0) {
        *(f32 *)(arg0 + 0x348) =
            *(f32 *)(arg0 + 0x2FC) - *(f32 *)(arg0 + 0x354);
        return;
    }
    if ((temp_t8 != 0) &&
        ((*(u8 **)(arg0 + 0x3D0))[0x102] == 0) &&
        (D_800BE9F0 != 0x17)) {
        *(f32 *)(arg0 + 0x348) = 40.0f;
        *(f32 *)(arg0 + 0x34C) = 40.0f;
        *(f32 *)(arg0 + 0x374) = 150.0f;
        return;
    }
    if ((*(u8 **)(arg0 + 0x3D0))[0x102] != 0) {
        *(f32 *)(arg0 + 0x348) = 40.0f;
        *(f32 *)(arg0 + 0x34C) = 40.0f;
        *(f32 *)(arg0 + 0x374) = 194.0f;
        return;
    }
    *(f32 *)(arg0 + 0x374) = D_800A34B0[*(s16 *)(arg0 + 0x1B4)][0];
    *(f32 *)(arg0 + 0x348) = D_800A34B0[*(s16 *)(arg0 + 0x1B4)][1];
    *(f32 *)(arg0 + 0x34C) = *(f32 *)(arg0 + 0x348);
}
void func_1507C3E0(void *, s16 *, s16 *, s16 *);
void func_1507E1D0(void *, f32 *, f32 *, f32 *);

void func_15124C38(void *arg0, f32 *arg1) {
    f32 target;
    f32 factor;
    f32 height;

    if ((*(u16 *)((u8 *)arg0 + 0x7F4) == 0) || (arg1 != 0)) {
        if ((*(u8 **)((u8 *)arg0 + 0x3D4)) != NULL) {
            if (((*(u8 **)((u8 *)arg0 + 0x3D4))[0x4E] & 0xF) == 1) {
                if (*(s32 *)((u8 *)arg0 + 0x2C) & 0x100) {
                    height = *(s16 *)((*(u8 **)((u8 *)arg0 + 0x3D4)) + 0x114) * D_800A3504;
                } else {
                    height = *(s16 *)((*(u8 **)((u8 *)arg0 + 0x3D4)) + 0x114) * D_800A3508;
                }
            } else if (*(s32 *)((u8 *)arg0 + 0x2C) & 0x100) {
                if (*((u8 *)arg0 + 0x23E) == 0) {
                    if (*(f32 *)((u8 *)arg0 + 0x77C) < -15.0f) {
                        height = *(s16 *)((*(u8 **)((u8 *)arg0 + 0x3D4)) + 0x114) * D_800A350C + *(s16 *)(*(u8 **)((u8 *)arg0 + 0x3D0) + 0xCC);
                    } else {
                        height = *(s16 *)((*(u8 **)((u8 *)arg0 + 0x3D4)) + 0x114) * 0.75f + *(s16 *)(*(u8 **)((u8 *)arg0 + 0x3D0) + 0xCC);
                    }
                } else {
                    height = *(s16 *)((*(u8 **)((u8 *)arg0 + 0x3D4)) + 0x114) * D_800A3510 + *(s16 *)(*(u8 **)((u8 *)arg0 + 0x3D0) + 0xCC);
                }
            } else if ((*((u8 *)arg0 + 0x23C) == 0) && (*((u8 *)arg0 + 0x600) != 0)) {
                height = (f32)*(s16 *)((*(u8 **)((u8 *)arg0 + 0x3D4)) + 0x114) + *(s16 *)(*(u8 **)((u8 *)arg0 + 0x3D0) + 0xCC);
            } else {
                height = *(s16 *)((*(u8 **)((u8 *)arg0 + 0x3D4)) + 0x114) * 0.75f + *(s16 *)(*(u8 **)((u8 *)arg0 + 0x3D0) + 0xCC);
            }
            if (*(s32 *)((u8 *)arg0 + 0x5F0) & 0x100) {
                height += 50.0f;
            } else if (*(s32 *)((u8 *)arg0 + 0x5F0) & 0x200) {
                height += 150.0f;
            } else if (*(s32 *)((u8 *)arg0 + 0x5F0) & 0x800) {
                height = 135.0f;
            }
        } else {
            s16 sp52;
            s16 sp50;
            s16 sp4E;

            func_1507C3E0(*(void **)((u8 *)arg0 + 0x3D0), &sp52, &sp50, &sp4E);
            height = sp52;
        }
        if ((*(u8 **)((u8 *)arg0 + 0x3D4))[0x120] != 0) {
            f32 sp48;
            f32 sp44;
            f32 sp40;

            func_1507E1D0(*(void **)((u8 *)arg0 + 0x3D0), &sp40, &sp44, &sp48);
            func_150495B0((f32 *)((u8 *)arg0 + 0x2C0), sp44, (f32 *)((u8 *)arg0 + 0x2A0), 4.0f, 8.0f,
                          *(f32 *)((u8 *)arg0 + 0x7B4));
            return;
        }
        {
            f32 speed;
            f32 limit;

            if (((*((u8 *)arg0 + 0x23E) == 0xC) || (*((u8 *)arg0 + 0x23E) == 9) || (*((u8 *)arg0 + 0x23E) == 0x38) ||
                 (*((u8 *)arg0 + 0x23E) == 0x39) || (*((u8 *)arg0 + 0x23E) == 0x37) || (*((u8 *)arg0 + 0x23E) == 0x3B) ||
                 (*((u8 *)arg0 + 0x23E) == 0x12) || (*((u8 *)arg0 + 0x23E) == 0x15) || (*((u8 *)arg0 + 0x23E) == 0x26) ||
                 (*((u8 *)arg0 + 0x23E) == 0x3A)) &&
                (*(s32 *)((u8 *)arg0 + 0x2C) & 0x100)) {
                height += 30.0f;
            }
            if ((*(s32 *)((u8 *)arg0 + 0x2C) & 0x80) || (func_15125490(arg0) != 0)) {
                target = *(f32 *)(*(u8 **)((u8 *)arg0 + 0x3D0) + 0x18) + height * 0.25f;
            } else if (*(s32 *)((u8 *)arg0 + 0x84) & 0x20000000) {
                target = *(f32 *)(*(u8 **)((u8 *)arg0 + 0x3D0) + 0x180) + height;
            } else if ((D_800C3671 != 0) || ((*(u8 **)((u8 *)arg0 + 0x3D0))[0x137] != 0) ||
                       (*(u16 *)(*(u8 **)((u8 *)arg0 + 0x3D0) + 0x84) == 0x194) ||
                       ((*(u8 **)((u8 *)arg0 + 0x3D0))[0xAD] == 1)) {
                target = *(f32 *)(*(u8 **)((u8 *)arg0 + 0x3D0) + 0x18) + height;
            } else if ((D_800A3514 == *(f32 *)((u8 *)arg0 + 0x360)) && !(*(s32 *)((u8 *)arg0 + 0x84) & 0x20000000) &&
                       !(*(s32 *)((u8 *)arg0 + 0x84) & 0x200000) &&
                       (*(f32 *)(*(u8 **)((u8 *)arg0 + 0x3D0) + 0x28) < 170.0f) &&
                       (300.0f < *(f32 *)((u8 *)arg0 + 0x370))) {
                target = *(f32 *)(*(u8 **)((u8 *)arg0 + 0x3D0) + 0x180) + height;
            } else {
                factor = *(f32 *)(*(u8 **)((u8 *)arg0 + 0x3D0) + 0x28) * D_800A3518;
                factor = (factor < 0.0f) ? 0.0f : ((1.0f < factor) ? 1.0f : factor);
                target = *(f32 *)(*(u8 **)((u8 *)arg0 + 0x3D0) + 0x28) * factor +
                         *(f32 *)(*(u8 **)((u8 *)arg0 + 0x3D0) + 0x180) + height;
            }
            if ((*(u8 **)((u8 *)arg0 + 0x3D0))[0x102] != 0) {
                if (*(f32 *)((u8 *)arg0 + 0x370) < 100.0f) {
                    if (*(f32 *)((u8 *)arg0 + 0x2FC) < *(f32 *)(*(u8 **)((u8 *)arg0 + 0x3D0) + 0x18)) {
                        target = *(f32 *)(*(u8 **)((u8 *)arg0 + 0x3D0) + 0x18) - 10.0f;
                    } else {
                        target = *(f32 *)(*(u8 **)((u8 *)arg0 + 0x3D0) + 0x18) + 10.0f;
                    }
                } else {
                    target = *(f32 *)(*(u8 **)((u8 *)arg0 + 0x3D0) + 0x18);
                }
            }
            if (arg1 != 0) {
                *arg1 = target;
                return;
            }
            if (*((u8 *)arg0 + 0x23C) != 0) {
                *(f32 *)((u8 *)arg0 + 0x2C0) = target;
                *(f32 *)((u8 *)arg0 + 0x2A0) = 0.0f;
                return;
            }
            if (*(s32 *)((u8 *)arg0 + 0x5F0) & 0x80) {
                speed = 5.0f;
                limit = 8.0f;
            } else if (*(s32 *)((u8 *)arg0 + 0x2C) & 0x100) {
                speed = 5.0f;
                limit = 9.0f;
            } else if ((*(u8 **)((u8 *)arg0 + 0x3D0))[0x102] != 0) {
                speed = 7.0f;
                limit = 9.0f;
            } else {
                speed = 4.0f;
                limit = 8.0f;
            }
            if ((*(s32 *)((u8 *)arg0 + 0x84) & 0x200000) && (target < *(f32 *)((u8 *)arg0 + 0x2CC))) {
                speed += speed;
                limit += limit;
            }
            func_150495B0((f32 *)((u8 *)arg0 + 0x2C0), target, (f32 *)((u8 *)arg0 + 0x2A0), speed, limit,
                          *(f32 *)((u8 *)arg0 + 0x7B4));
        }
    }
}

f32 func_150484A0(f32, f32);                        /* extern */

void func_1512523C(void *arg0) {
    f32 temp_fa0;
    f32 temp_fv0;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 var_fa1;

    temp_fv1 = *(f32 *)((u8 *)arg0 + 0x2BC) - *(f32 *)((u8 *)arg0 + 0x2F8);
    temp_fa0 = *(f32 *)((u8 *)arg0 + 0x2C4) - *(f32 *)((u8 *)arg0 + 0x300);
    temp_fv0 = sqrtf((temp_fv1 * temp_fv1) + (temp_fa0 * temp_fa0));
    if (temp_fv0 < 0.0f) {
        var_fa1 = -temp_fv0;
    } else {
        var_fa1 = temp_fv0;
    }
    temp_fv1_2 = func_150484A0(*(f32 *)((u8 *)arg0 + 0x2FC) - *(f32 *)((u8 *)arg0 + 0x2C0), var_fa1) * D_800A351C;
    *(f32 *)((u8 *)arg0 + 0x388) = temp_fv1_2;
    if (temp_fv1_2 > 180.0f) {
        *(f32 *)((u8 *)arg0 + 0x388) = (f32) (*(f32 *)((u8 *)arg0 + 0x388) - 360.0f);
    }
    *(f32 *)((u8 *)arg0 + 0x388) = (f32) -*(f32 *)((u8 *)arg0 + 0x388);
    *(f32 *)((u8 *)arg0 + 0x388) = (f32) (*(f32 *)((u8 *)arg0 + 0x388) - *(f32 *)((u8 *)arg0 + 0x3A8));
    *(f32 *)((u8 *)arg0 + 0x388) = (f32) (*(f32 *)((u8 *)arg0 + 0x38C) + *(f32 *)((u8 *)arg0 + 0x388));
    *(f32 *)((u8 *)arg0 + 0x398) = (f32) (*(f32 *)((u8 *)arg0 + 0x388) * D_800A3520);
}

void func_15125330(void *arg0) {
    f32 vector[3];
    f32 temp_fv0;

    vector[0] = *(f32 *)((u8 *)arg0 + 0x2BC) - *(f32 *)((u8 *)arg0 + 0x2F8);
    vector[1] = 0.0f;
    vector[2] = *(f32 *)((u8 *)arg0 + 0x2C4) - *(f32 *)((u8 *)arg0 + 0x300);
    temp_fv0 = func_15048FC8(vector);
    *(f32 *)((u8 *)arg0 + 0x37C) = temp_fv0;
    *(f32 *)((u8 *)arg0 + 0x39C) = (f32) (temp_fv0 * D_800A3524);
}
void func_15125394(struct108 *arg0) {
    s32 var_v0;
    s32 temp_v1;
    s32 mask;

    var_v0 = 0;
    temp_v1 = arg0->movementMode;
    if (!(temp_v1 & 1)) {
        do {
            var_v0 += 1;
            mask = 1 << var_v0;
        } while (!(temp_v1 & mask));
    }
    arg0->movementModeIndex = var_v0;
}
void func_15124AB4(void *);
void func_1512523C(void *);
void func_15125330(void *);
void func_15127EB8(struct108 *);
void func_1512C490(void *);

s32 func_151253CC(u8 *arg0) {
    f32 value;
    f32 scale;

    if (*(s32 *)(arg0 + 0x2C) & 0x40000) {
        *(s32 *)(arg0 + 0x84) &= ~0x4F;
        *(s32 *)(arg0 + 0x84) |= 0x2680;
        value = 0.0f;
        *(f32 *)(arg0 + 0x3A8) = value;
        *(f32 *)(arg0 + 0x5E8) = value;
        *(f32 *)(arg0 + 0x38C) = value;
        func_15125330(arg0);
        func_1512523C(arg0);
        scale = D_800A3528;
        value = *(f32 *)(arg0 + 0x37C);
        *(f32 *)(arg0 + 0x380) = value;
        *(f32 *)(arg0 + 0x3A0) = value * scale;
        *(f32 *)(arg0 + 0x398) = *(f32 *)(arg0 + 0x388) * scale;
        func_15124AB4(arg0);
        if ((*(u8 **)(arg0 + 0x3D4))[0x197] != 0) {
            func_15127EB8((struct108 *)arg0);
        }
        func_1512C490(arg0);
        return 1;
    }
    return 0;
}


s32 func_15125490(void *arg0) {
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

    a = arg0;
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

void func_151254F4(struct108 *arg0, s32 arg1) {
    f32 scale;

    scale = 0.01745329238474369f;
    arg0->viewYawRadians = arg0->viewYaw * scale;
    arg0->pitchRadians = arg0->pitch * scale;
    func_15124AB4(arg0);
    func_151239CC(arg0, 1);
    arg0->unk3D4->unk198 = 0;
    arg0->unk73C = 0;
    arg0->actor = &D_800CC2D0[(u32)arg1];
    arg0->focusFollowFraction = 0.0f;
}

void func_15125594(void *arg0) {
    f32 temp_fv0;
    f32 temp_fv1;

    func_1512523C(arg0);
    func_15125330(arg0);
    temp_fv0 = *(f32 *)((u8 *)arg0 + 0x37C);
    temp_fv1 = *(f32 *)((u8 *)arg0 + 0x5E8);
    *(f32 *)((u8 *)arg0 + 0x380) = (f32) (temp_fv0 - temp_fv1);
    if (temp_fv0 < temp_fv1) {
        *(f32 *)((u8 *)arg0 + 0x380) = (f32) (*(f32 *)((u8 *)arg0 + 0x380) + 360.0f);
    }
    *(f32 *)((u8 *)arg0 + 0x3A0) = (f32) (*(f32 *)((u8 *)arg0 + 0x380) * D_800A3530);
    func_15124AB4(arg0);
}
void func_15125608(f32 *arg0) {
    arg0[0x93] = 3.0f;
    arg0[0x94] = 2.5f;
}

void func_15125628(void) {
    u8 v0;
    u8 *p4 = D_800DBFF4;
    u8 *p5 = &D_800DBFF5;
    u8 *p6 = D_800DBFF6;
    u8 *p7 = &D_800DBFF6[1];

    v0 = *p4;
    if (v0 != 0) {
        *p4 = v0 - 1;
    }
    v0 = *p5;
    if (v0 != 0) {
        *p5 = v0 - 1;
    }
    v0 = *p6;
    if (v0 != 0) {
        *p6 = v0 - 1;
    }
    v0 = *p7;
    if (v0 != 0) {
        *p7 = v0 - 1;
    }
}

void func_15125690(void *arg0, s32 arg1) {
    u8 *temp_v0;

    temp_v0 = &D_800DBFF4[*(u8 *)((u8 *)arg0 + 0x23D)];
    if ((s32) *temp_v0 < arg1) {
        *temp_v0 = (u8) arg1;
    }
}
void func_1508EF80(f32 *, f32 *, f32, f32 *);

void func_151256BC(u8 *arg0) {
    f32 bound;
    f32 factor;
    f32 first_scale;
    f32 second_scale;
    u32 random_bits;
    s32 flags;
    f32 *first;
    f32 *second;

    flags = *(s32 *)(arg0 + 0x2C);
    if ((flags & 0x80000) || ((*(s32 *)(arg0 + 0x5F0) & 8) && !(flags & 0x40000))) {
        random_bits = func_150ADA20() % 3U;
        bound = D_800A3534;
        *(f32 *)(arg0 + 0x29C) += ((f32)random_bits + (f32)random_bits) * D_800A3538 * D_800BE9A4;
        while (bound < *(f32 *)(arg0 + 0x29C)) {
            *(f32 *)(arg0 + 0x29C) -= bound;
        }
        *(f32 *)(arg0 + 0x5EC) += ((func_15047D60(*(f32 *)(arg0 + 0x29C)) * 4.0f - *(f32 *)(arg0 + 0x5EC)) * D_800A353C);
        factor = *(f32 *)(arg0 + 0x5EC) * D_800A3540;
        if (*(s32 *)(arg0 + 0x2C) & 0x80000) {
            first_scale = 4.0f;
            second_scale = 4.0f;
        } else {
            first_scale = 1.0f;
            second_scale = 20.0f;
        }
        first = (f32 *)(arg0 + 0x2F8);
        second = (f32 *)(arg0 + 0x2BC);
        func_1508EF80(first, second, factor * first_scale, first);
        func_1508EF80(second, first, factor * second_scale, second);
        return;
    }
    if ((*(f32 *)(arg0 + 0x29C)) != 0.0f) {
        *(f32 *)(arg0 + 0x29C) = (*(f32 *)(arg0 + 0x29C)) - (*(f32 *)(arg0 + 0x29C)) * D_800A3544;
        first = (f32 *)(arg0 + 0x2F8);
        second = (f32 *)(arg0 + 0x2BC);
        *(f32 *)(arg0 + 0x5EC) += ((func_15047D60(*(f32 *)(arg0 + 0x29C)) * 4.0f - *(f32 *)(arg0 + 0x5EC)) * D_800A3548);
        factor = *(f32 *)(arg0 + 0x5EC) * D_800A354C;
        func_1508EF80(first, second, factor, first);
        func_1508EF80(second, first, factor * 20.0f, second);
    }
}

void func_15125924(struct108 *arg0) {
    s32 type;
    s32 value;
    u8 *target;

    target = (u8 *)arg0->unk3D4;
    if (target != 0) {
        type = target[0x4E];
        value = (s32)*(f32 *)(target + 0x1C);
    } else {
        value = 0;
        type = 0;
    }
    if (!(arg0->movementMode & 0x40) &&
        ((arg0->unk84 & 0x4000) ||
         arg0->actor->unk102 != 0)) {
        if ((func_15125490(arg0) != 0) &&
            (type == 0) && (value == 0)) {
            if ((func_15123934(arg0, 0x80, 1, 1, 0xD) != 0) &&
                (arg0->zoneCommandApplied == 0)) {
                func_15124B18((u8 *)arg0);
                arg0->unk5F0 |= 0x1000;
            }
        } else {
            s32 flags;
            f32 difference;

            if (arg0->movementMode & 0x80) {
                func_151239CC(arg0, 0xD);
                arg0->targetVerticalOffset = 0.0f;
            }
            flags = arg0->unk5F0;
            if (flags & 0x1000) {
                difference = arg0->position.y - arg0->baseY;
                arg0->unk5F0 = flags & ~0x1000;
                arg0->height = difference;
                arg0->targetHeight = difference;
            }
        }
    }
}

void func_1512D560(void *, s32, void *);

void func_15125A6C(struct108 *arg0) {
    f32 offsetCos;
    f32 offsetSin;
    f32 radius;
    f32 yaw;
    f32 offsetRadius;
    f32 height;
    f32 trig;
    f32 angle;
    f32 offsetAngle;
    u8 mode;

    mode = arg0->unk23E;
    if (mode == 0x2A) {
        yaw = arg0->actor->yaw;
        if (arg0->movementMode != 0x40000) {
            func_1512D560(arg0, 5, NULL);
            arg0->placedViewActive = 1U;
        }
        *D_800DBFF4 = 3;
        D_800C3600.unk_0 = 1;
        D_800C3600.unk_4 = 0;
        radius = 138.0f;
        offsetRadius = 46.0f;
        height = 96.0f;
        angle = yaw * D_800A3550;
        trig = func_15047D60(angle);
        offsetAngle = (yaw - 90.0f) * D_800A3554;
        offsetSin = func_15047D60(offsetAngle);
        D_800C3614 = (offsetSin * offsetRadius) + (arg0->actor->x_position + (radius * trig));
        D_800C3618 = arg0->actor->y_position + height;
        trig = func_15047C00(angle);
        offsetCos = func_15047C00(offsetAngle);
        D_800C361C = (offsetCos * offsetRadius) + (arg0->actor->z_position + (radius * trig));
        D_800C3600.unk_20 = 0.0f;
        D_800C3624 = -180.0f;
        D_800C3600.fovOffset = 0.0f;
        D_800C3600.unk_28 = yaw - 180.0f;
        D_800C365C[0] = 0;
        func_1512D560(arg0, 7, &D_800C3600);
        return;
    }
    if (arg0->placedViewActive != 0) {
        func_1512D560(arg0, 6, NULL);
        arg0->placedViewActive = 0U;
    }
}

s32 func_1509BFB0(s32, s32, s32, ...);

void func_15125C40(struct108 *arg0) {
    s32 isSpecial;
    s32 isActive;
    s32 mode;

    mode = arg0->unk23E;
    isSpecial = D_800D1940 == 0x42 && mode == 0x1A;
    isActive = mode == 3 || mode == 0x1A || isSpecial;
    arg0->forcedButtonDelay--;
    if (isActive != 0) {
        if (arg0->forcedButtonDelay == 0) {
            if (isSpecial != 0) {
                func_1509BFB0(3, 0x9000, 0x18,
                              (s32)arg0->actor->yaw, 0, 0xFA);
            } else if (mode == 0x1A) {
                func_1509BFB0(3, 0x9000, 0x18, 0, 0, 0xFA);
            }
            arg0->unk5F0 |= 2;
            arg0->controller->button |= 0x10;
            arg0->pressedButtons |= 0x10;
            arg0->forcedButtonDelay = 1;
        }
    } else {
        if ((arg0->unk5F0 & 2) && (isActive == 0)) {
            func_1509BFB0(1, 0x9000, 0x10, 0);
            func_1509BFB0(1, 0x9000, 0xF, 0);
            arg0->unk5F0 &= ~2;
        }
        arg0->forcedButtonDelay = 2;
    }
}

void func_15125DB4(struct108 *arg0) {
    s32 mode;

    mode = arg0->unk23E;
    if (arg0->unk3D4->deathStage != 0 || D_80084480 != 0) {
        arg0->pressedButtons = 0;
        arg0->controller->button &= ~0x1F;
        return;
    }
    if (mode != 0) {
        if (mode == 2 || mode == 0x12 || mode == 0x13 || mode == 0xA || mode == 0x34 || mode == 0x10 || mode == 0xF) {
            if (mode == 0xF) {
                func_1509BFB0(3, 0x9000, 0x18, 0x25, 0x13, 0x1E0);
            }
            arg0->controller->button |= 0x10;
            arg0->pressedButtons |= 0x10;
            arg0->controller->button &= ~0xF;
        } else {
            arg0->pressedButtons = D_800BE710[arg0->controllerIndex];
        }
        if (mode == 3 || mode == 0xD || mode == 0x1A || mode == 0x2A) {
            arg0->pressedButtons &= ~0xF;
            arg0->controller->button &= ~0xF;
        }
        if (mode == 0x29) {
            arg0->controller->button |= 0x10;
            arg0->pressedButtons |= 0x10;
        }
    } else if (arg0->movementMode & 0x100) {
        arg0->pressedButtons &= ~0xF;
        arg0->controller->button &= ~0xF;
    }
    if (arg0->actor->in_water == 1 && (arg0->movementMode & 0x80)) {
        arg0->pressedButtons &= ~0x1C;
        arg0->controller->button &= ~0xC;
    }
    if (arg0->unk84 & 0x200000) {
        arg0->pressedButtons &= ~0xF;
    }
    if (D_800C3671 != 0 || (arg0->unk5F0 & 0x80)) {
        arg0->pressedButtons &= ~0x1F;
        arg0->controller->button &= ~0x1F;
    }
    if (arg0->unk3D4->matrix_physics != 0 || arg0->unk3D4->unk_1AC != 0 || arg0->unk3D4->unk27 != 0) {
        arg0->pressedButtons &= ~0x10;
        arg0->controller->button &= ~0x10;
    }
    if (arg0->unk3D4->climbZone != 0 || (arg0->clearDepthFrames != 0 && arg0->unk3D4->strafing != 0)) {
        arg0->pressedButtons &= ~0x1F;
        arg0->controller->button &= ~0x1F;
    }
    if (((arg0->movementMode & 0x100) && arg0->unk73C == 0) || arg0->unk73C == 3) {
        arg0->pressedButtons &= ~0x10;
        arg0->controller->button &= ~0x10;
    }
    if (arg0->movementMode & 0x40) {
        if (arg0->unk_84A != 0) {
            arg0->unk_84A -= D_800BE9E4;
            arg0->pressedButtons &= ~0x10;
            arg0->controller->button &= ~0x10;
            if (arg0->unk_84A <= 0) {
                arg0->unk_84A = 0;
            }
        }
    }
}
void func_151220D0(void *);
void func_151247C0(void *);
void func_15124C38(void *, f32 *);

void func_15126138(u8 *arg0) {
    u8 *target;

    func_151247C0(arg0);
    target = *(u8 **)(arg0 + 0x3D0);
    if (((*(f32 *)(arg0 + 0x2B0) != *(f32 *)(target + 0x14)) ||
         (*(f32 *)(arg0 + 0x2B4) != *(f32 *)(target + 0x18)) ||
         (*(f32 *)(arg0 + 0x2B8) != *(f32 *)(target + 0x1C))) &&
        (*(s32 *)(arg0 + 0x2C) & ~0x100)) {
        *(s16 *)(arg0 + 0x298) = 1;
        *(s16 *)(arg0 + 0x7E6) = 0x3C;
        *(s8 *)(arg0 + 0x8ED) = 0;
    } else {
        *(s16 *)(arg0 + 0x298) = 0;
    }
    if (*(s32 *)(arg0 + 0x84) & 0x200000) {
        target = *(u8 **)(arg0 + 0x3D0);
        if ((*(s32 *)target != 0x1E) &&
            (target[0x102] == 0) &&
            (**(u16 **)(arg0 + 0x36C) & 0xF) &&
            !(*(s32 *)(arg0 + 0x2C) & 0x40)) {
            func_151220D0(arg0);
        }
    }
    func_15124C38(arg0, 0);
}

void func_15143134(const f32 *, f32 *, s32);

void func_1512623C(u8 *arg0, u8 *arg1, s32 arg2, f32 *arg3, f32 *arg4,
                   f32 *arg5, s32 arg6) {
    s32 saved_result;
    Vec3f input;
    Vec3f output;
    s32 mode;
    s32 result;

    result = 1;
    if (*(s32 *)(arg0 + 0x1D4) != 0) {
        result = 0;
        if (arg6 != 0) {
            mode = 3;
            input.x = 0.0f;
            input.z = 0.0f;
            input.y = 20.0f;
        } else if (arg2 == 0x1B) {
            mode = 4;
            input.y = 116.0f;
            input.x = 0.0f;
            input.z = 130.0f;
        } else {
            result = 1;
        }
        if (result == 0) {
            arg2 = *(s32 *)(arg0 + 0x1D4);
            arg2 += mode << 6;
            func_15143134(&input.x, &output.x, (saved_result = result, arg2));
            result = saved_result;
            *arg3 = output.x;
            *arg4 = output.y;
            *arg5 = output.z;
        }
    }
    if (result != 0) {
        *arg3 = *(f32 *)(arg0 + 0x14);
        *arg4 = ((f32)*(s16 *)(arg1 + 0x114) * 0.75f) + *(f32 *)(arg0 + 0x18);
        *arg5 = *(f32 *)(arg0 + 0x1C);
    }
}
void func_15048758(f32 *);
void func_150627D4(void *);
void func_1510B32C(s32, f32, f32, f32);
void func_151C9BA0(struct108 *, s32);
s32 func_15127520(u8 *, s32, s32, s32, s32, s32, u16 *);
typedef struct CameraCameraSoundRecord {
    u8 unk_0[0x2];
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
    u8 unk_8[0x8];
    s32 unk_10;
    u8 unk_14[0x4];
    struct108 *unk_18;
    u32 unk_1C;
    u8 unk_20[0x4];
    u16 unk_24;
} CameraCameraSoundRecord;
s32 func_151277B0(CameraCameraSoundRecord *, s32, s32, s32, s32, s32, u16 *);

s32 func_15126378(struct108 *arg0) {
    struct126 *state;
    struct127 *player;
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

    state = arg0->unk3D4;
    aspect = D_800BE628[arg0->viewIndex].scale_y / D_800BE628[arg0->viewIndex].scale_x;
    min_zoom = -(D_800BE628[arg0->viewIndex].scale_x - 5.0f);
    zoom_step = D_800BE628[arg0->viewIndex].scale_x * 0.02f;
    mode = arg0->unk23E;
    if ((mode == 0xC && arg0->actor->animationId.uh != 0x76) || mode == 0x1B) {
        arg0->pressedButtons |= 0x10;
        arg0->controller->button |= 0x10;
    }
    if (state->firstPersonView == 0 &&
        (arg0->controller->stick_x != 0 || arg0->controller->stick_y != 0)) {
        state->resetViewAngles = 1;
    }
    if (arg0->actor->parentIndexPlusOne != 0) {
        player = &D_800CC2D0[arg0->actor->parentIndexPlusOne - 1];
    } else {
        player = arg0->actor;
    }
    active = state->actionStage == 2 || mode == 0x1B || mode == 0x1F || mode == 0x29;
    if ((mode == 0x23 || mode == 0x24 || mode == 0x16 || mode == 0x18 || mode == 0x41 || mode == 0xC ||
         mode == 0x14 || mode == 0x3F || mode == 0x1B || mode == 0x1F || mode == 0x29) &&
        (arg0->controller->button & 0x10) && active &&
        ((s32)arg0->actor->heightAboveGround == 0 || (s32)player->heightAboveGround == 0) &&
        arg0->actor->stunned == 0 && state->firstPersonView == 0) {
        // RULE-EXCEPTION: frame and block local, the reference reserves a home at sp+0x74 that no instruction touches and loads mode (lw a2,0xB4(sp)) at 0x15126B90 after the status load; inlined into the angle expression the frame is 0xc8 not 0xd0 (score 3357), declared at function top 60, inside the inner if 325
        f32 offset;

        // RULE-EXCEPTION: reload, the reference reloads arg0->unk3D4 (lw t8,0x3D4(s0)) at 0x15126598; state here scores 1935
        arg0->unk3D4->unk198 = 0;
        arg0->unk73C = 0;
        if ((mode == 0x1F || mode == 0x29) && !(arg0->unk5F0 & 4)) {
            offset = player->unk2E4.h[0] * 0.02f;
            angle = (player->yaw - 90.0f) - offset;
            state->resetViewAngles = 1;
        } else {
            angle = arg0->actor->yaw - 90.0f;
        }
        func_15048758(&angle);
        radians = angle * 0.017453292f;
        func_151239CC(arg0, 1);
        state->firstPersonView = 2;
        func_151C9BA0(arg0, mode);
        // RULE-EXCEPTION: reload, the reference reloads arg0->unk3D4 (lw a1,0x3D4(s0)) at 0x15126668 and 0x15126BCC; state in both calls scores 10514
        func_1512623C((u8 *)player, (u8 *)arg0->unk3D4, mode, &arg0->position.x, &arg0->position.y, &arg0->position.z,
                      arg0->unk5F0 & 0x10);
        arg0->lookAt.x = arg0->position.x + func_15047D60(radians) * 100.0f;
        // RULE-EXCEPTION: reload, the reference reloads arg0->unk3D4 (lw t8,0x3D4(s0)) at 0x151266B0; state here scores 1160
        arg0->lookAt.y = arg0->actor->y_position + arg0->unk3D4->height * 0.75f;
        arg0->lookAt.z = arg0->position.z + func_15047C00(radians) * 100.0f;
        state->viewOrigin = arg0->position;
        state->unk_18C = arg0->yaw;
        state->unk_160 = arg0->position;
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
        arg0->fovOffsetX = state->viewZoomX;
        arg0->fovOffsetY = state->viewZoomY;
        arg0->targetFovOffsetX = state->viewZoomX;
        arg0->targetFovOffsetY = state->viewZoomY;
        func_1510B32C(arg0->viewIndex, arg0->fovOffsetX, arg0->fovOffsetY, 1.0f);
        D_800BE628[arg0->viewIndex].field84 = 1.0f;
        func_150627D4(arg0->actor);
        D_800DBFF4[arg0->viewIndex] = 2;
        if (mode == 0x24 || mode == 0x23) {
            func_1000FA64(0x605, 0, 0, 0, 0x6590, 0x12C, 0x12B, func_15127520, (s32)arg0,
                          (u32)(-arg0->targetFovOffsetX * 10000.0f), 0, 0);
        } else if (mode == 0x1B || mode == 0x1F || mode == 0x29) {
            sound = state->viewYawTarget * state->viewPitchTarget;
            func_1000FA64(0x622, 0, 0, 0, 0x6590, 0x12C, 0x12B, func_15127520, (s32)arg0,
                          (u32)(-arg0->targetFovOffsetX * 10000.0f) | 0x80000000, 0x100, 0);
            func_1000FA64(0x622, 0, 0, 0, 0x3E80, 0x12C, 0x12B, func_151277B0, (s32)arg0,
                          *(s32 *)&sound, 0x100, 0);
        }
        player->forcedHiddenViews |= 1 << arg0->viewIndex;
        player->hiddenViews |= 1 << arg0->viewIndex;
    }
    status = state->firstPersonView;
    if (status == 0) {
        return 0;
    }
    if (status == 2) {
        buttons = arg0->controller->button;
        func_1512623C((u8 *)player, (u8 *)arg0->unk3D4, mode, &arg0->position.x, &arg0->position.y, &arg0->position.z,
                      arg0->unk5F0 & 0x10);
        ratio = arg0->fovOffsetX / min_zoom;
        ratio = (ratio < 0.0f) ? 0.0f : ((ratio > 1.0f) ? 1.0f : ratio);
        if (!(buttons & 0x10) || mode == 0 || state->unk_1AC != 0 ||
            (arg0->actor->health == 0 && mode != 0x29) ||
            (arg0->actor->stunned != 0 && arg0->actor->parentIndexPlusOne == 0 && (s32)arg0->actor->heightAboveGround != 0 && mode != 0x1F &&
             mode != 0x29)) {
            func_15127EB8(arg0);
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
        dx = (f32)arg0->controller->stick_x * arg0->controller->stick_x * (t * t) * ((arg0->controller->stick_x < 0) ? -1 : 1);
        dy = (f32)arg0->controller->stick_y * arg0->controller->stick_y * (t * t) * ((arg0->controller->stick_y < 0) ? -1 : 1);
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
        func_15048758(&state->viewYawTarget);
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
        func_15049688(&state->viewYaw, state->viewYawTarget, &state->viewYawSpeed, 6.0f, 8.0f, arg0->timeStep);
        func_15049688(&state->viewPitch, state->viewPitchTarget, &state->viewPitchSpeed, 6.0f, 8.0f, arg0->timeStep);
        // RULE-EXCEPTION: always-true test, the reference compares mode with 0x29 at 0x15127060 and 0x1F at 0x1512706C before reading D_800BE616; without the test 3999
        if (mode != 0x16 && mode != 0xC && (mode != 0x29 || mode != 0x1F || D_800BE616 != 0) &&
            (buttons & 0xC) != 0xC) {
            // RULE-EXCEPTION: redundant test, the reference re-tests mode == 0xC (beq t1,v0) at 0x151270A4; without it 535
            if ((buttons & 8) && min_zoom < arg0->targetFovOffsetX && mode != 0xC) {
                arg0->targetFovOffsetX -= zoom_step;
                arg0->targetFovOffsetY -= zoom_step * aspect;
            } else if ((buttons & 4) && arg0->targetFovOffsetX < 0.0f) {
                arg0->targetFovOffsetX += zoom_step;
                arg0->targetFovOffsetY += zoom_step * aspect;
            }
        }
        if (mode == 0x24) {
            arg0->targetFovOffsetX = (arg0->targetFovOffsetX < min_zoom) ? min_zoom
                : ((arg0->targetFovOffsetX > 0.0f) ? 0.0f : arg0->targetFovOffsetX);
            arg0->targetFovOffsetY = (arg0->targetFovOffsetY < min_zoom * aspect) ? min_zoom * aspect
                : ((arg0->targetFovOffsetY > 0.0f) ? 0.0f : arg0->targetFovOffsetY);
        } else if (mode == 0x1B) {
            lo = min_zoom * 0.5f;
            arg0->targetFovOffsetX = (arg0->targetFovOffsetX < lo) ? lo
                : ((arg0->targetFovOffsetX > 0.0f) ? 0.0f : arg0->targetFovOffsetX);
            arg0->targetFovOffsetY = (arg0->targetFovOffsetY < lo * aspect) ? lo * aspect
                : ((arg0->targetFovOffsetY > 0.0f) ? 0.0f : arg0->targetFovOffsetY);
        } else {
            lo = min_zoom * 0.75f;
            arg0->targetFovOffsetX = (arg0->targetFovOffsetX < lo) ? lo
                : ((arg0->targetFovOffsetX > 0.0f) ? 0.0f : arg0->targetFovOffsetX);
            arg0->targetFovOffsetY = (arg0->targetFovOffsetY < lo * aspect) ? lo * aspect
                : ((arg0->targetFovOffsetY > 0.0f) ? 0.0f : arg0->targetFovOffsetY);
        }
        arg0->fovOffsetX = arg0->targetFovOffsetX;
        arg0->fovOffsetY = arg0->targetFovOffsetY;
        state->viewZoomX = arg0->targetFovOffsetX;
        state->viewZoomY = arg0->targetFovOffsetY;
        dir.x = 1.0f;
        x = func_15047C00(state->viewPitch * -0.017453292f) * dir.x;
        dir.y = func_15047D60(state->viewPitch * -0.017453292f) * dir.x;
        dir.x = x;
        x = func_15047C00(state->viewYaw * -0.017453292f) * dir.x;
        dir.z = func_15047D60(state->viewYaw * -0.017453292f) * dir.x;
        dir.x = x;
        arg0->lookAt.x = arg0->position.x + dir.x;
        arg0->lookAt.y = arg0->position.y + dir.y;
        arg0->lookAt.z = arg0->position.z + dir.z;
        arg0->focus.x = arg0->actor->x_position;
        arg0->focus.y = arg0->actor->y_position;
        arg0->focus.z = arg0->actor->z_position;
        state->viewTarget = arg0->lookAt;
        state->viewOrigin = arg0->position;
        state->viewDirection = dir;
        func_15048F90(&state->viewOrigin, &state->viewTarget, &state->viewDirection);
        D_800BE628[arg0->viewIndex].field84 = -0.94f * ratio + 1.0f;
        func_1510B128(arg0->viewIndex, arg0->fovOffsetX, arg0->fovOffsetY,
                      D_800BE628[arg0->viewIndex].field84, 71.0f * ratio + 54.0f);
        return 1;
    }
    // RULE-EXCEPTION: fall-off end, the reference leaves status in v0 (or v0,a0 at 0x15126B98) when status is neither 0 nor 2; return status scores 605
}
void func_100111C8(u16);
void func_10010F30(s32, s32, s32, s32, s32);
void func_151CC290(s32);
/* This unit's complete .data section, two three-id rows at
 * 0x800894E0-0x800894EC plus end-of-object padding to 0x800894F0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u16 D_800894E0[][3] = {
    { 0x0603, 0x0604, 0x0605 },
    { 0x0620, 0x0621, 0x0622 },
};

s32 func_15127520(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, u16 *arg6) {
    u32 previous;
    u8 *state;
    u32 index;
    s32 flags;
    s32 changed;
    f32 amount;

    state = *(u8 **)(arg0 + 0x18);
    index = *(u32 *)(arg0 + 0x1C) >> 31;
    previous = *(u32 *)(arg0 + 0x1C) & 0xFFFFFF;
    amount = *(f32 *)(state + 0x1A4) * D_800A3580;
    changed = 0;
    if (*arg6 == D_800894E0[index][2]) {
        *arg6 = 0;
    }
    *(s16 *)(arg0 + 2) = (s32)*(f32 *)(*(u8 **)(state + 0x3D0) + 0x14);
    *(s16 *)(arg0 + 4) = (s32)*(f32 *)(*(u8 **)(state + 0x3D0) + 0x18);
    *(s16 *)(arg0 + 6) = (s32)*(f32 *)(*(u8 **)(state + 0x3D0) + 0x1C);
    if ((*(u8 **)(state + 0x3D4))[0x197] == 2) {
        if (previous != (u32)amount) {
            changed = 1;
            *(u32 *)(arg0 + 0x1C) = (index << 31) | (u32)amount;
        }
        if (changed != 0) {
            if (*arg6 != D_800894E0[index][0]) {
                if (*(u16 *)(arg0 + 0x24) != 0) {
                    func_100111C8(*(u16 *)(arg0 + 0x24));
                }
                *(u16 *)(arg0 + 0x24) = 0;
                *(s32 *)(arg0 + 0x10) &= ~0x80;
                *arg6 = D_800894E0[index][0];
            }
            flags = *(s32 *)(arg0 + 0x10);
        } else if (*arg6 == D_800894E0[index][0]) {
            if (*(u16 *)(arg0 + 0x24) != 0) {
                func_100111C8(*(u16 *)(arg0 + 0x24));
            }
            *(u16 *)(arg0 + 0x24) = 0;
            *arg6 = D_800894E0[index][1];
            func_10010F30(D_800894E0[index][1], 0x4E20, 0x40, 0, 0);
            *(s32 *)(arg0 + 0x10) &= ~0x80;
            flags = *(s32 *)(arg0 + 0x10);
        } else {
            flags = *(s32 *)(arg0 + 0x10);
            if (flags & 0x80) {
                func_151CC290((s32)state);
                func_10010F30(D_800894E0[index][2], 0x4E20, 0x40, 0, 0);
                flags = *(s32 *)(arg0 + 0x10);
            }
        }
    } else {
        return 1;
    }
    *(s32 *)(arg0 + 0x10) = flags & ~0x80;
    return 0;
}
void func_100111C8(u16);

s32 func_151277B0(CameraCameraSoundRecord *arg0, s32 arg1, s32 arg2, s32 arg3,
                   s32 arg4, s32 arg5, u16 *arg6) {
    u32 previous;
    struct108 *owner;
    u32 timer;
    u32 current;
    s32 changed;
    union { f32 value; u32 bits; } product;

    owner = arg0->unk_18;
    changed = 0;
    previous = arg0->unk_1C & 0xFFFFFF;
    timer = arg0->unk_1C >> 24;
    product.value = owner->unk3D4->viewYawTarget * owner->unk3D4->viewPitchTarget;
    current = product.bits & 0xFFFFFF;
    if (*arg6 == 0x622) {
        *arg6 = 0;
    }
    arg0->unk_2 = owner->actor->x_position;
    arg0->unk_4 = owner->actor->y_position;
    arg0->unk_6 = owner->actor->z_position;
    if (owner->unk3D4->firstPersonView == 2) {
        if (previous != current) {
            if (timer < 10U) {
                // RULE-EXCEPTION: interchangeable, abs of an unsigned difference (IDO drops the always-false
                // < 0 test) keeps it in v0 for subu v0,t0,t2 at 0x15127880; the bare difference scores 280
                // and an ABS macro or other folded ternary wrappers also score 0
                if ((previous - current < 0 ? -(previous - current) : previous - current) > 100) {
                    timer += D_800BE9E4;
                }
            } else {
                changed = 1;
            }
        } else {
            timer = 0;
        }
        arg0->unk_1C = (timer << 24) | current;
        if (changed != 0) {
            if (*arg6 != 0x61C) {
                if (arg0->unk_24 != 0) {
                    func_100111C8(arg0->unk_24);
                }
                arg0->unk_24 = 0;
                arg0->unk_10 &= ~0x80;
                *arg6 = 0x61C;
            }
        } else if (*arg6 == 0x61C) {
            if (arg0->unk_24 != 0) {
                func_100111C8(arg0->unk_24);
            }
            arg0->unk_24 = 0;
            *arg6 = 0x61D;
            arg0->unk_10 &= ~0x80;
        }
    } else {
        return 1;
    }
    if (arg0->unk_24 == 0 && *arg6 == 0) {
        arg0->unk_10 &= ~0x80;
    }
    return 0;
}
void func_15048758(f32 *);
void func_15049688(void *, f32, void *, f32, f32, f32);
void func_150627D4(void *);

s32 func_151279A0(struct127 *arg0, OSContPad *arg1) {
    struct126 *target;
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
    scale = (f32)D_800BE9E4 * 0.016666668f;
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
        func_150627D4(arg0);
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
        point.x = func_15047D60(angle) * 100.0f + origin.x;
        point.z = func_15047C00(angle) * 100.0f + origin.z;
        origin.y += arg0->y_position - arg0->old_y_position;
        if (!(buttons & 0x10) || mode == 0) {
            target->firstPersonView = 0;
            func_150627D4(arg0);
            return 0;
        }
        target->viewYawTarget -= (f32)arg1->stick_x * 0.025f;
        target->viewPitchTarget += (f32)arg1->stick_y * 0.025f;
        func_15048758(&target->viewYawTarget);
        if (mode == 0x1F || mode == 0x29) {
            target->viewPitchTarget = target->viewPitchTarget < -20.0f ? -20.0f : target->viewPitchTarget > 80.0f ? 80.0f : target->viewPitchTarget;
        } else {
            target->viewPitchTarget = target->viewPitchTarget < -80.0f ? -80.0f : target->viewPitchTarget > 80.0f ? 80.0f : target->viewPitchTarget;
        }
        func_15049688(&target->viewYaw, target->viewYawTarget, &target->viewYawSpeed, 6.0f, 8.0f, scale);
        func_15049688(&target->viewPitch, target->viewPitchTarget, &target->viewPitchSpeed, 6.0f, 8.0f, scale);
        // RULE-EXCEPTION: in-place update, direction.x holds 1.0f and is then rotated in place (0x15127D80 swc1 $ft3,0x48($sp); 0x15127D94 lwc1 $ft5,0x48($sp); 0x15127DC8 swc1 $fv1,0x48($sp)); the 1.0f literal form scores 2029
        direction.x = 1.0f;
        horizontal = func_15047C00(target->viewPitch * -0.017453292f) * direction.x;
        direction.y = func_15047D60(target->viewPitch * -0.017453292f) * direction.x;
        direction.x = horizontal;
        horizontal = func_15047C00(target->viewYaw * -0.017453292f) * direction.x;
        direction.z = func_15047D60(target->viewYaw * -0.017453292f) * direction.x;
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

void func_150627D4(void *);
void func_1510B32C(s32, f32, f32, f32);
void func_151C9ED4(void *);

void func_15127EB8(struct108 *arg0)
{
  struct127 *v0;
  struct127 *v1;
  u8 index;
  func_151239CC(arg0, 1);
  arg0->unk3D4->firstPersonView = 0;
  func_151C9ED4(arg0);
  arg0->fovOffsetX = 0.0f;
  arg0->fovOffsetY = 0.0f;
  arg0->targetFovOffsetX = 0.0f;
  arg0->targetFovOffsetY = 0.0f;
  func_1510B32C(arg0->viewIndex, 0.0f, 0.0f, 1.0f);
  D_800BE628[arg0->viewIndex].field84 = 1.0f;
  func_150627D4(arg0->actor);
  D_800DBFF4[arg0->viewIndex] = 2;
  v1 = arg0->actor;
  index = v1->parentIndexPlusOne;
  if (index)
  {
    v0 = &D_800CC2D0[index - 1];
  }
  else
  {
    v0 = v1;
  }
  v0->forcedHiddenViews &= ~(1 << arg0->viewIndex);
  v0->hiddenViews &= ~(1 << arg0->viewIndex);
  arg0->snapUpdates = 1;
}
extern void func_1512A390(void);

void func_15127FEC(struct108 *arg0, s32 arg1, f32 arg2) {
    arg0->blend.stage = 1;
    arg0->blend.startLookAt.x = arg0->focus.x;
    arg0->blend.startLookAt.y = arg0->focus.y;
    arg0->blend.startLookAt.z = arg0->focus.z;
    func_1512A390();
}
f32 func_15048720(f32, f32, f32);
void func_15124C38(void *, f32 *);
void func_15125594(void *);
void func_151287E0(void *, void *, void *);

s32 func_15128030(struct108 *arg0) {
    CameraBlend *state;
    s32 done;
    f32 dx;
    f32 dz;

    state = &arg0->blend;
    if (arg0->snapUpdates) {
        // RULE-EXCEPTION: arg0-based reset beside state, the reference stores these through $s0 (0x15128060 sh $zero,0x834($s0); 0x15128064 sh $zero,0x7F4($s0)); state-> stores score 820
        arg0->blend.endYaw = D_800A35A0;
        arg0->blend.duration = 0;
        arg0->blend.stage = 0;
        return 0;
    }
    switch (state->stage) {
    case 0:
        return 0;
    case 1:
        dx = arg0->position.x - arg0->actor->x_position;
        dz = arg0->position.z - arg0->actor->z_position;
        state->startDistance = sqrtf(dx * dx + dz * dz);
        arg0->yawOffset = 0.0f;
        arg0->yawOffsetVelocity = 0.0f;
        arg0->pitchOffset = 0.0f;
        arg0->pitchOffsetVelocity = 0.0f;
        arg0->blendStartHeight = arg0->position.y - arg0->unk35C;
        func_15125594(arg0);
        state->startYaw = arg0->yaw;
        func_151287E0(arg0, &state->endYawOffset, &state->endPitchOffset);
        arg0->blendTicksLeft = state->duration;
        state->fraction = 0.0f;
        state->stage = 2;
    case 2: {
        f32 angle;

        done = arg0->blendTicksLeft == 0;
        if (arg0->snapUpdates) {
            done = 1;
            state->fraction = 1.0f;
            arg0->blendTicksLeft = 0;
        } else {
            state->fraction = 1.0f - (f32)arg0->blendTicksLeft / state->duration;
        }
        func_15123568(arg0);
        state->endDistance = arg0->targetDistance;
        arg0->blendEndHeight = arg0->targetHeight;
        state->endLookAt.x = arg0->actor->x_position;
        func_15124C38(arg0, &state->endLookAt.y);
        state->endLookAt.z = arg0->actor->z_position;
        angle = state->endYaw;
        while (angle < 0.0f) {
            angle += 360.0f;
        }
        arg0->focus.x = arg0->actor->x_position;
        arg0->focus.y = arg0->actor->y_position;
        arg0->focus.z = arg0->actor->z_position;
        arg0->relativeYaw = angle;
        while (arg0->relativeYaw < -360.0f) {
            arg0->relativeYaw += 360.0f;
        }
        arg0->lookAt.x = state->startLookAt.x + (state->endLookAt.x - state->startLookAt.x) * state->fraction;
        arg0->lookAt.y = state->startLookAt.y + (state->endLookAt.y - state->startLookAt.y) * state->fraction;
        arg0->lookAt.z = state->startLookAt.z + (state->endLookAt.z - state->startLookAt.z) * state->fraction;
        if (arg0->movementMode != 0x40) {
            arg0->yaw = func_15048720(state->fraction, state->startYaw, state->endYaw);
            arg0->yawRadians = arg0->yaw * D_800A35A4;
        }
        D_800DC000 = state->startDistance + (state->endDistance - state->startDistance) * state->fraction;
        D_800DC004 = arg0->blendStartHeight + (arg0->blendEndHeight - arg0->blendStartHeight) * state->fraction;
        arg0->yawOffset = func_15048720(state->fraction, 0.0f, state->endYawOffset);
        arg0->pitchOffset = func_15048720(state->fraction, 0.0f, state->endPitchOffset);
        if (done) {
            arg0->blend.endYaw = D_800A35A8;
            arg0->blend.duration = 0;
            arg0->blend.stage = 0;
            arg0->unk84 |= 8;
            break;
        }
        arg0->blendTicksLeft -= D_800BE9E4;
        if (arg0->blendTicksLeft < 0) {
            arg0->blendTicksLeft = 0;
        }
        return 1;
    }
    }
    // RULE-EXCEPTION: falling off the end, the reference leaves $v0 unset on the finished blend and for other states (0x15128374 b .L151283A0; 0x15128090 b .L151283A4); return 0 scores 675
}
void func_15120158();
void func_15122170();
void func_15122440();
void func_15129934();
void func_1512DEA4();

void func_151283B8(struct108 *arg0) {
    switch (arg0->movementMode) {
        case 0x80:
            func_15122440(arg0);
            return;
        case 0x40:
            func_15129934(arg0);
            return;
        case 1:
            func_15122980(arg0);
            return;
        case 8:
            func_15121C80((struct Game14F130Camera *)arg0, 0.0f);
            return;
        case 2:
            func_151220D0(arg0);
            return;
        case 0x400:
            func_15122170(arg0);
            return;
        case 0x800:
            func_15122980(arg0);
            return;
        case 0x100:
            func_15120158(arg0);
            return;
        case 0x800000:
            func_1512DEA4(arg0);
            break;
        case 0x2000:
            return;
    }
}

void func_151284C4(struct108 *arg0) {
    u8 temp_v1;
    struct127 *target;

    func_1512C490(arg0);
    target = arg0->actor;
    temp_v1 = arg0->snapUpdates;
    arg0->previousActorPosition.x = target->x_position;
    arg0->previousActorPosition.y = target->y_position;
    arg0->previousActorPosition.z = target->z_position;
    if (temp_v1 != 0) {
        arg0->snapUpdates = temp_v1 - 1;
    }
    if ((arg0->unk84 & 8) && (arg0->blockedTicksLeft <= 0)) {
        arg0->blockedTicksLeft = 0x3C;
        func_15128774(arg0, arg0->actor);
    }
}
s32 func_151253CC(u8 *);
s32 func_15128030(struct108 *);
void func_1512A360(void *);
void func_151256BC(u8 *);
void func_151236D0(u8 *);
void func_1512E4B0(u8 *);
void func_151219D0(u8 *);
void func_1512D380(s32);
s32 func_15126378(struct108 *);

s32 func_15128540(u8 *arg0) {
    s32 temp_v0;

    if (func_151253CC(arg0) != 0) {
        return 1;
    }
    if (func_15128030((struct108 *)arg0) != 0) {
        return 0;
    }
    temp_v0 = *(s32 *)(arg0 + 0x2C);
    if (temp_v0 & 0x80000) {
        func_1512A360(arg0);
        *(Vec3i *)(arg0 + 0x2BC) =
            *(Vec3i *)(arg0 + 0x2A4);
        func_151256BC(arg0);
        func_151236D0(arg0);
        func_151284C4((struct108 *)arg0);
        return 1;
    }
    if (temp_v0 & 0x100000) {
        func_1512E4B0(arg0);
        func_151236D0(arg0);
        func_151284C4((struct108 *)arg0);
        return 1;
    }
    if (temp_v0 & 0x200000) {
        func_151219D0(arg0);
        func_151236D0(arg0);
        func_151284C4((struct108 *)arg0);
        return 1;
    }
    if (temp_v0 & 0x400000) {
        func_1512D380((s32)arg0);
        func_151236D0(arg0);
        func_151284C4((struct108 *)arg0);
        return 1;
    }
    if (func_15126378((struct108 *)arg0) != 0) {
        func_151284C4((struct108 *)arg0);
        return 1;
    }
    return 0;
}
void func_15128680(s32 arg0) {

}
void func_1512868C(struct108 *arg0) {
    s32 var_v1;
    s32 temp_v0;
    struct127 *temp_v1;

    for (var_v1 = 0; var_v1 < 0x15; var_v1++) {
        arg0->savedSlotUsed[var_v1] = 0;
    }
    arg0->movementMode = 1;
    arg0->unkDC = 0;
    arg0->angleOffsetPreset = 1;
    arg0->unk84 = 0xE;
    arg0->distancePreset = 3;
    func_15124B18(arg0);
    temp_v0 = arg0->viewIndex;
    temp_v1 = &D_800CC2D0[temp_v0];
    arg0->actor = temp_v1;
    arg0->unk3CC = (s16) temp_v0;
    arg0->controllerIndex = (s16) temp_v0;
    arg0->unk3D4 = temp_v1->extension;
    arg0->targetVerticalOffset = 0.0f;
    arg0->targetSideOffset = 0.0f;
    arg0->verticalOffset = 0.0f;
    arg0->sideOffset = 0.0f;
    arg0->targetFocusFollowFraction = 1.0f;
    arg0->unk3D4->unk198 = 0;
    arg0->unk73C = 0;
}

void func_15128774(struct108 *arg0, struct127 *arg1) {
    struct108 *camera = arg0;
    struct127 *object = arg1;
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
    camera->unk3D4->unk_18C = D_800A35AC;
    camera->snapUpdates = 1;
}
