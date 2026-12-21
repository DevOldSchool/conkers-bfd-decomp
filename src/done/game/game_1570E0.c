#include "types.h"
#include "game_vec.h"

/*
 * Reviewed source unit: src/game/game_1570E0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct { u16 buttons; s8 x, y; } Game1570E0Input;
typedef struct {
    u8 pad00[0x23D]; u8 index;
    u8 pad23E[0x66]; Vec3f target;
    u8 pad2B0[0xC]; Vec3f look;
    u8 pad2C8[0x30]; f32 x, y, z;
    u8 pad304[0x40]; f32 value344;
    u8 pad348[0x18]; f32 ground;
    u8 pad364[6]; u16 pressed;
    Game1570E0Input *input;
    u8 pad370[0xC]; f32 yaw, yawCopy;
    u8 pad384[4]; f32 pitch;
    u8 pad38C[4]; f32 value390, savedYaw, pitchRadians, yawRadians, yawRadiansCopy;
    u8 pad3A4[0x248]; f32 roll; s32 flags;
    u8 pad5F4[0x4C]; s32 result640, result644, result648;
} Game1570E0Camera;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

f32 func_15047C00(f32);
f32 func_15047D60(f32);
void func_1510E7A4(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);

extern f32 D_80089560[];
extern f32 D_80089570[];
extern f32 D_80089580[];
extern s32 D_800BEA08;

void func_15129C30(Game1570E0Camera *arg0) {
    f32 sinYaw;
    f32 height;
    f32 cosYaw;
    f32 forward;
    f32 strafe;
    f32 stickX;
    f32 stickY;
    f32 turn;
    f32 speed;
    f32 ground;
    u16 buttons;
    u8 index;
    f32 temp;

    strafe = 0.0f;
    index = arg0->index;
    buttons = arg0->input->buttons;
    if (arg0->pressed & 0x400) {
        if (arg0->flags & 0x80000000) {
            arg0->flags &= ~0x80000000;
        } else {
            arg0->flags |= 0x80000000;
        }
    }
    if (!(arg0->flags & 0x80000000)) {
        if (arg0->input->x < -4 || arg0->input->x > 4) {
            stickX = arg0->input->x;
        } else {
            stickX = 0.0f;
        }
        if (arg0->input->y < -4 || arg0->input->y > 4) {
            stickY = arg0->input->y;
        } else {
            stickY = 0.0f;
        }
        turn = stickX / 80.0f;
        if (turn > 0.0f) {
            arg0->yaw -= turn * turn * D_800BEA08;
        } else {
            arg0->yaw += turn * turn * D_800BEA08;
        }
        arg0->yawRadians = arg0->yaw * 0.017453292f;
        speed = stickY / 80.0f * 7.0f;
        if (speed > 0.0f) {
            forward = speed * speed * D_800BEA08;
        } else {
            forward = -speed * speed * D_800BEA08;
        }
        if (buttons & 4) {
            D_80089560[index] += 0.2f;
            arg0->y -= D_80089560[index] * D_800BEA08;
        } else if (buttons & 8) {
            D_80089560[index] += 0.2f;
            arg0->y += D_80089560[index] * D_800BEA08;
        } else {
            D_80089560[index] = 0.0f;
        }
        if (buttons & 0x8000) {
            D_80089580[index] += 0.0125f;
            arg0->pitch -= D_80089580[index] * D_800BEA08;
        } else if (buttons & 0x4000) {
            D_80089580[index] += 0.0125f;
            arg0->pitch += D_80089580[index] * D_800BEA08;
        } else {
            D_80089580[index] = 0.0f;
        }
        if (arg0->pitch < -89.5f) {
            arg0->pitch = -89.5f;
        } else {
            // RULE-EXCEPTION: variable reuse, temp holds both clamp results and the planar
            // length: the ROM keeps all three in f16 with the single home sp+0x60 in frame
            // 0x90; a separate clamp local gives frame 0x98 (288), no local 3745.
            temp = (arg0->pitch > 89.5f) ? 89.5f : arg0->pitch;
            arg0->pitch = temp;
        }
        arg0->pitchRadians = arg0->pitch * 0.017453292f;
        if (buttons & 0x2000) {
            if ((buttons & 2) && (buttons & 0x2000)) {
                D_80089570[index] += 0.2f;
                arg0->roll -= D_80089570[index] * 0.1f;
            } else if ((buttons & 1) && (buttons & 0x2000)) {
                D_80089570[index] += 0.2f;
                arg0->roll += D_80089570[index] * 0.1f;
            } else {
                D_80089570[index] = 0.0f;
            }
        } else if (buttons & 2) {
            D_80089570[index] += 0.4f;
            strafe -= D_80089570[index];
        } else if (buttons & 1) {
            D_80089570[index] += 0.4f;
            strafe += D_80089570[index];
        } else {
            D_80089570[index] = 0.0f;
        }
        D_80089570[index] = (D_80089570[index] > 100.0f) ? 100.0f : D_80089570[index];
        D_80089580[index] = (D_80089580[index] > 8.0f) ? 8.0f : D_80089580[index];
        D_80089560[index] = (D_80089560[index] > 40.0f) ? 40.0f : D_80089560[index];
        if (arg0->roll < -45.0f) {
            arg0->roll = -45.0f;
        } else {
            temp = (arg0->roll > 45.0f) ? 45.0f : arg0->roll;
            arg0->roll = temp;
        }
        sinYaw = -func_15047D60(arg0->yawRadians);
        cosYaw = -func_15047C00(arg0->yawRadians);
        arg0->x += sinYaw * forward;
        arg0->z += cosYaw * forward;
        arg0->x += -cosYaw * strafe;
        arg0->z += sinYaw * strafe;
        arg0->value344 = 0.0f;
        sinYaw *= 600.0f;
        cosYaw *= 600.0f;
        temp = sqrtf(sinYaw * sinYaw + cosYaw * cosYaw);
        height = func_15047D60(arg0->pitchRadians) * temp;
        sinYaw = func_15047C00(arg0->pitchRadians) * sinYaw;
        cosYaw = func_15047C00(arg0->pitchRadians) * cosYaw;
        arg0->target.x = arg0->x + sinYaw;
        arg0->target.y = arg0->y + height;
        arg0->target.z = arg0->z + cosYaw;
        arg0->look.x = arg0->x + sinYaw;
        arg0->look.y = arg0->y + height;
        arg0->look.z = arg0->z + cosYaw;
        arg0->value390 = 0.0f;
        arg0->target = arg0->look;
    } else {
        arg0->savedYaw = arg0->yaw;
    }
    arg0->yawCopy = arg0->yaw;
    arg0->yawRadiansCopy = arg0->yawRadians = arg0->yaw * 0.017453292f;
    func_1510E7A4((s32)&arg0->result644, (s32)&arg0->result648, &ground, (s32)&arg0->ground,
                  (s32)&arg0->result640, 0, arg0->x, arg0->y, arg0->z, arg0->y, 0, 0, -10000.0f, arg0->y);
}

void func_151E6C1C(u8 arg0, void *arg1);

void func_1512A360(void *arg0) {
    func_151E6C1C(*(u8 *)((u8 *)arg0 + 0x23D), arg0);
}

/*
 * This unit's complete .data section, 0x80089560-0x80089590.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
f32 D_80089560[] = { 0.0f, 0.0f, 0.0f, 0.0f };
f32 D_80089570[] = { 0.0f, 0.0f, 0.0f, 0.0f };
f32 D_80089580[] = { 0.0f, 0.0f, 0.0f, 0.0f };
