#include "types.h"
#include "game_path.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_7FC10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 */

void func_15052760(void *arg0, s16 arg1) {
    f32 temp_fv1;
    f32 var_fv0;
    s8 direction;
    s32 var_a1;
    s32 var_v0;
    s32 temp_v1;
    s32 temp_v1_2;

    arg1 = (arg1 & 0xFFFF) - *(u16 *)((u8 *)arg0 + 0x76);
    var_v0 = (arg1 * 0x64) / (s16) D_800CC264;
    temp_v1 = *(u8 *)((u8 *)arg0 + 4);
    if (((temp_v1 == 0x29) || (temp_v1 != 8)) && !(*(u16 *)((u8 *)arg0 + 0x22C) & 8)) {
        var_fv0 = D_80099348;
        var_a1 = 7;
        if (temp_v1 == 0xA) {
            var_a1 = 0x28;
        }
        if (*(u8 *)((u8 *)arg0 + 0x226) == 0xFF) {
            direction = (s8) (var_v0 >> 8);
            if ((*(u8 *)((u8 *)arg0 + 0x87) ^ direction) & 0x80) {
                var_v0 = 0;
            }
            var_fv0 = D_8009934C;
            var_a1 = 4;
            *(u8 *)((u8 *)arg0 + 0x87) = direction;
        }
        temp_v1_2 = *(u8 *)((u8 *)arg0 + 0x1E5);
        if (temp_v1_2 != 0) {
            temp_fv1 = *(f32 *)((u8 *)arg0 + 0xC4);
            *(f32 *)((u8 *)arg0 + 0xC4) = (f32) ((f32) temp_fv1 + ((f32) (var_v0 / (s32) (temp_v1_2 * var_a1)) - temp_fv1) * var_fv0);
        }
    }
}
typedef struct Game7FC10Rider {
    u8 unk_00[0x75];
    u8 unk_75;
    u8 unk_76[0x16];
    u16 unk_8C;
    u8 unk_8E[0x9E];
    u16 unk_12C;
} Game7FC10Rider;

void func_1502178C(void *, s32, s32);
void func_1504CA60(struct127 *);
s32 func_150535F4(u8 *);
void func_15056B08(u8 *);
void func_150585F0(u8 *, f32);
void func_15058EA4(void *, f32, f32, f32, f32, f32, f32);
void func_15059140(u8 *);
u16 func_1505A630(f32, f32, s32);
void func_150D7790(u8 *, s32);

void func_150528C8(struct127 *actor) {
    f32 targetY;
    f32 scale;
    u32 count;
    s16 angle;
    f32 limit;
    s32 flag;
    s32 mode;

    scale = actor->unk22B;
    angle = actor->moveAngle;
    limit = D_800D2104[actor->spawnIndex]->y;
    mode = 0;
    flag = 1;
    if (actor->id == 0x4F && actor->parentIndexPlusOne && actor->jointMatrices) {
        actor->y_position = D_800CC2D0[actor->parentIndexPlusOne].y_position + D_800CC2D0[actor->parentIndexPlusOne - 1].y_scale * 284.0f;
    }
    actor->unkF8 |= 0x10000;
    actor->unk80 = 10;
    if (actor->id == 0xA) {
        targetY = D_800CC2D0[actor->unk222].y_position + 80.0f;
    } else {
        targetY = D_800D2104[actor->spawnIndex][actor->pathPointIndex + 1].y;
    }
    if (actor->unk224 != 0) {
        targetY = actor->unk224;
    }
    if (actor->unk223 == 0xE || actor->unk223 == 3) {
        targetY = D_800CC2D0[actor->unk222].y_position - 40.0f;
    }
    if (actor->id == 0x4F || actor->id == 0x83) {
        if (actor->unk251 == 1) {
            flag = 0;
            actor->pitch = (u32)func_1505A630(actor->xz_velocity, actor->y_velocity, 0) * -0.005493164f;
        } else {
            mode = 1;
            if (D_800CC2D0[actor->unk124 - 1].playerIndex == 0xFF) {
                actor->pitch *= D_80099350;
            }
        }
    }
    if (actor->id == 8) {
        targetY = D_800CC2D0[actor->unk222].y_position - 40.0f;
        if (actor->unk224 != 0) {
            targetY = actor->unk224;
        }
        if (limit < actor->y_position && actor->y_velocity > 0.0f) {
            actor->y_velocity *= D_80099354;
        }
        if (actor->unk223 != 3) {
            mode = 1;
        }
    }
    if (limit < targetY) {
        targetY = limit;
    }
    if (mode != 0) {
        f32 delta;
        f32 tolerance;

        tolerance = scale * D_800BE9A4;
        delta = targetY - actor->y_position;
        if (delta < tolerance && -tolerance < delta) {
            actor->y_position += delta * D_80099358;
            mode = 2;
            actor->y_velocity = 0.0f;
            actor->gravity = 0.0f;
        }
    }
    count = actor->unk226;
    if (count == 0xFF) {
        f32 speed;

        if (actor->extension != NULL) {
            if (D_800BE9E4 < ((Game7FC10Rider *)actor->extension)->unk_12C) {
                ((Game7FC10Rider *)actor->extension)->unk_12C -= D_800BE9E4;
                if (actor->health > 0) {
                    actor->xz_velocity = 254.0f;
                }
            } else {
                ((Game7FC10Rider *)actor->extension)->unk_12C = 0;
            }
            if ((actor->extension->pressedButtons & 0x2000) && actor->health != 0) {
                func_150D7790((u8 *)actor, actor->extension->availableAction & 0x7F);
            }
        }
        func_1504CA60(actor);
        speed = -actor->y_velocity;
        if (speed > 30.0f) {
            speed = 30.0f;
        }
        actor->pitch += (speed - actor->pitch) * D_8009935C;
    } else {
        if (mode != 2 && count != 0) {
            f32 width;

            width = count * D_80099360;
            func_15058EA4(actor, targetY, width, targetY, -width, scale, -scale);
        }
        if (flag != 0 && actor->id != 0x49 && !(actor->unk22C & 8)) {
            actor->pitch += (actor->y_velocity * -2.5f - actor->pitch) * D_80099364;
        }
    }
    if (actor->stunned != 0) {
        func_150585F0((u8 *)actor, 0.05f);
    } else {
        func_15056B08((u8 *)actor);
    }
    actor->yaw = (s16)(actor->facingAngle + 0x4000) * 0.005493164f;
    func_15059140((u8 *)actor);
    if (flag != 0) {
        func_15052760(actor, angle);
    }
    if (actor->id == 0x9E) {
        actor->unk2E4.w = 0;
    }
    if ((D_800BE616 != 0 && D_800C3E78 < D_8008FD90) || func_150535F4((u8 *)actor) == 0) {
        func_1502178C(actor, 0, -1);
    }
}
