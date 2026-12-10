#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_14D110.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15120158
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct {
    u8 pad0[0x40];
    f32 angle;
    u8 pad44[0x36];
    u16 unk_7A;
} Game14D110Target;

typedef struct {
    u8 pad0[0x12];
    s16 unk_12;
    u8 pad14[0x158];
    f32 unk_16C;
} Game14D110Player;

typedef struct {
    u8 pad0[0x20];
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 field2C;
    f32 unk_30;
    f32 angle;
    f32 unk_38;
    f32 unk_3C;
    u8 pad40[4];
    f32 unk_44;
    f32 unk_48;
    u8 field4C;
    u8 unk_4D;
    s8 unk_4E;
    u8 pad4F;
    f32 unk_50;
    f32 unk_54;
    f32 unk_58;
    u8 pad5C[8];
    s32 unk_64;
} Game14D110State;

typedef struct {
    u8 pad0[0x34];
    s32 unk_34;
    u8 pad38[0x4C];
    s32 unk_84;
    u8 pad88[0xAC];
    s32 unk_134;
    u8 pad138[0x54];
    f32 unk_18C;
    f32 unk_190;
    f32 unk_194;
    f32 unk_198;
    u8 pad19C[0xA0];
    u8 unk_23C;
    u8 unk_23D;
    u8 unk_23E;
    u8 pad23F[0x7D];
    Vec3f unk_2BC;
    u8 pad2C8[0x30];
    Vec3f unk_2F8;
    u8 pad304[0x40];
    f32 unk_344;
    f32 unk_348;
    u8 pad34C[8];
    f32 unk_354;
    u8 pad358[4];
    f32 unk_35C;
    u8 pad360[0x10];
    f32 unk_370;
    f32 unk_374;
    u8 pad378[4];
    f32 unk_37C;
    u8 pad380[0x1C];
    f32 unk_39C;
    u8 pad3A0[0x30];
    Game14D110Target *unk_3D0;
    Game14D110Player *unk_3D4;
    u8 pad3D8[0x218];
    s32 unk_5F0;
    u8 pad5F4[0x148];
    s16 unk_73C;
    u8 pad73E[2];
    Game14D110State turn;
    u8 pad7A8[0xA2];
    s16 unk_84A;
    u8 unk_84C;
    u8 pad84D[0xDF];
    u8 unk_92C;
} Game14D110Camera;

#define CAMERA_KIND_IS_SPECIAL(kind) \
    ((kind) == 9 || (kind) == 0x38 || (kind) == 0x39 || (kind) == 0x37 || (kind) == 0x3B || \
     (kind) == 0x15 || (kind) == 0x26 || (kind) == 0x3A)

