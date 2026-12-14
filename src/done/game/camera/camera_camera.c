#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"

/*
 * Reviewed source unit: src/game/camera/camera_camera.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_beta_camera_rope_bee.md
 */

s32 func_150859AC(s16, s16);
typedef struct CameraCameraControl CameraCameraControl;
void func_15122C5C(CameraCameraControl *);
void func_15123568(CameraCameraControl *);

void func_1512C490(void *);
extern s32 D_80082FA0;
extern s32 D_800894B0;
extern f32 D_800A34D0;
extern s32 D_800BEA08;
extern u8 D_800BEAC0;
extern u8 D_800C35EA;
extern s32 D_800D2DB4;
extern u8 *D_800DBFF0;

typedef struct Func15122AE0Camera {
    /* 0x000 */ u8 unk_00[0x134];
    /* 0x134 */ s32 unk_134;
    /* 0x138 */ u8 unk_138[0x67C];
    /* 0x7B4 */ f32 unk_7B4;
} Func15122AE0Camera;

void func_15122AE0(void) {
    f32 scale = (f32)D_800BEA08 * D_800A34D0;
    s32 i;
    u8 *camera;

    for (i = 0; D_80082FA0 >= i; i = (s16)(i + 1)) {
        camera = D_800DBFF0 + i * 0x9A0;
        if (func_150859AC((s16)i, 0) != 0 || i == 0) {
            ((Func15122AE0Camera *)camera)->unk_7B4 = scale;
            if (D_800BEAC0 == 0 || D_800C35EA != 0 || D_800D2DB4 != 0) {
                func_151239CC(camera, 5);
                func_15122C5C(camera);
            } else {
                func_15123934(camera, 0x2000, 0, ((Func15122AE0Camera *)camera)->unk_134, 5);
                func_1512C490(camera);
            }
        }
    }
    D_800894B0++;
}
void func_15097798(s32);
void func_1510B128(s32, f32, f32, f32, f32);
void func_15123508(void *);
void func_15125394(void *);
void func_15125594(void *);
void func_151256BC(u8 *);
void func_15126138(u8 *);
void func_15127EB8(struct108 *);
void func_151283B8(void *);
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
void func_1512D980(void *);
void func_1512E8E0(void *);
void func_15125A6C(struct108 *);
void func_15125DB4(CameraCameraControl *);
void func_15125C40();
void func_151284C4();
void func_1512317C(u8 *);
void func_15125924(u8 *);
extern f32 D_800A34D4;
extern u16 **D_800BE728;
extern s32 D_800BE9F0;
extern u8 D_800DBFF4[];
extern u16 D_800BE710[];

typedef struct CameraCameraPlayerState {
    u8 unk_0[0x27];
    u8 unk_27;
    u8 unk_28[0x50];
    u8 unk_78;
    u8 unk_79[0x4];
    u8 unk_7D;
    u8 unk_7E[0x17];
    u8 unk_95;
    u8 unk_96[0x7E];
    s16 unk_114;
    u8 unk_116[0x4];
    u8 unk_11A;
    u8 unk_11B[0x5];
    u8 unk_120;
    u8 unk_121[0xF];
    Vec3f unk_130;
    Vec3f unk_13C;
    Vec3f unk_148;
    u8 unk_154[0xC];
    Vec3f unk_160;
    f32 unk_16C;
    f32 unk_170;
    f32 unk_174;
    f32 unk_178;
    f32 unk_17C;
    f32 unk_180;
    f32 unk_184;
    f32 unk_188;
    f32 unk_18C;
    s32 unk_190;
    u8 unk_194;
    u8 unk_195[0x2];
    u8 unk_197;
    u8 unk_198;
    u8 unk_199[0x13];
    u8 unk_1AC;
    u8 unk_1AD[0x6];
    u8 unk_1B3;
} CameraCameraPlayerState;

typedef struct CameraCameraTarget {
    u8 pad_0[0x14];
    f32 field_14;
    f32 field_18;
    f32 field_1C;
    u8 pad_20[0x8];
    f32 unk_28;
    u8 unk_2C[0x14];
    f32 field_40;
    u8 unk_44[0x21];
    u8 unk_65;
    u8 unk_66[0xE];
    u8 unk_74;
    u8 unk_75[0xF];
    u16 unk_84;
    u8 unk_86[0x27];
    u8 field_AD;
    u8 pad_AE[0x54];
    u8 field_102;
    u8 unk_103;
    u8 unk_104;
    u8 unk_105[0x13];
    f32 field_118;
    u8 unk_11C[0xAE];
    u8 unk_1CA;
    u8 unk_1CB[0x119];
    s16 unk_2E4;
    u8 unk_2E6[0x16];
    u8 unk_2FC;
    u8 unk_2FD[0x2F];
} CameraCameraTarget;

typedef struct CameraCameraBlend {
    u16 unk_0;
    Vec3f unk_4;
    Vec3f unk_10;
    f32 unk_1C;
    f32 unk_20;
    u8 unk_24[0x4];
    f32 unk_28;
    f32 unk_2C;
    u8 unk_30[0x4];
    f32 unk_34;
    f32 unk_38;
    f32 unk_3C;
    u16 unk_40;
    u8 unk_42[0x2];
} CameraCameraBlend;

struct CameraCameraControl {
    u8 unk_0[0x2C];
    s32 unk_2C;
    u8 unk_30[0x54];
    s32 unk_84;
    u8 unk_88[0x54];
    s32 unk_DC;
    u8 unk_E0[0xB0];
    f32 unk_190;
    u8 unk_194[0x4];
    f32 unk_198;
    f32 unk_19C;
    f32 unk_1A0;
    f32 unk_1A4;
    f32 unk_1A8;
    u8 unk_1AC[0x8];
    s16 unk_1B4;
    u8 unk_1B6[0x2A];
    s16 unk_1E0;
    u8 unk_1E2[0x5A];
    u8 unk_23C;
    u8 unk_23D;
    u8 unk_23E;
    u8 unk_23F[0x19];
    f32 unk_258;
    u8 unk_25C[0x3C];
    s16 unk_298;
    u8 unk_29A[0xA];
    f32 unk_2A4;
    f32 unk_2A8;
    f32 unk_2AC;
    u8 unk_2B0[0xC];
    Vec3f unk_2BC;
    Vec3f unk_2C8;
    u8 unk_2D4[0xC];
    Vec3f unk_2E0;
    Vec3f unk_2EC;
    Vec3f unk_2F8;
    Vec3f unk_304;
    u8 unk_310[0x38];
    f32 unk_348;
    u8 unk_34C[0x8];
    f32 unk_354;
    f32 unk_358;
    f32 unk_35C;
    u8 unk_360[0x8];
    s16 unk_368;
    u16 unk_36A;
    u16 *unk_36C;
    f32 unk_370;
    f32 unk_374;
    u8 unk_378[0x4];
    f32 unk_37C;
    u8 unk_380[0x10];
    f32 unk_390;
    u8 unk_394[0x8];
    f32 unk_39C;
    u8 unk_3A0[0x8];
    f32 unk_3A8;
    u8 unk_3AC[0x8];
    f32 unk_3B4;
    f32 unk_3B8;
    u8 unk_3BC[0x14];
    CameraCameraTarget *unk_3D0;
    CameraCameraPlayerState *unk_3D4;
    u8 unk_3D8[0x10];
    u8 unk_3E8;
    u8 unk_3E9[0x1FF];
    f32 unk_5E8;
    u8 unk_5EC[0x4];
    s32 unk_5F0;
    u8 unk_5F4[0x8];
    s16 unk_5FC;
    u8 unk_5FE[0x2];
    u8 unk_600;
    u8 unk_601[0x3];
    f32 unk_604;
    u8 unk_608[0x54];
    f32 unk_65C;
    f32 unk_660;
    u8 unk_664[0x64];
    s32 unk_6C8;
    u8 unk_6CC[0x2C];
    f32 unk_6F8;
    u32 unk_6FC;
    u8 unk_700[0x3C];
    s16 unk_73C;
    u8 unk_73E[0x76];
    f32 unk_7B4;
    s32 unk_7B8;
    u8 unk_7BC[0x4];
    f32 unk_7C0;
    u8 unk_7C4[0x1C];
    f32 unk_7E0;
    u8 unk_7E4[0x10];
    CameraCameraBlend unk_7F4;
    f32 unk_838;
    f32 unk_83C;
    s16 unk_840;
    u8 unk_842[0x2];
    f32 unk_844;
    u8 unk_848[0x2];
    s16 unk_84A;
    u8 unk_84C[0x94];
    f32 unk_8E0;
    u8 unk_8E4;
    u8 unk_8E5[0x3];
    s32 unk_8E8;
    u8 unk_8EC;
    u8 unk_8ED[0x33];
    u16 unk_920;
    u8 unk_922[0xA];
    u8 unk_92C;
    u8 unk_92D[0x37];
    f32 unk_964;
    f32 unk_968;
    u8 unk_96C[0x8];
    f32 unk_974;
    f32 unk_978;
    u8 unk_97C[0x8];
    f32 unk_984;
    f32 unk_988;
};

void func_15122C5C(CameraCameraControl *arg0) {
    f32 var_fv0;
    f32 blend;
    f32 x;
    f32 y;
    s32 flags;

    if (arg0->unk_23C) {
        arg0->unk_2E0 = arg0->unk_2BC;
        arg0->unk_2EC = arg0->unk_2F8;
    }
    if (arg0->unk_3D4 != NULL && arg0->unk_73C != 3 && (arg0->unk_2C != 0x100 || arg0->unk_73C != 0)) {
        arg0->unk_23E = arg0->unk_3D4->unk_78;
    }
    if (D_800DBFF4[arg0->unk_23D] != 4) {
        arg0->unk_5F0 &= ~4;
    }
    if (!(arg0->unk_2C & 0x400000)) {
        arg0->unk_2BC = arg0->unk_2E0;
        arg0->unk_2F8 = arg0->unk_2EC;
    }
    arg0->unk_36C = D_800BE728[arg0->unk_23D];
    arg0->unk_36A = D_800BE710[arg0->unk_23D];
    arg0->unk_304 = arg0->unk_2F8;
    arg0->unk_358 = arg0->unk_35C;
    arg0->unk_2C8 = arg0->unk_2BC;
    if (arg0->unk_23C) {
        arg0->unk_19C = arg0->unk_1A4;
        arg0->unk_1A0 = arg0->unk_1A8;
    } else {
        x = arg0->unk_19C;
        y = arg0->unk_1A0;
        blend = D_800A34D4;
        arg0->unk_19C += (arg0->unk_1A4 - x) * blend;
        arg0->unk_1A0 += (arg0->unk_1A8 - y) * blend;
    }
    if (arg0->unk_2C & 0x100) {
        var_fv0 = 16.0f;
    } else {
        var_fv0 = 0.0f;
    }
    func_1510B128(arg0->unk_23D, arg0->unk_19C, arg0->unk_1A0, D_800BE628[arg0->unk_23D].field84, var_fv0);
    func_15097798(arg0->unk_23D);
    func_15125A6C((struct108 *)arg0);
    func_15128CB0(arg0);
    func_15125DB4(arg0);
    if (arg0->unk_3D4->unk_120 != 0 && arg0->unk_3D4->unk_197 != 0) {
        func_15127EB8((struct108 *)arg0);
    }
    if (func_15128540((u8 *)arg0) == 0) {
        flags = arg0->unk_84;
        if ((flags & 0x08000000) && !(flags & 0x400)) {
            func_1512E8E0(arg0);
        }
        func_15130230(arg0, (void *)D_800BE9F0);
        func_15126138((u8 *)arg0);
        func_15125C40(arg0);
        func_15128680((s32)arg0);
        func_1512317C((u8 *)arg0);
        func_15125394(arg0);
        flags = arg0->unk_84;
        if (!(flags & 0x08000000) && !(flags & 0x400)) {
            func_1512E8E0(arg0);
        }
        func_15123568(arg0);
        func_1512C200((s32)arg0);
        func_15125924((u8 *)arg0);
        func_151283B8(arg0);
        if (arg0->unk_23C) {
            func_15125594(arg0);
            func_15123070((struct108 *)arg0);
            func_151283B8(arg0);
            func_151283B8(arg0);
        }
        func_15123508(arg0);
        if ((arg0->unk_84 & 2) && arg0->unk_3D4->unk_120 == 0) {
            func_1512D390(arg0);
        }
        func_15125594(arg0);
        func_151256BC((u8 *)arg0);
        func_1512D980(arg0);
        func_1512C068(arg0);
        func_1512B100(arg0);
        func_1512C20C(arg0);
        func_1512BB10(arg0);
        if (arg0->unk_23C) {
            func_1512C068(arg0);
            func_1512B100(arg0);
            func_1512C20C(arg0);
            func_1512BB10(arg0);
        }
        func_15125594(arg0);
        func_15123070((struct108 *)arg0);
        if (arg0->unk_7F4.unk_0 == 0) {
            func_151287E0(arg0, NULL, NULL);
        }
        func_1512C150(arg0);
        func_151284C4(arg0);
    }
}

void func_15123070(struct108 *arg0) {
    f32 temp_f0;
    struct17 tmp;

    if ((arg0->unk6C8 != 0) && ((arg0->unk6FC == 10) || (arg0->unk6FC == 14))) {
        f32 hi = 360.0f;
        func_15048F90(&arg0->unk618, &arg0->unk2A4, &tmp);
        arg0->unk390 = arg0->unk37C - func_15048FC8(&tmp.unk0);
    } else {
        temp_f0 = (arg0->unk3D0->unk40 - arg0->unk37C) - 180.0f;
        if (temp_f0 < 0.0f) {
            do {
                temp_f0 += 360.0f;
            } while (temp_f0 < 0.0f);
        }
        arg0->unk390 = temp_f0;
    }
    if (arg0->unk390 < -360.0f) {
        do {
            arg0->unk390 += 360.0f;
        } while (arg0->unk390 < -360.0f);
    }
}
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
void func_1511FC60(void *);
s32 func_15125490(void *);

typedef struct Func1512317CTarget {
    /* 0x000 */ u8 unk_00[0x28];
    /* 0x028 */ f32 unk_28;
    /* 0x02C */ u8 unk_2C[0x10];
    /* 0x03C */ f32 unk_3C;
    /* 0x040 */ u8 unk_40[0x25];
    /* 0x065 */ u8 unk_65;
    /* 0x066 */ u8 unk_66[0x47];
    /* 0x0AD */ u8 unk_AD;
    /* 0x0AE */ u8 unk_AE[0x56];
    /* 0x104 */ u8 unk_104;
} Func1512317CTarget;

typedef struct Func1512317CArg0 {
    /* 0x000 */ u8 unk_00[0x2C];
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ u8 unk_30[0x54];
    /* 0x084 */ s32 unk_84;
    /* 0x088 */ u8 unk_88[0xAC];
    /* 0x134 */ s32 unk_134;
    /* 0x138 */ u8 unk_138[0x106];
    /* 0x23E */ u8 unk_23E;
    /* 0x23F */ u8 unk_23F[0x12B];
    /* 0x36A */ u16 unk_36A;
    /* 0x36C */ u16 *unk_36C;
    /* 0x370 */ u8 unk_370[0x60];
    /* 0x3D0 */ u8 *unk_3D0;
    /* 0x3D4 */ u8 *unk_3D4;
    /* 0x3D8 */ u8 unk_3D8[0x218];
    /* 0x5F0 */ s32 unk_5F0;
    /* 0x5F4 */ u8 unk_5F4[0x4];
    /* 0x5F8 */ s16 unk_5F8;
    /* 0x5FA */ u8 unk_5FA[0x2];
    /* 0x5FC */ s16 unk_5FC;
    /* 0x5FE */ u8 unk_5FE[0x13E];
    /* 0x73C */ s16 unk_73C;
    /* 0x73E */ u8 unk_73E[0xE];
    /* 0x74C */ f32 unk_74C;
    /* 0x750 */ u8 unk_750[0x4];
    /* 0x754 */ f32 unk_754;
    /* 0x758 */ u8 unk_758[0x44];
    /* 0x79C */ f32 unk_79C;
    /* 0x7A0 */ f32 unk_7A0;
    /* 0x7A4 */ u8 unk_7A4[0x10];
    /* 0x7B4 */ f32 unk_7B4;
} Func1512317CArg0;

