#include "types.h"
#include "game_functions.h"
#include "game_path.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_C4DC0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_callback_families.md
 */

typedef struct GameC4DC0Owner {
    /* 0x000 */ u8 unk_0[0x8];
    /* 0x008 */ s16 unk_8;
    /* 0x00A */ u8 unk_A[0x4];
    /* 0x00E */ s16 unk_E;
    /* 0x010 */ u8 unk_10[0x6];
    /* 0x016 */ u8 unk_16;
    /* 0x017 */ u8 unk_17;
    /* 0x018 */ u8 unk_18[0x2];
    /* 0x01A */ u8 unk_1A;
    /* 0x01B */ u8 unk_1B;
    /* 0x01C */ u8 unk_1C[0x4];
    /* 0x020 */ u8 unk_20;
    /* 0x021 */ u8 unk_21[2];
    /* 0x023 */ s8 unk_23;
    /* 0x024 */ u8 unk_24[0xD];
    /* 0x031 */ u8 unk_31;
    /* 0x032 */ u16 unk_32;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0x14];
    /* 0x04A */ u8 unk_4A;
    /* 0x04B */ u8 unk_4B[0x3];
    /* 0x04E */ u8 unk_4E;
    /* 0x04F */ u8 unk_4F[2];
    /* 0x051 */ u8 unk_51;
    /* 0x052 */ u8 unk_52[5];
    /* 0x057 */ u8 unk_57;
    /* 0x058 */ u8 unk_58[0x1D];
    /* 0x075 */ u8 unk_75;
    /* 0x076 */ u8 unk_76;
    /* 0x077 */ u8 unk_77;
    /* 0x078 */ u8 unk_78;
    /* 0x079 */ u8 unk_79;
    /* 0x07A */ u8 unk_7A;
    /* 0x07B */ u8 unk_7B;
    /* 0x07C */ u8 unk_7C;
    /* 0x07D */ u8 unk_7D;
    /* 0x07E */ u8 unk_7E[0xC];
    /* 0x08A */ s16 unk_8A;
    /* 0x08C */ s16 unk_8C;
    /* 0x08E */ u8 unk_8E;
    /* 0x08F */ u8 unk_8F;
    /* 0x090 */ u8 unk_90[5];
    /* 0x095 */ u8 unk_95;
    /* 0x096 */ u8 unk_96[0x84];
    /* 0x11A */ u8 unk_11A;
    /* 0x11B */ u8 unk_11B[0xD];
    /* 0x128 */ u8 unk_128;
    /* 0x129 */ u8 unk_129;
    /* 0x12A */ u8 unk_12A[0x6B];
    /* 0x195 */ s8 unk_195;
    /* 0x196 */ s8 unk_196;
    /* 0x197 */ u8 unk_197[0x17];
    /* 0x1AE */ s8 unk_1AE;
    /* 0x1AF */ u8 unk_1AF;
} GameC4DC0Owner;

typedef struct GameC4DC0Actor {
    /* 0x000 */ s32 unk_0;
    /* 0x004 */ u8 unk_4;
    /* 0x005 */ u8 unk_5;
    /* 0x006 */ u8 unk_6[0xA];
    /* 0x010 */ s16 unk_10;
    /* 0x012 */ u8 unk_12[0x2];
    /* 0x014 */ f32 x;
    /* 0x018 */ f32 y;
    /* 0x01C */ f32 z;
    /* 0x020 */ f32 unk_20;
    /* 0x024 */ f32 unk_24;
    /* 0x028 */ f32 unk_28;
    /* 0x02C */ u8 unk_2C[0xF];
    /* 0x03B */ u8 unk_3B;
    /* 0x03C */ f32 unk_3C;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ f32 unk_44;
    /* 0x048 */ f32 unk_48;
    /* 0x04C */ u8 unk_4C[0x10];
    /* 0x05C */ s32 unk_5C;
    /* 0x060 */ u8 unk_60[0x5];
    /* 0x065 */ u8 unk_65;
    /* 0x066 */ u8 unk_66[0x2];
    /* 0x068 */ u8 unk_68[4];
    /* 0x06C */ u8 unk_6C[4];
    /* 0x070 */ u8 unk_70[0x4];
    /* 0x074 */ u8 unk_74;
    /* 0x075 */ u8 unk_75[0x1];
    /* 0x076 */ u16 unk_76;
    /* 0x078 */ u16 unk_78;
    /* 0x07A */ u16 unk_7A;
    /* 0x07C */ u8 unk_7C[0x7];
    /* 0x083 */ u8 unk_83;
    /* 0x084 */ u16 unk_84;
    /* 0x086 */ u8 unk_86[3];
    /* 0x089 */ u8 unk_89;
    /* 0x08A */ u8 unk_8A;
    /* 0x08B */ u8 unk_8B[0x9];
    /* 0x094 */ s32 unk_94;
    /* 0x098 */ u8 unk_98[0x4];
    /* 0x09C */ s32 unk_9C;
    /* 0x0A0 */ s32 unk_A0;
    /* 0x0A4 */ u8 unk_A4;
    /* 0x0A5 */ u8 unk_A5;
    /* 0x0A6 */ u8 unk_A6;
    /* 0x0A7 */ u8 unk_A7;
    /* 0x0A8 */ u8 unk_A8;
    /* 0x0A9 */ u8 unk_A9;
    /* 0x0AA */ u8 unk_AA[3];
    /* 0x0AD */ u8 unk_AD;
    /* 0x0AE */ u8 unk_AE[0xA];
    /* 0x0B8 */ f32 unk_B8;
    /* 0x0BC */ u8 unk_BC[0x14];
    /* 0x0D0 */ u8 unk_D0;
    /* 0x0D1 */ u8 unk_D1[0x23];
    /* 0x0F4 */ s32 unk_F4;
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ u8 unk_FC[0x5];
    /* 0x101 */ u8 unk_101;
    /* 0x102 */ u8 unk_102[0x2];
    /* 0x104 */ u8 unk_104;
    /* 0x105 */ u8 unk_105[0x5];
    /* 0x10A */ u8 unk_10A;
    /* 0x10B */ u8 unk_10B[0x9];
    /* 0x114 */ f32 unk_114;
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ u8 unk_11C[8];
    /* 0x124 */ u8 unk_124;
    /* 0x125 */ u8 unk_125;
    /* 0x126 */ u8 unk_126[2];
    /* 0x128 */ u8 unk_128;
    /* 0x129 */ u8 unk_129[0x13];
    /* 0x13C */ u8 unk_13C;
    /* 0x13D */ u8 unk_13D;
    /* 0x13E */ u8 unk_13E[0x1];
    /* 0x13F */ u8 unk_13F;
    /* 0x140 */ u8 unk_140;
    /* 0x141 */ u8 unk_141[0x3];
    /* 0x144 */ s16 * unk_144;
    /* 0x148 */ u8 unk_148[8];
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ f32 unk_15C;
    /* 0x160 */ u8 unk_160[0x20];
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ u8 unk_184[0x45];
    /* 0x1C9 */ u8 unk_1C9;
    /* 0x1CA */ u8 unk_1CA;
    /* 0x1CB */ u8 unk_1CB[0x1];
    /* 0x1CC */ f32 unk_1CC;
    /* 0x1D0 */ u8 unk_1D0[0x14];
    /* 0x1E4 */ u8 unk_1E4;
    /* 0x1E5 */ u8 unk_1E5[0x25];
    /* 0x20A */ u8 unk_20A;
    /* 0x20B */ u8 unk_20B[4];
    /* 0x20F */ u8 unk_20F;
    /* 0x210 */ u8 unk_210[0x1];
    /* 0x211 */ u8 unk_211;
    /* 0x212 */ u8 unk_212;
    /* 0x213 */ u8 unk_213;
    /* 0x214 */ u8 unk_214[2];
    /* 0x216 */ s16 unk_216;
    /* 0x218 */ s32 unk_218;
    /* 0x21C */ u16 unk_21C;
    /* 0x21E */ u8 unk_21E;
    /* 0x21F */ u8 unk_21F[0x2];
    /* 0x221 */ u8 unk_221;
    /* 0x222 */ u8 unk_222;
    /* 0x223 */ u8 unk_223;
    /* 0x224 */ u8 unk_224[8];
    /* 0x22C */ u16 unk_22C;
    /* 0x22E */ s16 unk_22E;
    /* 0x230 */ u8 unk_230[0x2];
    /* 0x232 */ u8 unk_232;
    /* 0x233 */ u8 unk_233[0x1];
    /* 0x234 */ u8 unk_234;
    /* 0x235 */ u8 unk_235[0x1];
    /* 0x236 */ u8 unk_236;
    /* 0x237 */ u8 unk_237;
    /* 0x238 */ u8 unk_238;
    /* 0x239 */ u8 unk_239;
    /* 0x23A */ u8 unk_23A[0x3];
    /* 0x23D */ u8 unk_23D;
    /* 0x23E */ u8 unk_23E;
    /* 0x23F */ u8 unk_23F[0x7];
    /* 0x246 */ u8 unk_246;
    /* 0x247 */ u8 unk_247;
    /* 0x248 */ u8 unk_248[0x1];
    /* 0x249 */ u8 unk_249;
    /* 0x24A */ u8 unk_24A[0x7];
    /* 0x251 */ u8 unk_251;
    /* 0x252 */ u8 unk_252[0xA];
    /* 0x25C */ s32 unk_25C;
    /* 0x260 */ u8 unk_260[0x15];
    /* 0x275 */ u8 unk_275;
    /* 0x276 */ u8 unk_276[0x54];
    /* 0x2CA */ s8 unk_2CA;
    /* 0x2CB */ u8 unk_2CB[0xD];
    /* 0x2D8 */ f32 unk_2D8[3];
    /* 0x2E4 */ s32 unk_2E4[3];
    /* 0x2F0 */ u8 unk_2F0[0x8];
    /* 0x2F8 */ u16 unk_2F8;
    /* 0x2FA */ u8 unk_2FA;
    /* 0x2FB */ u8 unk_2FB[0x21];
    /* 0x31C */ struct GameC4DC0Owner * owner;
    /* 0x320 */ u8 unk_320[0x8];
    /* 0x328 */ u8 unk_328;
    /* 0x329 */ u8 unk_329[0x3];
} GameC4DC0Actor;