void func_15048758(f32 *);
void func_151216F8(void *);
void func_151C9BA0(u8 *, s32);
extern f32 D_800A3380;
extern f32 D_800A3384;
extern f32 D_800A3388;
extern u8 D_800D1940;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_1511FC60(Game14D110Camera *arg0) {
    Game14D110State *turn = &arg0->turn;
    s32 kind;

    kind = arg0->unk_23E;
    arg0->unk_84A = 0x3C;
    // RULE-EXCEPTION: two spellings, the reference tests the loaded unk_23E ($v0) and keeps kind as its copy ($a1, move at 0x1511FC84); kind here scores 355 / 885
    if ((arg0->unk_5F0 & 2) || arg0->unk_23E == 9 || arg0->unk_23E == 0x38 || arg0->unk_23E == 0x39 ||
        arg0->unk_23E == 0x37 || arg0->unk_23E == 0x3B) {
        // RULE-EXCEPTION: dead store, the reference stores 0 and then 1 (0x1511FCB8 sb $zero,0x4D($v1) before 0x1511FCC4 sb $t9,0x4D($v1)); without the if/else the 0x5F0/0x23E test chain at 0x1511FC6C-0x1511FCAC disappears (5380)
        turn->unk_4D = 0;
    } else {
        turn->unk_4D = 1;
    }
    turn->unk_4D = 1;
    arg0->unk_84C = 0;
    if (arg0->unk_34 == 0x40) {
        turn->angle = arg0->unk_37C;
    } else if (turn->unk_4D != 0) {
        if (CAMERA_KIND_IS_SPECIAL(arg0->unk_23E)) {
            turn->angle = (f32)((arg0->unk_3D0->unk_7A - arg0->unk_3D4->unk_12) + 0xC000) * 0.005493164f;
        } else if (D_800D1940 == 0x42 && kind == 0x1A) {
            turn->angle = arg0->unk_3D0->angle;
        } else {
            turn->angle = arg0->unk_3D0->angle - 180.0f;
        }
    } else {
        turn->angle = arg0->unk_37C;
        arg0->unk_84 &= ~0x280;
    }
    if (CAMERA_KIND_IS_SPECIAL(kind)) {
        turn->unk_38 = 0.0f;
        turn->unk_3C = 0.0f;
        func_151C9BA0((u8 *)arg0, kind);
        arg0->unk_84C = 1;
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
            turn->angle = arg0->unk_3D0->angle + 225.0f;
        } else {
            turn->unk_38 = 0.0f;
            turn->unk_3C = 0.0f;
        }
    }
    func_151216F8(arg0);
    func_15048758(&turn->angle);
    if (turn->field4C != 0) {
        turn->unk_38 = turn->unk_50;
        turn->unk_3C = turn->unk_50;
        turn->unk_44 = turn->unk_58;
        turn->angle += turn->unk_54;
    }
    turn->unk_20 = arg0->unk_37C;
    turn->field2C = arg0->unk_134;
    if (arg0->unk_92C != 0) {
        turn->unk_24 = sqrtf((arg0->unk_2BC.x - arg0->unk_2F8.x) * (arg0->unk_2BC.x - arg0->unk_2F8.x) +
                             (arg0->unk_2BC.z - arg0->unk_2F8.z) * (arg0->unk_2BC.z - arg0->unk_2F8.z));
        turn->unk_28 = arg0->unk_344;
        turn->unk_30 = arg0->unk_354;
    } else {
        turn->unk_24 = arg0->unk_374;
        turn->unk_28 = arg0->unk_348;
        turn->unk_30 = arg0->unk_354;
    }
    arg0->unk_35C = arg0->unk_2BC.y;
    arg0->unk_354 = arg0->unk_2BC.y;
    turn->unk_44 = 110.0f;
    arg0->unk_348 = 30.0f;
    arg0->unk_3D4->unk_16C = turn->angle;
    if (kind == 0 || kind == 0xC || CAMERA_KIND_IS_SPECIAL(kind)) {
        arg0->unk_348 += 30.0f;
    }
    turn->unk_64 = 0;
    arg0->unk_73C = 1;
    if (arg0->unk_23C != 0) {
        turn->angle = arg0->unk_3D0->angle - 180.0f;
        arg0->unk_37C = turn->angle;
        arg0->unk_39C = arg0->unk_37C * D_800A3380;
        arg0->unk_194 = arg0->unk_198;
        arg0->unk_18C = arg0->unk_190;
    }
    if (turn->unk_44 < arg0->unk_370) {
        turn->unk_48 = turn->unk_44 * D_800A3384;
        turn->unk_4E = -1;
    } else {
        turn->unk_48 = turn->unk_44 * D_800A3388;
        turn->unk_4E = 1;
    }
    if (kind == 0xA || kind == 2 || kind == 0x12 || kind == 3 || kind == 0x34) {
        turn->unk_48 = arg0->unk_374;
        turn->unk_4E = -1;
    }
    arg0->unk_84 &= ~0x280;
    arg0->unk_374 = turn->unk_44;
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_14D110/func_15120158.s")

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

typedef struct {
    u8 pad0[0x14];
    Vec3f position;
    u8 pad20[0x10];
    f32 groundY;
    u8 pad34[0xC];
    f32 angle;
    u8 pad44[0x2D8];
    Game14D110Aim *aim;
} Game14D110Actor;

f32 func_15047D60(f32);
f32 func_15047C00(f32);
extern f32 D_800A3408, D_800A340C, D_800A3410, D_800A3414, D_800A3418;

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
            angle = (arg0->angle - 90.0f) * D_800A3408;
            destination.x = arg0->position.x;
            destination.y = arg0->position.y + (f32)aim->height * 0.75f;
            destination.z = arg0->position.z;
            origin = destination;
            destination.x = func_15047D60(angle) * 100.0f + origin.x;
            destination.y = origin.y;
            destination.z = func_15047C00(angle) * 100.0f + origin.z;
            origin.y += arg0->position.y - arg0->groundY;
            aim->origin = origin;
            aim->destination = destination;
            aim->active = 1;
            direction.x = 1.0f;
            intermediate = func_15047C00(aim->yaw * D_800A340C) * direction.x;
            direction.y = func_15047D60(aim->yaw * D_800A3410) * direction.x;
            direction.x = intermediate;
            intermediate = func_15047C00(aim->pitch * D_800A3414) * direction.x;
            direction.z = func_15047D60(aim->pitch * D_800A3418) * direction.x;
            direction.x = intermediate;
            aim->direction = direction;
        }
    }
}
extern s32 D_800BE9F0;