typedef struct Func1512317CArg0Unk3D4 {
    /* 0x00 */ u8 unk_00[0x9C];
    /* 0x9C */ s32 unk_9C;
} Func1512317CArg0Unk3D4;

void func_1512317C(u8 *arg0) {
    u8 *target;
    u8 *other;
    u16 *status;
    s32 first_flag;
    s32 second_flag;
    s32 special;
    s32 blocked;

    target = ((Func1512317CArg0 *)arg0)->unk_3D0;
    first_flag = ((Func1512317CArg0 *)arg0)->unk_5F0 & 0x100;
    second_flag = ((Func1512317CArg0 *)arg0)->unk_5F0 & 0x200;
    special = ((Func1512317CTarget *)target)->unk_104 != 0 && ((Func1512317CArg0 *)arg0)->unk_23E != 9 && ((Func1512317CArg0 *)arg0)->unk_23E != 0x38 && ((Func1512317CArg0 *)arg0)->unk_23E != 0x39 &&
        ((Func1512317CArg0 *)arg0)->unk_23E != 0x3B && ((Func1512317CArg0 *)arg0)->unk_23E != 0x37 && ((Func1512317CArg0 *)arg0)->unk_23E != 0x15 && ((Func1512317CArg0 *)arg0)->unk_23E != 0x26 && ((Func1512317CArg0 *)arg0)->unk_23E != 0x3A;
    blocked = (((Func1512317CArg0 *)arg0)->unk_2C & 0x80) != 0 ||
        (((Func1512317CArg0 *)arg0)->unk_84 & 0x1000000) != 0 ||
        (((Func1512317CTarget *)target)->unk_28 != 0.0f && ((Func1512317CTarget *)target)->unk_AD == 0 &&
         ((Func1512317CArg0Unk3D4 *)((Func1512317CArg0 *)arg0)->unk_3D4)->unk_9C == 0 &&
         first_flag == 0 && second_flag == 0 && ((Func1512317CArg0 *)arg0)->unk_23E != 3) ||
        (((Func1512317CTarget *)target)->unk_65 != 0 && first_flag == 0 && second_flag == 0) ||
        special != 0 || func_15125490(arg0) != 0 ||
        (target = ((Func1512317CArg0 *)arg0)->unk_3D0)[0x1CA] == 0 ||
        (((other = ((Func1512317CArg0 *)arg0)->unk_3D4)[0x4E] & 0xF) == 1 && ((Func1512317CTarget *)target)->unk_3C > 15.0f) ||
        other[0x1AC] != 0;
    if ((*((Func1512317CArg0 *)arg0)->unk_36C & 0x10) && blocked == 0) {
        if ((((Func1512317CArg0 *)arg0)->unk_36A & 0x10) &&
            func_15123934(arg0, 0x100, 4, ((Func1512317CArg0 *)arg0)->unk_134, 1) != 0) {
            func_1511FC60(arg0);
        }
    } else {
        if (((Func1512317CArg0 *)arg0)->unk_2C == 0x100 && ((Func1512317CArg0 *)arg0)->unk_73C == 0) {
            func_151239CC(arg0, 1);
            ((Func1512317CArg0 *)arg0)->unk_3D4[0x198] = 0;
            ((Func1512317CArg0 *)arg0)->unk_3D4[0x197] = 0;
            status = ((Func1512317CArg0 *)arg0)->unk_36C;
            ((Func1512317CArg0 *)arg0)->unk_5F8 = 1;
            ((Func1512317CArg0 *)arg0)->unk_5FC = 2;
            ((Func1512317CArg0 *)arg0)->unk_36A &= ~0x10;
            *status &= ~0x10;
        }
        if (((Func1512317CArg0 *)arg0)->unk_2C == 0x100 || ((Func1512317CArg0 *)arg0)->unk_73C != 0) {
            status = ((Func1512317CArg0 *)arg0)->unk_36C;
            ((Func1512317CArg0 *)arg0)->unk_36A &= ~0x10;
            *status &= ~0x10;
        }
        ((Func1512317CArg0 *)arg0)->unk_3D4[0x198] = ((Func1512317CArg0 *)arg0)->unk_73C;
        if (((Func1512317CArg0 *)arg0)->unk_73C != 0 || ((Func1512317CArg0 *)arg0)->unk_73C == 3) {
            func_150495B0(&((Func1512317CArg0 *)arg0)->unk_74C, 0.0f, &((Func1512317CArg0 *)arg0)->unk_79C,
                4.0f, 9.0f, ((Func1512317CArg0 *)arg0)->unk_7B4);
            func_150495B0(&((Func1512317CArg0 *)arg0)->unk_754, 0.0f, &((Func1512317CArg0 *)arg0)->unk_7A0,
                4.0f, 9.0f, ((Func1512317CArg0 *)arg0)->unk_7B4);
        }
        if (((Func1512317CArg0 *)arg0)->unk_2C != 0x100 && ((Func1512317CArg0 *)arg0)->unk_73C != 0) {
            ((Func1512317CArg0 *)arg0)->unk_73C = 0;
        }
    }
}
typedef struct Func15123508Arg0 {
    /* 0x000 */ u8 unk_00[0x84];
    /* 0x084 */ s32 unk_84;
    /* 0x088 */ u8 unk_88[0x2E2];
    /* 0x36A */ u16 unk_36A;
    /* 0x36C */ u8 unk_36C[0x32C];
    /* 0x698 */ s32 unk_698;
    /* 0x69C */ u8 unk_69C[0x14];
    /* 0x6B0 */ s32 unk_6B0;
} Func15123508Arg0;

void func_15123508(void *arg0) {
    if (((Func15123508Arg0 *)arg0)->unk_84 & 2) {
        if ((((Func15123508Arg0 *)arg0)->unk_36A & 2) && (((Func15123508Arg0 *)arg0)->unk_698 == 0)) {
            ((Func15123508Arg0 *)arg0)->unk_6B0 = -1;
        }
        if ((((Func15123508Arg0 *)arg0)->unk_36A & 1) && (((Func15123508Arg0 *)arg0)->unk_698 == 0)) {
            ((Func15123508Arg0 *)arg0)->unk_6B0 = 1;
        }
    }
}
void func_15124B18(u8 *);
void func_15125608(f32 *);
extern f32 D_800A34D8;
extern s32 D_800BE9E4;

void func_15123568(CameraCameraControl *arg0) {
    if (arg0->unk_3D4->unk_120 == 4 && arg0->unk_2C != 0x40 && arg0->unk_92C == 0) {
        arg0->unk_7C0 = D_800A34D8;
        arg0->unk_1B4 = 1;
        func_15124B18((u8 *)arg0);
        arg0->unk_198 = 0.0f;
        arg0->unk_190 = 0.0f;
        return;
    }
    if (arg0->unk_7B8 > 0) {
        arg0->unk_7B8 -= D_800BE9E4;
        if (arg0->unk_7B8 < 0) {
            arg0->unk_7B8 = 0;
        }
    } else if ((arg0->unk_84 & 4) && (arg0->unk_36A & 8) && arg0->unk_DC != 4 &&
               (arg0->unk_6C8 == 0 || arg0->unk_6FC == 4) &&
               // RULE-EXCEPTION: redundant test, the reference tests unk_1B4 != 1 after the field_AD test and again before the loop (0x15123650, 0x1512365C, 0x1512366C)
               (arg0->unk_3D0->field_AD != 1 || arg0->unk_1B4 != 1)) {
        // RULE-EXCEPTION: once-used flag, register-only (tier B; an inverted flag `atFirst = arg0->unk_1B4 == 1; if (!atFirst)` also scores 0): testing arg0->unk_1B4 directly moves the constant 1 from $a1 to $v1 at 0x151235A8 (li a1,1) and scores 230; a block-scoped index local scores 40
        s32 canCycle = arg0->unk_1B4 != 1;

        if (canCycle) {
            do {
                arg0->unk_1B4 -= 1;
                if (arg0->unk_1B4 <= 0) {
                    arg0->unk_1B4 = 3;
                }
            } while (!((1 << arg0->unk_1B4) & arg0->unk_1E0));
            func_15124B18((u8 *)arg0);
            func_15125608((f32 *)arg0);
            arg0->unk_7B8 = 0x14;
        }
    }
}
void func_1515BA10(s32);
void func_1515BA1C(s16);
void func_1515BA48(s32);
void func_1515BA54(s16);
void func_1515BA80(s16);
void func_1515BAAC(s16);

typedef struct Func151236D0Arg0 {
    /* 0x000 */ u8 unk_00[0x2C];
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ u8 unk_30[0x20C];
    /* 0x23C */ u8 unk_23C;
    /* 0x23D */ u8 unk_23D;
    /* 0x23E */ u8 unk_23E[0xBE];
    /* 0x2FC */ f32 unk_2FC;
    /* 0x300 */ u8 unk_300[0x60];
    /* 0x360 */ f32 unk_360;
    /* 0x364 */ u8 unk_364[0x6C];
    /* 0x3D0 */ u8 *unk_3D0;
    /* 0x3D4 */ void *unk_3D4;
    /* 0x3D8 */ u8 unk_3D8[0x218];
    /* 0x5F0 */ s32 unk_5F0;
    /* 0x5F4 */ u8 unk_5F4[0x1BC];
    /* 0x7B0 */ f32 unk_7B0;
} Func151236D0Arg0;

typedef struct Func151236D0Ptr {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ u8 unk_0A[0xC];
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17[0x7E];
    /* 0x95 */ u8 unk_95;
    /* 0x96 */ u8 unk_96[0x6];
    /* 0x9C */ s32 unk_9C;
} Func151236D0Ptr;

typedef struct Func151236D0Arg0Unk3D0 {
    /* 0x000 */ u8 unk_00[0x28];
    /* 0x028 */ f32 unk_28;
    /* 0x02C */ u8 unk_2C[0x10B];
    /* 0x137 */ u8 unk_137;
} Func151236D0Arg0Unk3D0;

typedef struct Func151236D0Arg0Unk3D4 {
    /* 0x00 */ u8 unk_00[0x4E];
    /* 0x4E */ u8 unk_4E;
} Func151236D0Arg0Unk3D4;

void func_151236D0(u8 *arg0) {
    s32 isSet;
    void *ptr;

    ptr = ((Func151236D0Arg0 *)arg0)->unk_3D4;
    isSet = ((Func151236D0Arg0 *)arg0)->unk_5F0 & 1;
    if (ptr != NULL) {
        if (((Func151236D0Ptr *)ptr)->unk_9C != 0 || (((Func151236D0Ptr *)ptr)->unk_95 != 0 && ((Func151236D0Arg0Unk3D0 *)((Func151236D0Arg0 *)arg0)->unk_3D0)->unk_137 == 0)) {
            ((Func151236D0Arg0 *)arg0)->unk_5F0 |= 0x40;
        } else {
            ((Func151236D0Arg0 *)arg0)->unk_5F0 &= ~0x40;
        }
        if (((Func151236D0Arg0Unk3D0 *)((Func151236D0Arg0 *)arg0)->unk_3D0)->unk_28 == 0.0f) {
            ((Func151236D0Arg0 *)arg0)->unk_5F0 &= ~0x400;
        }
        ptr = ((Func151236D0Arg0 *)arg0)->unk_3D4;
        if (((Func151236D0Ptr *)ptr)->unk_08 != 0 && ((Func151236D0Ptr *)ptr)->unk_16 == 0) {
            ((Func151236D0Arg0 *)arg0)->unk_5F0 |= 8;
        } else {
            ((Func151236D0Arg0 *)arg0)->unk_5F0 &= ~8;
        }
        if (((Func151236D0Arg0Unk3D4 *)(*(u8 * *)&((Func151236D0Arg0 *)arg0)->unk_3D4))->unk_4E == 2) {
            ((Func151236D0Arg0 *)arg0)->unk_5F0 |= 0x80;
        } else {
            ((Func151236D0Arg0 *)arg0)->unk_5F0 &= ~0x80;
        }
    }
    if (((Func151236D0Arg0 *)arg0)->unk_2FC <= ((Func151236D0Arg0 *)arg0)->unk_360 && ((Func151236D0Arg0 *)arg0)->unk_2C != 0x100) {
        ((Func151236D0Arg0 *)arg0)->unk_5F0 |= 1;
    } else {
        ((Func151236D0Arg0 *)arg0)->unk_5F0 &= ~1;
    }
    if (((Func151236D0Arg0 *)arg0)->unk_23C != 0) {
        if (((Func151236D0Arg0 *)arg0)->unk_5F0 & 1) {
            func_1515BA80(((Func151236D0Arg0 *)arg0)->unk_23D);
            return;
        }
        func_1515BA48(((Func151236D0Arg0 *)arg0)->unk_23D);
        ((Func151236D0Arg0 *)arg0)->unk_7B0 = 0.0f;
        return;
    }
    if (!isSet && (((Func151236D0Arg0 *)arg0)->unk_5F0 & 1)) {
        if ((((Func151236D0Arg0 *)arg0)->unk_5F0 & 4) || (((Func151236D0Arg0 *)arg0)->unk_2C & 0x40000)) {
            func_1515BA80(((Func151236D0Arg0 *)arg0)->unk_23D);
            return;
        }
        func_1515BAAC(((Func151236D0Arg0 *)arg0)->unk_23D);
        return;
    }
    if (isSet && !(((Func151236D0Arg0 *)arg0)->unk_5F0 & 1)) {
        if ((((Func151236D0Arg0 *)arg0)->unk_5F0 & 4) || (((Func151236D0Arg0 *)arg0)->unk_2C & 0x40000)) {
            func_1515BA48(((Func151236D0Arg0 *)arg0)->unk_23D);
            ((Func151236D0Arg0 *)arg0)->unk_7B0 = 0.0f;
            return;
        }
        func_1515BA54(((Func151236D0Arg0 *)arg0)->unk_23D);
        func_15124B18(arg0);
        return;
    }
    if (((Func151236D0Arg0 *)arg0)->unk_5F0 & 1) {
        func_1515BA1C(((Func151236D0Arg0 *)arg0)->unk_23D);
        return;
    }
    func_1515BA10(((Func151236D0Arg0 *)arg0)->unk_23D);
}
void func_15125394(void *);

typedef struct Func15123934TempV1 {
    /* 0x000 */ u8 unk_00[0x2];
    /* 0x002 */ u16 unk_02;
    /* 0x004 */ u8 unk_04[0x1B2];
    /* 0x1B6 */ s16 unk_1B6;
    /* 0x1B8 */ u8 unk_1B8[0x2A];
    /* 0x1E2 */ s16 unk_1E2;
    /* 0x1E4 */ u8 unk_1E4[0x28];
    /* 0x20C */ s16 unk_20C;
} Func15123934TempV1;

typedef struct Func15123934TempV0 {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ s32 unk_30;
    /* 0x034 */ u8 unk_34[0x54];
    /* 0x088 */ s32 unk_88;
    /* 0x08C */ u8 unk_8C[0x54];
    /* 0x0E0 */ s32 unk_E0;
    /* 0x0E4 */ u8 unk_E4[0x54];
    /* 0x138 */ s32 unk_138;
} Func15123934TempV0;

