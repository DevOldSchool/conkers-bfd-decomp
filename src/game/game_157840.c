#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"

/*
 * Reviewed source unit: src/game/game_157840.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1512AD54
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_1507C3E0(void *, s16 *, s16 *, s16 *);
s32 func_150A3FC4(f32, f32, s32, void *, f32 *);
void func_1510E8BC(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32, s32);
void func_151236D0(u8 *);
void func_1512523C(void *);
s32 func_15125490(void *);
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
extern s32 D_800BE9F0;
extern u8 D_800C3671;
extern u8 D_800BE616;
f32 fabsf(f32);
#pragma intrinsic(fabsf)

#define CAMERA_MAX(a, b) ((a) < (b) ? (b) : (a))
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : (x) > (hi) ? (hi) : (x))

typedef struct Game1512A390Target {
    u8 pad00[0x18];
    f32 unk_18;
    u8 pad1C[0xC];
    f32 height;
    u8 pad2C[0x55];
    u8 unk_81;
    u8 pad82[0x2B];
    u8 unk_AD;
    u8 padAE[0x54];
    u8 unk_102;
    u8 pad103[0x15];
    f32 unk_118;
    u8 pad11C[0x1B];
    u8 unk_137;
    u8 pad138[0x44];
    f32 unk_17C;
    f32 unk_180;
} Game1512A390Target;

typedef struct Game1512A390Owner {
    u8 pad00[0x4E];
    u8 unk_4E;
    u8 pad4F[0xC5];
    s16 unk_114;
} Game1512A390Owner;

typedef struct Game1512A390Camera {
    u8 pad000[0x2C];
    s32 unk_2C;
    u8 pad030[0x54];
    s32 unk_84;
    u8 pad088[0x1B4];
    u8 unk_23C;
    u8 pad23D[0x6B];
    f32 unk_2A8;
    u8 pad2AC[8];
    f32 unk_2B4;
    u8 pad2B8[0x40];
    f32 unk_2F8;
    f32 unk_2FC;
    f32 unk_300;
    u8 pad304[4];
    f32 unk_308;
    u8 pad30C[0x3C];
    f32 unk_348;
    f32 unk_34C;
    u8 pad350[4];
    f32 unk_354;
    u8 pad358[4];
    f32 unk_35C;
    f32 unk_360;
    f32 unk_364;
    u8 pad368[0x68];
    Game1512A390Target *unk_3D0;
    Game1512A390Owner *unk_3D4;
    u8 pad3D8[0x218];
    s32 unk_5F0;
    u8 pad5F4[0x4C];
    s32 unk_640;
    s32 unk_644;
    s32 unk_648;
    u8 pad64C[0x28];
    f32 unk_674;
    u8 pad678[0x50];
    s32 unk_6C8;
    u8 pad6CC[0x64];
    s16 unk_730;
    u8 pad732[0x82];
    f32 unk_7B4;
    u8 pad7B8[0x3C];
    u16 unk_7F4;
    u8 pad7F6[0x52];
    u8 unk_848;
    u8 pad849[0x7B];
    f32 unk_8C4;
    f32 unk_8C8;
    f32 unk_8CC;
    s32 unk_8D0;
    u8 pad8D4[0x54];
    f32 unk_928;
    u8 unk_92C;
} Game1512A390Camera;

void func_1512A390(Game1512A390Camera *arg0) {
    f32 targetHeight;
    s32 hasOwner;
    s16 rotX;
    s16 rotY;
    s16 rotZ;
    f32 ownerYaw;
    f32 height;

    targetHeight = arg0->unk_3D0->height;
    if (arg0->unk_3D4 != NULL) {
        hasOwner = arg0->unk_3D4->unk_4E;
        ownerYaw = arg0->unk_3D4->unk_114;
    } else {
        hasOwner = 0;
        func_1507C3E0(arg0->unk_3D0, &rotX, &rotY, &rotZ);
        ownerYaw = rotX;
    }
    if (!arg0->unk_84 & 0x40) {
        arg0->unk_35C = arg0->unk_354 = arg0->unk_3D0->unk_180;
        return;
    }
    if (arg0->unk_23C != 0 || (arg0->unk_84 & 0x400000) || (arg0->unk_5F0 & 0x40) ||
        func_150A3FC4(arg0->unk_2F8, arg0->unk_300, arg0->unk_644, &arg0->unk_648, &arg0->unk_35C) == 0) {
        func_1510E8BC((s32)&arg0->unk_644, (s32)&arg0->unk_648, &arg0->unk_35C, (s32)&arg0->unk_360, (s32)&arg0->unk_640, 0,
                      arg0->unk_2F8, arg0->unk_35C, arg0->unk_300, arg0->unk_308,
                      0, 0, -10000.0f, arg0->unk_2FC, 1);
    }
    if (D_800BE9F0 == 0x28) {
        arg0->unk_360 = arg0->unk_364 = -10000.0f;
    }
    if (arg0->unk_364 != -10000.0f) {
        arg0->unk_360 = arg0->unk_364;
    }
    func_151236D0((u8 *)arg0);
    if (!(arg0->unk_84 & 0x10)) {
        if (arg0->unk_3D0->unk_102 == 0 && D_800C3671 == 0 && arg0->unk_92C == 0 &&
            arg0->unk_3D0->unk_17C < arg0->unk_35C) {
            func_15128774((struct CameraCameraTargetState *)arg0, (struct CameraCameraTarget *)arg0->unk_3D0);
        }
    }
    if (arg0->unk_35C == -10000.0f) {
        if (D_800BE616 != 0) {
            arg0->unk_35C = arg0->unk_3D0->unk_180;
        } else {
            arg0->unk_35C = 10000.0f;
            arg0->unk_84 |= 0x800000;
            func_1510E8BC((s32)&arg0->unk_644, (s32)&arg0->unk_648, &arg0->unk_35C, (s32)&arg0->unk_360, (s32)&arg0->unk_640, 0,
                          arg0->unk_2F8, arg0->unk_2FC, arg0->unk_300, arg0->unk_308,
                          0, 0, -10000.0f, arg0->unk_2FC, 1);
        }
    } else {
        arg0->unk_84 &= ~0x800000;
    }
    if (arg0->unk_364 != -10000.0f) {
        arg0->unk_360 = arg0->unk_364;
    }
    // RULE-EXCEPTION: write-only store, reference stores the target height to sp+0x7C at 0x1512A3B8
    // and never reads it; this empty test keeps that store (2800 without it, volatile 1075)
    if (targetHeight == 0.0f) {
    }
    if (arg0->unk_3D0->unk_137 != 0) {
        arg0->unk_35C = arg0->unk_354 = arg0->unk_3D0->unk_18;
    }
    if (D_800C3671 != 0 || arg0->unk_7F4 != 0) {
        arg0->unk_35C = arg0->unk_354 = arg0->unk_3D0->unk_180;
        return;
    }
    if (((arg0->unk_2C & 0x100) || arg0->unk_2C != 0x80) &&
        arg0->unk_35C < (height = arg0->unk_360) && height < arg0->unk_2FC) {
        arg0->unk_354 = arg0->unk_35C = height;
    } else {
        arg0->unk_354 = arg0->unk_35C;
    }
    if (arg0->unk_92C != 0) {
        if ((arg0->unk_354 == -10000.0f &&
             arg0->unk_354 < arg0->unk_3D0->unk_180) ||
            arg0->unk_928 < fabsf(arg0->unk_354 - arg0->unk_3D0->unk_180)) {
            arg0->unk_354 = arg0->unk_3D0->unk_180;
        }
    } else if (D_800C3671 == 0 && !(arg0->unk_84 & 0x20000000)) {
        if ((arg0->unk_84 & 0x10000000) &&
            arg0->unk_354 < arg0->unk_3D0->unk_180) {
            arg0->unk_35C = arg0->unk_354 = arg0->unk_3D0->unk_180;
        }
        if (arg0->unk_2C != 0x80 ||
            ((arg0->unk_5F0 & 0x80) && arg0->unk_3D0->unk_81 != 0) ||
            (arg0->unk_84 & 0x800)) {
            if (arg0->unk_354 < arg0->unk_2A8) {
                arg0->unk_354 = arg0->unk_2A8;
            }
        }
    }
    if (!(arg0->unk_84 & 0x10000000) && arg0->unk_2C != 0x80) {
        if ((arg0->unk_5F0 & 1) && hasOwner != 0) {
            arg0->unk_35C = arg0->unk_3D0->unk_118;
        }
        if (arg0->unk_2C == 0x80) {
            if (arg0->unk_2FC < arg0->unk_354 + 30.0f) {
                arg0->unk_2FC = arg0->unk_354 + 30.0f;
            }
            func_1512523C(arg0);
            return;
        }
        if (arg0->unk_6C8 != 0 && arg0->unk_730 != 0) {
            arg0->unk_348 = arg0->unk_730;
        } else {
            arg0->unk_348 = arg0->unk_34C;
        }
    } else {
        arg0->unk_354 = arg0->unk_35C;
    }
    arg0->unk_354 = arg0->unk_35C + (arg0->unk_354 - arg0->unk_35C);
    if (!(arg0->unk_84 & 0x4000) || func_15125490(arg0) == 0) {
        if (arg0->unk_3D0->unk_AD == 1 && arg0->unk_2C != 0x80 &&
            arg0->unk_360 != -10000.0f) {
            arg0->unk_354 = arg0->unk_360 + 50.0f;
        }
    }
    if ((arg0->unk_5F0 & 0x40) && arg0->unk_3D0->unk_137 == 0) {
        f32 delta;

        delta = arg0->unk_2A8 - arg0->unk_2B4;
        if (delta < -5.0f) {
            arg0->unk_8D0 = 2;
            arg0->unk_8C4 += 10.0f;
        } else if (delta > 5.0f) {
            arg0->unk_8D0 = 1;
            arg0->unk_8C4 -= 10.0f;
        } else {
            arg0->unk_8D0 = 0;
            arg0->unk_8C4 = 0.0f;
        }
        arg0->unk_8C4 = CLAMP(arg0->unk_8C4, -300.0f, 300.0f);
        func_150495B0(&arg0->unk_8CC, arg0->unk_8C4, &arg0->unk_8C8, 1.0f, 1.5f, arg0->unk_7B4);
        arg0->unk_354 = (arg0->unk_2A8 + arg0->unk_8CC) + ownerYaw * 0.85f;
        arg0->unk_354 = CAMERA_MAX(arg0->unk_354, arg0->unk_3D0->unk_180 + arg0->unk_348);
        arg0->unk_354 = CAMERA_MAX(arg0->unk_354, arg0->unk_35C + 50.0f);
        arg0->unk_354 = CAMERA_MAX(arg0->unk_354, arg0->unk_360 + 50.0f);
        arg0->unk_674 = 0.0f;
        arg0->unk_84 |= 0x10000000;
        arg0->unk_848 = 1;
    } else if (arg0->unk_848 != 0) {
        arg0->unk_674 = 1.0f;
        arg0->unk_84 &= ~0x10000000;
        arg0->unk_8D0 = 0;
        arg0->unk_848 = 0;
    }
    if (arg0->unk_2C != 0x100 && arg0->unk_3D0->unk_137 == 0) {
        if (arg0->unk_2FC < arg0->unk_35C + 40.0f) {
            arg0->unk_2FC = arg0->unk_35C + 40.0f;
        }
    }
}

typedef struct Game157840Record {
    u8 bytes[8];
} Game157840Record;

void func_100226F0(void *, s32);
extern s32 D_80082FA0;
/* This unit's .data section, 0x80089590-0x800895B4 plus end-of-object padding
 * to 0x800895C0 (partial: the block at 0x800895C0 stays outside).
 * camera_camera also reads D_800895B0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game157840Record D_80089590[] = {
    { { 0x00, 0x23, 0x00, 0x2D, 0x01, 0x90, 0x01, 0x2C } },
    { { 0x00, 0x23, 0x00, 0x2D, 0x01, 0x2C, 0x01, 0x2C } },
    { { 0x00, 0x23, 0x00, 0x2D, 0x00, 0xFA, 0x01, 0x2C } },
    { { 0x00, 0x23, 0x00, 0x2D, 0x02, 0x12, 0x01, 0x2C } },
};
f32 D_800895B0 = 0.0f;
extern s32 D_800BE9F0;
typedef struct Game1512B730Slot {
    u8 state;
    u8 pad01[3];
    s32 value;
    u8 pad08[4];
} Game1512B730Slot;

typedef struct Game1512B730Entry {
    Game1512B730Slot slots[4];
    u8 side;
    u8 pad31[0x1B];
} Game1512B730Entry;

extern Game1512B730Entry D_800DC0C0[4];
extern Game157840Record D_800DC200[4][4];

void func_1512ABF8(void) {
    u8 row;
    u8 column;

    for (row = 0; row < 4; row++) {
        column = 0;
        while (column < 4) {
            D_800DC200[row][column] = D_80089590[column];
            if ((D_80082FA0 > 0) && (D_80082FA0 < 4)) {
                *(s16 *)&D_800DC200[row][column].bytes[0] = *(s16 *)&D_800DC200[row][column].bytes[0] * 0.5f;
                *(s16 *)&D_800DC200[row][column].bytes[2] = *(s16 *)&D_800DC200[row][column].bytes[2] * 0.5f;
            }
            if ((D_800BE9F0 == 0x1B) || (D_800BE9F0 == 0x1E)) {
                *(s16 *)&D_800DC200[row][column].bytes[0] = *(s16 *)&D_800DC200[row][column].bytes[0] * 0.75f;
                *(s16 *)&D_800DC200[row][column].bytes[2] = *(s16 *)&D_800DC200[row][column].bytes[2] * 0.75f;
            }
            column++;
        }
    }
    func_100226F0(&D_800DC0C0, 0x130);
}
typedef struct Game157840ModeInfo {
    u8 unk_00[0xAD];
    u8 unk_AD;
    u8 unk_AE[0xCE];
    f32 unk_17C;
    f32 unk_180;
} Game157840ModeInfo;

typedef struct Game157840Controller {
    u8 unk_000[0x120];
    u8 unk_120;
} Game157840Controller;

typedef struct Game157840Owner {
    u8 unk_000[0x2C];
    s32 unk_02C;
    u8 unk_030[0x54];
    s32 unk_084;
    u8 unk_088[0x12C];
    s16 unk_1B4;
    u8 unk_1B6[0x86];
    u8 unk_23C;
    u8 unk_23D;
    u8 unk_23E[2];
    s32 unk_240;
    u8 unk_244[0x28];
    f32 unk_26C;
    u8 unk_270[0x4C];
    Vec3f unk_2BC;
    u8 unk_2C8[0x30];
    Vec3f unk_2F8;
    u8 unk_304[0x44];
    f32 unk_348;
    u8 unk_34C[0x20];
    u16 *unk_36C;
    u8 unk_370[4];
    f32 unk_374;
    u8 unk_378[0x58];
    Game157840ModeInfo *unk_3D0;
    Game157840Controller *unk_3D4;
    u8 unk_3D8[0x14];
    f32 unk_3EC;
    s16 unk_3F0;
    u8 unk_3F2[2];
    f32 unk_3F4;
    f32 unk_3F8;
    Vec3f unk_3FC;
    u8 unk_408[0x1F0];
    s16 unk_5F8;
    u8 unk_5FA[4];
    s16 unk_5FE;
    u8 unk_600[0xC];
    f32 unk_60C;
    f32 unk_610;
    u8 unk_614[0x84];
    s32 unk_698;
    u8 unk_69C[0x118];
    f32 unk_7B4;
    u8 unk_7B8[0x100];
    u8 unk_8B8;
    u8 unk_8B9;
    s16 unk_8BA;
    u16 *unk_8BC;
} Game157840Owner;

s32 func_1512B53C(u8 *);
void func_1512B1B8(Game157840Owner *, s32, s32, s32);
s32 func_1512B730(Game157840Owner *, f32 *, f32 *);
void func_1501A764(s16, f32, f32, f32, f32 *, f32 *, f32 *);
void func_1508EF80(f32 *, f32 *, f32, f32 *);
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
extern f32 D_800DC1F0;
extern f32 D_800DC1F4;
extern f32 D_800DC1F8;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1512AD54 CURRENT (0) */
void func_1512AD54(Game157840Owner *arg0) {
    /* Only this function references 0x800DC1FC; func_1512B730 ignores the pointer, so no known code writes it.
     * As an extern or file-scope definition the tail's float registers differ. */
    static f32 D_800DC1FC;
    s32 x;
    s32 y;
    s32 z;
    f32 height;
    Vec3f target;

    height = arg0->unk_2BC.y;
    if (func_1512B53C((u8 *)arg0) != 0) {
        return;
    }
    if (!(arg0->unk_084 & 0x10)) {
        if (arg0->unk_3D0->unk_180 < arg0->unk_3D0->unk_17C) {
            if (arg0->unk_3D0->unk_17C - 40.0f <= height) {
                height = arg0->unk_3D0->unk_17C - 40.0f;
            }
        }
    }
    func_1501A764(arg0->unk_23D, arg0->unk_2BC.x, height, arg0->unk_2BC.z, &D_800DC1F0, &D_800DC1F4, &D_800DC1F8);
    z = D_800DC1F8;
    x = ((s32)D_800DC1F0 < (s32)D_800BE628[arg0->unk_23D].left) ? (s32)D_800BE628[arg0->unk_23D].left
        : (((s32)D_800BE628[arg0->unk_23D].right < (s32)D_800DC1F0) ? (s32)D_800BE628[arg0->unk_23D].right : (s32)D_800DC1F0);
    y = ((s32)D_800DC1F4 < (s32)D_800BE628[arg0->unk_23D].top) ? (s32)D_800BE628[arg0->unk_23D].top
        : (((s32)D_800BE628[arg0->unk_23D].bottom < (s32)D_800DC1F4) ? (s32)D_800BE628[arg0->unk_23D].bottom : (s32)D_800DC1F4);
    if (((f32)x < D_800BE628[arg0->unk_23D].left) || (D_800BE628[arg0->unk_23D].right <= (f32)x) || ((f32)y < D_800BE628[arg0->unk_23D].top) || (D_800BE628[arg0->unk_23D].bottom <= (f32)y)) {
        arg0->unk_5F8 = 1;
        arg0->unk_8B8 = 0;
        return;
    }
    arg0->unk_8B8 = 1;
    arg0->unk_8BA = y;
    func_1512B1B8(arg0, x, y, z);
    target = arg0->unk_2F8;
    func_1512B730(arg0, &arg0->unk_3EC, &D_800DC1FC);
    if (fabsf(arg0->unk_3EC) > 3.0f) {
        func_1508EF80(&target.x, &arg0->unk_2BC.x, arg0->unk_3EC, &target.x);
        {
            f32 rate;
            f32 limit;

            rate = 6.0f;
            limit = 8.0f;
            if (*arg0->unk_36C & 3) {
                rate *= 1.2f;
                limit *= 1.2f;
            }
            func_150495B0(&arg0->unk_2F8.x, target.x, &arg0->unk_3FC.x, rate, limit, arg0->unk_7B4);
            func_150495B0(&arg0->unk_2F8.y, target.y, &arg0->unk_3FC.y, rate, limit, arg0->unk_7B4);
            func_150495B0(&arg0->unk_2F8.z, target.z, &arg0->unk_3FC.z, rate, limit, arg0->unk_7B4);
            arg0->unk_5F8 = 0;
        }
    } else {
        arg0->unk_5F8 = 1;
    }
    if (0.0f != D_800DC1FC) {
        arg0->unk_2F8.y -= D_800DC1FC;
    }
    if (arg0->unk_240 == 1) {
        arg0->unk_240 = 0;
    }
    arg0->unk_698 = 0;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1512AD54 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_157840/func_1512AD54.s")
void func_1512AD54(Game157840Owner *);
extern u8 D_800BEAC0;
extern u8 D_800C3671;

void func_1512B100(void *arg0) {
    u8 *base;
    s32 state;
    s32 flags;

    base = (u8 *)arg0;
    state = *(s32 *)(base + 0x2C);
    if ((state & ~0x100) && (D_800BEAC0 == 0) && (D_800C3671 == 0)) {
        if (state != 0x40) {
            flags = *(s32 *)(base + 0x84);
            if ((flags & 8) && !(flags & 0x200) && (*(u8 *)(base + 0x23C) == 0)) {
                flags = *(s32 *)(base + 0x5F0);
                if (!(flags & 0x80) && !(flags & 0x40)) {
                    func_1512AD54(arg0);
                    return;
                }
            }
        }
        *(s16 *)(base + 0x5F8) = 1;
        *(s16 *)(base + 0x5FC) = 2;
        *(s16 *)(base + 0x5FE) = 0x3C;
    }
}
typedef struct Game157840DepthEncoding {
    s32 shift;
    s32 base;
} Game157840DepthEncoding;

s32 func_1512B630(void *, u8 *, s32, s32, s32, s32);
extern Game157840DepthEncoding D_80089630[];

void func_1512B1B8(Game157840Owner *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 radius;
    s32 depths[640];
    s32 index;
    Game157840Record *record;
    s32 targetY;
    u16 packed;
    s32 start;
    s32 hit;

    record = &D_800DC200[arg0->unk_23D][arg0->unk_1B4];
    radius = *(s16 *)&record->bytes[0];
    targetY = *(s16 *)&record->bytes[2];
    arg0->unk_60C += ((f32)radius - arg0->unk_60C) * 0.05f;
    radius = (s16)arg0->unk_60C + 0.5f;
    arg0->unk_610 += ((f32)targetY - arg0->unk_610) * 0.05f;
    start = radius / 4;
    for (index = start; index < radius; index++) {
        if (D_800BE628[arg0->unk_23D].left < (f32)(arg1 - index)) {
            packed = arg0->unk_8BC[arg1 - index];
            {
                Game157840DepthEncoding *entry = &D_80089630[packed >> 13];

                depths[radius - index] = arg3 - ((u32)(entry->base + (((packed >> 2) & 0x7FF) << entry->shift)) >> 3);
                hit = func_1512B630(arg0, &D_800DC0C0[arg0->unk_23D].slots[0].state, depths[radius - index], index,
                                    radius * 3 / 4, 0);
            }
            if (hit != 0) {
                index = radius;
            }
        }
    }
    for (index = start; index < radius; index++) {
        if ((f32)(arg1 + index) < D_800BE628[arg0->unk_23D].right) {
            packed = arg0->unk_8BC[arg1 + index];
            {
                Game157840DepthEncoding *entry = &D_80089630[packed >> 13];

                depths[index + radius] = arg3 - ((u32)(entry->base + (((packed >> 2) & 0x7FF) << entry->shift)) >> 3);
                hit = func_1512B630(arg0, &D_800DC0C0[arg0->unk_23D].slots[1].state, depths[index + radius], index,
                                    radius * 3 / 4, 0);
            }
            if (hit != 0) {
                index = radius;
            }
        }
    }
}

s32 func_1512B53C(u8 *arg0) {
    if (*(s16 *)(arg0 + 0x5FC) != 0) {
        s32 i;

        *(s16 *)(arg0 + 0x5F8) = 1;
        for (i = 0; i < D_800BE628[arg0[0x23D]].width; i++) {
            (*(u16 **)(arg0 + 0x8BC))[i] = 0xFFFC;
        }
        *(f32 *)(arg0 + 0x60C) = 0.0f;
        *(s16 *)(arg0 + 0x5FC) -= 1;
        return 1;
    }
    return 0;
}
void func_1512B5FC(void *arg0, s32 arg1, s32 arg2) {
    *(u8 *)((u8 *)arg0 + 2) = (u8) *(u8 *)((u8 *)arg0 + 1);
    if (*(s32 *)((u8 *)arg0 + 4) < arg1) {
        *(u8 *)((u8 *)arg0 + 1) = 0U;
    } else {
        *(u8 *)((u8 *)arg0 + 1) = 1U;
    }
    *(s32 *)((u8 *)arg0 + 8) = arg2;
    *(s32 *)((u8 *)arg0 + 4) = arg1;
}
extern u8 D_800DC204[];
extern u8 D_800DC206[];

s32 func_1512B630(void *arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s16 var_v0;

    if (arg5 == 0) {
        var_v0 = *(s16 *)(D_800DC204 + (*(s16 *)((u8 *)arg0 + 0x1B4) << 3) + (*(u8 *)((u8 *)arg0 + 0x23D) << 5));
    } else {
        var_v0 = *(s16 *)(D_800DC206 + (*(s16 *)((u8 *)arg0 + 0x1B4) << 3) + (*(u8 *)((u8 *)arg0 + 0x23D) << 5));
    }
    if (*(s32 *)((u8 *)arg0 + 0x84) & 0x8000) {
        var_v0 *= 2;
    }
    if ((var_v0 < arg2) && (arg3 < arg4)) {
        arg1[0] = 2;
        func_1512B5FC(arg1, arg3, arg2);
        return 1;
    }
    if ((var_v0 < arg2) && (arg4 < arg3)) {
        arg1[0] = 1;
        func_1512B5FC(arg1, arg3, arg2);
        return 1;
    }
    arg1[1] = 0;
    arg1[0] = 0;
    *(u32 *)(arg1 + 8) = 0xFFFC;
    return 0;
}
extern f32 D_800A367C, D_800A3680, D_800A3684;
extern s32 D_800BE9E4;

s32 func_1512B730(Game157840Owner *arg0, f32 *arg1, f32 *arg2) {
    s32 result;
    u8 first;
    u8 second;
    u8 third;
    u8 fourth;
    f32 low;
    f32 high;

    result = 0;
    first = D_800DC0C0[arg0->unk_23D].slots[0].state;
    second = D_800DC0C0[arg0->unk_23D].slots[1].state;
    third = D_800DC0C0[arg0->unk_23D].slots[2].state;
    fourth = D_800DC0C0[arg0->unk_23D].slots[3].state;
    low = (f32)D_800DC0C0[arg0->unk_23D].slots[0].value + 1.0f;
    high = (f32)D_800DC0C0[arg0->unk_23D].slots[1].value + 1.0f;
    if ((first == 2) && (second != 2)) {
        D_800DC0C0[arg0->unk_23D].side = 0;
    } else if ((first != 2) && (second == 2)) {
        D_800DC0C0[arg0->unk_23D].side = 1;
    }
    if ((third == 2) && (fourth != 2)) {
        D_800DC0C0[arg0->unk_23D].side = 2;
    } else if ((third != 2) && (fourth == 2)) {
        D_800DC0C0[arg0->unk_23D].side = 3;
    }
    if ((first == 2) || (second == 2)) {
        f32 base = (f32)(*(s16 *)&D_800DC200[arg0->unk_23D][arg0->unk_1B4].bytes[0] + 1);
        if ((first == 2) && (second == 2)) {
            if (arg0->unk_3D0->unk_AD != 1) {
                if (arg0->unk_3D4->unk_120 == 0) {
                    arg0->unk_5FE -= D_800BE9E4;
                    if (arg0->unk_5FE < 0) {
                        arg0->unk_5FE = 0;
                    }
                }
            }
            if (arg0->unk_02C != 0x80) {
                arg0->unk_3F0 = 0x1E;
            }
            if (D_800DC0C0[arg0->unk_23D].slots[1].value < D_800DC0C0[arg0->unk_23D].slots[0].value) {
                *arg1 = base - low;
            } else if (D_800DC0C0[arg0->unk_23D].slots[0].value < D_800DC0C0[arg0->unk_23D].slots[1].value) {
                *arg1 = high - base;
            } else if (D_800DC0C0[arg0->unk_23D].side == 0) {
                *arg1 = base - low;
            } else {
                *arg1 = high - base;
            }
        } else {
            arg0->unk_3F0 = 0;
            arg0->unk_5FE = 0x3C;
            if (D_800DC0C0[arg0->unk_23D].slots[0].state == 2) {
                // RULE-EXCEPTION: redundant test, the reference tests unk_23C (0x1512B96C lbu $t9,0x23C($a0); 0x1512B970 beql $t9,$zero) and both arms compute base - (value + 1.0f); one plain assignment scores 6588 with an 8-byte frame
                if (arg0->unk_23C != 0) {
                    *arg1 = base - ((f32)D_800DC0C0[arg0->unk_23D].slots[0].value + 1.0f);
                } else {
                    *arg1 = base - ((f32)D_800DC0C0[arg0->unk_23D].slots[0].value + 1.0f);
                }
            // RULE-EXCEPTION: redundant test, the reference tests unk_23C again (0x1512B9B8 lbu $t8,0x23C($a0); 0x1512B9BC beql $t8,$zero) and both arms compute (value + 1.0f) - base; a plain else scores 2620
            } else if (arg0->unk_23C != 0) {
                *arg1 = ((f32)D_800DC0C0[arg0->unk_23D].slots[1].value + 1.0f) - base;
            } else {
                *arg1 = ((f32)D_800DC0C0[arg0->unk_23D].slots[1].value + 1.0f) - base;
            }
        }
        result = 1;
        arg0->unk_26C = D_800A367C;
    } else {
        D_800DC0C0[arg0->unk_23D].slots[0].state = 4;
        D_800DC0C0[arg0->unk_23D].slots[1].state = 4;
        *arg1 = *arg1 - *arg1 * D_800A3680;
        arg0->unk_5FE = 0x3C;
    }
    if (arg0->unk_3F0 != 0) {
        arg0->unk_3F0 -= D_800BE9E4;
        if (arg0->unk_3F0 < 0) {
            arg0->unk_3F0 = 0;
        }
        if (arg0->unk_3F4 == -1.0f) {
            arg0->unk_3F4 = arg0->unk_374;
            arg0->unk_3F8 = arg0->unk_348;
            arg0->unk_374 = 150.0f;
            arg0->unk_348 = D_800A3684;
        }
    } else if (arg0->unk_3F4 != -1.0f) {
        arg0->unk_374 = arg0->unk_3F4;
        arg0->unk_348 = arg0->unk_3F8;
        arg0->unk_3F4 = -1.0f;
        arg0->unk_3F8 = -1.0f;
    }
    return result;
}

typedef struct Game1512BB10Probe {
    s32 type;
    u8 pad04[0x10];
    f32 x;
    f32 y;
    f32 z;
    f32 field20;
    u8 pad24[4];
    f32 field28;
    u8 pad2C[0x14];
    f32 field40;
    u8 pad44[0x13C];
    f32 floor180;
    u8 pad184[4];
    s32 field188;
    u8 pad18C[0x18C];
    u8 *owner;
    u8 pad31C[0x10];
} Game1512BB10Probe;

void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
void func_1510E8BC(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32, s32);
void func_151236D0(u8 *);
s32 func_15044380(f32, f32, f32, void *, s32, s32);
extern u8 D_80089120[];
extern f32 D_800A3688;
extern f32 D_800A368C;
extern f32 D_800A3690;
extern u8 D_800CBDD2;
extern u8 D_800CBDD3;
extern u8 D_800CBDD4;

void func_1512BB10(u8 *arg0) {
    s32 savedDD3;
    s32 flag;
    Game1512BB10Probe probe;
    s32 flags;
    s32 savedFlag2;
    s32 savedFlag1;
    s32 savedDD4;

    flags = *(s32 *) (arg0 + 0x84);
    flag = 0;
    if (!(flags & 0x40000) && ((*(u8 **) (arg0 + 0x3D4))[0x95] == 0) &&
        *(s32 *) (arg0 + 0x2C) != 0x40 && !(flags & 0x80) && !(flags & 0x200)) {
        savedFlag2 = D_80089120[2];
        savedFlag1 = D_80089120[1];
        flags = *(s32 *) (arg0 + 0x5F0);
        if (flags & 0x800) {
            *(f32 *) (arg0 + 0x94C) = 20.0f;
            *(f32 *) (arg0 + 0x950) = 40.0f;
        } else if (flags & 0x10) {
            *(f32 *) (arg0 + 0x94C) = 20.0f;
            *(f32 *) (arg0 + 0x950) = 72.0f;
        } else if (*(f32 *) (arg0 + 0x374) > 580.0f) {
            *(f32 *) (arg0 + 0x94C) = 70.0f;
            *(f32 *) (arg0 + 0x950) = 140.0f;
        } else if (D_800BE9F0 == 0x31 && arg0[0x23E] == 3) {
            flag = 1;
            *(f32 *) (arg0 + 0x94C) = 20.0f;
            *(f32 *) (arg0 + 0x950) = 50.0f;
        } else {
            if ((*(s16 *) (arg0 + 0x73C) != 0 && *(s16 *) (arg0 + 0x73C) != 1 && *(s16 *) (arg0 + 0x73C) != 3) ||
                ((*(u8 **) (arg0 + 0x3D0))[0x102] != 0 &&
                 (*(f32 *) (arg0 + 0x2B0) != *(f32 *) (*(u8 **) (arg0 + 0x3D0) + 0x14) ||
                  *(f32 *) (arg0 + 0x2B8) != *(f32 *) (*(u8 **) (arg0 + 0x3D0) + 0x1C))) ||
                (*(u8 **) (arg0 + 0x3D4))[0x1B3] != 0) {
                *(f32 *) (arg0 + 0x94C) = 20.0f;
                *(f32 *) (arg0 + 0x950) = 20.0f;
            } else if ((*(u8 **) (arg0 + 0x3D0))[0x102] != 0) {
                flag = 1;
                *(f32 *) (arg0 + 0x94C) = 25.0f;
                *(f32 *) (arg0 + 0x950) = 30.0f;
            } else {
                *(f32 *) (arg0 + 0x94C) = 30.0f;
                *(f32 *) (arg0 + 0x950) = 60.0f;
            }
        }
        if (arg0[0x23C] != 0) {
            *(f32 *) (arg0 + 0x954) = 0.0f;
            *(f32 *) (arg0 + 0x95C) = *(f32 *) (arg0 + 0x94C);
            *(f32 *) (arg0 + 0x958) = 0.0f;
            *(f32 *) (arg0 + 0x960) = *(f32 *) (arg0 + 0x950);
        } else {
            func_150495B0((f32 *) (arg0 + 0x95C), *(f32 *) (arg0 + 0x94C), (f32 *) (arg0 + 0x954), 4.0f, 6.0f,
                          *(f32 *) (arg0 + 0x7B4));
            func_150495B0((f32 *) (arg0 + 0x960), *(f32 *) (arg0 + 0x950), (f32 *) (arg0 + 0x958), 4.0f, 6.0f,
                          *(f32 *) (arg0 + 0x7B4));
        }
        probe.type = 0x2D;
        probe.owner = arg0;
        probe.x = *(f32 *) (arg0 + 0x2F8);
        if (*(s32 *) (arg0 + 0x5F0) & 0x800) {
            probe.y = *(f32 *) (arg0 + 0x18C) + *(f32 *) (arg0 + 0x2FC);
        } else {
            probe.y = *(f32 *) (arg0 + 0x2FC);
        }
        probe.z = *(f32 *) (arg0 + 0x300);
        probe.field188 = *(s32 *) (arg0 + 0x644);
        probe.field28 = probe.y - *(f32 *) (arg0 + 0x354);
        probe.floor180 = *(f32 *) (arg0 + 0x354);
        probe.field20 = 0.0f;
        probe.field40 = *(f32 *) (arg0 + 0x37C);
        if ((*(s32 *) (arg0 + 0x84) & 0x80000000) || D_800BE9F0 == 0x37) {
            D_80089120[2] = 0;
        }
        if (*(s32 *) (arg0 + 0x84) & 0x10000) {
            D_80089120[1] = 0;
        }
        D_800CBDD2 = 1;
        savedDD3 = D_800CBDD3;
        if ((*(u8 **) (arg0 + 0x3D0))[0x102] != 0) {
            D_800CBDD3 = 1;
        } else {
            D_800CBDD3 = 0;
        }
        savedDD4 = D_800CBDD4;
        if (arg0[0x23C] != 0 || (*(s32 *) (arg0 + 0x2C) == 0x100 && flag == 0)) {
            D_800CBDD4 = 1;
        } else {
            D_800CBDD4 = 0;
        }
        flags = func_15044380(*(f32 *) (arg0 + 0x304), *(f32 *) (arg0 + 0x308), *(f32 *) (arg0 + 0x30C), &probe, 0, 0);
        D_800CBDD4 = savedDD4;
        D_800CBDD2 = 0;
        D_800CBDD3 = savedDD3;
        D_80089120[2] = savedFlag2;
        D_80089120[1] = savedFlag1;
        if (flags != 0) {
            arg0[0x3E8] = 0;
            *(f32 *) (arg0 + 0x26C) = D_800A3688;
        } else {
            arg0[0x3E8] = 1;
            *(f32 *) (arg0 + 0x26C) += (1.0f - *(f32 *) (arg0 + 0x26C)) * D_800A368C;
        }
        *(f32 *) (arg0 + 0x2F8) = probe.x;
        if (*(s32 *) (arg0 + 0x2C) != 0x100) {
            if (*(s32 *) (arg0 + 0x5F0) & 0x800) {
                *(f32 *) (arg0 + 0x2FC) = probe.y - *(f32 *) (arg0 + 0x18C);
            } else {
                *(f32 *) (arg0 + 0x2FC) = probe.y;
            }
        }
        *(f32 *) (arg0 + 0x300) = probe.z;
        if (D_800BE9F0 != 0x1B && flags != 0 && *(s32 *) (arg0 + 0x2C) != 0x100) {
            f32 height;
            func_1510E8BC(0, 0, &height, 0, 0, 0, *(f32 *) (arg0 + 0x2F8), *(f32 *) (arg0 + 0x2FC),
                          *(f32 *) (arg0 + 0x300), *(f32 *) (arg0 + 0x308), 0, 0, D_800A3690,
                          *(f32 *) (arg0 + 0x2FC), 1);
            if (*(f32 *) (arg0 + 0x2FC) < height + 40.0f) {
                *(f32 *) (arg0 + 0x2FC) = height + 40.0f;
            }
        }
    } else {
        arg0[0x3E8] = 1;
    }
    func_151236D0(arg0);
}
void func_15123A54(u8 *);
void func_1512C150(void *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_1512C068(u8 *arg0) {
    f32 temp_fa0;
    f32 temp_fv0;
    f32 temp_fv1;
    f32 var_fa1;
    s32 temp_v0;

    if (*(f32 *)(arg0 + 0x390) < 180.0f) {
        var_fa1 = 2.0f;
    } else {
        var_fa1 = -2.0f;
    }
    temp_v0 = *(s32 *)(arg0 + 0x2C);
    if ((temp_v0 != 0x80) && (temp_v0 != 0x40)) {
        temp_fv1 = *(f32 *)(arg0 + 0x2F8) - *(f32 *)(arg0 + 0x2BC);
        temp_fa0 = *(f32 *)(arg0 + 0x300) - *(f32 *)(arg0 + 0x2C4);
        temp_fv0 = sqrtf((temp_fv1 * temp_fv1) + (temp_fa0 * temp_fa0));
        *(f32 *)(arg0 + 0x370) = temp_fv0;
        if (temp_fv0 < 42.0f) {
            *(f32 *)(arg0 + 0x384) = *(f32 *)(arg0 + 0x37C) - 45.0f * var_fa1;
            *(f32 *)(arg0 + 0x5CC) = 0.0f;
            func_15123A54(arg0);
            *(s32 *)(arg0 + 0x240) |= 2;
        }
    }
    func_1512C150(arg0);
}
f32 func_15048A70(f32, f32);                        /* extern */
extern f32 D_800A3694;
extern f32 D_800A3698;

void func_1512C150(void *arg0) {
    f32 temp_fv0;

    *(f32 *)((u8 *)arg0 + 0x5CC) = (f32) (*(f32 *)((u8 *)arg0 + 0x5CC) + D_800A3694);
    temp_fv0 = *(f32 *)((u8 *)arg0 + 0x5CC);
    if (temp_fv0 > 1.0f) {
        *(f32 *)((u8 *)arg0 + 0x5CC) = 1.0f;
    } else {
        *(f32 *)((u8 *)arg0 + 0x5CC) = temp_fv0;
    }
    if (*(f32 *)((u8 *)arg0 + 0x5CC) == 1.0f) {
        *(f32 *)((u8 *)arg0 + 0x384) = (f32) D_800A3698;
        *(s32 *)((u8 *)arg0 + 0x240) = (s32) (*(s32 *)((u8 *)arg0 + 0x240) & ~2);
        return;
    }
    temp_fv0 = func_15048A70(*(f32 *)((u8 *)arg0 + 0x384),
                            *(f32 *)((u8 *)arg0 + 0x37C));
    *(f32 *)((u8 *)arg0 + 0x384) =
        (temp_fv0 * *(f32 *)((u8 *)arg0 + 0x5CC)) +
        *(f32 *)((u8 *)arg0 + 0x384);
}
void func_1512C200(s32 arg0) {

}
typedef union GameC20CVector {
    f32 value[3];
    u32 bits[3];
} GameC20CVector;

typedef struct GameC20CActor {
    u8 pad0[0x2A4];
    GameC20CVector previous;
    u8 pad2B0[0x48];
    GameC20CVector current;
    u8 pad304[0x78];
    f32 fallback_angle;
    u8 pad380[0x5B0];
    f32 angle;
    u8 pad934[4];
    f32 radius;
    GameC20CVector anchor;
    u8 pending;
} GameC20CActor;

void func_15048758(f32 *);
void func_15049148(void *, f32, void *);
void func_150491EC(void *, void *, void *);
void func_1508EF80(f32 *, f32 *, f32, f32 *);

void func_1512C20C(GameC20CActor *arg0) {

    if (arg0->pending) {
        f32 distance;
        GameC20CVector point;
        GameC20CVector direction;
        GameC20CVector unused;
        f32 delta;
        GameC20CVector previous;
        f32 opposite;

        distance = sqrtf((arg0->current.value[2] - arg0->anchor.value[2]) * (arg0->current.value[2] - arg0->anchor.value[2]) + (arg0->current.value[0] - arg0->anchor.value[0]) * (arg0->current.value[0] - arg0->anchor.value[0]));
        point = arg0->current;
        if (distance < arg0->radius) {
            f32 angle;

            previous = arg0->previous;
            previous.value[1] = 0.0f;
            point.value[1] = 0.0f;
            arg0->anchor.value[1] = 0.0f;
            func_150491EC(&arg0->anchor, &point, &direction);
            opposite = func_15048FC8(direction.value) - 180.0f;
            func_15048758(&opposite);
            func_150491EC(&previous, &point, &unused);
            func_15049148(&direction, arg0->radius, &direction);
            point.value[0] = direction.value[0] + arg0->anchor.value[0];
            point.value[1] = 0.0f;
            point.value[2] = direction.value[2] + arg0->anchor.value[2];
            distance = sqrtf((previous.value[2] - point.value[2]) * (previous.value[2] - point.value[2]) +
                             (previous.value[0] - point.value[0]) * (previous.value[0] - point.value[0]));
            func_15048F90(&point, &previous, &direction);
            angle = func_15048FC8(direction.value);
            func_15048758(&angle);
            arg0->angle = angle;
            delta = func_15048A70(opposite, angle);
            if (fabsf(delta) < 35.0f) {
                if (delta <= 0.0f) {
                    delta = 5.0f;
                } else {
                    delta = -5.0f;
                }
                func_1508EF80(point.value, arg0->anchor.value, delta, point.value);
            }
            D_800895B0 = distance;
            point.value[1] = arg0->current.value[1];
            arg0->current = point;
        } else {
            D_800895B0 = 0.0f;
            arg0->angle = arg0->fallback_angle;
        }
    } else {
        D_800895B0 = 0.0f;
        arg0->angle = 0.0f;
    }
    arg0->pending = 0;
}

s32 func_1512C47C(s32 arg0) {
    return 1;
}