s32 func_15082A44(void *, s32, s32, s32, s32);
s32 func_15083E0C(s32);
void *func_15083E90(u8);
extern s32 D_800D20FC;

s32 func_15097910(s32 arg0, u8 arg1) {
    s32 result;
    s32 index;
    s32 selector;
    void *entry;

    selector = arg0 & 0xFF;
    result = func_15083E0C(selector);
    if (result != -1) {
        entry = func_15083E90(((u8 *)&selector)[3]);
        if (entry == 0) {
            *(u8 *)((u8 *)D_800D20FC + result * 0x30 + 2) = 0;
            if (func_15082A44((void *)(result * 0x30 + D_800D20FC), result, 0, 0, 0) == 0) {
                return -1;
            }
            index = func_15083E0C(((u8 *)&selector)[3]);
            result = index;
        } else {
            result = *(u8 *)((u8 *)entry + 0x13F);
        }
    }
    if (result != 0) {
        result |= 0x2000;
    }
    return result;
}
void func_15060F28(u8 *, s32);
s32 func_15053430(u8 *);
u8 *func_1505EEF4(s32);
extern u8 D_800D2100;
extern s32 D_800D3840;

s32 func_150979CC(s32 arg0, void *arg1) {
    u8 *object;

    object = func_1505EEF4(arg0);
    if (object == NULL) {
        return 0;
    }
    if (arg0 < D_800D2100) {
        *(u8 *)((u8 *)D_800D20FC + arg0 * 0x30 + 2) = 1;
    }
    if (D_800D3840 == 2) {
        if (*(s32 *)((u8 *)arg1 + 4) == 0) {
            func_15060F28(object, 0);
        } else {
            func_15053430(object);
        }
    } else {
        func_15060F28(object, 0);
    }
    return 0xF423F;
}
typedef struct GameC4DC0Link {
    /* 0x00 */ u8 unk_0[0x38];
    /* 0x38 */ s32 unk_38;
} GameC4DC0Link;

