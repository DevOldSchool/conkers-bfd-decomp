#include "types.h"
#include "game_path.h"

/*
 * Reviewed source unit: src/game/game_7FC10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 */

extern f32 D_80099348;
extern f32 D_8009934C;
extern s16 D_800CC264;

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

typedef struct Game7FC10Actor {
    u8 unk_00[0x4];
    u8 kind;
    u8 unk_05[0x13];
    f32 y;
    u8 unk_1C[0x4];
    f32 velocityY;
    f32 gravity;
    u8 unk_28[0x14];
    f32 speed;
    f32 unk_40;
    u8 unk_44[0x21];
    u8 unk_65;
    u8 unk_66[0x10];
    u16 unk_76;
    u8 unk_78[0x2];
    u16 unk_7A;
    u8 unk_7C[0x4];
    u8 unk_80;
    u8 unk_81[0x37];
    f32 unk_B8;
    u8 unk_BC[0x3C];
    s32 unk_F8;
    u8 unk_FC[0x8];
    u8 unk_104;
    u8 unk_105[0x1F];
    u8 unk_124;
    u8 unk_125[0x2];
    u8 unk_127;
    u8 unk_128[0x17];
    u8 unk_13F;
    u8 unk_140[0x10];
    f32 unk_150;
    u8 unk_154[0x76];
    u8 health;
    u8 unk_1CB[0x9];
    void *unk_1D4;
    u8 unk_1D8[0x46];
    u8 unk_21E;
    u8 unk_21F[0x3];
    u8 unk_222;
    u8 unk_223;
    s16 unk_224;
    u8 unk_226;
    u8 unk_227[0x4];
    s8 unk_22B;
    u16 unk_22C;
    u8 unk_22E[0x23];
    u8 unk_251;
    u8 unk_252[0x92];
    s32 unk_2E4;
    u8 unk_2E8[0x34];
    Game7FC10Rider *rider;
    u8 unk_320[0xC];
} Game7FC10Actor;

void func_1502178C(void *, s32, s32);
void func_1504CA60(u8 *);
s32 func_150535F4(u8 *);
void func_15056B08(u8 *);
void func_150585F0(u8 *, f32);
void func_15058EA4(void *, f32, f32, f32, f32, f32, f32);
void func_15059140(u8 *);
s32 func_1505A630(f32, f32, s32);
void func_150D7790(u8 *, s32);

extern s8 D_8008FD90;
extern f32 D_80099350;
extern f32 D_80099354;
extern f32 D_80099358;
extern f32 D_8009935C;
extern f32 D_80099360;
extern f32 D_80099364;
extern u8 D_800BE616;
extern f32 D_800BE9A4;
extern s32 D_800BE9E4;
extern u8 D_800C3E78;
extern Game7FC10Actor D_800CC2D0[];

void func_150528C8(Game7FC10Actor *actor) {
    f32 targetY;
    f32 scale;
    u32 count;
    s16 angle;
    f32 limit;
    s32 flag;
    s32 mode;

    scale = actor->unk_22B;
    angle = actor->unk_76;
    limit = D_800D2104[actor->unk_13F]->y;
    mode = 0;
    flag = 1;
    if (actor->kind == 0x4F && actor->unk_65 && actor->unk_1D4) {
        actor->y = D_800CC2D0[actor->unk_65].y + D_800CC2D0[actor->unk_65 - 1].unk_150 * 284.0f;
    }
    actor->unk_F8 |= 0x10000;
    actor->unk_80 = 10;
    if (actor->kind == 0xA) {
        targetY = D_800CC2D0[actor->unk_222].y + 80.0f;
    } else {
        targetY = D_800D2104[actor->unk_13F][actor->unk_21E + 1].y;
    }
    if (actor->unk_224 != 0) {
        targetY = actor->unk_224;
    }
    if (actor->unk_223 == 0xE || actor->unk_223 == 3) {
        targetY = D_800CC2D0[actor->unk_222].y - 40.0f;
    }
    if (actor->kind == 0x4F || actor->kind == 0x83) {
        if (actor->unk_251 == 1) {
            flag = 0;
            actor->unk_B8 = (u32)func_1505A630(actor->speed, actor->velocityY, 0) * -0.005493164f;
        } else {
            mode = 1;
            if (D_800CC2D0[actor->unk_124 - 1].unk_127 == 0xFF) {
                actor->unk_B8 *= D_80099350;
            }
        }
    }
    if (actor->kind == 8) {
        targetY = D_800CC2D0[actor->unk_222].y - 40.0f;
        if (actor->unk_224 != 0) {
            targetY = actor->unk_224;
        }
        if (limit < actor->y && actor->velocityY > 0.0f) {
            actor->velocityY *= D_80099354;
        }
        if (actor->unk_223 != 3) {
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
        delta = targetY - actor->y;
        if (delta < tolerance && -tolerance < delta) {
            actor->y += delta * D_80099358;
            mode = 2;
            actor->velocityY = 0.0f;
            actor->gravity = 0.0f;
        }
    }
    count = actor->unk_226;
    if (count == 0xFF) {
        f32 speed;

        if (actor->rider != NULL) {
            if (D_800BE9E4 < actor->rider->unk_12C) {
                actor->rider->unk_12C -= D_800BE9E4;
                if (actor->health > 0) {
                    actor->speed = 254.0f;
                }
            } else {
                actor->rider->unk_12C = 0;
            }
            if ((actor->rider->unk_8C & 0x2000) && actor->health != 0) {
                func_150D7790((u8 *)actor, actor->rider->unk_75 & 0x7F);
            }
        }
        func_1504CA60((u8 *)actor);
        speed = -actor->velocityY;
        if (speed > 30.0f) {
            speed = 30.0f;
        }
        actor->unk_B8 += (speed - actor->unk_B8) * D_8009935C;
    } else {
        if (mode != 2 && count != 0) {
            f32 width;

            width = count * D_80099360;
            func_15058EA4(actor, targetY, width, targetY, -width, scale, -scale);
        }
        if (flag != 0 && actor->kind != 0x49 && !(actor->unk_22C & 8)) {
            actor->unk_B8 += (actor->velocityY * -2.5f - actor->unk_B8) * D_80099364;
        }
    }
    if (actor->unk_104 != 0) {
        func_150585F0((u8 *)actor, 0.05f);
    } else {
        func_15056B08((u8 *)actor);
    }
    actor->unk_40 = (s16)(actor->unk_7A + 0x4000) * 0.005493164f;
    func_15059140((u8 *)actor);
    if (flag != 0) {
        func_15052760(actor, angle);
    }
    if (actor->kind == 0x9E) {
        actor->unk_2E4 = 0;
    }
    if ((D_800BE616 != 0 && D_800C3E78 < D_8008FD90) || func_150535F4((u8 *)actor) == 0) {
        func_1502178C(actor, 0, -1);
    }
}