typedef struct Func15123934Arg0 {
    /* 0x000 */ u8 unk_00[0x2C];
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ u8 unk_30[0x54];
    /* 0x084 */ s32 unk_84;
    /* 0x088 */ u8 unk_88[0x54];
    /* 0x0DC */ s32 unk_DC;
    /* 0x0E0 */ u8 unk_E0[0x54];
    /* 0x134 */ s32 unk_134;
    /* 0x138 */ u8 unk_138[0x7C];
    /* 0x1B4 */ s16 unk_1B4;
    /* 0x1B6 */ u8 unk_1B6[0x2A];
    /* 0x1E0 */ s16 unk_1E0;
} Func15123934Arg0;

s32 func_15123934(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 *temp_v0;
    u8 *temp_v1;

    temp_v1 = (u8 *)arg0 + (arg4 * 2);
    if (((Func15123934TempV1 *)temp_v1)->unk_20C == 0) {
        ((Func15123934TempV1 *)temp_v1)->unk_02 = *(u16 *)arg0;
        temp_v0 = (u8 *)arg0 + (arg4 * 4);
        ((Func15123934TempV0 *)temp_v0)->unk_30 = ((Func15123934Arg0 *)arg0)->unk_2C;
        ((Func15123934TempV0 *)temp_v0)->unk_88 = ((Func15123934Arg0 *)arg0)->unk_84;
        ((Func15123934TempV0 *)temp_v0)->unk_E0 = ((Func15123934Arg0 *)arg0)->unk_DC;
        ((Func15123934TempV0 *)temp_v0)->unk_138 = ((Func15123934Arg0 *)arg0)->unk_134;
        ((Func15123934TempV1 *)temp_v1)->unk_1B6 = ((Func15123934Arg0 *)arg0)->unk_1B4;
        ((Func15123934TempV1 *)temp_v1)->unk_1E2 = ((Func15123934Arg0 *)arg0)->unk_1E0;
        ((Func15123934Arg0 *)arg0)->unk_2C = arg1;
        ((Func15123934Arg0 *)arg0)->unk_DC = arg2;
        ((Func15123934Arg0 *)arg0)->unk_134 = arg3;
        ((Func15123934TempV1 *)temp_v1)->unk_20C = 1;
        func_15125394(arg0);
        return 1;
    }
    return 0;
}
s32 func_151239CC(void *arg0, s32 arg1) {
    if (*(s16 *)((u8 *)arg0 + (arg1 * 2) + 0x20C) != 0) {
        *(u16 *)arg0 = *(u16 *)((u8 *)arg0 + (arg1 * 2) + 2);
        ((Func15123934Arg0 *)arg0)->unk_2C = *(s32 *)((u8 *)arg0 + (arg1 * 4) + 0x30);
        ((Func15123934Arg0 *)arg0)->unk_DC = *(s32 *)((u8 *)arg0 + (arg1 * 4) + 0xE0);
        ((Func15123934Arg0 *)arg0)->unk_84 = *(s32 *)((u8 *)arg0 + (arg1 * 4) + 0x88);
        ((Func15123934Arg0 *)arg0)->unk_134 = *(s32 *)((u8 *)arg0 + (arg1 * 4) + 0x138);
        ((Func15123934Arg0 *)arg0)->unk_1B4 = *(s16 *)((u8 *)arg0 + (arg1 * 2) + 0x1B6);
        ((Func15123934Arg0 *)arg0)->unk_1E0 = *(s16 *)((u8 *)arg0 + (arg1 * 2) + 0x1E2);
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
extern u8 D_800C3671;
extern f32 D_800895B0;
extern f32 D_800A34DC;
extern f32 D_800A34E0;
extern f32 D_800A34E4;
extern f32 D_800A34E8;
extern f32 D_800A34EC;
extern f32 D_800A34F0;
extern f32 D_800A34F4;
extern f32 D_800A34F8;
extern u8 D_800BE616;
extern u8 D_800BEA0C;
extern f32 D_800DC000;

void func_15123A54(CameraCameraControl *arg0) {
    f32 angle;
    f32 saved_distance;

    saved_distance = arg0->unk_374;
    arg0->unk_600 = 0;
    arg0->unk_604 = arg0->unk_374;
    if (D_800C3671 == 0) {
        if (arg0->unk_6F8 != 0.0f) {
            arg0->unk_374 = (arg0->unk_6F8 < arg0->unk_374) ? arg0->unk_6F8 : arg0->unk_374;
        }
        if (arg0->unk_23C == 0) {
            if ((arg0->unk_5F0 & 0x10) && (*arg0->unk_36C & 0x10)) {
                arg0->unk_374 = 130.0f;
            }
            if ((arg0->unk_73C == 0) && (arg0->unk_5F0 & 0x40)) {
                arg0->unk_374 = 420.0f;
            }
            if (arg0->unk_2C & 0x403) {
                if (arg0->unk_36A & 4) {
                    arg0->unk_8E4 = 1;
                    arg0->unk_8E8 = 0xB4;
                    arg0->unk_8E0 = 0.0f;
                } else if ((*arg0->unk_36C & 4) || arg0->unk_8E4) {
                    if (arg0->unk_8E4 && (*arg0->unk_36C & 4)) {
                        arg0->unk_8E4 += D_800BEA08;
                        arg0->unk_8E4 = (arg0->unk_8E4 >= 0x10) ? 0xF : arg0->unk_8E4;
                    }
                    if (arg0->unk_8E4 == 0xF) {
                        arg0->unk_8EC = 1;
                        arg0->unk_7B8 = 0x14;
                        arg0->unk_374 = 300.0f;
                        arg0->unk_348 = 150.0f;
                        func_15049688(&arg0->unk_37C, arg0->unk_3D0->field_40 - 180.0f, &arg0->unk_8E0, 1.5f, 2.0f, arg0->unk_7B4);
                        if (!(*arg0->unk_36C & 4)) {
                            arg0->unk_8E4 = 0;
                        }
                    } else {
                        func_15049688(&arg0->unk_37C, arg0->unk_3D0->field_40 - 180.0f, &arg0->unk_8E0, 2.0f, 4.0f, arg0->unk_7B4);
                    }
                    arg0->unk_39C = arg0->unk_37C * D_800A34DC;
                    if ((arg0->unk_8E4 < 0xF) && !(*arg0->unk_36C & 4)) {
                        if (arg0->unk_298 == 0) {
                            arg0->unk_8E8 -= D_800BEA08;
                            if (arg0->unk_8E8 <= 0) {
                                arg0->unk_8E4 = 0;
                            } else if (fabsf(arg0->unk_37C - (arg0->unk_3D0->field_40 - 180.0f)) <= 2.0f) {
                                arg0->unk_8E4 = 0;
                            }
                        } else {
                            arg0->unk_8E4 = 0;
                        }
                    }
                } else if (arg0->unk_8EC != 0) {
                    func_15124B18((u8 *)arg0);
                    arg0->unk_8EC = 0;
                    arg0->unk_8E4 = 0;
                }
            }
        } else {
            arg0->unk_39C = arg0->unk_37C * D_800A34E0;
        }
        angle = arg0->unk_39C;
        if (D_800BEA0C != 0) {
            // RULE-EXCEPTION: R17 `* 1`, the reference multiplies by 1.0f (15123D90 mul.s $ft1, $ft0, $ft2 with $ft0 = 0x3F800000)
            arg0->unk_37C += 1 * arg0->unk_7E0 * D_800BEA08;
            angle = arg0->unk_39C = arg0->unk_37C * D_800A34E4;
        } else if (func_150ADA20() & 1) {
            arg0->unk_7E0 = -1.0f;
        } else {
            arg0->unk_7E0 = 1.0f;
        }
        if ((arg0->unk_3D4->unk_95 != 0) && (arg0->unk_5F0 & 0x40)) {
            angle = arg0->unk_3D0->field_40 + 180.0f;
            func_15049688(&arg0->unk_37C, angle, &arg0->unk_844, 2.0f, 4.0f, arg0->unk_7B4);
            angle = arg0->unk_39C = arg0->unk_37C * D_800A34E8;
            arg0->unk_374 = D_800A34EC;
        }
        if (arg0->unk_2C != 0x2000) {
            arg0->unk_370 = sqrtf((arg0->unk_2F8.x - arg0->unk_2BC.x) * (arg0->unk_2F8.x - arg0->unk_2BC.x) + (arg0->unk_2F8.z - arg0->unk_2BC.z) * (arg0->unk_2F8.z - arg0->unk_2BC.z));
            if ((arg0->unk_73C != 0) || (arg0->unk_23C != 0) || (arg0->unk_3D0->field_102 != 0) || (!(arg0->unk_84 & 0x1000) && (arg0->unk_92C == 0) && !(arg0->unk_84 & 0x40000) && !(arg0->unk_5F0 & 0x80))) {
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

                direction[0] = func_15047D60(arg0->unk_39C);
                direction[1] = 0.0f;
                forward_z = func_15047C00(arg0->unk_39C);
                direction[2] = forward_z;
                if ((func_150AC9C0(arg0->unk_2A4, arg0->unk_2A8 + 140.0f, arg0->unk_2AC, direction[0], direction[1], forward_z, 0, triangle, &hit_x, &hit_y, &hit_z, &hit_distance, 0, 0, arg0->unk_374 + 30.0f) != 0) && (hit_distance < arg0->unk_374)) {
                    offset_x = arg0->unk_374 * func_15047D60(arg0->unk_39C + D_800A34F0);
                    offset_z = arg0->unk_374 * func_15047C00(arg0->unk_39C + D_800A34F4);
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
                        if (func_150AC9C0(arg0->unk_2A4 - offset_x, arg0->unk_2A8 + 140.0f, arg0->unk_2AC - offset_z, offset_x, 0.0f, offset_z, 0, side_triangle, &side_hit_x, &side_hit_y, &side_hit_z, &side_hit_distance, 0, 0, arg0->unk_374 + 30.0f) != 0) {
                            f32 hit_spread = sqrtf((side_hit_x - hit_x) * (side_hit_x - hit_x) + (side_hit_z - hit_z) * (side_hit_z - hit_z));
                            if ((hit_spread < 1.0f) || (arg0->unk_5F0 & 0x10) || ((mode = arg0->unk_23E) == 0xC) || (mode == 9) || (mode == 0x38) || (mode == 0x39) || (mode == 0x37) || (mode == 0x3B) || (mode == 0x12) || (mode == 0x15) || (mode == 0x26) || (mode == 0x3A) || (arg0->unk_23C != 0)) {
                                old_distance = arg0->unk_374;
                                if (arg0->unk_73C != 0) {
                                    hit_distance -= 16.0f;
                                } else {
                                    hit_distance -= 12.0f;
                                }
                                hit_distance = (hit_distance < 50.0f) ? 50.0f : hit_distance;
                                arg0->unk_374 = (hit_distance < arg0->unk_374) ? hit_distance : arg0->unk_374;
                                if (arg0->unk_23E == 3) {
                                    arg0->unk_348 = arg0->unk_348 * (arg0->unk_374 / old_distance);
                                    if (arg0->unk_5F0 & 0x10) {
                                        arg0->unk_348 = (arg0->unk_348 < arg0->unk_2BC.y - arg0->unk_354) ? arg0->unk_2BC.y - arg0->unk_354 : arg0->unk_348;
                                    }
                                }
                                arg0->unk_604 = hit_distance;
                                arg0->unk_600 = 1;
                            }
                        }
                    }
                }
            }
            if (arg0->unk_7F4.unk_0 != 0) {
                arg0->unk_374 = D_800DC000;
            }
            if (arg0->unk_23C != 0) {
                arg0->unk_370 = arg0->unk_374;
                arg0->unk_258 = 0.0f;
                if (arg0->unk_84 & 0x200000) {
                    if (arg0->unk_2C & 0x40) {
                        arg0->unk_974 = 1.0f;
                        arg0->unk_964 = 1.0f;
                        arg0->unk_978 = 2.0f;
                        arg0->unk_968 = 2.0f;
                    } else {
                        arg0->unk_978 = 8.0f;
                        arg0->unk_968 = 8.0f;
                        arg0->unk_974 = 6.0f;
                        arg0->unk_964 = 6.0f;
                    }
                    arg0->unk_984 = 0.0f;
                    arg0->unk_988 = 0.0f;
                }
            } else {
                if ((arg0->unk_7B8 != 0) || (arg0->unk_2C & 0x100) || ((arg0->unk_2C & 0x80) && (*arg0->unk_36C & 0x10))) {
                    arg0->unk_3B4 = 6.0f;
                    arg0->unk_3B8 = 10.0f;
                } else if ((D_800BE616 != 0) || (arg0->unk_84 & 0x200000)) {
                    if (arg0->unk_2C & 0x40) {
                        arg0->unk_974 = 1.0f;
                        arg0->unk_978 = 2.0f;
                    } else {
                        arg0->unk_974 = 6.0f;
                        arg0->unk_978 = 8.0f;
                    }
                    func_150495B0(&arg0->unk_964, arg0->unk_974, &arg0->unk_984, 1.0f, 2.0f, arg0->unk_7B4);
                    func_150495B0(&arg0->unk_968, arg0->unk_978, &arg0->unk_988, 1.0f, 2.0f, arg0->unk_7B4);
                    arg0->unk_3B4 = arg0->unk_964;
                    arg0->unk_3B8 = arg0->unk_968;
                } else if ((arg0->unk_3D0->field_102 != 0) || (arg0->unk_8EC != 0) || ((arg0->unk_92C != 0) && (arg0->unk_920 & 0x40))) {
                    arg0->unk_3B4 = 6.0f;
                    arg0->unk_3B8 = 8.0f;
                } else if ((arg0->unk_36A & 3) || (arg0->unk_2C & 0x40)) {
                    arg0->unk_3B4 = 1.0f;
                    arg0->unk_3B8 = 2.0f;
                } else {
                    arg0->unk_3B4 = 2.0f;
                    arg0->unk_3B8 = 3.0f;
                }
                if (D_800BEA0C == 0) {
                    if (arg0->unk_600 != 0) {
                        if ((arg0->unk_73C != 0) || (D_800BE616 != 0)) {
                            func_150495B0(&arg0->unk_370, arg0->unk_374, &arg0->unk_258, 8.0f, 10.0f, arg0->unk_7B4);
                        } else {
                            func_150495B0(&arg0->unk_370, arg0->unk_374, &arg0->unk_258, 6.0f, 8.0f, arg0->unk_7B4);
                        }
                    } else {
                        func_150495B0(&arg0->unk_370, arg0->unk_374, &arg0->unk_258, arg0->unk_3B4, arg0->unk_3B8, arg0->unk_7B4);
                    }
                } else if ((D_800895B0 == 0.0f) && ((arg0->unk_3E8 != 0) || (arg0->unk_3D0->field_102 != 0))) {
                    func_150495B0(&arg0->unk_370, 200.0f, &arg0->unk_258, 4.0f, 8.0f, arg0->unk_7B4);
                } else {
                    func_150495B0(&arg0->unk_370, 200.0f, &arg0->unk_258, 0.5f, 1.0f, arg0->unk_7B4);
                }
            }
            arg0->unk_2F8.x = (func_15047D60(angle) * arg0->unk_370) + arg0->unk_2BC.x;
            arg0->unk_2F8.z = func_15047C00(angle) * arg0->unk_370 + arg0->unk_2BC.z;
            arg0->unk_370 = sqrtf((arg0->unk_2F8.x - arg0->unk_2BC.x) * (arg0->unk_2F8.x - arg0->unk_2BC.x) + (arg0->unk_2F8.z - arg0->unk_2BC.z) * (arg0->unk_2F8.z - arg0->unk_2BC.z));
            if ((2.0f * arg0->unk_374) < arg0->unk_370) {
                if ((*arg0->unk_36C & 3) && (D_800BE616 == 0)) {
                    *arg0->unk_36C &= 0xFFFC;
                    arg0->unk_36A &= 0xFFFC;
                }
            }
            arg0->unk_374 = saved_distance;
        }
    }
}
typedef struct {
    u8 pad_0[0x244];
    s16 field_244;
    u8 pad_246[2];
    void *field_248;
} CameraCameraState;

extern u8 D_800CC2D0[];

void func_15124770(CameraCameraState *arg0, s32 arg1) {
    if (arg1 != 0) {
        arg0->field_244 = arg1;
        arg0->field_248 = D_800CC2D0 + (arg1 * 0x32C);
    } else {
        arg0->field_244 = 0;
        arg0->field_248 = 0;
    }
}
f32 func_15047C00(f32);
f32 func_15047D60(f32);
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
void func_15125594(void *);
extern f32 D_800A34FC;
extern f32 D_800A3500;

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

typedef struct Func15124AB4Arg0 {
    /* 0x000 */ u8 unk_00[0x398];
    /* 0x398 */ f32 unk_398;
    /* 0x39C */ f32 unk_39C;
    /* 0x3A0 */ u8 unk_3A0[0x2C4];
    /* 0x664 */ f32 unk_664;
    /* 0x668 */ f32 unk_668;
    /* 0x66C */ f32 unk_66C;
} Func15124AB4Arg0;

void func_15124AB4(void *arg0) {
    ((Func15124AB4Arg0 *)arg0)->unk_668 = (f32) -func_15047D60(((Func15124AB4Arg0 *)arg0)->unk_398);
    ((Func15124AB4Arg0 *)arg0)->unk_66C = func_15047C00(((Func15124AB4Arg0 *)arg0)->unk_398);
    ((Func15124AB4Arg0 *)arg0)->unk_664 = (f32) (((Func15124AB4Arg0 *)arg0)->unk_66C * func_15047D60(((Func15124AB4Arg0 *)arg0)->unk_39C));
    ((Func15124AB4Arg0 *)arg0)->unk_66C = (f32) (((Func15124AB4Arg0 *)arg0)->unk_66C * func_15047C00(((Func15124AB4Arg0 *)arg0)->unk_39C));
}
extern f32 D_800A34B0[][2];
extern s32 D_800BE9F0;


typedef struct Func15124B18Arg0 {
    /* 0x000 */ u8 unk_00[0x2C];
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ u8 unk_30[0x184];
    /* 0x1B4 */ s16 unk_1B4;
    /* 0x1B6 */ u8 unk_1B6[0x146];
    /* 0x2FC */ f32 unk_2FC;
    /* 0x300 */ u8 unk_300[0x48];
    /* 0x348 */ f32 unk_348;
    /* 0x34C */ f32 unk_34C;
    /* 0x350 */ u8 unk_350[0x4];
    /* 0x354 */ f32 unk_354;
    /* 0x358 */ u8 unk_358[0x14];
    /* 0x36C */ u16 *unk_36C;
    /* 0x370 */ u8 unk_370[0x4];
    /* 0x374 */ f32 unk_374;
    /* 0x378 */ u8 unk_378[0x58];
    /* 0x3D0 */ u8 *unk_3D0;
} Func15124B18Arg0;

void func_15124B18(u8 *arg0) {
    s32 temp_t8;

    if (((Func15124B18Arg0 *)arg0)->unk_1B4 == 0) {
        ((Func15124B18Arg0 *)arg0)->unk_1B4 = 4;
    }
    temp_t8 = ((Func15124B18Arg0 *)arg0)->unk_2C & 0x80;
    if ((temp_t8 != 0) &&
        (*((Func15124B18Arg0 *)arg0)->unk_36C & 0x10)) {
        ((Func15124B18Arg0 *)arg0)->unk_348 = 40.0f;
        ((Func15124B18Arg0 *)arg0)->unk_34C = 40.0f;
        ((Func15124B18Arg0 *)arg0)->unk_374 = 150.0f;
        return;
    }
    if (temp_t8 != 0) {
        ((Func15124B18Arg0 *)arg0)->unk_348 =
            ((Func15124B18Arg0 *)arg0)->unk_2FC - ((Func15124B18Arg0 *)arg0)->unk_354;
        return;
    }
    if ((temp_t8 != 0) &&
        (((Func15124B18Arg0 *)arg0)->unk_3D0[0x102] == 0) &&
        (D_800BE9F0 != 0x17)) {
        ((Func15124B18Arg0 *)arg0)->unk_348 = 40.0f;
        ((Func15124B18Arg0 *)arg0)->unk_34C = 40.0f;
        ((Func15124B18Arg0 *)arg0)->unk_374 = 150.0f;
        return;
    }
    if (((Func15124B18Arg0 *)arg0)->unk_3D0[0x102] != 0) {
        ((Func15124B18Arg0 *)arg0)->unk_348 = 40.0f;
        ((Func15124B18Arg0 *)arg0)->unk_34C = 40.0f;
        ((Func15124B18Arg0 *)arg0)->unk_374 = 194.0f;
        return;
    }
    ((Func15124B18Arg0 *)arg0)->unk_374 = D_800A34B0[((Func15124B18Arg0 *)arg0)->unk_1B4][0];
    ((Func15124B18Arg0 *)arg0)->unk_348 = D_800A34B0[((Func15124B18Arg0 *)arg0)->unk_1B4][1];
    ((Func15124B18Arg0 *)arg0)->unk_34C = ((Func15124B18Arg0 *)arg0)->unk_348;
}
void func_1507C3E0(void *, s16 *, s16 *, s16 *);
void func_1507E1D0(void *, f32 *, f32 *, f32 *);
extern u8 D_800C3671;
extern f32 D_800A3504;
extern f32 D_800A3508;
extern f32 D_800A350C;
extern f32 D_800A3510;
extern f32 D_800A3514;
extern f32 D_800A3518;

typedef struct Func15124C38Arg0 {
    /* 0x000 */ u8 unk_00[0x2C];
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ u8 unk_30[0x54];
    /* 0x084 */ s32 unk_84;
    /* 0x088 */ u8 unk_88[0x1B4];
    /* 0x23C */ u8 unk_23C;
    /* 0x23D */ u8 unk_23D[0x1];
    /* 0x23E */ u8 unk_23E;
    /* 0x23F */ u8 unk_23F[0x61];
    /* 0x2A0 */ f32 unk_2A0;
    /* 0x2A4 */ u8 unk_2A4[0x1C];
    /* 0x2C0 */ f32 unk_2C0;
    /* 0x2C4 */ u8 unk_2C4[0x8];
    /* 0x2CC */ f32 unk_2CC;
    /* 0x2D0 */ u8 unk_2D0[0x2C];
    /* 0x2FC */ f32 unk_2FC;
    /* 0x300 */ u8 unk_300[0x60];
    /* 0x360 */ f32 unk_360;
    /* 0x364 */ u8 unk_364[0xC];
    /* 0x370 */ f32 unk_370;
    /* 0x374 */ u8 unk_374[0x5C];
    /* 0x3D0 */ u8 *unk_3D0;
    /* 0x3D4 */ u8 *unk_3D4;
    /* 0x3D8 */ u8 unk_3D8[0x218];
    /* 0x5F0 */ s32 unk_5F0;
    /* 0x5F4 */ u8 unk_5F4[0xC];
    /* 0x600 */ u8 unk_600;
    /* 0x601 */ u8 unk_601[0x17B];
    /* 0x77C */ f32 unk_77C;
    /* 0x780 */ u8 unk_780[0x34];
    /* 0x7B4 */ f32 unk_7B4;
    /* 0x7B8 */ u8 unk_7B8[0x3C];
    /* 0x7F4 */ u16 unk_7F4;
} Func15124C38Arg0;

void func_15124C38(void *arg0, f32 *arg1) {
    f32 target;
    f32 factor;
    f32 height;

    if ((((Func15124C38Arg0 *)arg0)->unk_7F4 == 0) || (arg1 != 0)) {
        if (((Func15124C38Arg0 *)arg0)->unk_3D4 != NULL) {
            if ((((Func15124C38Arg0 *)arg0)->unk_3D4[0x4E] & 0xF) == 1) {
                if (((Func15124C38Arg0 *)arg0)->unk_2C & 0x100) {
                    height = *(s16 *)(((Func15124C38Arg0 *)arg0)->unk_3D4 + 0x114) * D_800A3504;
                } else {
                    height = *(s16 *)(((Func15124C38Arg0 *)arg0)->unk_3D4 + 0x114) * D_800A3508;
                }
            } else if (((Func15124C38Arg0 *)arg0)->unk_2C & 0x100) {
                if (((Func15124C38Arg0 *)arg0)->unk_23E == 0) {
                    if (((Func15124C38Arg0 *)arg0)->unk_77C < -15.0f) {
                        height = *(s16 *)(((Func15124C38Arg0 *)arg0)->unk_3D4 + 0x114) * D_800A350C + *(s16 *)(((Func15124C38Arg0 *)arg0)->unk_3D0 + 0xCC);
                    } else {
                        height = *(s16 *)(((Func15124C38Arg0 *)arg0)->unk_3D4 + 0x114) * 0.75f + *(s16 *)(((Func15124C38Arg0 *)arg0)->unk_3D0 + 0xCC);
                    }
                } else {
                    height = *(s16 *)(((Func15124C38Arg0 *)arg0)->unk_3D4 + 0x114) * D_800A3510 + *(s16 *)(((Func15124C38Arg0 *)arg0)->unk_3D0 + 0xCC);
                }
            } else if ((((Func15124C38Arg0 *)arg0)->unk_23C == 0) && (((Func15124C38Arg0 *)arg0)->unk_600 != 0)) {
                height = (f32)*(s16 *)(((Func15124C38Arg0 *)arg0)->unk_3D4 + 0x114) + *(s16 *)(((Func15124C38Arg0 *)arg0)->unk_3D0 + 0xCC);
            } else {
                height = *(s16 *)(((Func15124C38Arg0 *)arg0)->unk_3D4 + 0x114) * 0.75f + *(s16 *)(((Func15124C38Arg0 *)arg0)->unk_3D0 + 0xCC);
            }
            if (((Func15124C38Arg0 *)arg0)->unk_5F0 & 0x100) {
                height += 50.0f;
            } else if (((Func15124C38Arg0 *)arg0)->unk_5F0 & 0x200) {
                height += 150.0f;
            } else if (((Func15124C38Arg0 *)arg0)->unk_5F0 & 0x800) {
                height = 135.0f;
            }
        } else {
            s16 sp52;
            s16 sp50;
            s16 sp4E;

            func_1507C3E0((void *)((Func15124C38Arg0 *)arg0)->unk_3D0, &sp52, &sp50, &sp4E);
            height = sp52;
        }
        if (((Func15124C38Arg0 *)arg0)->unk_3D4[0x120] != 0) {
            f32 sp48;
            f32 sp44;
            f32 sp40;

            func_1507E1D0((void *)((Func15124C38Arg0 *)arg0)->unk_3D0, &sp40, &sp44, &sp48);
            func_150495B0(&((Func15124C38Arg0 *)arg0)->unk_2C0, sp44, &((Func15124C38Arg0 *)arg0)->unk_2A0, 4.0f, 8.0f,
                          ((Func15124C38Arg0 *)arg0)->unk_7B4);
            return;
        }
        {
            f32 speed;
            f32 limit;

            if (((((Func15124C38Arg0 *)arg0)->unk_23E == 0xC) || (((Func15124C38Arg0 *)arg0)->unk_23E == 9) || (((Func15124C38Arg0 *)arg0)->unk_23E == 0x38) ||
                 (((Func15124C38Arg0 *)arg0)->unk_23E == 0x39) || (((Func15124C38Arg0 *)arg0)->unk_23E == 0x37) || (((Func15124C38Arg0 *)arg0)->unk_23E == 0x3B) ||
                 (((Func15124C38Arg0 *)arg0)->unk_23E == 0x12) || (((Func15124C38Arg0 *)arg0)->unk_23E == 0x15) || (((Func15124C38Arg0 *)arg0)->unk_23E == 0x26) ||
                 (((Func15124C38Arg0 *)arg0)->unk_23E == 0x3A)) &&
                (((Func15124C38Arg0 *)arg0)->unk_2C & 0x100)) {
                height += 30.0f;
            }
            if ((((Func15124C38Arg0 *)arg0)->unk_2C & 0x80) || (func_15125490(arg0) != 0)) {
                target = *(f32 *)(((Func15124C38Arg0 *)arg0)->unk_3D0 + 0x18) + height * 0.25f;
            } else if (((Func15124C38Arg0 *)arg0)->unk_84 & 0x20000000) {
                target = *(f32 *)(((Func15124C38Arg0 *)arg0)->unk_3D0 + 0x180) + height;
            } else if ((D_800C3671 != 0) || (((Func15124C38Arg0 *)arg0)->unk_3D0[0x137] != 0) ||
                       (*(u16 *)(((Func15124C38Arg0 *)arg0)->unk_3D0 + 0x84) == 0x194) ||
                       (((Func15124C38Arg0 *)arg0)->unk_3D0[0xAD] == 1)) {
                target = *(f32 *)(((Func15124C38Arg0 *)arg0)->unk_3D0 + 0x18) + height;
            } else if ((D_800A3514 == ((Func15124C38Arg0 *)arg0)->unk_360) && !(((Func15124C38Arg0 *)arg0)->unk_84 & 0x20000000) &&
                       !(((Func15124C38Arg0 *)arg0)->unk_84 & 0x200000) &&
                       (*(f32 *)(((Func15124C38Arg0 *)arg0)->unk_3D0 + 0x28) < 170.0f) &&
                       (300.0f < ((Func15124C38Arg0 *)arg0)->unk_370)) {
                target = *(f32 *)(((Func15124C38Arg0 *)arg0)->unk_3D0 + 0x180) + height;
            } else {
                factor = *(f32 *)(((Func15124C38Arg0 *)arg0)->unk_3D0 + 0x28) * D_800A3518;
                factor = (factor < 0.0f) ? 0.0f : ((1.0f < factor) ? 1.0f : factor);
                target = *(f32 *)(((Func15124C38Arg0 *)arg0)->unk_3D0 + 0x28) * factor +
                         *(f32 *)(((Func15124C38Arg0 *)arg0)->unk_3D0 + 0x180) + height;
            }
            if (((Func15124C38Arg0 *)arg0)->unk_3D0[0x102] != 0) {
                if (((Func15124C38Arg0 *)arg0)->unk_370 < 100.0f) {
                    if (((Func15124C38Arg0 *)arg0)->unk_2FC < *(f32 *)(((Func15124C38Arg0 *)arg0)->unk_3D0 + 0x18)) {
                        target = *(f32 *)(((Func15124C38Arg0 *)arg0)->unk_3D0 + 0x18) - 10.0f;
                    } else {
                        target = *(f32 *)(((Func15124C38Arg0 *)arg0)->unk_3D0 + 0x18) + 10.0f;
                    }
                } else {
                    target = *(f32 *)(((Func15124C38Arg0 *)arg0)->unk_3D0 + 0x18);
                }
            }
            if (arg1 != 0) {
                *arg1 = target;
                return;
            }
            if (((Func15124C38Arg0 *)arg0)->unk_23C != 0) {
                ((Func15124C38Arg0 *)arg0)->unk_2C0 = target;
                ((Func15124C38Arg0 *)arg0)->unk_2A0 = 0.0f;
                return;
            }
            if (((Func15124C38Arg0 *)arg0)->unk_5F0 & 0x80) {
                speed = 5.0f;
                limit = 8.0f;
            } else if (((Func15124C38Arg0 *)arg0)->unk_2C & 0x100) {
                speed = 5.0f;
                limit = 9.0f;
            } else if (((Func15124C38Arg0 *)arg0)->unk_3D0[0x102] != 0) {
                speed = 7.0f;
                limit = 9.0f;
            } else {
                speed = 4.0f;
                limit = 8.0f;
            }
            if ((((Func15124C38Arg0 *)arg0)->unk_84 & 0x200000) && (target < ((Func15124C38Arg0 *)arg0)->unk_2CC)) {
                speed += speed;
                limit += limit;
            }
            func_150495B0(&((Func15124C38Arg0 *)arg0)->unk_2C0, target, &((Func15124C38Arg0 *)arg0)->unk_2A0, speed, limit,
                          ((Func15124C38Arg0 *)arg0)->unk_7B4);
        }
    }
}

f32 func_150484A0(f32, f32);                        /* extern */
extern f32 D_800A351C;
extern f32 D_800A3520;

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
extern f32 D_800A3524;

typedef struct Func15125330Arg0 {
    /* 0x000 */ u8 unk_00[0x2BC];
    /* 0x2BC */ f32 unk_2BC;
    /* 0x2C0 */ u8 unk_2C0[0x4];
    /* 0x2C4 */ f32 unk_2C4;
    /* 0x2C8 */ u8 unk_2C8[0x30];
    /* 0x2F8 */ f32 unk_2F8;
    /* 0x2FC */ u8 unk_2FC[0x4];
    /* 0x300 */ f32 unk_300;
    /* 0x304 */ u8 unk_304[0x78];
    /* 0x37C */ f32 unk_37C;
    /* 0x380 */ u8 unk_380[0x1C];
    /* 0x39C */ f32 unk_39C;
} Func15125330Arg0;

void func_15125330(void *arg0) {
    f32 vector[3];
    f32 temp_fv0;

    vector[0] = ((Func15125330Arg0 *)arg0)->unk_2BC - ((Func15125330Arg0 *)arg0)->unk_2F8;
    vector[1] = 0.0f;
    vector[2] = ((Func15125330Arg0 *)arg0)->unk_2C4 - ((Func15125330Arg0 *)arg0)->unk_300;
    temp_fv0 = func_15048FC8(vector);
    ((Func15125330Arg0 *)arg0)->unk_37C = temp_fv0;
    ((Func15125330Arg0 *)arg0)->unk_39C = (f32) (temp_fv0 * D_800A3524);
}
typedef struct Func15125394Arg0 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u8 unk_02[0x2A];
    /* 0x2C */ s32 unk_2C;
} Func15125394Arg0;