void *func_1503195C(void *, s32, s32);
void func_15042D78(u8);
void func_150432CC(s32, s32);
void func_150432FC(s16, s16);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
s32 func_15048AD0(s32, s32);
void func_1504BAF0(void *);
void func_15052F9C(void *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_1505959C(void *, s32);
s32 func_1505D024(void *, s32, u16, s32);
void func_1505D1C4(f32, f32, f32, s32, s32, u16, s32, s32);
void func_1505E650(void *, u16, f32, f32, f32, f32, s32);
void func_1506160C(u8 *, u8, u8, u8, u8);
void func_15063254(void *, s32, s32, f32);
void func_15063404(void *);
void func_150634E4(void *);
void func_15063570(void *);
void *func_15072208(void *, s32);
s32 func_1507BB28(s32, s32);
void func_1507CD64(void *, s32);
void func_1507D1D8(void *);
void func_1507D4F8(s32);
void func_1507EB4C(void *, s32);
void func_15080620(s32, s32, s32, s32);
s32 func_15083568(s32, s32, f32, s32);
void func_150836CC(void *, s32);
s32 func_15084000(s32);
void func_15085410(void *, s32);
void func_15085710(s16, s16, s32);
s32 func_150859AC(s16, s16);
s32 func_15086CBC(s32, f32 *, f32 *, f32 *);
s32 func_15086D48(s32);
void func_1510E7A4(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void func_1514DE94(s32);
void func_15172D28(void *, s32);
void *func_1518BA90(void *, u8, s32);
void func_1518BBF4(void *);
void func_15193660(u8 *, u8, s32);
void func_151D6BFC(u8 *, u8, s32);
extern s32 D_80082FA0;
extern s8 D_8008FD8C;
extern s8 D_8008FD90;
extern u16 D_8008FDBC;
extern s32 D_800BE3E4;
extern u8 D_800BE616;
extern u16 D_800BE710[];
extern u16 **D_800BE728;
extern s8 D_800C3E78;
extern s16 D_800C3FF4[];
extern GameC4DC0Actor D_800CC2D0[];
extern GameC4DC0Actor *D_800D154C;
extern f32 D_800D1898[];
extern u8 D_800D18C0;
extern u8 D_800D2456;
extern u8 D_800D2457;
extern s32 D_800E9D00;

s32 func_15097A8C(s32 arg0, s32 arg1, s32 *arg2) {
    GameC4DC0Actor *actor;
    s32 point;

    actor = (GameC4DC0Actor *)func_1505EEF4(arg0);
    if (actor == NULL) {
        return 0;
    }
    switch (arg1) {
    case 1:
        if (arg2[2] != 0) {
            actor->unk_25C |= arg2[3];
        } else {
            actor->unk_25C &= ~arg2[3];
        }
        return 1;
    case 0x52:
    case 0x5E:
        break;
    case 7:
        D_800D154C = actor;
        func_1504BAF0(D_800D154C);
        return 1;
    case 2:
        actor->unk_25C |= 8;
        return 1;
    case 3:
        actor->unk_25C &= ~8;
        return 1;
    case 4:
        actor->unk_25C |= 0x10;
        return 1;
    case 0xA:
        actor->unk_25C &= ~4;
        break;
    case 6:
        actor->unk_25C |= 4;
        actor->unk_25C &= ~1;
        return 1;
    case 5:
        actor->unk_25C |= 1;
        return 1;
    case 8:
        if (arg2[2] != 0x7FFFFFFF) {
            actor->x = arg2[2];
        }
        if (arg2[3] != 0x7FFFFFFF) {
            actor->y = arg2[3];
        }
        if (arg2[4] != 0x7FFFFFFF) {
            actor->z = arg2[4];
        }
        break;
    case 9:
        point = func_15086D48(arg2[2]);
        if (point != -1) {
            func_15086CBC(point, &actor->x, &actor->y, &actor->z);
        }
        return 1;
    case 0xC:
    case 0xD:
        actor->unk_3C = arg2[2] * (1.0f / 65536.0f);
        break;
    case 0xE:
        actor->unk_20 = arg2[2] * (1.0f / 65536.0f);
        break;
    case 0xF:
        actor->unk_24 = arg2[2] * (1.0f / 65536.0f);
        break;
    case 0x10:
        actor->unk_76 = actor->unk_7A = (u16)(arg2[2] * (1.0f / 65536.0f) * 182.04445f) - 0x4000;
        break;
    case 0x11:
        actor->unk_76 = actor->unk_7A = (u32)(arg2[2] * (1.0f / 256.0f));
        break;
    case 0x12:
        actor->unk_78 = (u32)(arg2[2] * (1.0f / 256.0f));
        break;
    case 0x13:
        actor->unk_125 = arg2[2];
        break;
    case 0x14:
        actor->unk_232 = arg2[2];
        D_800D154C = actor;
        D_800C3E78 = D_800D154C - D_800CC2D0;
        actor->unk_218 = func_1507BB28(0, actor->unk_232);
        actor->unk_21C = 0;
        break;
    case 0x61: {
        s32 value;

        value = arg2[2];
        if (actor->owner != NULL) {
            if (value == -1) {
                value = 0x8000;
            }
            actor->owner->unk_8C = value;
            actor->owner->unk_8F = 0;
            switch (arg2[2]) {
            case -1:
            case 4:
            case 0x2000:
                actor->owner->unk_8A = value;
                actor->owner->unk_8E = 2;
                break;
            }
        }
    }
        break;
    case 0x66:
        func_150432CC((s32)actor, arg2[2]);
        break;
    case 0x67: {
        s32 value;

        value = arg2[2];
        func_15042D78(0);
        switch (D_80082FA0) {
        case 2:
        case 3:
            func_150432FC((value & 1) * 150 + 10, (value >> 1) * 115);
            break;
        }
    }
        break;
    case 0x62: {
        s32 index;

        index = actor - D_800CC2D0;
        if (index >= 0 && index < D_8008FD8C) {
            func_15085710(index, 10, arg2[2]);
        }
        D_800BE3E4 = func_150859AC(index, 6);
    }
        break;
    case 0x63: {
        s32 index;

        index = actor - D_800CC2D0;
        if (index >= 0 && index < D_8008FD8C) {
            func_15085710(index, 9, arg2[2]);
        }
        D_800BE3E4 = func_150859AC(index, 6);
    }
        break;
    case 0x64: {
        s32 value;
        s32 index;

        value = arg2[2];
        if (D_800BE616 == 0 && (D_800E9D00 & 0x200)) {
            value = 0x33;
        }
        index = actor - D_800CC2D0;
        if (index >= 0 && index < D_8008FD8C) {
            func_15085710(index, 2, value);
        }
    }
        break;
    case 0x65: {
        s32 index;

        index = actor - D_800CC2D0;
        if (index >= 0 && index < D_8008FD8C) {
            func_15085710(index, 3, arg2[2]);
        }
    }
        break;
    case 0x5F:
        if ((f32)arg2[2] < actor->unk_44) {
            actor->unk_44 = arg2[2];
        }
        break;
    case 0x60:
        if (arg2[2] < 0) {
            actor->unk_211 = 0xFF;
        } else {
            actor->unk_211 = func_15086D48(arg2[2]);
        }
        actor->unk_20F = 0xFF;
        actor->unk_25C &= ~0x800;
        actor->unk_232 = arg2[3];
        D_800D154C = actor;
        D_800C3E78 = D_800D154C - D_800CC2D0;
        actor->unk_218 = func_1507BB28(0, actor->unk_232);
        actor->unk_21C = 0;
        break;
    case 0x5B:
        if (arg2[2] < 0) {
            actor->unk_211 = 0xFF;
        } else {
            actor->unk_211 = func_15086D48(arg2[2]);
        }
        break;
    case 0x5C:
        if (arg2[2] < 0) {
            actor->unk_20F = 0xFF;
        } else {
            actor->unk_20F = func_15086D48(arg2[2]);
        }
        break;
    case 0x5D:
        if (arg2[2] < 0) {
            actor->unk_212 = 0xFF;
        } else {
            actor->unk_212 = func_15086D48(arg2[2]);
        }
        break;
    case 0xB:
        actor->unk_13D = arg2[2];
        break;
    case 0x15:
        actor->unk_B8 = arg2[2] * (1.0f / 65536.0f);
        break;
    case 0x16:
        actor->unk_48 = arg2[2] * (1.0f / 65536.0f);
        break;
    case 0x17:
        if (arg2[2] != 0) {
            func_1518BA90(actor, 0xFF, 0);
        } else {
            func_1518BBF4(actor);
        }
        break;
    case 0x72: {
        GameC4DC0Owner *owner;

        owner = actor->owner;
        if (owner != NULL) {
            owner->unk_129 = arg2[2];
        } else {
            actor->unk_222 = arg2[2];
        }
        break;
    }
    case 0x18:
        actor->unk_247 = arg2[2];
        break;
    case 0x19:
        if (arg2[2] < 0) {
            actor->unk_222 = arg2[2];
        } else if (func_15084000(arg2[2] & 0xFFFF0FFF) != -1) {
            actor->unk_222 = func_15084000(arg2[2] & 0xFFFF0FFF);
        }
        break;
    case 0x1A:
        actor->unk_20A = arg2[2];
        break;
    case 0x1B:
        if (arg2[2] == 1) {
            actor->unk_9C |= arg2[3];
        } else {
            actor->unk_9C &= ~arg2[3];
        }
        break;
    case 0x1C:
        actor->unk_154 = arg2[2] * (1.0f / 65536.0f);
        actor->unk_158 = arg2[3] * (1.0f / 65536.0f);
        actor->unk_15C = arg2[4] * (1.0f / 65536.0f);
        break;
    case 0x1E:
        if (arg2[2] != 0) {
            actor->unk_2FA |= 0x80;
        } else {
            actor->unk_2FA &= ~0x80;
        }
        break;
    case 0x1F:
        func_15085410(actor, arg2[2] & 0xFFF);
        break;
    case 0x5A:
        func_15172D28(actor, -1);
        break;
    case 0x20:
        actor->unk_1CA = arg2[2];
        if (D_800D3840 == 4) {
            D_800D2456 = actor->unk_1CA;
            D_800D2457 = D_800D2456;
        }
        break;
    case 0x1D:
        if (arg2[2] != 0) {
            actor->unk_89 = 0xFF;
            actor->unk_8A = 0xFF;
            actor->unk_83 = 0xFF;
        } else {
            actor->unk_89 = 0;
            actor->unk_8A = 0;
            actor->unk_83 = 0;
        }
        break;
    case 0x53:
        actor->unk_89 = arg2[2];
        break;
    case 0x21:
        func_15085710(arg0, (s16)arg2[2], arg2[3]);
        break;
    case 0x22: {
        s32 i;

        for (i = 0; i < D_800D3840 - 2; i++) {
            if (arg2[i + 2] != 0x78000000) {
                actor->unk_2D8[i] = arg2[i + 2] * (1.0f / 65536.0f);
            }
        }
    }
        break;
    case 0x23: {
        s32 i;

        for (i = 0; i < D_800D3840 - 2; i++) {
            if (arg2[i + 2] != 0x7FFFFFFF) {
                actor->unk_2E4[i] = arg2[i + 2];
            }
        }
    }
        break;
    case 0x25:
        actor->owner->unk_8 = arg2[2];
        actor->owner->unk_E = 0xA6;
        break;
    case 0x24:
        if (arg2[2] == 0) {
            func_1507EB2C((struct GameAB760State *)actor);
            actor->owner->unk_8 = 0;
            actor->owner->unk_16 = 0;
        } else {
            actor->owner->unk_8 = 1;
            if (arg2[2] == 1) {
                func_1507EB4C(actor, 0x15);
            } else if (arg2[2] == 2) {
                func_1507EB4C(actor, 0x2A);
                actor->owner->unk_16 = 0xFF;
            }
        }
        break;
    case 0x26:
        func_15080620(arg0, 0, arg2[2], 0);
        break;
    case 0x27:
        func_15080620(arg0, 1, arg2[2], 0);
        if (D_800D3840 == 3 && arg2[2] == 0) {
            actor->owner->unk_78 = 0;
        }
        break;
    case 0x70:
        if (arg2[3] == 0) {
            actor->owner->unk_128 &= ~arg2[2];
        } else {
            actor->owner->unk_128 |= arg2[2];
        }
        break;
    case 0x28:
        actor->owner->unk_76 = arg2[2];
        break;
    case 0x29:
        actor->unk_251 = arg2[2];
        break;
    case 0x2A:
        func_1505D024(actor, arg2[2], (u16)arg2[3], -1);
        break;
    case 0x2B:
        func_1505D024(actor, arg2[2], (u16)arg2[3], arg2[4]);
        break;
    case 0x2C:
        func_1505D1C4(arg2[3], arg2[4], arg2[5], arg2[2], arg2[6], arg2[7], 0, 0);
        break;
    case 0x2D:
        actor->unk_21E = arg2[2];
        break;
    case 0x2E:
        D_800BE710[arg2[2]] = arg2[3];
        *D_800BE728[arg2[2]] = arg2[3];
        break;
    case 0x56:
        actor->unk_65 = arg2[2];
        break;
    case 0x2F: {
        GameC4DC0Actor *other;

        other = func_15072208(actor, arg2[2]);
        if (other != NULL) {
            switch (arg2[3]) {
            case 0:
                func_15062BDC((u8 *)actor, arg2[4] * (1.0f / 65536.0f), arg2[5] * (1.0f / 65536.0f));
                break;
            case 1:
                func_1505E650(other, (u16)arg2[4], arg2[5] * (1.0f / 65536.0f), arg2[6] * (1.0f / 65536.0f), 0.0f, 0.0f, 0);
                break;
            case 2:
                other->unk_218 = 0;
                other->unk_232 = arg2[4];
                break;
            }
        }
    }
        break;
    case 0x30:
        actor->unk_104 = arg2[2];
        break;
    case 0x31:
        actor->unk_239 = arg2[2];
        break;
    case 0x32:
        actor->unk_10A = arg2[2];
        break;
    case 0x33:
        D_800D1898[arg2[2]] = arg2[3] * (1.0f / 65536.0f);
        break;
    case 0x34: {
        s32 x;
        s32 z;
        f32 y;

        x = D_800DBFF0->unk2F8;
        z = D_800DBFF0->unk300;
        x -= func_15047D60(D_800DBFF0->unk3A0) * 1800.0f;
        z -= func_15047C00(D_800DBFF0->unk3A0) * 1800.0f;
        x += func_150ADA20() % 800 - 400;
        z += func_150ADA20() % 800 - 400;
        if (x < arg2[2]) {
            x = arg2[2] + (arg2[2] - x);
        } else if (arg2[3] < x) {
            x = arg2[3] + (arg2[3] - x);
        }
        if (z < arg2[4]) {
            z = arg2[4] + (arg2[4] - z);
        } else if (arg2[5] < z) {
            z = arg2[5] + (arg2[5] - z);
        }
        y = D_800DBFF0->unk2FC;
        func_1510E7A4(0, 0, &y, 0, 0, 0, x, y, z, y, 0, 0, -10000.0f, 20000.0f);
        actor->x = x;
        actor->y = arg2[6] + y;
        actor->z = z;
    }
        break;
    case 0x35:
        D_800D154C = actor;
        D_800C3E78 = D_800D154C - D_800CC2D0;
        actor->unk_218 = func_1507BB28(0, arg2[2]);
        actor->unk_21C = 0;
        break;
    case 0x36:
        if (arg2[2] != 0) {
            actor->owner->unk_20 |= arg2[3];
        } else {
            actor->owner->unk_20 &= ~arg2[3];
        }
        break;
    case 0x37:
        actor->unk_1E4 = arg2[2];
        break;
    case 0x38:
        actor->unk_232 = arg2[2];
        break;
    case 0x39:
        actor->unk_221 = arg2[2];
        break;
    case 0x3A: {
        f32 scale;

        scale = arg2[2] * (1.0f / 65536.0f);
        func_15062BDC((u8 *)actor, scale, scale);
    }
        break;
    case 0x3B:
        actor->owner->unk_32 |= arg2[2];
        if (D_800D3840 == 4) {
            actor->owner->unk_34 = arg2[3];
        }
        break;
    case 0x3C:
        if (arg2[2] != 0) {
            actor->owner->unk_1A = 1;
        } else {
            actor->owner->unk_1A = 0;
        }
        break;
    case 0x3D:
        if (arg2[2] == 0) {
            actor->unk_94 = ~(arg2[3] | 1);
        } else if (arg2[2] == 1) {
            actor->unk_94 &= ~arg2[3];
        } else {
            actor->unk_94 |= arg2[3];
        }
        break;
    case 0x3E:
        func_1503DE70(actor, arg2[2], arg2[3]);
        break;
    case 0x3F:
        actor->unk_8A = arg2[2];
        break;
    case 0x40:
        if (arg2[2] != 0) {
            actor->unk_F8 |= arg2[3];
        } else {
            actor->unk_F8 &= ~arg2[3];
        }
        break;
    case 0x41:
        actor->unk_1CC = arg2[2];
        break;
    case 0x42:
        actor->unk_246 = arg2[2] >> 8;
        actor->unk_249 = arg2[2] & 0xFF;
        break;
    case 0x43:
        D_800D2104[actor->unk_13F][arg2[2] + 1].x = arg2[3];
        D_800D2104[actor->unk_13F][arg2[2] + 1].y = arg2[4];
        D_800D2104[actor->unk_13F][arg2[2] + 1].z = arg2[5];
        break;
    case 0x44: {
        f32 px;
        f32 py;
        f32 pz;

        point = func_15086D48(arg2[3]);
        if (point != -1) {
            func_15086CBC(point, &px, &py, &pz);
            D_800D2104[actor->unk_13F][arg2[2] + 1].x = px;
            D_800D2104[actor->unk_13F][arg2[2] + 1].y = py;
            D_800D2104[actor->unk_13F][arg2[2] + 1].z = pz;
        }
        break;
    }
    case 0x45:
        actor->owner->unk_7B = arg2[2];
        break;
    case 0x46:
        actor->unk_234 = arg2[2];
        actor->unk_236 = arg2[3];
        actor->unk_237 = arg2[4];
        break;
    case 0x47:
        actor->owner->unk_1B = arg2[2];
        break;
    case 0x48:
        actor->unk_D0 = arg2[2];
        actor->unk_114 = arg2[3];
        break;
    case 0x49:
        actor->unk_1C9 = arg2[2];
        break;
    case 0x4A:
        func_1507EB4C(actor, arg2[2]);
        break;
    case 0x4B: {
        // RULE-EXCEPTION: block, the declaration keeps lw $a1,0x8($s0) after mfc1 $a2,$fv0 (0x1509919C, 0x150991A0); without the block it moves ahead of the mfc1 and scores 80 (20 is the relocation-only baseline); any declaration works, an anim copy would add a frame slot
        s32 func_15083568(s32, s32, f32, s32);

        func_15083568((s32)actor, arg2[2], 0.0f, 0);
        break;
    }
    case 0x4C: {
        // RULE-EXCEPTION: once-used copy, the reference loads arg2[2] into $a1 (0x150991B4 lw $a1,0x8($s0)) before or $a0,$s1; inline scores 204, an unused declaration 140, a block-scope prototype 204
        s32 anim;

        anim = arg2[2];
        func_150836CC(actor, anim);
        break;
    }
    case 0x4D: {
        // RULE-EXCEPTION: once-used copies, type and count put the loads first (0x150991C8 lw $a1,0x8($s0); 0x150991CC lw $a2,0xC($s0)); inline type scores 354 (unused declaration 290), inline count 204 (unused declaration 140)
        s32 type;
        s32 count;
        GameC4DC0Link *link;

        type = arg2[2];
        count = arg2[3];
        link = func_1503195C(actor, type, count);
        if (link != NULL) {
            link->unk_38 = arg2[4];
        }
    }
        break;
    case 0x4E: {
        GameC4DC0Actor *other;
        // RULE-EXCEPTION: frame, the reference reserves a home at 0xC0 that no instruction touches; without this local the lower homes shift (score 84; without both this and the 0x8D id the frame is 0x120 not 0x128, score 266)
        s32 index;

        other = func_15083E90(arg2[2] & 0xFF);
        if (other != NULL) {
            if (arg2[4] == 0) {
                actor->unk_101 |= 4;
            }
            index = other - D_800CC2D0;
            actor->unk_65 = index + 1;
            actor->unk_5C = arg2[3];
        }
    }
        break;
    case 0x4F:
        actor->unk_3B = arg2[2];
        break;
    case 0x50:
        actor->unk_74 = (actor->unk_74 & ~arg2[3]) | arg2[2];
        break;
    case 0x51:
        actor->owner->unk_4A = arg2[2];
        break;
    case 0x54: {
        // RULE-EXCEPTION: once-used copy, the reference loads arg2[2] (0x150992B0 lw $t0,0x8($s0)) before the D_800D3840 test; reading it at the call scores 719 (unused declaration 655)
        s32 kind;
        s32 index;
        s32 value;

        kind = arg2[2];
        if (D_800D3840 == 3) {
            index = 1;
            value = 0;
        } else {
            index = 2;
            value = arg2[3];
        }
        func_1506160C((u8 *)actor, index, kind, value, 0);
    }
        break;
    case 0x57:
        actor->unk_21C = arg2[2];
        break;
    case 0x58:
        actor->unk_140 = arg2[2];
        break;
    case 0x55: {
        s32 index;

        index = actor - D_800CC2D0;
        if (index < 4) {
            *D_800BE728[index] |= 0x4000;
            D_800BE710[index] |= 0x4000;
        }
    }
        break;
    case 0x59:
        actor->unk_20B[arg2[3]] = arg2[2];
        break;
    case 0x68:
        actor->unk_10 = arg2[2];
        break;
    case 0x69:
        D_800D18C0 |= arg2[2];
        break;
    case 0x6C:
        if (arg2[2] == 9) {
            func_15063404(actor);
        } else if (arg2[2] == 0x3B) {
            func_15063570(actor);
        }
        break;
    case 0x6D:
        if (arg2[2] == 9) {
            func_150634E4(actor);
        }
        break;
    case 0x6A:
        if (arg2[2] != 0) {
            actor->unk_101 |= 1;
        } else {
            actor->unk_101 &= ~1;
        }
        break;
    case 0x6B:
        if (arg2[2] == 1) {
            actor->unk_101 |= arg2[3];
        } else {
            actor->unk_101 &= ~arg2[3];
        }
        break;
    case 0x6E: {
        // RULE-EXCEPTION: once-used copies, slot and level are loaded first into $v1 and $a0 (0x1509948C lw $v1,0x8($s0); 0x15099490 lw $a0,0xC($s0)); inline slot scores 1199 (unused declaration 1135), inline level 1119 (unused declaration 1055)
        s32 slot;
        s32 level;

        slot = arg2[2];
        level = arg2[3];
        actor->unk_6C[slot] = level + 10;
    }
        break;
    case 0x6F: {
        // RULE-EXCEPTION: once-used copies, slot and level are loaded first into $v1 and $a0 (0x150994A8 lw $v1,0x8($s0); 0x150994AC lw $a0,0xC($s0)); inline slot scores 1109 (unused declaration 1045), inline level 1099 (unused declaration 1035)
        s32 slot;
        s32 level;

        slot = arg2[2];
        level = arg2[3];
        actor->unk_68[slot] = level;
    }
        break;
    case 0x71: {
        s32 lo;
        s32 hi;
        s32 dist;
        s32 range;
        f32 angle;

        if (arg2[6] >= arg2[7]) {
            lo = arg2[7] ^ arg2[6];
            hi = arg2[7] ^ lo;
            arg2[6] = lo ^ hi;
            arg2[7] = hi;
        }
        dist = func_15048AD0((f32)arg2[6], (f32)arg2[7]);
        dist = arg2[6] + func_150ADA20() % dist;
        range = arg2[4] + func_150ADA20() % (arg2[5] - arg2[4]);
        angle = dist * 0.017453292f;
        actor->x = arg2[2] + func_15047D60(angle) * -(f32)range;
        actor->z = arg2[3] + func_15047C00(angle) * -(f32)range;
    }
        break;
    case 0x73:
        actor->unk_0 = arg2[2];
        break;
    case 0x74:
        actor->owner->unk_31 = arg2[2];
        break;
    case 0x75:
        if (arg2[2] != 0) {
            actor->unk_2F8 |= arg2[3];
        } else {
            actor->unk_2F8 &= ~arg2[3];
        }
        break;
    case 0x76: {
        GameC4DC0Owner *owner;

        owner = actor->owner;
        if (owner != NULL) {
            owner->unk_1AE = arg2[2];
        }
        break;
    }
    case 0x77:
        D_800C3FF4[0] = arg2[2];
        D_800C3FF4[1] = arg2[3];
        D_800C3FF4[2] = arg2[4];
        break;
    case 0x78:
        switch (arg2[2]) {
        case 0: {
            s32 index;

            func_15083568((s32)actor, 0x79, 0.0f, 0);
            index = actor - D_800CC2D0;
            if (index < D_8008FD90) {
                actor->owner->unk_4E = 2;
                func_1505E650(actor, 5, 1.0f, 0.0f, 0.0f, 0.0f, 0);
            }
            break;
        }
        case 1:
            func_1514DE94((s32)actor);
            break;
        case 2:
            actor->owner->unk_17 = 1;
            actor->unk_1C9 = 6;
            break;
        case 3: {
            GameC4DC0Actor *other;

            other = (GameC4DC0Actor *)func_1505EEF4(arg2[3] & 0xFFFF0FFF);
            if (other != NULL) {
                actor->owner->unk_4E = 1;
                func_15052F9C(other, 50.0f, 0x17, 4, 0, 1, 0, 0, 1, 0);
            }
            break;
        }
        case 4:
            func_15193660((u8 *)actor, 0xFF, 1);
            func_151937F4(actor, 0xFF, 1);
            func_151D6BFC((u8 *)actor, 0xFF, 1);
            break;
        case 5:
            func_1505E650(actor, 0x16, 1.0f, 0.0f, 0.0f, 0.0f, 0);
            break;
        }
        break;
    case 0x79:
        if (arg2[2] != 0) {
            actor->owner->unk_7D = 1;
        } else {
            actor->owner->unk_7D = 0;
        }
        break;
    case 0x7A: {
        GameC4DC0Actor *other;
        s32 index;

        other = func_15083E90(arg2[2] & 0xFF);
        if (other != NULL) {
            index = other - D_800CC2D0;
            actor->unk_13C = index + 100;
            actor->unk_3C = 0.0f;
            func_1505959C(other, actor - D_800CC2D0);
        }
    }
        break;
    case 0x7B:
        actor->owner->unk_1AF = arg2[2];
        break;
    case 0x7C:
        actor->unk_23E = arg2[2];
        break;
    case 0x7D:
        actor->unk_328 = arg2[2] + 1;
        break;
    case 0x7E:
        actor->owner->unk_7C = arg2[2];
        break;
    case 0x7F:
        *actor->unk_144 = arg2[2];
        break;
    case 0x80: {
        f32 speed;

        speed = arg2[4] * 0.01f;
        func_15063254(actor, arg2[2], arg2[3], speed);
        break;
    }
    case 0x81:
        actor->unk_275 = arg2[2];
        break;
    case 0x82: {
        u16 saved;

        saved = D_8008FDBC;
        D_8008FDBC = 0;
        func_1507D1D8(actor);
        D_8008FDBC = saved;
    }
        break;
    case 0x83:
        actor->unk_238 = arg2[2];
        break;
    case 0x84:
        actor->owner->unk_4E = arg2[2];
        break;
    case 0x85:
        func_1507D4F8(actor - D_800CC2D0);
        break;
    case 0x86:
        actor->unk_23D = arg2[2];
        break;
    case 0x87:
        func_1507CD64(actor, 0xF);
        break;
    case 0x88:
        func_1507CD64(actor, 9);
        break;
    case 0x89:
        actor->unk_22E = arg2[2];
        break;
    case 0x8A:
        actor->unk_A4 = arg2[2];
        actor->unk_A5 = arg2[3];
        actor->unk_A6 = arg2[4];
        actor->unk_A0 = arg2[5];
        actor->unk_A7 = arg2[6];
        break;
    case 0x8C:
        actor->owner->unk_11A = arg2[2];
        break;
    case 0x8B: {
        s32 index;

        index = actor - D_800CC2D0;
        if (D_80082FA0 >= index) {
            func_1517EE40(arg2[2], arg2[3], arg2[4], arg2[5], arg2[6], index);
        }
        break;
    }
    case 0x8D: {
        s32 i;
        // RULE-EXCEPTION: frame, the reference reserves a home at 0x64 that no instruction touches; without this local the lower homes shift (score 60; without both this and the 0x4E index the frame is 0x120 not 0x128, score 266)
        s32 id;

        id = (actor - D_800CC2D0) + 1;
        for (i = 0; i < 25; i++) {
            if (D_800CC2D0[i].unk_0 != 0 && id == D_800CC2D0[i].unk_124 && D_800CC2D0[i].unk_5 == 5) {
                func_15060F28((u8 *)&D_800CC2D0[i], 0);
            }
        }
    }
        break;
    case 0x8E:
        actor->unk_180 = arg2[2];
        break;
    default:
        return 0;
    }
    return 1;
}

typedef struct GameC4DC0Node {
    /* 0x0 */ u8 unk_0[0x7];
    /* 0x7 */ u8 unk_7;
    /* 0x8 */ u8 unk_8[0x8];
} GameC4DC0Node;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);
s32 func_1505A630(f32, f32, s32);
u8 func_15085420(void *);
u8 func_15085DA8(f32);
s32 func_15086098(f32, f32, f32, s8, s8, u8 *, u8 *);
s32 func_15086364(s32, s8, s8, u8 *, u8 *);
f32 func_15086D94(f32, f32, f32, f32, f32);
u32 func_150A2AEC(u32, s32, s32 *);
s32 func_150A3194(s32, s32, s32, s32, s32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
f32 func_15144BC8(f32);
s8 func_151E564C(void);
s32 func_151E565C(void);
extern u8 D_80087298;
extern u8 D_8008729C;
extern u8 D_800D18A8;
extern u8 D_800D18A9;
extern u8 *D_800D2108;
extern GameC4DC0Node *D_800D2350;
extern s32 D_800D3098;
extern s8 D_800E0AC0[];
extern u8 D_800E0BB8[];

s32 func_15099C14(s32 arg0, s32 arg1, s32 *arg2) {
    GameC4DC0Actor *obj;
    GameC4DC0Actor *other;
    s32 result;
    f32 dx;
    f32 dz;

    if (arg1 == 0xB7) {
        return func_15083E0C(arg0 & 0xFF);
    }
    obj = (GameC4DC0Actor *)func_1505EEF4(arg0);
    if (arg1 == 0xB0) {
        if (obj == NULL) {
            return 1;
        }
        return 0;
    }
    if (arg1 == 0xB1) {
        if (obj == NULL) {
            return 1;
        }
        if (obj->unk_0 == 8 || obj->unk_0 == 0x27) {
            return 1;
        }
        return 0;
    }
    if (obj == NULL) {
        return 0;
    }
    switch (arg1) {
    case 0xA5:
        return func_150859AC(arg0, arg2[2]);
    case 0x91:
        return obj->unk_232;
    case 0x92:
        return obj->unk_21C;
    case 0x93:
        return obj->unk_1CA;
    case 0xA8:
        if (obj->unk_104 != 0) {
            return 1;
        }
        break;
    case 0x94:
        if (obj->unk_13D != 0) {
            return 1;
        }
        break;
    case 0x95:
        if (obj->unk_13C != 0 && func_15084000(arg2[2] & 0xFFFF0FFF) + 100 == obj->unk_13C) {
            return 1;
        }
        break;
    case 0x96:
        if (obj->unk_AD == 1) {
            return 1;
        }
        break;
    case 0x97: {
        s32 x = obj->x;
        s32 z = obj->z;

        return (x << 16) | (z & 0xFFFF);
    }
    case 0x98:
        return (s16)obj->y;
    case 0x99: {
        s32 range;

        other = (GameC4DC0Actor *)func_1505EEF4(arg2[2] & 0xFFFF0FFF);
        range = arg2[3];
        dx = obj->x - other->x;
        dz = obj->z - other->z;
        if (dx * dx + dz * dz < range * range) {
            return 1;
        }
        return 0;
    }
    case 0x9A:
        other = (GameC4DC0Actor *)func_1505EEF4(arg2[2] & 0xFFFF0FFF);
        if (other == NULL) {
            return 32000;
        }
        dx = obj->x - other->x;
        dz = obj->z - other->z;
        return sqrtf(dx * dx + dz * dz);
    case 0x9B:
        return sqrtf((obj->x - arg2[2]) * (obj->x - arg2[2]) + (obj->z - arg2[3]) * (obj->z - arg2[3]));
    case 0x9C: {
        s32 yaw;
        f32 angle;

        other = (GameC4DC0Actor *)func_1505EEF4(arg2[2] & 0xFFFF0FFF);
        yaw = func_1505A630(other->x - obj->x, obj->z - other->z, 0) + 0x4000;
        angle = yaw * 0.005493164f;
        return angle * 65536.0f;
    }
    case 0x9D: {
        u16 yaw = func_1505A630(arg2[2] - obj->x, obj->z - arg2[3], 0) - 0x4000;
        f32 angle = yaw * 0.005493164f;

        return angle * 65536.0f;
    }
    case 0x9E: {
        s32 range = arg2[4];
        s32 dx = (s32)obj->x - arg2[2];
        s32 dz = (s32)obj->z - arg2[3];

        if (dx * dx + dz * dz < range * range) {
            return 1;
        }
        return 0;
    }
    case 0x9F:
        return obj->unk_48;
    case 0xA0:
        return obj->unk_223;
    case 0xA1:
        return obj->unk_234;
    case 0xB3:
        return obj->unk_40 * 65536.0f;
    case 0xA4:
        return obj->unk_7A;
    case 0xA2:
        result = 0;
        if (obj->owner->unk_57 != 0) {
            result = 1;
        }
        return result;
    case 0xA3:
        return obj->unk_25C & 0x40;
    case 0xA6:
        return obj->unk_1CC - obj->y > 150.0f;
    case 0xA7:
        return func_15085420(obj) | 0xD000;
    case 0xA9:
        return obj->owner->unk_77;
    case 0xAA:
        return obj->owner->unk_78;
    case 0xAB:
        return obj->owner->unk_79;
    case 0xAC:
        result = func_150A2AEC(obj - D_800CC2D0, D_800D3840 - 2, &arg2[2]);
        if (result != -1) {
            return result | 0x4000;
        }
        return 0;
    case 0xAD:
        return obj->unk_251;
    case 0xAE:
        return obj->unk_3C;
    case 0xAF: {
        GameC4DC0Owner *owner = obj->owner;

        if (owner->unk_16 != 0) {
            return 2;
        }
        if (owner->unk_8 != 0) {
            return 1;
        }
        return 0;
    }
    case 0xB2:
        return obj->unk_2E4[arg2[2]];
    case 0xB4:
        return obj->unk_10A;
    case 0xB5:
        result = obj->unk_10A;
        if (result & 0x80) {
            return D_800CC2D0[result & ~0x80].unk_0;
        }
        return 0xFFFF;
    case 0xB6: {
        u8 *flags = &D_800E0BB8[obj - D_800CC2D0];
        s32 value = *flags;

        *flags &= 0x7F;
        return value;
    }
    case 0xB8:
        return obj->unk_2CA;
    case 0xB9: {
        s32 x = D_800D2104[obj->unk_13F][arg2[2]].x;
        s32 z = D_800D2104[obj->unk_13F][arg2[2]].z;

        return (x << 16) | (z & 0xFFFF);
    }
    case 0xBA:
        return D_800D2104[obj->unk_13F][arg2[2]].y;
    case 0xBB:
        if (obj->unk_65 != 0) {
            return D_800CC2D0[obj->unk_65 - 1].unk_13F;
        }
        return -1;
    case 0xBC:
        return obj->unk_13C;
    case 0xBE:
        return obj->unk_20;
    case 0xBD: {
        GameC4DC0Actor *target = (GameC4DC0Actor *)func_1505EEF4(arg2[2] & 0xFFFF0FFF);

        dx = obj->x - target->x;
        dz = obj->z - target->z;
        return sqrtf(dx * dx + dz * dz);
    }
    case 0xBF:
        return (s32)obj->unk_28 * 65536.0f;
    case 0xC0:
        return obj->owner->unk_1B;
    case 0xC1:
        return obj->owner->unk_4E;
    case 0xC2:
        return obj->unk_3B;
    case 0xC3:
        return obj->unk_F4;
    case 0xC4:
        return obj->unk_25C;
    case 0xC5:
        return obj->unk_89;
    case 0xC7:
        if (obj->unk_211 == 0xFF) {
            return 1;
        }
        return obj->unk_25C & 0x800;
    case 0xDB:
        if (arg2[2] == 1) {
            if (obj->unk_20F == 0xFF) {
                return 0xFF;
            }
            return D_800D2350[obj->unk_20F].unk_7;
        }
        if (obj->unk_211 == 0xFF) {
            return 0xFF;
        }
        return D_800D2350[obj->unk_211].unk_7;
    case 0xC8: {
        f32 x;
        f32 y;
        f32 z;
        s32 found;
        s32 dist;
        s32 dist2;

        if (obj->unk_20F == 0xFF || obj->unk_211 == 0xFF) {
            return 0;
        }
        found = func_15086CBC(obj->unk_20F, &x, &y, &z);
        if (found != 0) {
            x -= obj->x;
            y -= obj->y;
            z -= obj->z;
            dist = (s32)sqrtf(x * x + y * y + z * z) + obj->unk_216;
            if (obj->unk_20F != obj->unk_211) {
                found = func_15086CBC(obj->unk_211, &x, &y, &z);
                if (found != 0) {
                    x -= obj->x;
                    y -= obj->y;
                    z -= obj->z;
                    dist2 = sqrtf(x * x + y * y + z * z);
                    if (dist < dist2) {
                        dist = dist2;
                    }
                }
            }
        } else {
            dist = -1;
        }
        return dist;
    }
    case 0xC9:
        return func_15085DA8(obj->y);
    case 0xCA: {
        u8 none = 0xFF;

        if (obj->unk_20F != 0xFF) {
            return D_800D2350[obj->unk_20F].unk_7;
        }
        D_8008729C = obj->unk_213;
        result = func_15086098(obj->x, obj->y, obj->z, 0, 0, &none, &none);
        obj->unk_213 = result;
        if (result != 0xFF) {
            return D_800D2350[result].unk_7;
        }
        return 0xFF;
    }
    case 0xCB: {
        f32 dx;
        f32 dy;
        f32 dz;
        f32 hitX;
        f32 hitY;
        f32 hitZ;
        f32 hitDist;
        f32 dist;

        other = (GameC4DC0Actor *)func_1505EEF4(arg2[2] & 0xFFFF0FFF);
        if (other == NULL) {
            return 0;
        }
        dx = other->x - obj->x;
        dy = other->y - obj->y;
        dz = other->z - obj->z;
        dist = sqrtf(dx * dx + dy * dy + dz * dz);
        if (func_150AC9C0(obj->x, obj->y + 100.0f, obj->z, dx, dy, dz, NULL, NULL, &hitX, &hitY, &hitZ, &hitDist, NULL, NULL, 0.0f) == 0) {
            return dist;
        }
        if (dist < hitDist) {
            if (func_15086D94(obj->x, obj->y, obj->z, dx, dz) > 0.0f) {
                return 0;
            }
            return dist;
        }
        return 0;
    }
    case 0xCC: {
        s32 entry = func_150A3194(3, 11, obj->x, obj->y, obj->z);
        s32 index;

        if (entry == 0) {
            return -1;
        }
        index = (entry - D_800D3098) / 52;
        return index;
    }
    case 0xCF: {
        u8 node;
        s32 i;
        s32 n;
        s8 count;
        s8 extra;
        u8 list[16];

        extra = 0;
        n = arg2[2];
        count = 0;
        for (i = 0; i < n; i++) {
            list[count] = func_15086D48(arg2[i + 3]);
            if (list[count] != 0xFF) {
                count++;
            }
        }
        // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): n holds the loop bound then the
        // returned node; the ROM keeps both in t0 and stores both to the one home sp+0x13C (sw at 0x1509A8E4 and
        // 0x1509A958); a separate local scores 713.
        n = -1;
        if (count != 0) {
            node = func_15086098(obj->x, obj->y, obj->z, count, extra, list, &extra);
            D_80087298 = 0xFF;
            if (node != 0xFF) {
                func_15086364(node, count, extra, list, &extra);
            }
            if (D_80087298 != 0xFF) {
                n = D_800D2350[D_80087298].unk_7;
            }
        }
        return n;
    }
    case 0xD0: {
        s32 dist;
        f32 x;
        f32 y;
        f32 z;
        s32 point;

        point = func_15086D48(arg2[2]);
        if (func_15086CBC(point, &x, &y, &z) != 0) {
            x -= obj->x;
            z -= obj->z;
            dist = sqrtf(x * x + z * z);
        } else {
            dist = 30000;
        }
        return dist;
    }
    case 0xCD: {
        f32 diff;
        f32 angle;
        f32 target;
        f32 facing;

        other = (GameC4DC0Actor *)func_1505EEF4(arg2[2] & 0xFFFF0FFF);
        angle = (func_1505A630(other->x - obj->x, obj->z - other->z, 0) + 0x4000) * 0.005493164f;
        facing = obj->unk_40;
        target = func_15144BC8(angle);
        diff = func_15144BC8(facing);
        diff = func_15144BC8(diff - target);
        if (diff > 180.0f) {
            diff = -360.0f + diff;
        }
        if (arg2[3] == 1 && diff < 0.0f) {
            diff = -diff;
        }
        return diff;
    }
    case 0xCE: {
        f32 dx;
        f32 dz;
        f32 dist;
        f32 angle;

        other = (GameC4DC0Actor *)func_1505EEF4(arg2[2] & 0xFFFF0FFF);
        dx = other->x - obj->x;
        dz = other->z - obj->z;
        dist = sqrtf(dx * dx + dz * dz);
        angle = (u32)func_1505A630(dist, other->y - obj->y, 0) * 0.005493164f;
        angle = func_15144BC8(angle);
        if (angle > 180.0f) {
            angle = -360.0f + angle;
        }
        if (arg2[3] == 1 && angle < 0.0f) {
            angle = -angle;
        }
        return angle;
    }
    case 0xD1: {
        s32 flags = obj->unk_22C;

        obj->unk_22C = flags & 0xFEFF;
        return flags & 0x100;
    }
    case 0xD2: {
        s32 flags = obj->unk_22C;

        obj->unk_22C = flags & 0xFDFF;
        return flags & 0x200;
    }
    case 0xD4: {
        GameC4DC0Owner *owner = obj->owner;
        s32 result = 0;

        if (owner != NULL) {
            result = owner->unk_78;
        }
        return result;
    }
    case 0xD3: {
        GameC4DC0Owner *owner = obj->owner;
        s32 result = 0;

        if (owner != NULL) {
            switch (owner->unk_75 & 0x7F) {
            case 0x3:
            case 0x9:
            case 0x15:
                return 2;
            case 0x21:
            case 0x22:
                return 3;
            case 0x14:
            case 0x16:
            case 0x18:
            case 0x23:
            case 0x24:
            case 0x37:
            case 0x38:
            case 0x39:
            case 0x3F:
            case 0x41:
                result = 1;
                break;
            }
        }
        return result;
    }
    case 0xD5:
        return func_151E564C();
    case 0xD6:
        return func_151E565C();
    case 0xD7:
        if (obj->unk_1CC - obj->y > 600.0f && obj->unk_118 == -10000.0f) {
            return 1;
        }
        return 0;
    case 0xD8:
        return obj->unk_AD;
    case 0xD9:
        if (obj->unk_A9 == 2) {
            return 1;
        }
        return 0;
    case 0xDA:
        return obj->unk_180;
    case 0xDC:
        if (obj->owner->unk_195 != 0) {
            return obj->owner->unk_196 | 0x80;
        }
        return 0;
    case 0xDD:
        if (obj->owner != NULL) {
            return obj->owner->unk_23;
        }
        return 0;
    case 0xDE:
        return obj - D_800CC2D0;
    case 0xC6: {
        s32 index = obj - D_800CC2D0;

        if (index >= 0 && index < D_8008FD8C) {
            return func_150859AC(index, 6);
        }
        break;
    }
    case 0xDF:
        if (obj->owner != NULL) {
            return obj->owner->unk_1AE;
        }
        return 0;
    case 0xE0:
        return obj->unk_150 * 65536.0f;
    case 0xE1:
        return obj->unk_125;
    case 0xE2:
        return obj->owner->unk_7D;
    case 0xE3:
        return D_800D18A9;
    case 0xE4:
        return D_800D18A8;
    case 0xE5:
        return obj->unk_275;
    case 0xE6:
        if (obj->unk_275 != 0) {
            other = &D_800CC2D0[obj->unk_275 - 1];
            obj->unk_275 = 0;
            if (other->unk_4 == arg2[2]) {
                return 1;
            }
            return 0;
        }
        return 0;
    case 0xE7: {
        GameSpatialPoint *points = D_800D2104[obj->unk_13F];
        s32 count = D_800D2108[obj->unk_13F];
        s32 best = -1;
        s32 x;
        s32 z;
        s32 maxDist;
        s32 minDist;
        s32 i;
        s32 dist;
        s32 dz;
        s32 id;
        GameC4DC0Actor *target;

        if (points != NULL && count != 0) {
            // RULE-EXCEPTION: frame, the ROM frame (0x1E0) has one more home below best (sp+0xCC) that no instruction
            // touches, so it does not show which value owns it; 712 with the mask in the call.
            id = arg2[2] & 0xFFFF0FFF;
            target = (GameC4DC0Actor *)func_1505EEF4(id);
            x = target->x;
            z = target->z;
            maxDist = 100000000;
            minDist = -1;
            if (D_800D3840 >= 4) {
                // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): dist holds each range
                // here, then the x delta and the squared distance in the loop; the ROM keeps all of them in v1 (lw at
                // 0x1509B004 and 0x1509B01C, subu at 0x1509B054, addu at 0x1509B06C) but stores none, so it does not
                // show that they share one local; a separate range local scores 55.
                dist = arg2[3];
                minDist = dist * dist;
                if (D_800D3840 >= 5) {
                    dist = arg2[4];
                    maxDist = dist * dist;
                }
            }
            for (i = 0; i < count; i++, points++) {
                // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): dist holds the x delta
                // then the squared distance; both are in v1 (0x1509B054, 0x1509B06C), which is register evidence only;
                // a separate x delta scores 380 at best.
                dist = points->x - x;
                dz = points->z - z;
                dist = dz * dz + dist * dist;
                if (dist < maxDist && minDist < dist) {
                    best = i;
                    maxDist = dist;
                }
            }
        }
        return best;
    }
    case 0xE8:
        return obj->unk_84;
    case 0xE9:
        return obj->owner->unk_51;
    case 0xEA: {
        // RULE-EXCEPTION: frame, the ROM frame (0x1E0) has room for two more locals here that no instruction touches;
        // 895 with arg2[2] and arg2[3] in the call.
        s32 type = arg2[2];
        s32 count = arg2[3];
        GameC4DC0Link *anim = func_1503195C(obj, type, count);

        if (anim != NULL) {
            return anim->unk_38;
        }
        return 0;
    }
    case 0xEB: {
        s32 x = arg2[2];
        s32 z = arg2[3];
        f32 radius = arg2[4];
        f32 length;
        Vec3f *d;
        Vec3f delta;
        f32 distSq;
        f32 scale;

        // RULE-EXCEPTION: interchangeable form, the ROM reloads delta.x and delta.z after storing them (sp+0x7C at
        // 0x1509B268, sp+0x84 at 0x1509B270), as access through a pointer does; 350 with direct member access.
        d = &delta;
        d->x = obj->x - x;
        d->y = 0.0f;
        d->z = obj->z - z;
        distSq = d->z * d->z + d->x * d->x;
        if (distSq <= radius * radius) {
            x = obj->x;
            z = obj->z;
        } else {
            // RULE-EXCEPTION: frame, the ROM frame (0x1E0) has one more home above delta that no instruction touches, so
            // it does not show which value owns it; 712 with sqrtf() in the division.
            length = sqrtf(distSq);
            scale = radius / length;
            d->x *= scale;
            d->z *= scale;
            x = d->x + x;
            z = d->z + z;
        }
        return (x << 16) | (z & 0xFFFF);
    }
    case 0xEC:
        return obj->owner->unk_95;
    case 0xED:
        return D_800BE710[arg0];
    case 0xEE: {
        f32 offsetX;
        f32 offsetY;
        f32 offsetZ;
        s16 x;
        s16 z;

        func_1505A184(obj->unk_7A + 0x8000, arg2[2], 0.0f, &offsetX, &offsetZ, &offsetY);
        x = (s16)obj->x + offsetX;
        z = (s16)obj->z + offsetZ;
        return (x << 16) | (z & 0xFFFF);
    }
    case 0xEF:
        return obj->unk_0;
    case 0xF0:
        return D_800E0AC0[obj->unk_128];
    case 0xF1:
        return (obj->unk_74 & 0xF) == 0xF;
    case 0xF2:
        if (obj->unk_13C != 0) {
            return D_800CC2D0[obj->unk_13C].unk_13F | 0x2000;
        }
        return 0;
    case 0xF3:
        if (obj->unk_A9 == 2) {
            return 1;
        }
        return 0;
    default:
        return 0;
    }
    return 0;
}
