#include "types.h"
#include "game_vec.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/camera_free_and_menu.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct { u16 buttons; s8 x, y; } FreeCameraInput;
typedef struct FreeCameraState {
    u8 unk_0[0x23D]; u8 viewIndex;
    u8 unk_23E[0x66]; Vec3f focus;
    u8 unk_2B0[0xC]; Vec3f lookAt;
    u8 unk_2C8[0x30]; f32 x, y, z;
    u8 unk_304[0x40]; f32 height;
    u8 unk_348[0x18]; f32 waterY;
    u8 unk_364[6]; u16 pressedButtons;
    FreeCameraInput *controller;
    u8 unk_370[0xC]; f32 yaw, viewYaw;
    u8 unk_384[4]; f32 pitch;
    u8 unk_38C[4]; f32 relativeYaw, savedYaw, pitchRadians, yawRadians, viewYawRadians;
    u8 unk_3A4[0x248]; f32 roll; s32 specialFlags;
    u8 unk_5F4[0x4C]; s32 attributes, floorTriangle, floorVertices;
} FreeCameraState;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

f32 cosf(f32);
f32 sinf(f32);
void collision_query_ground_in_range(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);

void camera_update_free_movement(FreeCameraState *view) {
    f32 sinYaw;
    f32 verticalOffset;
    f32 cosYaw;
    f32 forward;
    f32 strafe;
    f32 stickX;
    f32 stickY;
    f32 turn;
    f32 speed;
    f32 groundY;
    u16 buttons;
    u8 viewIndex;
    f32 temp;

    strafe = 0.0f;
    viewIndex = view->viewIndex;
    buttons = view->controller->buttons;
    if (view->pressedButtons & 0x400) {
        if (view->specialFlags & 0x80000000) {
            view->specialFlags &= ~0x80000000;
        } else {
            view->specialFlags |= 0x80000000;
        }
    }
    if (!(view->specialFlags & 0x80000000)) {
        if (view->controller->x < -4 || view->controller->x > 4) {
            stickX = view->controller->x;
        } else {
            stickX = 0.0f;
        }
        if (view->controller->y < -4 || view->controller->y > 4) {
            stickY = view->controller->y;
        } else {
            stickY = 0.0f;
        }
        turn = stickX / 80.0f;
        if (turn > 0.0f) {
            view->yaw -= turn * turn * gFrameTicksUnscaled;
        } else {
            view->yaw += turn * turn * gFrameTicksUnscaled;
        }
        view->yawRadians = view->yaw * 0.017453292f;
        speed = stickY / 80.0f * 7.0f;
        if (speed > 0.0f) {
            forward = speed * speed * gFrameTicksUnscaled;
        } else {
            forward = -speed * speed * gFrameTicksUnscaled;
        }
        if (buttons & 4) {
            gFreeCameraVerticalSpeed[viewIndex] += 0.2f;
            view->y -= gFreeCameraVerticalSpeed[viewIndex] * gFrameTicksUnscaled;
        } else if (buttons & 8) {
            gFreeCameraVerticalSpeed[viewIndex] += 0.2f;
            view->y += gFreeCameraVerticalSpeed[viewIndex] * gFrameTicksUnscaled;
        } else {
            gFreeCameraVerticalSpeed[viewIndex] = 0.0f;
        }
        if (buttons & 0x8000) {
            gFreeCameraPitchSpeed[viewIndex] += 0.0125f;
            view->pitch -= gFreeCameraPitchSpeed[viewIndex] * gFrameTicksUnscaled;
        } else if (buttons & 0x4000) {
            gFreeCameraPitchSpeed[viewIndex] += 0.0125f;
            view->pitch += gFreeCameraPitchSpeed[viewIndex] * gFrameTicksUnscaled;
        } else {
            gFreeCameraPitchSpeed[viewIndex] = 0.0f;
        }
        if (view->pitch < -89.5f) {
            view->pitch = -89.5f;
        } else {
            // RULE-EXCEPTION: variable reuse, temp holds both clamp results and the planar
            // length: the ROM keeps all three in f16 with the single home sp+0x60 in frame
            // 0x90; a separate clamp local gives frame 0x98 (288), no local 3745.
            temp = (view->pitch > 89.5f) ? 89.5f : view->pitch;
            view->pitch = temp;
        }
        view->pitchRadians = view->pitch * 0.017453292f;
        if (buttons & 0x2000) {
            if ((buttons & 2) && (buttons & 0x2000)) {
                gFreeCameraStrafeRollSpeed[viewIndex] += 0.2f;
                view->roll -= gFreeCameraStrafeRollSpeed[viewIndex] * 0.1f;
            } else if ((buttons & 1) && (buttons & 0x2000)) {
                gFreeCameraStrafeRollSpeed[viewIndex] += 0.2f;
                view->roll += gFreeCameraStrafeRollSpeed[viewIndex] * 0.1f;
            } else {
                gFreeCameraStrafeRollSpeed[viewIndex] = 0.0f;
            }
        } else if (buttons & 2) {
            gFreeCameraStrafeRollSpeed[viewIndex] += 0.4f;
            strafe -= gFreeCameraStrafeRollSpeed[viewIndex];
        } else if (buttons & 1) {
            gFreeCameraStrafeRollSpeed[viewIndex] += 0.4f;
            strafe += gFreeCameraStrafeRollSpeed[viewIndex];
        } else {
            gFreeCameraStrafeRollSpeed[viewIndex] = 0.0f;
        }
        gFreeCameraStrafeRollSpeed[viewIndex] =
            (gFreeCameraStrafeRollSpeed[viewIndex] > 100.0f) ? 100.0f : gFreeCameraStrafeRollSpeed[viewIndex];
        gFreeCameraPitchSpeed[viewIndex] =
            (gFreeCameraPitchSpeed[viewIndex] > 8.0f) ? 8.0f : gFreeCameraPitchSpeed[viewIndex];
        gFreeCameraVerticalSpeed[viewIndex] =
            (gFreeCameraVerticalSpeed[viewIndex] > 40.0f) ? 40.0f : gFreeCameraVerticalSpeed[viewIndex];
        if (view->roll < -45.0f) {
            view->roll = -45.0f;
        } else {
            temp = (view->roll > 45.0f) ? 45.0f : view->roll;
            view->roll = temp;
        }
        sinYaw = -sinf(view->yawRadians);
        cosYaw = -cosf(view->yawRadians);
        view->x += sinYaw * forward;
        view->z += cosYaw * forward;
        view->x += -cosYaw * strafe;
        view->z += sinYaw * strafe;
        view->height = 0.0f;
        sinYaw *= 600.0f;
        cosYaw *= 600.0f;
        temp = sqrtf(sinYaw * sinYaw + cosYaw * cosYaw);
        verticalOffset = sinf(view->pitchRadians) * temp;
        sinYaw = cosf(view->pitchRadians) * sinYaw;
        cosYaw = cosf(view->pitchRadians) * cosYaw;
        view->focus.x = view->x + sinYaw;
        view->focus.y = view->y + verticalOffset;
        view->focus.z = view->z + cosYaw;
        view->lookAt.x = view->x + sinYaw;
        view->lookAt.y = view->y + verticalOffset;
        view->lookAt.z = view->z + cosYaw;
        view->relativeYaw = 0.0f;
        view->focus = view->lookAt;
    } else {
        view->savedYaw = view->yaw;
    }
    view->viewYaw = view->yaw;
    view->viewYawRadians = view->yawRadians = view->yaw * 0.017453292f;
    collision_query_ground_in_range((s32)&view->floorTriangle, (s32)&view->floorVertices, &groundY, (s32)&view->waterY,
                  (s32)&view->attributes, 0, view->x, view->y, view->z, view->y, 0, 0, -10000.0f, view->y);
}

void menu_update_camera(s32);

void camera_update_menu_view(Camera *arg0) {
    menu_update_camera(arg0->viewIndex);
}

/*
 * This unit's complete .data section, 0x80089560-0x80089590.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
f32 gFreeCameraVerticalSpeed[] = { 0.0f, 0.0f, 0.0f, 0.0f };
f32 gFreeCameraStrafeRollSpeed[] = { 0.0f, 0.0f, 0.0f, 0.0f };
f32 gFreeCameraPitchSpeed[] = { 0.0f, 0.0f, 0.0f, 0.0f };