void func_15125394(void *arg0) {
    s32 var_v0;
    s32 temp_v1;
    s32 mask;

    var_v0 = 0;
    temp_v1 = ((Func15125394Arg0 *)arg0)->unk_2C;
    if (!(temp_v1 & 1)) {
        do {
            var_v0 += 1;
            mask = 1 << var_v0;
        } while (!(temp_v1 & mask));
    }
    ((Func15125394Arg0 *)arg0)->unk_00 = var_v0;
}
void func_15124AB4(void *);
void func_1512523C(void *);
void func_15125330(void *);
void func_15127EB8(struct108 *);
void func_1512C490(void *);
extern f32 D_800A3528;

typedef struct Func151253CCArg0 {
    /* 0x000 */ u8 unk_00[0x2C];
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ u8 unk_30[0x54];
    /* 0x084 */ s32 unk_84;
    /* 0x088 */ u8 unk_88[0x2F4];
    /* 0x37C */ f32 unk_37C;
    /* 0x380 */ f32 unk_380;
    /* 0x384 */ u8 unk_384[0x4];
    /* 0x388 */ f32 unk_388;
    /* 0x38C */ f32 unk_38C;
    /* 0x390 */ u8 unk_390[0x8];
    /* 0x398 */ f32 unk_398;
    /* 0x39C */ u8 unk_39C[0x4];
    /* 0x3A0 */ f32 unk_3A0;
    /* 0x3A4 */ u8 unk_3A4[0x4];
    /* 0x3A8 */ f32 unk_3A8;
    /* 0x3AC */ u8 unk_3AC[0x28];
    /* 0x3D4 */ u8 *unk_3D4;
    /* 0x3D8 */ u8 unk_3D8[0x210];
    /* 0x5E8 */ f32 unk_5E8;
} Func151253CCArg0;