void func_151216F8(void *arg0) {
    s32 temp_v0;

    temp_v0 = *(u8 *)((u8 *)arg0 + 0x23E);
    if (temp_v0 != 0) {
        if (temp_v0 == 0x34) {
            *(f32 *)((u8 *)arg0 + 0x190) = 80.0f;
            *(f32 *)((u8 *)arg0 + 0x784) = 350.0f;
            return;
        }
        if ((temp_v0 == 0x3B) && ((D_800BE9F0 == 0x41) || (D_800BE9F0 == 0x3C))) {
            *(f32 *)((u8 *)arg0 + 0x190) = -12.0f;
            *(f32 *)((u8 *)arg0 + 0x99C) = -28.0f;
            *(f32 *)((u8 *)arg0 + 0x784) = 106.0f;
            return;
        }
        if ((temp_v0 == 2) || (temp_v0 == 0xA) || (temp_v0 == 0x13)) {
            *(f32 *)((u8 *)arg0 + 0x190) = 10.0f;
            *(s32 *)((u8 *)arg0 + 0x84) = (s32) (*(s32 *)((u8 *)arg0 + 0x84) | 0x80);
            *(f32 *)((u8 *)arg0 + 0x784) = 135.0f;
            *(f32 *)((u8 *)arg0 + 0x99C) = 0.0f;
            return;
        }
        if ((temp_v0 == 0x12) && (D_800BE9F0 == 0x3C)) {
            *(f32 *)((u8 *)arg0 + 0x190) = 10.0f;
            *(f32 *)((u8 *)arg0 + 0x784) = 180.0f;
            *(f32 *)((u8 *)arg0 + 0x99C) = 0.0f;
            return;
        }
        if (temp_v0 == 0xF) {
            *(f32 *)((u8 *)arg0 + 0x190) = 10.0f;
            *(f32 *)((u8 *)arg0 + 0x784) = 480.0f;
            *(f32 *)((u8 *)arg0 + 0x99C) = 0.0f;
            return;
        }
        if (temp_v0 == 0x38) {
            *(f32 *)((u8 *)arg0 + 0x784) = 110.0f;
            *(f32 *)((u8 *)arg0 + 0x190) = 5.0f;
            *(f32 *)((u8 *)arg0 + 0x99C) = 0.0f;
            return;
        }
        if (temp_v0 == 0x15) {
            *(f32 *)((u8 *)arg0 + 0x784) = 110.0f;
            *(f32 *)((u8 *)arg0 + 0x190) = 25.0f;
            *(f32 *)((u8 *)arg0 + 0x99C) = 0.0f;
            return;
        }
        *(f32 *)((u8 *)arg0 + 0x190) = 5.0f;
        *(f32 *)((u8 *)arg0 + 0x784) = 75.0f;
        *(f32 *)((u8 *)arg0 + 0x99C) = 0.0f;
        return;
    }
    *(f32 *)((u8 *)arg0 + 0x784) = 90.0f;
    *(f32 *)((u8 *)arg0 + 0x190) = 25.0f;
    *(f32 *)((u8 *)arg0 + 0x99C) = 0.0f;
}
void func_1506160C(u8 *, u8, u8, u8, u8);
void func_151C9ED4(void *);

void func_151218C4(void *arg0) {
    Game14D110State *temp_v0 = (Game14D110State *)((u8 *)arg0 + 0x740);

    if (**(u16 **)((u8 *)arg0 + 0x36C) & 0x10) {
        return;
    }
    if (*(s32 *)((u8 *)arg0 + 0x34) == 0x40) {
        if (*(s32 *)((u8 *)arg0 + 0x6FC) == 0xF) {
            *(f32 *)((u8 *)arg0 + 0x898) = 0.0f;
            *(f32 *)((u8 *)arg0 + 0x89C) = 0.0f;
        }
        *(s8 *)(*(u8 **)((u8 *)arg0 + 0x3D4) + 0x198) = 0;
        *(s16 *)((u8 *)arg0 + 0x73C) = 0;
        *(s16 *)((u8 *)arg0 + 0x84A) = 0x3C;
    } else {
        *(s16 *)((u8 *)arg0 + 0x84A) = 0x3C;
        *(s16 *)((u8 *)arg0 + 0x73C) = 3;
    }
    *(f32 *)((u8 *)arg0 + 0x374) = 200.0f;
    *(f32 *)((u8 *)arg0 + 0x348) = 100.0f;
    *(s32 *)((u8 *)arg0 + 0x134) = (s32)temp_v0->field2C;
    temp_v0->field4C = 0;
    *(f32 *)((u8 *)arg0 + 0x190) = 0.0f;
    *(f32 *)((u8 *)arg0 + 0x99C) = 0.0f;
    *(f32 *)((u8 *)arg0 + 0x198) = 0.0f;
    func_1506160C(*(u8 **)((u8 *)arg0 + 0x3D0), 2, 0xFF, 0x20,
                  *(u8 *)((u8 *)arg0 + 0x23D));
    if (*(u8 *)((u8 *)arg0 + 0x84C) != 0) {
        func_151C9ED4(arg0);
        *(u8 *)((u8 *)arg0 + 0x84C) = 0;
    }
}