s32 func_151253CC(u8 *arg0) {
    f32 value;
    f32 scale;

    if (((Func151253CCArg0 *)arg0)->unk_2C & 0x40000) {
        ((Func151253CCArg0 *)arg0)->unk_84 &= ~0x4F;
        ((Func151253CCArg0 *)arg0)->unk_84 |= 0x2680;
        value = 0.0f;
        ((Func151253CCArg0 *)arg0)->unk_3A8 = value;
        ((Func151253CCArg0 *)arg0)->unk_5E8 = value;
        ((Func151253CCArg0 *)arg0)->unk_38C = value;
        func_15125330(arg0);
        func_1512523C(arg0);
        scale = D_800A3528;
        value = ((Func151253CCArg0 *)arg0)->unk_37C;
        ((Func151253CCArg0 *)arg0)->unk_380 = value;
        ((Func151253CCArg0 *)arg0)->unk_3A0 = value * scale;
        ((Func151253CCArg0 *)arg0)->unk_398 = ((Func151253CCArg0 *)arg0)->unk_388 * scale;
        func_15124AB4(arg0);
        if (((Func151253CCArg0 *)arg0)->unk_3D4[0x197] != 0) {
            func_15127EB8((struct108 *)arg0);
        }
        func_1512C490(arg0);
        return 1;
    }
    return 0;
}

typedef struct CameraCameraTargetState {
    u8 pad_0[0x84];
    u32 field_84;
    u8 pad_88[0x1B4];
    u8 field_23C;
    u8 pad_23D[0x73];
    f32 field_2B0;
    f32 field_2B4;
    f32 field_2B8;
    u8 pad_2BC[0x114];
    CameraCameraTarget *field_3D0;
    u8 pad_3D4[0x22A];
    s16 field_5FE;
} CameraCameraTargetState;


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

typedef struct Func151254F4Arg0 {
    /* 0x000 */ u8 unk_00[0x380];
    /* 0x380 */ f32 unk_380;
    /* 0x384 */ u8 unk_384[0x4];
    /* 0x388 */ f32 unk_388;
    /* 0x38C */ u8 unk_38C[0xC];
    /* 0x398 */ f32 unk_398;
    /* 0x39C */ u8 unk_39C[0x4];
    /* 0x3A0 */ f32 unk_3A0;
    /* 0x3A4 */ u8 unk_3A4[0x2C];
    /* 0x3D0 */ void *unk_3D0;
    /* 0x3D4 */ void *unk_3D4;
    /* 0x3D8 */ u8 unk_3D8[0x298];
    /* 0x670 */ f32 unk_670;
    /* 0x674 */ u8 unk_674[0xC8];
    /* 0x73C */ s16 unk_73C;
} Func151254F4Arg0;

typedef struct Func151254F4Arg0Unk3D4 {
    /* 0x000 */ u8 unk_00[0x198];
    /* 0x198 */ u8 unk_198;
} Func151254F4Arg0Unk3D4;

void func_151254F4(void *arg0, s32 arg1) {
    f32 scale;

    scale = 0.01745329238474369f;
    ((Func151254F4Arg0 *)arg0)->unk_3A0 = ((Func151254F4Arg0 *)arg0)->unk_380 * scale;
    ((Func151254F4Arg0 *)arg0)->unk_398 = ((Func151254F4Arg0 *)arg0)->unk_388 * scale;
    func_15124AB4(arg0);
    func_151239CC(arg0, 1);
    ((Func151254F4Arg0Unk3D4 *)((Func151254F4Arg0 *)arg0)->unk_3D4)->unk_198 = 0;
    ((Func151254F4Arg0 *)arg0)->unk_73C = 0;
    ((Func151254F4Arg0 *)arg0)->unk_3D0 = (void *)((u32)D_800CC2D0 + (u32)arg1 * 0x32CU);
    ((Func151254F4Arg0 *)arg0)->unk_670 = 0.0f;
}
extern f32 D_800A3530;

typedef struct Func15125594Arg0 {
    /* 0x000 */ u8 unk_00[0x37C];
    /* 0x37C */ f32 unk_37C;
    /* 0x380 */ f32 unk_380;
    /* 0x384 */ u8 unk_384[0x1C];
    /* 0x3A0 */ f32 unk_3A0;
    /* 0x3A4 */ u8 unk_3A4[0x244];
    /* 0x5E8 */ f32 unk_5E8;
} Func15125594Arg0;

void func_15125594(void *arg0) {
    f32 temp_fv0;
    f32 temp_fv1;

    func_1512523C(arg0);
    func_15125330(arg0);
    temp_fv0 = ((Func15125594Arg0 *)arg0)->unk_37C;
    temp_fv1 = ((Func15125594Arg0 *)arg0)->unk_5E8;
    ((Func15125594Arg0 *)arg0)->unk_380 = (f32) (temp_fv0 - temp_fv1);
    if (temp_fv0 < temp_fv1) {
        ((Func15125594Arg0 *)arg0)->unk_380 = (f32) (((Func15125594Arg0 *)arg0)->unk_380 + 360.0f);
    }
    ((Func15125594Arg0 *)arg0)->unk_3A0 = (f32) (((Func15125594Arg0 *)arg0)->unk_380 * D_800A3530);
    func_15124AB4(arg0);
}
void func_15125608(f32 *arg0) {
    arg0[0x93] = 3.0f;
    arg0[0x94] = 2.5f;
}
extern u8 D_800DBFF4[];
extern u8 D_800DBFF5;
extern u8 D_800DBFF6[];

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

typedef struct Func15125690Arg0 {
    /* 0x000 */ u8 unk_00[0x23D];
    /* 0x23D */ u8 unk_23D;
} Func15125690Arg0;

void func_15125690(void *arg0, s32 arg1) {
    u8 *temp_v0;

    temp_v0 = &D_800DBFF4[((Func15125690Arg0 *)arg0)->unk_23D];
    if ((s32) *temp_v0 < arg1) {
        *temp_v0 = (u8) arg1;
    }
}
void func_1508EF80(f32 *, f32 *, f32, f32 *);
extern f32 D_800BE9A4;
extern f32 D_800A3534;
extern f32 D_800A3538;
extern f32 D_800A353C;
extern f32 D_800A3540;
extern f32 D_800A3544;
extern f32 D_800A3548;
extern f32 D_800A354C;

typedef struct Func151256BCArg0 {
    /* 0x000 */ u8 unk_00[0x2C];
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ u8 unk_30[0x26C];
    /* 0x29C */ f32 unk_29C;
    /* 0x2A0 */ u8 unk_2A0[0x1C];
    /* 0x2BC */ f32 unk_2BC;
    /* 0x2C0 */ u8 unk_2C0[0x38];
    /* 0x2F8 */ f32 unk_2F8;
    /* 0x2FC */ u8 unk_2FC[0x2F0];
    /* 0x5EC */ f32 unk_5EC;
    /* 0x5F0 */ s32 unk_5F0;
} Func151256BCArg0;

void func_151256BC(u8 *arg0) {
    f32 bound;
    f32 factor;
    f32 first_scale;
    f32 second_scale;
    u32 random_bits;
    s32 flags;
    f32 *first;
    f32 *second;

    flags = ((Func151256BCArg0 *)arg0)->unk_2C;
    if ((flags & 0x80000) || ((((Func151256BCArg0 *)arg0)->unk_5F0 & 8) && !(flags & 0x40000))) {
        random_bits = func_150ADA20() % 3U;
        bound = D_800A3534;
        ((Func151256BCArg0 *)arg0)->unk_29C += ((f32)random_bits + (f32)random_bits) * D_800A3538 * D_800BE9A4;
        while (bound < ((Func151256BCArg0 *)arg0)->unk_29C) {
            ((Func151256BCArg0 *)arg0)->unk_29C -= bound;
        }
        ((Func151256BCArg0 *)arg0)->unk_5EC += ((func_15047D60(((Func151256BCArg0 *)arg0)->unk_29C) * 4.0f - ((Func151256BCArg0 *)arg0)->unk_5EC) * D_800A353C);
        factor = ((Func151256BCArg0 *)arg0)->unk_5EC * D_800A3540;
        if (((Func151256BCArg0 *)arg0)->unk_2C & 0x80000) {
            first_scale = 4.0f;
            second_scale = 4.0f;
        } else {
            first_scale = 1.0f;
            second_scale = 20.0f;
        }
        first = &((Func151256BCArg0 *)arg0)->unk_2F8;
        second = &((Func151256BCArg0 *)arg0)->unk_2BC;
        func_1508EF80(first, second, factor * first_scale, first);
        func_1508EF80(second, first, factor * second_scale, second);
        return;
    }
    if (((Func151256BCArg0 *)arg0)->unk_29C != 0.0f) {
        ((Func151256BCArg0 *)arg0)->unk_29C = ((Func151256BCArg0 *)arg0)->unk_29C - ((Func151256BCArg0 *)arg0)->unk_29C * D_800A3544;
        first = &((Func151256BCArg0 *)arg0)->unk_2F8;
        second = &((Func151256BCArg0 *)arg0)->unk_2BC;
        ((Func151256BCArg0 *)arg0)->unk_5EC += ((func_15047D60(((Func151256BCArg0 *)arg0)->unk_29C) * 4.0f - ((Func151256BCArg0 *)arg0)->unk_5EC) * D_800A3548);
        factor = ((Func151256BCArg0 *)arg0)->unk_5EC * D_800A354C;
        func_1508EF80(first, second, factor, first);
        func_1508EF80(second, first, factor * 20.0f, second);
    }
}

typedef struct Func15125924Target {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 unk_20[0x2E];
    /* 0x4E */ u8 unk_4E;
} Func15125924Target;

typedef struct Func15125924Arg0 {
    /* 0x000 */ u8 unk_00[0x2C];
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ u8 unk_30[0x54];
    /* 0x084 */ s32 unk_84;
    /* 0x088 */ u8 unk_88[0x108];
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ u8 unk_194[0x168];
    /* 0x2FC */ f32 unk_2FC;
    /* 0x300 */ u8 unk_300[0x44];
    /* 0x344 */ f32 unk_344;
    /* 0x348 */ f32 unk_348;
    /* 0x34C */ u8 unk_34C[0x8];
    /* 0x354 */ f32 unk_354;
    /* 0x358 */ u8 unk_358[0x78];
    /* 0x3D0 */ u8 *unk_3D0;
    /* 0x3D4 */ u8 *unk_3D4;
    /* 0x3D8 */ u8 unk_3D8[0x218];
    /* 0x5F0 */ s32 unk_5F0;
    /* 0x5F4 */ u8 unk_5F4[0xD4];
    /* 0x6C8 */ s32 unk_6C8;
} Func15125924Arg0;

void func_15125924(u8 *arg0) {
    s32 type;
    s32 value;
    u8 *target;

    target = ((Func15125924Arg0 *)arg0)->unk_3D4;
    if (target != 0) {
        type = ((Func15125924Target *)target)->unk_4E;
        value = (s32)((Func15125924Target *)target)->unk_1C;
    } else {
        value = 0;
        type = 0;
    }
    if (!(((Func15125924Arg0 *)arg0)->unk_2C & 0x40) &&
        ((((Func15125924Arg0 *)arg0)->unk_84 & 0x4000) ||
         ((Func15125924Arg0 *)arg0)->unk_3D0[0x102] != 0)) {
        if ((func_15125490(arg0) != 0) &&
            (type == 0) && (value == 0)) {
            if ((func_15123934(arg0, 0x80, 1, 1, 0xD) != 0) &&
                (((Func15125924Arg0 *)arg0)->unk_6C8 == 0)) {
                func_15124B18(arg0);
                ((Func15125924Arg0 *)arg0)->unk_5F0 |= 0x1000;
            }
        } else {
            s32 flags;
            f32 difference;

            if (((Func15125924Arg0 *)arg0)->unk_2C & 0x80) {
                func_151239CC(arg0, 0xD);
                ((Func15125924Arg0 *)arg0)->unk_190 = 0.0f;
            }
            flags = ((Func15125924Arg0 *)arg0)->unk_5F0;
            if (flags & 0x1000) {
                difference = ((Func15125924Arg0 *)arg0)->unk_2FC - ((Func15125924Arg0 *)arg0)->unk_354;
                ((Func15125924Arg0 *)arg0)->unk_5F0 = flags & ~0x1000;
                ((Func15125924Arg0 *)arg0)->unk_344 = difference;
                ((Func15125924Arg0 *)arg0)->unk_348 = difference;
            }
        }
    }
}
typedef struct CameraFixedViewState {
    s32 enabled;
    s32 mode;
    f32 field_08;
    u8 pad_0C[0x14];
    f32 field_20;
    u8 pad_24[4];
    f32 field_28;
} CameraFixedViewState;

void func_1512D560(void *, s32, void *);
extern f32 D_800A3550;
extern f32 D_800A3554;
extern CameraFixedViewState D_800C3600;
extern f32 D_800C3614;
extern f32 D_800C3618;
extern f32 D_800C361C;
extern f32 D_800C3624;
extern s8 D_800C365C;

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
        yaw = arg0->unk3D0->unk40;
        if (arg0->unk2C != 0x40000) {
            func_1512D560(arg0, 5, NULL);
            arg0->unk7E4 = 1U;
        }
        *D_800DBFF4 = 3;
        ((struct168 *)&D_800C3600)->unk0 = 1;
        ((struct168 *)&D_800C3600)->unk4 = 0;
        radius = 138.0f;
        offsetRadius = 46.0f;
        height = 96.0f;
        angle = yaw * D_800A3550;
        trig = func_15047D60(angle);
        offsetAngle = (yaw - 90.0f) * D_800A3554;
        offsetSin = func_15047D60(offsetAngle);
        D_800C3614 = (offsetSin * offsetRadius) + (arg0->unk3D0->x_position + (radius * trig));
        D_800C3618 = arg0->unk3D0->y_position + height;
        trig = func_15047C00(angle);
        offsetCos = func_15047C00(offsetAngle);
        D_800C361C = (offsetCos * offsetRadius) + (arg0->unk3D0->z_position + (radius * trig));
        ((struct168 *)&D_800C3600)->unk20 = 0.0f;
        D_800C3624 = -180.0f;
        ((struct168 *)&D_800C3600)->unk8 = 0.0f;
        ((struct168 *)&D_800C3600)->unk28 = yaw - 180.0f;
        D_800C365C = 0;
        func_1512D560(arg0, 7, &D_800C3600);
        return;
    }
    if (arg0->unk7E4 != 0) {
        func_1512D560(arg0, 6, NULL);
        arg0->unk7E4 = 0U;
    }
}
typedef struct CameraCameraTransition {
    u8 pad0[0x23E];
    u8 mode;
    u8 pad23F[0x12B];
    u16 status36A;
    u16 *status36C;
    u8 pad370[0x60];
    u8 *position;
    u8 pad3D4[0x21C];
    s32 flags;
    u8 pad5F4[0x1D8];
    s32 timer;
} CameraCameraTransition;

s32 func_1509BFB0(s32, s32, s32, ...);
extern u8 D_800D1940;

void func_15125C40(CameraCameraTransition *arg0) {
    s32 isSpecial;
    s32 isActive;
    s32 mode;

    mode = arg0->mode;
    isSpecial = D_800D1940 == 0x42 && mode == 0x1A;
    isActive = mode == 3 || mode == 0x1A || isSpecial;
    arg0->timer--;
    if (isActive != 0) {
        if (arg0->timer == 0) {
            if (isSpecial != 0) {
                func_1509BFB0(3, 0x9000, 0x18,
                              (s32)*(f32 *)(arg0->position + 0x40), 0, 0xFA);
            } else if (mode == 0x1A) {
                func_1509BFB0(3, 0x9000, 0x18, 0, 0, 0xFA);
            }
            arg0->flags |= 2;
            *arg0->status36C |= 0x10;
            arg0->status36A |= 0x10;
            arg0->timer = 1;
        }
    } else {
        if ((arg0->flags & 2) && (isActive == 0)) {
            func_1509BFB0(1, 0x9000, 0x10, 0);
            func_1509BFB0(1, 0x9000, 0xF, 0);
            arg0->flags &= ~2;
        }
        arg0->timer = 2;
    }
}
extern s16 D_80084480;
extern u16 D_800BE710[];
extern u8 D_800C3671;

void func_15125DB4(CameraCameraControl *arg0) {
    s32 mode;

    mode = arg0->unk_23E;
    if (arg0->unk_3D4->unk_120 != 0 || D_80084480 != 0) {
        arg0->unk_36A = 0;
        *arg0->unk_36C &= ~0x1F;
        return;
    }
    if (mode != 0) {
        if (mode == 2 || mode == 0x12 || mode == 0x13 || mode == 0xA || mode == 0x34 || mode == 0x10 || mode == 0xF) {
            if (mode == 0xF) {
                func_1509BFB0(3, 0x9000, 0x18, 0x25, 0x13, 0x1E0);
            }
            *arg0->unk_36C |= 0x10;
            arg0->unk_36A |= 0x10;
            *arg0->unk_36C &= ~0xF;
        } else {
            arg0->unk_36A = D_800BE710[arg0->unk_368];
        }
        if (mode == 3 || mode == 0xD || mode == 0x1A || mode == 0x2A) {
            arg0->unk_36A &= ~0xF;
            *arg0->unk_36C &= ~0xF;
        }
        if (mode == 0x29) {
            *arg0->unk_36C |= 0x10;
            arg0->unk_36A |= 0x10;
        }
    } else if (arg0->unk_2C & 0x100) {
        arg0->unk_36A &= ~0xF;
        *arg0->unk_36C &= ~0xF;
    }
    if (arg0->unk_3D0->field_AD == 1 && (arg0->unk_2C & 0x80)) {
        arg0->unk_36A &= ~0x1C;
        *arg0->unk_36C &= ~0xC;
    }
    if (arg0->unk_84 & 0x200000) {
        arg0->unk_36A &= ~0xF;
    }
    if (D_800C3671 != 0 || (arg0->unk_5F0 & 0x80)) {
        arg0->unk_36A &= ~0x1F;
        *arg0->unk_36C &= ~0x1F;
    }
    if (arg0->unk_3D4->unk_7D != 0 || arg0->unk_3D4->unk_1AC != 0 || arg0->unk_3D4->unk_27 != 0) {
        arg0->unk_36A &= ~0x10;
        *arg0->unk_36C &= ~0x10;
    }
    if (arg0->unk_3D4->unk_95 != 0 || (arg0->unk_5FC != 0 && arg0->unk_3D4->unk_1B3 != 0)) {
        arg0->unk_36A &= ~0x1F;
        *arg0->unk_36C &= ~0x1F;
    }
    if (((arg0->unk_2C & 0x100) && arg0->unk_73C == 0) || arg0->unk_73C == 3) {
        arg0->unk_36A &= ~0x10;
        *arg0->unk_36C &= ~0x10;
    }
    if (arg0->unk_2C & 0x40) {
        if (arg0->unk_84A != 0) {
            arg0->unk_84A -= D_800BE9E4;
            arg0->unk_36A &= ~0x10;
            *arg0->unk_36C &= ~0x10;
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

void func_15143134(f32 *, f32 *, s32);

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
void func_151C9BA0(u8 *, s32);
s32 func_15127520(u8 *, s32, s32, s32, s32, s32, u16 *);
typedef struct CameraCameraSoundRecord {
    u8 unk_0[0x2];
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
    u8 unk_8[0x8];
    s32 unk_10;
    u8 unk_14[0x4];
    CameraCameraControl *unk_18;
    u32 unk_1C;
    u8 unk_20[0x4];
    u16 unk_24;
} CameraCameraSoundRecord;
s32 func_151277B0(CameraCameraSoundRecord *, s32, s32, s32, s32, s32, u16 *);
typedef struct CameraCameraPad {
    u16 buttons;
    s8 stick_x;
    s8 stick_y;
} CameraCameraPad;

s32 func_15126378(CameraCameraControl *arg0) {
    CameraCameraPlayerState *state;
    CameraCameraTarget *player;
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

    state = arg0->unk_3D4;
    aspect = D_800BE628[arg0->unk_23D].scale_y / D_800BE628[arg0->unk_23D].scale_x;
    min_zoom = -(D_800BE628[arg0->unk_23D].scale_x - 5.0f);
    zoom_step = D_800BE628[arg0->unk_23D].scale_x * 0.02f;
    mode = arg0->unk_23E;
    if ((mode == 0xC && arg0->unk_3D0->unk_84 != 0x76) || mode == 0x1B) {
        arg0->unk_36A |= 0x10;
        *arg0->unk_36C |= 0x10;
    }
    if (state->unk_197 == 0 &&
        (((CameraCameraPad *)arg0->unk_36C)->stick_x != 0 || ((CameraCameraPad *)arg0->unk_36C)->stick_y != 0)) {
        state->unk_194 = 1;
    }
    if (arg0->unk_3D0->unk_65 != 0) {
        player = &((CameraCameraTarget *)D_800CC2D0)[arg0->unk_3D0->unk_65 - 1];
    } else {
        player = arg0->unk_3D0;
    }
    active = state->unk_11A == 2 || mode == 0x1B || mode == 0x1F || mode == 0x29;
    if ((mode == 0x23 || mode == 0x24 || mode == 0x16 || mode == 0x18 || mode == 0x41 || mode == 0xC ||
         mode == 0x14 || mode == 0x3F || mode == 0x1B || mode == 0x1F || mode == 0x29) &&
        (*arg0->unk_36C & 0x10) && active &&
        ((s32)arg0->unk_3D0->unk_28 == 0 || (s32)player->unk_28 == 0) &&
        arg0->unk_3D0->unk_104 == 0 && state->unk_197 == 0) {
        // RULE-EXCEPTION: frame and block local, the reference reserves a home at sp+0x74 that no instruction touches and loads mode (lw a2,0xB4(sp)) at 0x15126B90 after the status load; inlined into the angle expression the frame is 0xc8 not 0xd0 (score 3357), declared at function top 60, inside the inner if 325
        f32 offset;

        // RULE-EXCEPTION: reload, the reference reloads arg0->unk_3D4 (lw t8,0x3D4(s0)) at 0x15126598; state here scores 1935
        arg0->unk_3D4->unk_198 = 0;
        arg0->unk_73C = 0;
        if ((mode == 0x1F || mode == 0x29) && !(arg0->unk_5F0 & 4)) {
            offset = player->unk_2E4 * 0.02f;
            angle = (player->field_40 - 90.0f) - offset;
            state->unk_194 = 1;
        } else {
            angle = arg0->unk_3D0->field_40 - 90.0f;
        }
        func_15048758(&angle);
        radians = angle * 0.017453292f;
        func_151239CC(arg0, 1);
        state->unk_197 = 2;
        func_151C9BA0((u8 *)arg0, mode);
        // RULE-EXCEPTION: reload, the reference reloads arg0->unk_3D4 (lw a1,0x3D4(s0)) at 0x15126668 and 0x15126BCC; state in both calls scores 10514
        func_1512623C((u8 *)player, (u8 *)arg0->unk_3D4, mode, &arg0->unk_2F8.x, &arg0->unk_2F8.y, &arg0->unk_2F8.z,
                      arg0->unk_5F0 & 0x10);
        arg0->unk_2BC.x = arg0->unk_2F8.x + func_15047D60(radians) * 100.0f;
        // RULE-EXCEPTION: reload, the reference reloads arg0->unk_3D4 (lw t8,0x3D4(s0)) at 0x151266B0; state here scores 1160
        arg0->unk_2BC.y = arg0->unk_3D0->field_18 + arg0->unk_3D4->unk_114 * 0.75f;
        arg0->unk_2BC.z = arg0->unk_2F8.z + func_15047C00(radians) * 100.0f;
        state->unk_13C = arg0->unk_2F8;
        state->unk_18C = arg0->unk_37C;
        state->unk_160 = arg0->unk_2F8;
        if (mode != state->unk_190) {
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
            state->unk_184 = (0.0f - min_zoom) * t + min_zoom;
            state->unk_194 = 1;
            state->unk_190 = mode;
        }
        if (state->unk_194 != 0) {
            state->unk_174 = angle;
            state->unk_178 = 0.0f;
            state->unk_170 = 0.0f;
            state->unk_17C = 0.0f;
            state->unk_180 = 0.0f;
            state->unk_194 = 0;
            state->unk_16C = state->unk_174;
        }
        state->unk_188 = state->unk_184 * aspect;
        arg0->unk_19C = state->unk_184;
        arg0->unk_1A0 = state->unk_188;
        arg0->unk_1A4 = state->unk_184;
        arg0->unk_1A8 = state->unk_188;
        func_1510B32C(arg0->unk_23D, arg0->unk_19C, arg0->unk_1A0, 1.0f);
        D_800BE628[arg0->unk_23D].field84 = 1.0f;
        func_150627D4(arg0->unk_3D0);
        D_800DBFF4[arg0->unk_23D] = 2;
        if (mode == 0x24 || mode == 0x23) {
            func_1000FA64(0x605, 0, 0, 0, 0x6590, 0x12C, 0x12B, func_15127520, (s32)arg0,
                          (u32)(-arg0->unk_1A4 * 10000.0f), 0, 0);
        } else if (mode == 0x1B || mode == 0x1F || mode == 0x29) {
            sound = state->unk_174 * state->unk_178;
            func_1000FA64(0x622, 0, 0, 0, 0x6590, 0x12C, 0x12B, func_15127520, (s32)arg0,
                          (u32)(-arg0->unk_1A4 * 10000.0f) | 0x80000000, 0x100, 0);
            func_1000FA64(0x622, 0, 0, 0, 0x3E80, 0x12C, 0x12B, func_151277B0, (s32)arg0,
                          *(s32 *)&sound, 0x100, 0);
        }
        player->unk_2FC |= 1 << arg0->unk_23D;
        player->unk_74 |= 1 << arg0->unk_23D;
    }
    status = state->unk_197;
    if (status == 0) {
        return 0;
    }
    if (status == 2) {
        buttons = *arg0->unk_36C;
        func_1512623C((u8 *)player, (u8 *)arg0->unk_3D4, mode, &arg0->unk_2F8.x, &arg0->unk_2F8.y, &arg0->unk_2F8.z,
                      arg0->unk_5F0 & 0x10);
        ratio = arg0->unk_19C / min_zoom;
        ratio = (ratio < 0.0f) ? 0.0f : ((ratio > 1.0f) ? 1.0f : ratio);
        if (!(buttons & 0x10) || mode == 0 || state->unk_1AC != 0 ||
            (arg0->unk_3D0->unk_1CA == 0 && mode != 0x29) ||
            (arg0->unk_3D0->unk_104 != 0 && arg0->unk_3D0->unk_65 == 0 && (s32)arg0->unk_3D0->unk_28 != 0 && mode != 0x1F &&
             mode != 0x29)) {
            func_15127EB8((struct108 *)arg0);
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
        dx = (f32)((CameraCameraPad *)arg0->unk_36C)->stick_x * ((CameraCameraPad *)arg0->unk_36C)->stick_x * (t * t) * ((((CameraCameraPad *)arg0->unk_36C)->stick_x < 0) ? -1 : 1);
        dy = (f32)((CameraCameraPad *)arg0->unk_36C)->stick_y * ((CameraCameraPad *)arg0->unk_36C)->stick_y * (t * t) * ((((CameraCameraPad *)arg0->unk_36C)->stick_y < 0) ? -1 : 1);
        if (mode == 0x1B) {
            dx *= 0.25f;
            dy *= 0.5f;
            dx = (dx < -3.0f) ? -3.0f : ((dx > 3.0f) ? 3.0f : dx);
            dy = (dy < -3.0f) ? -3.0f : ((dy > 3.0f) ? 3.0f : dy);
        } else if (mode == 0xC) {
            dx *= 1.5f;
            dy *= 1.5f;
        }
        state->unk_174 -= dx;
        state->unk_178 += dy;
        func_15048758(&state->unk_174);
        if (mode == 0x1F || mode == 0x29) {
            state->unk_178 = (state->unk_178 < -80.0f) ? -80.0f
                : ((state->unk_178 > 30.0f) ? 30.0f : state->unk_178);
        } else if (mode == 0x1B) {
            state->unk_178 = (state->unk_178 < -60.0f) ? -60.0f
                : ((state->unk_178 > 50.0f) ? 50.0f : state->unk_178);
        } else {
            state->unk_178 = (state->unk_178 < -80.0f) ? -80.0f
                : ((state->unk_178 > 80.0f) ? 80.0f : state->unk_178);
        }
        func_15049688(&state->unk_16C, state->unk_174, &state->unk_17C, 6.0f, 8.0f, arg0->unk_7B4);
        func_15049688(&state->unk_170, state->unk_178, &state->unk_180, 6.0f, 8.0f, arg0->unk_7B4);
        // RULE-EXCEPTION: always-true test, the reference compares mode with 0x29 at 0x15127060 and 0x1F at 0x1512706C before reading D_800BE616; without the test 3999
        if (mode != 0x16 && mode != 0xC && (mode != 0x29 || mode != 0x1F || D_800BE616 != 0) &&
            (buttons & 0xC) != 0xC) {
            // RULE-EXCEPTION: redundant test, the reference re-tests mode == 0xC (beq t1,v0) at 0x151270A4; without it 535
            if ((buttons & 8) && min_zoom < arg0->unk_1A4 && mode != 0xC) {
                arg0->unk_1A4 -= zoom_step;
                arg0->unk_1A8 -= zoom_step * aspect;
            } else if ((buttons & 4) && arg0->unk_1A4 < 0.0f) {
                arg0->unk_1A4 += zoom_step;
                arg0->unk_1A8 += zoom_step * aspect;
            }
        }
        if (mode == 0x24) {
            arg0->unk_1A4 = (arg0->unk_1A4 < min_zoom) ? min_zoom
                : ((arg0->unk_1A4 > 0.0f) ? 0.0f : arg0->unk_1A4);
            arg0->unk_1A8 = (arg0->unk_1A8 < min_zoom * aspect) ? min_zoom * aspect
                : ((arg0->unk_1A8 > 0.0f) ? 0.0f : arg0->unk_1A8);
        } else if (mode == 0x1B) {
            lo = min_zoom * 0.5f;
            arg0->unk_1A4 = (arg0->unk_1A4 < lo) ? lo
                : ((arg0->unk_1A4 > 0.0f) ? 0.0f : arg0->unk_1A4);
            arg0->unk_1A8 = (arg0->unk_1A8 < lo * aspect) ? lo * aspect
                : ((arg0->unk_1A8 > 0.0f) ? 0.0f : arg0->unk_1A8);
        } else {
            lo = min_zoom * 0.75f;
            arg0->unk_1A4 = (arg0->unk_1A4 < lo) ? lo
                : ((arg0->unk_1A4 > 0.0f) ? 0.0f : arg0->unk_1A4);
            arg0->unk_1A8 = (arg0->unk_1A8 < lo * aspect) ? lo * aspect
                : ((arg0->unk_1A8 > 0.0f) ? 0.0f : arg0->unk_1A8);
        }
        arg0->unk_19C = arg0->unk_1A4;
        arg0->unk_1A0 = arg0->unk_1A8;
        state->unk_184 = arg0->unk_1A4;
        state->unk_188 = arg0->unk_1A8;
        dir.x = 1.0f;
        x = func_15047C00(state->unk_170 * -0.017453292f) * dir.x;
        dir.y = func_15047D60(state->unk_170 * -0.017453292f) * dir.x;
        dir.x = x;
        x = func_15047C00(state->unk_16C * -0.017453292f) * dir.x;
        dir.z = func_15047D60(state->unk_16C * -0.017453292f) * dir.x;
        dir.x = x;
        arg0->unk_2BC.x = arg0->unk_2F8.x + dir.x;
        arg0->unk_2BC.y = arg0->unk_2F8.y + dir.y;
        arg0->unk_2BC.z = arg0->unk_2F8.z + dir.z;
        arg0->unk_2A4 = arg0->unk_3D0->field_14;
        arg0->unk_2A8 = arg0->unk_3D0->field_18;
        arg0->unk_2AC = arg0->unk_3D0->field_1C;
        state->unk_148 = arg0->unk_2BC;
        state->unk_13C = arg0->unk_2F8;
        state->unk_130 = dir;
        func_15048F90(&state->unk_13C, &state->unk_148, &state->unk_130);
        D_800BE628[arg0->unk_23D].field84 = -0.94f * ratio + 1.0f;
        func_1510B128(arg0->unk_23D, arg0->unk_19C, arg0->unk_1A0,
                      D_800BE628[arg0->unk_23D].field84, 71.0f * ratio + 54.0f);
        return 1;
    }
    // RULE-EXCEPTION: fall-off end, the reference leaves status in v0 (or v0,a0 at 0x15126B98) when status is neither 0 nor 2; return status scores 605
}
void func_100111C8(u16);
void func_10010F30(s32, s32, s32, s32, s32);
void func_151CC290(s32);
extern u16 D_800894E0[][3];
extern f32 D_800A3580;

typedef struct Func15127520Arg0 {
    /* 0x00 */ u8 unk_00[0x2];
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u8 unk_08[0x8];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x4];
    /* 0x18 */ u8 *unk_18;
    /* 0x1C */ u32 unk_1C;
    /* 0x20 */ u8 unk_20[0x4];
    /* 0x24 */ u16 unk_24;
} Func15127520Arg0;

typedef struct Func15127520State {
    /* 0x000 */ u8 unk_00[0x1A4];
    /* 0x1A4 */ f32 unk_1A4;
    /* 0x1A8 */ u8 unk_1A8[0x228];
    /* 0x3D0 */ u8 *unk_3D0;
    /* 0x3D4 */ u8 *unk_3D4;
} Func15127520State;

typedef struct Func15127520StateUnk3D0 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
} Func15127520StateUnk3D0;

s32 func_15127520(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, u16 *arg6) {
    u32 previous;
    u8 *state;
    u32 index;
    s32 flags;
    s32 changed;
    f32 amount;

    state = ((Func15127520Arg0 *)arg0)->unk_18;
    index = ((Func15127520Arg0 *)arg0)->unk_1C >> 31;
    previous = ((Func15127520Arg0 *)arg0)->unk_1C & 0xFFFFFF;
    amount = ((Func15127520State *)state)->unk_1A4 * D_800A3580;
    changed = 0;
    if (*arg6 == D_800894E0[index][2]) {
        *arg6 = 0;
    }
    ((Func15127520Arg0 *)arg0)->unk_02 = (s32)((Func15127520StateUnk3D0 *)((Func15127520State *)state)->unk_3D0)->unk_14;
    ((Func15127520Arg0 *)arg0)->unk_04 = (s32)((Func15127520StateUnk3D0 *)((Func15127520State *)state)->unk_3D0)->unk_18;
    ((Func15127520Arg0 *)arg0)->unk_06 = (s32)((Func15127520StateUnk3D0 *)((Func15127520State *)state)->unk_3D0)->unk_1C;
    if (((Func15127520State *)state)->unk_3D4[0x197] == 2) {
        if (previous != (u32)amount) {
            changed = 1;
            ((Func15127520Arg0 *)arg0)->unk_1C = (index << 31) | (u32)amount;
        }
        if (changed != 0) {
            if (*arg6 != D_800894E0[index][0]) {
                if (((Func15127520Arg0 *)arg0)->unk_24 != 0) {
                    func_100111C8(((Func15127520Arg0 *)arg0)->unk_24);
                }
                ((Func15127520Arg0 *)arg0)->unk_24 = 0;
                ((Func15127520Arg0 *)arg0)->unk_10 &= ~0x80;
                *arg6 = D_800894E0[index][0];
            }
            flags = ((Func15127520Arg0 *)arg0)->unk_10;
        } else if (*arg6 == D_800894E0[index][0]) {
            if (((Func15127520Arg0 *)arg0)->unk_24 != 0) {
                func_100111C8(((Func15127520Arg0 *)arg0)->unk_24);
            }
            ((Func15127520Arg0 *)arg0)->unk_24 = 0;
            *arg6 = D_800894E0[index][1];
            func_10010F30(D_800894E0[index][1], 0x4E20, 0x40, 0, 0);
            ((Func15127520Arg0 *)arg0)->unk_10 &= ~0x80;
            flags = ((Func15127520Arg0 *)arg0)->unk_10;
        } else {
            flags = ((Func15127520Arg0 *)arg0)->unk_10;
            if (flags & 0x80) {
                func_151CC290((s32)state);
                func_10010F30(D_800894E0[index][2], 0x4E20, 0x40, 0, 0);
                flags = ((Func15127520Arg0 *)arg0)->unk_10;
            }
        }
    } else {
        return 1;
    }
    ((Func15127520Arg0 *)arg0)->unk_10 = flags & ~0x80;
    return 0;
}
void func_100111C8(u16);

s32 func_151277B0(CameraCameraSoundRecord *arg0, s32 arg1, s32 arg2, s32 arg3,
                   s32 arg4, s32 arg5, u16 *arg6) {
    u32 previous;
    CameraCameraControl *owner;
    u32 timer;
    u32 current;
    s32 changed;
    union { f32 value; u32 bits; } product;

    owner = arg0->unk_18;
    changed = 0;
    previous = arg0->unk_1C & 0xFFFFFF;
    timer = arg0->unk_1C >> 24;
    product.value = owner->unk_3D4->unk_174 * owner->unk_3D4->unk_178;
    current = product.bits & 0xFFFFFF;
    if (*arg6 == 0x622) {
        *arg6 = 0;
    }
    arg0->unk_2 = owner->unk_3D0->field_14;
    arg0->unk_4 = owner->unk_3D0->field_18;
    arg0->unk_6 = owner->unk_3D0->field_1C;
    if (owner->unk_3D4->unk_197 == 2) {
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

s32 func_151279A0(struct127 *arg0, CameraCameraPad *arg1) {
    CameraCameraPlayerState *target;
    s32 mode;
    Vec3f point;
    Vec3f origin;
    f32 scale;
    Vec3f direction;
    f32 horizontal;
    s32 state;
    s32 buttons;
    f32 angle;

    target = (CameraCameraPlayerState *)arg0->unk31C;
    mode = target->unk_78;
    scale = (f32)D_800BE9E4 * 0.016666668f;
    if (mode == 0xC || mode == 0x1B) {
        arg1->buttons |= 0x10;
    }
    if ((mode == 0x23 || mode == 0x24 || mode == 0x16 || mode == 0x12 ||
         mode == 0x18 || mode == 0x41 || mode == 0xC || mode == 0x14 ||
         mode == 0x3F || mode == 0x1B || mode == 0x1F || mode == 0x29) &&
        (arg1->buttons & 0x10) && target->unk_197 == 0) {
        target->unk_197 = 2;
        // RULE-EXCEPTION: uninitialised read, the reference copies origin's home before any store on this path (0x15127A70 addiu $t3,$sp,0x58; 0x15127A80 lw $at,0x0($t3); 0x15127A88 sw $at,0x13C($s0)); dropping the copy scores 3161 with frame 0x70
        target->unk_13C = origin;
        target->unk_174 = arg0->unk40 - 90.0f;
        target->unk_178 = 0.0f;
        target->unk_170 = 0.0f;
        target->unk_17C = 0.0f;
        target->unk_180 = 0.0f;
        target->unk_16C = target->unk_174;
        func_150627D4(arg0);
    }
    state = target->unk_197;
    if (state == 0) {
        return 0;
    }
    if (state == 2) {
        buttons = arg1->buttons;
        angle = (arg0->unk40 - 90.0f) * 0.017453292f;
        point.x = arg0->x_position;
        point.y = arg0->y_position + (f32)target->unk_114 * 0.75f;
        point.z = arg0->z_position;
        origin = point;
        // RULE-EXCEPTION: reuse and dead stores, point's home holds the eye and then these two values, overwritten before any read (0x15127B20 swc1 $ft0,0x64($sp); 0x15127BAC swc1 $ft4,0x64($sp); 0x15127BDC swc1 $ft3,0x6C($sp)); a separate eye Vec3f scores 328 with frame 0x80
        point.x = func_15047D60(angle) * 100.0f + origin.x;
        point.z = func_15047C00(angle) * 100.0f + origin.z;
        origin.y += arg0->y_position - arg0->old_y_position;
        if (!(buttons & 0x10) || mode == 0) {
            target->unk_197 = 0;
            func_150627D4(arg0);
            return 0;
        }
        target->unk_174 -= (f32)arg1->stick_x * 0.025f;
        target->unk_178 += (f32)arg1->stick_y * 0.025f;
        func_15048758(&target->unk_174);
        if (mode == 0x1F || mode == 0x29) {
            target->unk_178 = target->unk_178 < -20.0f ? -20.0f : target->unk_178 > 80.0f ? 80.0f : target->unk_178;
        } else {
            target->unk_178 = target->unk_178 < -80.0f ? -80.0f : target->unk_178 > 80.0f ? 80.0f : target->unk_178;
        }
        func_15049688(&target->unk_16C, target->unk_174, &target->unk_17C, 6.0f, 8.0f, scale);
        func_15049688(&target->unk_170, target->unk_178, &target->unk_180, 6.0f, 8.0f, scale);
        // RULE-EXCEPTION: in-place update, direction.x holds 1.0f and is then rotated in place (0x15127D80 swc1 $ft3,0x48($sp); 0x15127D94 lwc1 $ft5,0x48($sp); 0x15127DC8 swc1 $fv1,0x48($sp)); the 1.0f literal form scores 2029
        direction.x = 1.0f;
        horizontal = func_15047C00(target->unk_170 * -0.017453292f) * direction.x;
        direction.y = func_15047D60(target->unk_170 * -0.017453292f) * direction.x;
        direction.x = horizontal;
        horizontal = func_15047C00(target->unk_16C * -0.017453292f) * direction.x;
        direction.z = func_15047D60(target->unk_16C * -0.017453292f) * direction.x;
        direction.x = horizontal;
        point.x = origin.x + horizontal;
        point.y = origin.y + direction.y;
        point.z = origin.z + direction.z;
        target->unk_148 = point;
        target->unk_13C = origin;
        target->unk_130 = direction;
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
  arg0->unk3D4->unk197 = 0;
  func_151C9ED4(arg0);
  arg0->unk19C = 0.0f;
  arg0->unk1A0 = 0.0f;
  arg0->unk1A4 = 0.0f;
  arg0->unk1A8 = 0.0f;
  func_1510B32C(arg0->unk23D, 0.0f, 0.0f, 1.0f);
  D_800BE628[arg0->unk23D].field84 = 1.0f;
  func_150627D4(arg0->unk3D0);
  D_800DBFF4[arg0->unk23D] = 2;
  v1 = arg0->unk3D0;
  index = v1->unk65;
  if (index)
  {
    v0 = &((struct127 *)D_800CC2D0)[index - 1];
  }
  else
  {
    v0 = v1;
  }
  v0->pad2FC[0] &= ~(1 << arg0->unk23D);
  v0->unk74 &= ~(1 << arg0->unk23D);
  arg0->unk23C = 1;
}
extern void func_1512A390(void);

typedef struct Func15127FECArg0 {
    /* 0x000 */ u8 unk_00[0x2A4];
    /* 0x2A4 */ f32 unk_2A4;
    /* 0x2A8 */ f32 unk_2A8;
    /* 0x2AC */ f32 unk_2AC;
    /* 0x2B0 */ u8 unk_2B0[0x544];
    /* 0x7F4 */ s16 unk_7F4;
    /* 0x7F6 */ u8 unk_7F6[0x2];
    /* 0x7F8 */ f32 unk_7F8;
    /* 0x7FC */ f32 unk_7FC;
    /* 0x800 */ f32 unk_800;
} Func15127FECArg0;

void func_15127FEC(void *arg0, void *arg1, void *arg2) {
    ((Func15127FECArg0 *)arg0)->unk_7F4 = 1;
    ((Func15127FECArg0 *)arg0)->unk_7F8 = ((Func15127FECArg0 *)arg0)->unk_2A4;
    ((Func15127FECArg0 *)arg0)->unk_7FC = ((Func15127FECArg0 *)arg0)->unk_2A8;
    ((Func15127FECArg0 *)arg0)->unk_800 = ((Func15127FECArg0 *)arg0)->unk_2AC;
    func_1512A390();
}
f32 func_15048720(f32, f32, f32);
void func_15124C38(void *, f32 *);
void func_15125594(void *);
void func_151287E0(void *, void *, void *);

extern f32 D_800A35A0;
extern f32 D_800A35A4;
extern f32 D_800A35A8;
extern f32 D_800DC004;

s32 func_15128030(CameraCameraControl *arg0) {
    CameraCameraBlend *state;
    s32 done;
    f32 dx;
    f32 dz;

    state = &arg0->unk_7F4;
    if (arg0->unk_23C) {
        // RULE-EXCEPTION: arg0-based reset beside state, the reference stores these through $s0 (0x15128060 sh $zero,0x834($s0); 0x15128064 sh $zero,0x7F4($s0)); state-> stores score 820
        arg0->unk_7F4.unk_2C = D_800A35A0;
        arg0->unk_7F4.unk_40 = 0;
        arg0->unk_7F4.unk_0 = 0;
        return 0;
    }
    switch (state->unk_0) {
    case 0:
        return 0;
    case 1:
        dx = arg0->unk_2F8.x - arg0->unk_3D0->field_14;
        dz = arg0->unk_2F8.z - arg0->unk_3D0->field_1C;
        state->unk_1C = sqrtf(dx * dx + dz * dz);
        arg0->unk_5E8 = 0.0f;
        arg0->unk_660 = 0.0f;
        arg0->unk_3A8 = 0.0f;
        arg0->unk_65C = 0.0f;
        arg0->unk_83C = arg0->unk_2F8.y - arg0->unk_35C;
        func_15125594(arg0);
        state->unk_20 = arg0->unk_37C;
        func_151287E0(arg0, &state->unk_34, &state->unk_38);
        arg0->unk_840 = state->unk_40;
        state->unk_3C = 0.0f;
        state->unk_0 = 2;
    case 2: {
        f32 angle;

        done = arg0->unk_840 == 0;
        if (arg0->unk_23C) {
            done = 1;
            state->unk_3C = 1.0f;
            arg0->unk_840 = 0;
        } else {
            state->unk_3C = 1.0f - (f32)arg0->unk_840 / state->unk_40;
        }
        func_15123568(arg0);
        state->unk_28 = arg0->unk_374;
        arg0->unk_838 = arg0->unk_348;
        state->unk_10.x = arg0->unk_3D0->field_14;
        func_15124C38(arg0, &state->unk_10.y);
        state->unk_10.z = arg0->unk_3D0->field_1C;
        angle = state->unk_2C;
        while (angle < 0.0f) {
            angle += 360.0f;
        }
        arg0->unk_2A4 = arg0->unk_3D0->field_14;
        arg0->unk_2A8 = arg0->unk_3D0->field_18;
        arg0->unk_2AC = arg0->unk_3D0->field_1C;
        arg0->unk_390 = angle;
        while (arg0->unk_390 < -360.0f) {
            arg0->unk_390 += 360.0f;
        }
        arg0->unk_2BC.x = state->unk_4.x + (state->unk_10.x - state->unk_4.x) * state->unk_3C;
        arg0->unk_2BC.y = state->unk_4.y + (state->unk_10.y - state->unk_4.y) * state->unk_3C;
        arg0->unk_2BC.z = state->unk_4.z + (state->unk_10.z - state->unk_4.z) * state->unk_3C;
        if (arg0->unk_2C != 0x40) {
            arg0->unk_37C = func_15048720(state->unk_3C, state->unk_20, state->unk_2C);
            arg0->unk_39C = arg0->unk_37C * D_800A35A4;
        }
        D_800DC000 = state->unk_1C + (state->unk_28 - state->unk_1C) * state->unk_3C;
        D_800DC004 = arg0->unk_83C + (arg0->unk_838 - arg0->unk_83C) * state->unk_3C;
        arg0->unk_5E8 = func_15048720(state->unk_3C, 0.0f, state->unk_34);
        arg0->unk_3A8 = func_15048720(state->unk_3C, 0.0f, state->unk_38);
        if (done) {
            arg0->unk_7F4.unk_2C = D_800A35A8;
            arg0->unk_7F4.unk_40 = 0;
            arg0->unk_7F4.unk_0 = 0;
            arg0->unk_84 |= 8;
            break;
        }
        arg0->unk_840 -= D_800BE9E4;
        if (arg0->unk_840 < 0) {
            arg0->unk_840 = 0;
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

typedef struct Func151283B8Arg0 {
    /* 0x00 */ u8 unk_00[0x2C];
    /* 0x2C */ s32 unk_2C;
} Func151283B8Arg0;

void func_151283B8(void *arg0) {
    switch (((Func151283B8Arg0 *)arg0)->unk_2C) {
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
            func_15121C80(arg0, 0.0f);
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

void func_151284C4(CameraCameraTargetState *arg0) {
    u8 temp_v1;
    CameraCameraTarget *target;

    func_1512C490(arg0);
    target = arg0->field_3D0;
    temp_v1 = arg0->field_23C;
    arg0->field_2B0 = target->field_14;
    arg0->field_2B4 = target->field_18;
    arg0->field_2B8 = target->field_1C;
    if (temp_v1 != 0) {
        arg0->field_23C = temp_v1 - 1;
    }
    if ((arg0->field_84 & 8) && (arg0->field_5FE <= 0)) {
        arg0->field_5FE = 0x3C;
        func_15128774(arg0, arg0->field_3D0);
    }
}
s32 func_151253CC(u8 *);
s32 func_15128030(CameraCameraControl *);
void func_1512A360(void *);
void func_151256BC(u8 *);
void func_151236D0(u8 *);
void func_1512E4B0(u8 *);
void func_151219D0(u8 *);
void func_1512D380(s32);
s32 func_15126378(CameraCameraControl *);

typedef struct Func15128540Arg0 {
    /* 0x000 */ u8 unk_00[0x2C];
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ u8 unk_30[0x274];
    /* 0x2A4 */ Vec3i unk_2A4;
    /* 0x2B0 */ u8 unk_2B0[0xC];
    /* 0x2BC */ Vec3i unk_2BC;
} Func15128540Arg0;

s32 func_15128540(u8 *arg0) {
    s32 temp_v0;

    if (func_151253CC(arg0) != 0) {
        return 1;
    }
    if (func_15128030((CameraCameraControl *)arg0) != 0) {
        return 0;
    }
    temp_v0 = ((Func15128540Arg0 *)arg0)->unk_2C;
    if (temp_v0 & 0x80000) {
        func_1512A360(arg0);
        ((Func15128540Arg0 *)arg0)->unk_2BC =
            ((Func15128540Arg0 *)arg0)->unk_2A4;
        func_151256BC(arg0);
        func_151236D0(arg0);
        func_151284C4((CameraCameraTargetState *)arg0);
        return 1;
    }
    if (temp_v0 & 0x100000) {
        func_1512E4B0(arg0);
        func_151236D0(arg0);
        func_151284C4((CameraCameraTargetState *)arg0);
        return 1;
    }
    if (temp_v0 & 0x200000) {
        func_151219D0(arg0);
        func_151236D0(arg0);
        func_151284C4((CameraCameraTargetState *)arg0);
        return 1;
    }
    if (temp_v0 & 0x400000) {
        func_1512D380((s32)arg0);
        func_151236D0(arg0);
        func_151284C4((CameraCameraTargetState *)arg0);
        return 1;
    }
    if (func_15126378((CameraCameraControl *)arg0) != 0) {
        func_151284C4((CameraCameraTargetState *)arg0);
        return 1;
    }
    return 0;
}
void func_15128680(s32 arg0) {

}
typedef struct Func1512868CTempV1 {
    /* 0x000 */ u8 unk_00[0x31C];
    /* 0x31C */ void *unk_31C;
} Func1512868CTempV1;

typedef struct Func1512868CArg0 {
    /* 0x000 */ u8 unk_00[0x2C];
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ u8 unk_30[0x54];
    /* 0x084 */ s32 unk_84;
    /* 0x088 */ u8 unk_88[0x54];
    /* 0x0DC */ s32 unk_DC;
    /* 0x0E0 */ u8 unk_E0[0x54];
    /* 0x134 */ s32 unk_134;
    /* 0x138 */ u8 unk_138[0x54];
    /* 0x18C */ f32 unk_18C;
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ f32 unk_198;
    /* 0x19C */ u8 unk_19C[0x18];
    /* 0x1B4 */ s16 unk_1B4;
    /* 0x1B6 */ u8 unk_1B6[0x87];
    /* 0x23D */ u8 unk_23D;
    /* 0x23E */ u8 unk_23E[0x12A];
    /* 0x368 */ s16 unk_368;
    /* 0x36A */ u8 unk_36A[0x62];
    /* 0x3CC */ s16 unk_3CC;
    /* 0x3CE */ u8 unk_3CE[0x2];
    /* 0x3D0 */ void *unk_3D0;
    /* 0x3D4 */ u8 *unk_3D4;
    /* 0x3D8 */ u8 unk_3D8[0x29C];
    /* 0x674 */ f32 unk_674;
    /* 0x678 */ u8 unk_678[0xC4];
    /* 0x73C */ s16 unk_73C;
} Func1512868CArg0;

typedef struct Func1512868CArg0Unk3D4 {
    /* 0x000 */ u8 unk_00[0x198];
    /* 0x198 */ s8 unk_198;
} Func1512868CArg0Unk3D4;

void func_1512868C(u8 *arg0) {
    s32 var_v1;
    s32 temp_v0;
    u8 *temp_v1;

    for (var_v1 = 0; var_v1 < 0x15; var_v1++) {
        *(s16 *)(arg0 + 0x20C + var_v1 * 2) = 0;
    }
    ((Func1512868CArg0 *)arg0)->unk_2C = 1;
    ((Func1512868CArg0 *)arg0)->unk_DC = 0;
    ((Func1512868CArg0 *)arg0)->unk_134 = 1;
    ((Func1512868CArg0 *)arg0)->unk_84 = 0xE;
    ((Func1512868CArg0 *)arg0)->unk_1B4 = 3;
    func_15124B18(arg0);
    temp_v0 = ((Func1512868CArg0 *)arg0)->unk_23D;
    temp_v1 = (void *)((temp_v0 * 0x32C) + D_800CC2D0);
    ((Func1512868CArg0 *)arg0)->unk_3D0 = temp_v1;
    ((Func1512868CArg0 *)arg0)->unk_3CC = (s16) temp_v0;
    ((Func1512868CArg0 *)arg0)->unk_368 = (s16) temp_v0;
    *(void * *)&((Func1512868CArg0 *)arg0)->unk_3D4 = ((Func1512868CTempV1 *)temp_v1)->unk_31C;
    ((Func1512868CArg0 *)arg0)->unk_190 = 0.0f;
    ((Func1512868CArg0 *)arg0)->unk_198 = 0.0f;
    ((Func1512868CArg0 *)arg0)->unk_18C = 0.0f;
    ((Func1512868CArg0 *)arg0)->unk_194 = 0.0f;
    ((Func1512868CArg0 *)arg0)->unk_674 = 1.0f;
    ((Func1512868CArg0Unk3D4 *)((Func1512868CArg0 *)arg0)->unk_3D4)->unk_198 = 0;
    ((Func1512868CArg0 *)arg0)->unk_73C = 0;
}
extern f32 D_800A35AC;

typedef struct Func15128774Camera {
    /* 0x000 */ u8 unk_00[0x23C];
    /* 0x23C */ u8 unk_23C;
    /* 0x23D */ u8 unk_23D[0xBB];
    /* 0x2F8 */ f32 unk_2F8;
    /* 0x2FC */ f32 unk_2FC;
    /* 0x300 */ f32 unk_300;
    /* 0x304 */ f32 unk_304;
    /* 0x308 */ f32 unk_308;
    /* 0x30C */ f32 unk_30C;
    /* 0x310 */ u8 unk_310[0x4C];
    /* 0x35C */ f32 unk_35C;
    /* 0x360 */ u8 unk_360[0x1C];
    /* 0x37C */ f32 unk_37C;
    /* 0x380 */ u8 unk_380[0x50];
    /* 0x3D0 */ u8 *unk_3D0;
    /* 0x3D4 */ u8 *unk_3D4;
} Func15128774Camera;

typedef struct Func15128774Object {
    /* 0x000 */ u8 unk_00[0x14];
    /* 0x014 */ f32 unk_14;
    /* 0x018 */ f32 unk_18;
    /* 0x01C */ f32 unk_1C;
    /* 0x020 */ u8 unk_20[0x160];
    /* 0x180 */ f32 unk_180;
} Func15128774Object;

typedef struct Func15128774CameraUnk3D0 {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ f32 unk_40;
} Func15128774CameraUnk3D0;

typedef struct Func15128774CameraUnk3D4 {
    /* 0x000 */ u8 unk_00[0x18C];
    /* 0x18C */ f32 unk_18C;
} Func15128774CameraUnk3D4;

void func_15128774(CameraCameraTargetState *arg0, CameraCameraTarget *arg1) {
    u8 *camera = (u8 *)arg0;
    u8 *object = (u8 *)arg1;
    f32 coordinate;

    ((Func15128774Camera *)camera)->unk_35C = ((Func15128774Object *)object)->unk_180;
    coordinate = ((Func15128774Object *)object)->unk_14;
    ((Func15128774Camera *)camera)->unk_2F8 = coordinate;
    ((Func15128774Camera *)camera)->unk_304 = coordinate;
    coordinate = ((Func15128774Object *)object)->unk_18;
    ((Func15128774Camera *)camera)->unk_2FC = coordinate;
    ((Func15128774Camera *)camera)->unk_308 = coordinate;
    coordinate = ((Func15128774Object *)object)->unk_1C;
    ((Func15128774Camera *)camera)->unk_300 = coordinate;
    ((Func15128774Camera *)camera)->unk_30C = coordinate;
    ((Func15128774Camera *)camera)->unk_37C =
        ((Func15128774CameraUnk3D0 *)((Func15128774Camera *)camera)->unk_3D0)->unk_40 - 180.0f;
    ((Func15128774CameraUnk3D4 *)((Func15128774Camera *)camera)->unk_3D4)->unk_18C = D_800A35AC;
    ((Func15128774Camera *)camera)->unk_23C = 1;
}
