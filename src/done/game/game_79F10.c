#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_79F10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_beta_groups.md
 *
 * Original object compiled with a raised uopt size limit: at the default
 * -Olimit 1000 uopt leaves the 18,000-byte func_1504CB98 unoptimised (it warns
 * "this procedure not optimized because it exceeds size threshold"), but the
 * raw body is optimised (0x1C0 frame, only $s0 and $f20 callee-saved, values
 * kept in registers across blocks). Approved 2026-12-17; evidence in the
 * boundary document above.
 */
/* CONKER_COMPILE_WITH: -Olimit 2000 */

void func_15058EA4(void *, f32, f32, f32, f32, f32, f32);

void func_1504CA60(u8 *arg0) {
    f32 horizontal;
    f32 vertical;

    horizontal = 18.0f;
    vertical = *(f32 *)(arg0 + 0x180) + 20.0f;
    *(f32 *)(arg0 + 0x1CC) = *(f32 *)(arg0 + 0x18);
    if (*(f32 *)(arg0 + 0x28) > 30.0f) {
        horizontal = 80.0f;
    }
    if (arg0[0x81] != 0) {
        horizontal = 80.0f;
        vertical -= 30.0f;
        if ((*(f32 *)(arg0 + 0x28) < 5.0f) && (*(f32 *)(arg0 + 0x20) < 0.0f)) {
            arg0[0x81] = 0;
            *(f32 *)(arg0 + 0x20) = 45.0f;
        }
    } else if (*(f32 *)(arg0 + 0x28) < 20.0f) {
        if (!(func_150ADA20() & 0x3F)) {
            *(f32 *)(arg0 + 0x20) = 25.0f;
        }
    }
    func_15058EA4(arg0, vertical, 3.8f, vertical, -3.5f, 80.0f,
                  -horizontal);
    arg0[0x80] = 1;
}
typedef struct Game79F10ActorState {
    f32 unk_0;
    s32 unk_4;
    s16 unk_8;
    u8 padA[0x1];
    u8 unk_B;
    u8 padC[0x4];
    s16 unk_10;
    s16 unk_12;
    u8 pad14[0x3];
    u8 unk_17;
    u8 pad18[0x8];
    u8 unk_20;
    u8 unk_21;
    s8 unk_22;
    s8 unk_23;
    s16 unk_24;
    u8 unk_26;
    u8 pad27[0x1];
    f32 unk_28;
    f32 unk_2C;
    s8 unk_30;
    u8 unk_31;
    u16 unk_32;
    u16 unk_34;
    u8 unk_36;
    u8 pad37[0x1];
    s32 unk_38;
    u8 unk_3C;
    u8 pad3D[0x1];
    u16 unk_3E;
    f32 unk_40;
    s8 unk_44;
    u8 pad45[0x1];
    s16 unk_46;
    s16 unk_48;
    u8 pad4A[0x2];
    u16 unk_4C;
    u8 unk_4E;
    u8 unk_4F;
    s8 unk_50;
    u8 pad51[0x1];
    u8 unk_52;
    s8 unk_53;
    s8 unk_54;
    s8 unk_55;
    u8 pad56[0x15];
    u8 unk_6B;
    u8 pad6C[0x9];
    u8 unk_75;
    u8 pad76[0x2];
    u8 unk_78;
    u8 pad79[0x4];
    u8 unk_7D;
    u8 pad7E[0x6];
    u8 unk_84;
    s8 unk_85;
    s8 unk_86;
    u8 pad87[0x1];
    s16 unk_88;
    u16 unk_8A;
    u16 unk_8C;
    u8 pad8E[0x7];
    u8 unk_95;
    u8 unk_96;
    u8 unk_97;
    u8 unk_98;
    u8 pad99[0x3];
    struct Game79F10Motion *unk_9C;
    f32 unk_A0;
    u8 padA4[0xB];
    u8 unk_AF;
    u8 padB0[0x58];
    u8 unk_108;
    u8 unk_109;
    u8 pad10A[0x10];
    u8 unk_11A;
    u8 pad11B[0x5];
    u8 unk_120;
    u8 pad121[0xB];
    u16 unk_12C;
    u8 pad12E[0x3E];
    f32 unk_16C;
    f32 unk_170;
    u8 pad174[0x23];
    u8 unk_197;
    u8 unk_198;
    u8 pad199[0x1];
    u8 unk_19A;
    u8 unk_19B;
    u8 pad19C[0x6];
    u16 unk_1A2;
    u8 pad1A4[0x8];
    u8 unk_1AC;
    u8 pad1AD[0x4];
    u8 unk_1B1;
    u8 pad1B2[0x1];
    u8 unk_1B3;
} Game79F10ActorState;

typedef struct Game79F10Actor {
    u8 pad0[0x4];
    u8 kind;
    u8 pad5[0xF];
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 height;
    f32 unk_2C;
    f32 unk_30;
    f32 unk_34;
    u8 pad38[0x4];
    f32 speed;
    f32 unk_40;
    f32 unk_44;
    u8 pad48[0x4];
    f32 unk_4C;
    u8 pad50[0x4];
    f32 unk_54;
    u8 pad58[0xD];
    u8 unk_65;
    u8 pad66[0x10];
    u16 unk_76;
    u16 unk_78;
    u16 unk_7A;
    u8 pad7C[0x3];
    u8 unk_7F;
    s8 unk_80;
    u8 unk_81;
    u8 pad82[0x1];
    u8 unk_83;
    u16 unk_84;
    u8 pad86[0x1];
    s8 unk_87;
    u8 pad88[0x1];
    u8 state;
    u8 unk_8A;
    u8 pad8B[0x19];
    u8 unk_A4;
    u8 padA5[0x3];
    u8 unk_A8;
    s8 unk_A9;
    u8 unk_AA;
    u8 padAB[0x2];
    u8 unk_AD;
    u8 unk_AE;
    u8 padAF[0x3];
    s16 unk_B2;
    u8 padB4[0x4];
    f32 pitch;
    f32 unk_BC;
    f32 unk_C0;
    f32 roll;
    u8 padC8[0x4];
    s16 unk_CC;
    s16 unk_CE;
    u8 unk_D0;
    u8 padD1[0x13];
    s16 unk_E4;
    u8 padE6[0xE];
    s32 unk_F4;
    u32 flags;
    u8 padFC[0x4];
    u8 unk_100;
    u8 pad101[0x1];
    u8 unk_102;
    u8 pad103[0x1];
    u8 unk_104;
    s8 unk_105;
    u8 pad106[0x5];
    u8 unk_10B;
    s16 unk_10C;
    u8 pad10E[0x2];
    u8 unk_110;
    u8 pad111[0x1];
    u16 unk_112;
    u8 pad114[0x4];
    f32 unk_118;
    f32 unk_11C;
    s16 unk_120;
    u8 pad122[0x3];
    s8 unk_125;
    u8 pad126[0x11];
    u8 unk_137;
    u8 pad138[0x4];
    u8 unk_13C;
    u8 pad13D[0xB];
    f32 unk_148;
    u8 pad14C[0x16];
    u8 unk_162;
    u8 pad163[0x1];
    f32 tiltX;
    f32 tiltZ;
    f32 unk_16C;
    f32 unk_170;
    u8 pad174[0xC];
    f32 unk_180;
    u32 unk_184;
    void *surface;
    f32 position[3];
    u8 pad198[0xA];
    u16 unk_1A2;
    u8 pad1A4[0x26];
    u8 unk_1CA;
    u8 pad1CB[0x1];
    f32 unk_1CC;
    u8 pad1D0[0x14];
    u8 unk_1E4;
    u8 pad1E5[0x33];
    s32 unk_218;
    u8 pad21C[0x8];
    s16 unk_224;
    u8 tiltScale;
    u8 pad227[0x1];
    u8 unk_228;
    u8 pad229[0x9];
    s8 unk_232;
    u8 pad233[0x6];
    s8 unk_239;
    u8 pad23A[0x17];
    u8 unk_251;
    u8 pad252[0x22];
    u8 unk_274;
    u8 pad275[0x83];
    u16 unk_2F8;
    u8 pad2FA[0x1E];
    struct Game79F10Link *unk_318;
    Game79F10ActorState *unk_31C;
    u8 pad320[0xC];
} Game79F10Actor;

typedef struct Game79F10Link {
    u8 pad0[0x2C];
    s32 unk_2C;
} Game79F10Link;

typedef struct Game79F10Motion {
    u8 pad0[0x2C];
    f32 unk_2C;
} Game79F10Motion;

typedef struct Game79F10Spawn {
    s16 unk_0;
    s16 unk_2;
    s16 unk_4;
    u8 pad6[2];
    s16 unk_8;
    u8 padA[6];
    f32 unk_10;
    u8 pad14[0x20];
} Game79F10Spawn;

extern u16 D_8009917C[];
extern u8 D_800BE616;
extern u8 D_800BE9A0;
extern u8 D_800C3E78;
extern s32 D_800CC250;
extern u8 D_800CC27C;
extern s32 D_800D1580;
extern u16 D_800BE710[];
extern f32 D_800DDDC8[];
extern u8 D_800DDE3C[];
extern Game79F10Actor *D_800D154C;
extern Game79F10Spawn *D_800D3098;
void func_1506045C(void *, s32, s32, f32, s32);
void func_15051558(Game79F10Actor *, f32, f32, u16);
f32 fabsf(f32);
f32 sqrtf(f32);
#pragma intrinsic(fabsf, sqrtf)
s32 func_1000F568(s32, s32);
void func_1502178C(void *, s32, s32);
void func_1502EA0C(u8 *, s32, s32, s32, s32, s32);
void func_1502EA50(u8 *);
void func_1504BA38(void *);
void func_1504BB88(u8 *);
void func_1504C0E8(u8 *, s32, f32);
void func_1504C9E4(void *, s8, u8);
void func_1504CA60(u8 *);
void func_1505250C(void *, s32);
void func_150585F0(u8 *, f32);
void func_15059C84(void *);
void func_1505A3A8(f32, void *, f32, f32, u8);
f32 func_1505A5CC(void *);
u16 func_1505A630(f32, f32, s32);
void func_1505A770(void *);
void func_1505B5F8(u8 *, f32);
s32 func_1505D024(void *, s32, u16, s32);
void func_1505D6F0(void *, s32);
void func_1505E650(void *, s32, f32, f32, f32, f32, s32);
void func_1506AF74(void);
void func_1506B100(s32, f32, f32);
void func_1506D538(void);
void func_1506E5FC(void);
void func_1506E8D8(void);
void func_1506E9D8(void);
s32 func_15083568(s32, s32, f32, s32);
void * func_15083E90(u8);
void func_15087E54(s32, u8 *);
s32 func_150A3FC4(f32, f32, s32, void *, f32 *);
f32 func_150AD78C(f32);
void func_150D7790(u8 *, s32);
void func_1510E8BC(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32, s32);
void func_151AE264(void *);
s32 func_100107F8(void *);
s32 func_10010894(void *, s32);
s32 func_15044380(f32, f32, f32, void *, s32, s32);
f32 func_1504B0FC(void *, f32);
void func_1504BC38(void *);
void func_1504BE2C(void *, u16 *, f32 *, s8 *);
void func_15052260(void *);
void func_15055E50(void *, s32);
void func_15056B08(void *);
u8 func_150599C8(void *, u8, u16);
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);
void func_1505A9AC(void *, f32);
s32 func_1505C7D8(void *, s32);
void func_1505F298(void *, u16 *);
void func_15060A30(s32, void *);
void func_15063168(void *);
s32 func_1506E46C(void *, s32 *, s32);
void func_1507CD64(void *, s32);
void func_1507FEA0(void *);
void func_150D5A6C(void *, u8, s32);
void func_15121490(void *, u16 *);
s32 func_151279A0(void *, u16 *);
extern s32 D_80082FA0;
extern f32 D_800BE9A4;
extern u8 D_800BE9B4;
extern s32 D_800BE9E4;
extern s32 D_800BE9F0;
extern u8 D_800BEA0C;
extern u8 D_800BEAC0;
extern u8 D_800C3638;
extern f32 D_800CBD90;
extern f32 D_800CBD94;
extern f32 D_800CBD98;
extern s8 D_800CBDD3;
extern s8 D_800CBDD4;
extern f32 D_800CBDF4;
extern f32 D_800CBDF8;
extern f32 D_800CBDFC;
extern s16 D_800CC264;
extern s32 D_800CC268;
extern u8 D_800CC26C;
extern f32 D_800CC270;
extern f32 D_800CC274;
extern f32 D_800CC278;
extern u16 D_800CC27E;
extern s32 D_800CC280;
extern s32 D_800CC288;
extern s32 D_800CC28C;
extern s32 D_800CC290;
extern u8 D_800CC2B1;
extern s16 D_800CC2B2;
extern f32 D_800CC2B4;
extern s32 D_800CC2BC;
extern f32 D_800D1550;
extern u8 D_800E0B94;
typedef struct Game79F10Input {
    u16 buttons;
    s8 stickX;
    s8 stickY;
    u16 unk_4;
} Game79F10Input;

extern Game79F10Input *D_800CC284;
extern Game79F10Actor D_800CC2D0[];

/* Per-frame update of a player-controlled actor: reads the pad, picks heading and speed for the current state, moves the
 * actor against the world and starts the matching animations. */
void func_1504CB98(Game79F10Actor *arg0) {
    u16 prevHeading;
    u16 heading;
    u8 side;
    // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): slope holds the size of the turn
    // left to the new heading, then the turn that func_150599C8 returns. The ROM shows it only through registers: at
    // 0x1504E8B4-0x1504E8D8 heading is in v0 and the amount in t1; a separate amount variable puts them in a0 and v0
    // (11 words differ).
    u8 slope;
    u8 turnMode;
    f32 speed;
    f32 accel;
    // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): limit holds the lean target, then
    // the acceleration limit. Both are in f14 in the ROM, which does not prove one variable; with separate ones the
    // frame is 0x1C8 instead of 0x1C0.
    f32 limit;
    f32 dip;
    f32 divisor;
    f32 maxLean;
    // RULE-EXCEPTION: once-used locals (maintainer ruling 2026-12-22, MATCH-PENDING), not flagged by the checker:
    // distance here and bank, leanChange, deltaX, bounce and edge below each name a value that is read once. The ROM
    // shows only the stack space they take: with any one of them written in place, later locals or saved values move to
    // other slots. Names and split are a guess.
    f32 distance;
    s32 animation;
    s8 tilt;
    f32 startX;
    f32 startZ;
    s32 heldButtons;
    Game79F10Input savedInput;
    s32 inputBlocked;
    f32 ceiling;

    speed = 0.0f;
    animation = 0;
    tilt = 0;
    D_800CC28C = D_800BE710[D_800C3E78];
    D_800CC290 = D_800CC284->buttons;
    D_800CC2B1 = 0;
    D_800CC2B2 = 0;
    D_800CC2B4 = 4.0f;
    prevHeading = arg0->unk_76;
    inputBlocked = 0;
    savedInput = *D_800CC284;
    D_800CC2BC = 1;
    arg0->unk_31C->unk_1B3 = 0;
    if (arg0->unk_31C->unk_84 != 0) {
        if (arg0->unk_104 == 0) {
            func_15056B08(arg0);
        }
        savedInput = *D_800CC284;
        D_800CC284->stickX = arg0->unk_31C->unk_85;
        D_800CC284->stickY = arg0->unk_31C->unk_86;
        D_800CC284->buttons = arg0->unk_31C->unk_8A;
        D_800CC288 = arg0->unk_31C->unk_8C;
        heldButtons = arg0->unk_31C->unk_8A;
        if (arg0->unk_318 == NULL) {
            func_151279A0(arg0, D_800CC284);
            func_15121490(arg0, D_800CC284);
        }
        func_1504C854(arg0);
    } else {
        arg0->unk_31C->unk_8A = D_800CC284->buttons;
        D_800CC288 = D_800BE710[D_800C3E78];
        heldButtons = arg0->unk_31C->unk_8A;
    }
    if ((D_80082FA0 >= D_800C3E78) && (D_800DDE3C[D_800C3E78] != 0) && (D_800DDDC8[D_800C3E78] > 0.75f) && (D_800E0B94 != 2)) {
        D_800CC284->stickX = 0;
        D_800CC284->stickY = 0;
        D_800CC284->buttons = 0;
        D_800CC288 = 0;
        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test
        // here, so its wording and position are a guess. The only effect is a stack slot: without it the two stores at
        // 0x150501D8 and 0x1505021C go to 0x60(sp) instead of 0x58(sp).
        if (prevHeading != arg0->unk_76) {
        }
        inputBlocked = 1;
        D_800CC2BC |= 2;
    }
    if ((arg0->unk_104 != 0) && (arg0->unk_1CA != 0)) {
        if (((arg0->unk_31C->unk_26 & 1) && (D_800CC288 & 0x8000)) ||
            ((arg0->unk_31C->unk_26 & 2) && (func_1505A5CC(D_800CC284) > 15.0f))) {
            arg0->unk_10C = 0;
            arg0->unk_105 = 3;
            func_150585F0((u8 *) arg0, 0.05f);
        }
    }
    if (D_800BE616 != 0) {
        if (D_800BE9A0 < arg0->unk_31C->unk_1B1) {
            arg0->unk_31C->unk_1B1 -= D_800BE9A0;
            if (arg0->unk_A4 != 4) {
                func_1502EA0C((u8 *) arg0, 0xFF, 0xFF, 0xFF, 0xBF, 4);
            }
        } else if (arg0->unk_A4 == 4) {
            arg0->unk_31C->unk_1B1 = 0;
            func_1502EA50((u8 *) arg0);
        }
        if (((D_800BE9F0 == 0x2D) || (D_800BE9F0 == 0x30) || (D_800BE9F0 == 0x34) || (D_800BE9F0 == 0x1A) || (D_800BE9F0 == 0x3F)) &&
            (D_800CC288 & 4) && !(D_800CC288 & 0xC000) && ((s32) arg0->height == 0) && (arg0->unk_20 < 0.0f) &&
            (arg0->state == 0) && (arg0->unk_13C == 0) && (arg0->unk_31C->unk_19B == 0) && (arg0->unk_31C->unk_78 == 0) &&
            ((arg0->unk_31C->unk_75 & ~0x80) != 3) && (arg0->unk_31C->unk_19A != 0)) {
            if ((arg0->kind == 0x3B) || (D_800BE9F0 == 0x1A) || (D_800BE9F0 == 0x3F)) {
                arg0->unk_31C->unk_19B = 5;
            } else {
                arg0->unk_31C->unk_19B = 1;
            }
        }
    }
    arg0->unk_31C->unk_38 = D_800CC284->buttons;
    if (D_800C3638 != 0) {
        D_800CC284->stickX = 0;
        D_800CC284->stickY = 0;
        D_800CC284->buttons = 0;
        D_800CC288 = 0;
        D_800CC2BC |= 4;
    }
    func_1507FEA0(arg0);
    func_1504BB88((u8 *) arg0);
    func_1504BA38(arg0);
    if ((arg0->unk_228 != 0) || (arg0->unk_2F8 & 0x10)) {
        D_800CC284->stickX = 0;
        D_800CC284->stickY = 0;
        D_800CC284->buttons = 0;
        D_800CC288 = 0;
        inputBlocked = 1;
        D_800CC2BC |= 8;
    }
    if (arg0->unk_1CA == 0) {
        arg0->state = 0x14;
        if ((arg0->unk_104 == 0) && (arg0->unk_31C->unk_120 == 0)) {
            if ((arg0->unk_184 & 0x1F) == 0xE) {
                func_1507CD64(arg0, 0xD);
            } else if ((arg0->unk_184 & 0x1F) == 0x13) {
                func_1507CD64(arg0, 0xD);
            } else {
                func_1507CD64(arg0, 0);
            }
        }
    }
    if (arg0->unk_31C->unk_78 != 0x1B) {
        if (((arg0->unk_31C->unk_198 == 0) || (arg0->unk_31C->unk_78 == 3)) && (arg0->unk_31C->unk_78 != 0x12) &&
            (arg0->unk_31C->unk_78 != 2) && (arg0->unk_31C->unk_78 != 0x13) && (arg0->unk_31C->unk_78 != 0xA) &&
            (arg0->unk_31C->unk_78 != 0x34)) {
            s32 mode;

            mode = arg0->unk_31C->unk_78;
            D_800CC2BC |= 0x10;
            heading = func_1505A630(D_800CC284->stickX, D_800CC284->stickY, 0);
            speed = func_1505A5CC(D_800CC284);
            if (arg0->unk_31C->unk_4E == 2) {
                s16 turn;
                f32 lift;

                turn = D_800CC284->stickX * D_800CC264;
                lift = D_800CC284->stickY;
                lift *= 0.6f;
                if (lift > 45.0f) {
                    lift = 45.0f;
                }
                if (lift < -35.0f) {
                    lift = -35.0f;
                }
                if (arg0->unk_31C->unk_50 > 0) {
                    arg0->unk_31C->unk_50 -= D_800BE9A0;
                    turn /= 3;
                    arg0->unk_8A = 6;
                    lift -= 60.0f;
                } else if ((arg0->height > 100.0f) || (arg0->unk_83 != 0)) {
                    turn /= 2;
                }
                speed = 135.0f + lift;
                arg0->unk_239 = 0x29;
                if (arg0->unk_31C->unk_84 == 0) {
                    if (arg0->state == 0) {
                        arg0->unk_76 -= turn / 9;
                    } else {
                        speed = 0.0f;
                    }
                    func_15087E54(D_800C3E78, (u8 *) arg0);
                    heading = arg0->unk_76 - D_800CC280;
                }
            }
            if (arg0->unk_31C->unk_4E == 0x81) {
                s16 turn;
                u16 base;
                u16 high;
                u16 low;
                u16 offset;

                base = 0x6000;
                turn = D_800CC284->stickX * D_800CC264;
                arg0->unk_76 -= turn / 8;
                if (D_800BE9F0 == 6) {
                    speed = 42.0f;
                    base = func_1505A630(2540.0f - arg0->unk_14, arg0->unk_1C - -160.0f, 0);
                    high = 0xF000;
                    low = 0x8000;
                } else {
                    high = 0xB000;
                    low = 0x2000;
                    speed = 65.0f;
                }
                offset = arg0->unk_76 - base;
                if (offset > high) {
                    arg0->unk_76 = base + high;
                }
                if (offset < low) {
                    arg0->unk_76 = base + low;
                }
                heading = arg0->unk_76 - D_800CC280;
                arg0->unk_78 = arg0->unk_76;
                arg0->unk_7A = arg0->unk_76;
            }
            if (arg0->unk_31C->unk_197 != 0) {
                f32 yaw;

                // RULE-EXCEPTION: second spelling of 0.1f (maintainer ruling 2026-12-22, MATCH-PENDING), not flagged by the
                // checker: here and at blend below. The ROM shows separate words for this value (0x8009920C, 0x80099260,
                // 0x80099280) but not how they were spelled. With 0.1f in either place the smoothing at
                // 0x1504F290-0x1504F2B8 loads its word twice and later registers change.
                speed = 0.1;
                arg0->unk_7A = (s32) (arg0->unk_31C->unk_16C * 182.04445f);
                heading = arg0->unk_7A - D_800CC280;
                if (arg0->unk_31C->unk_84 != 0) {
                    arg0->unk_76 = arg0->unk_7A;
                }
                yaw = arg0->unk_31C->unk_170;
                if (yaw > 180.0f) {
                    yaw -= 360.0f;
                }
                yaw *= 0.91022223f;
                tilt = yaw;
                if ((D_800BE616 != 0) && ((arg0->kind == 0x3B) || (arg0->kind == 0x80)) &&
                    ((mode == 0x18) || (mode == 0x41) || (mode == 0x23) || (mode == 0x24)) &&
                    (D_800CC284->buttons & 0x2000) && ((arg0->unk_31C->unk_109 == 3) || (arg0->unk_31C->unk_109 == 2))) {
                    s32 chance;

                    chance = 0;
                    if (arg0->unk_31C->unk_AF < 0x3C) {
                        chance = 0x30;
                    }
                    if ((func_10010894(arg0, mode) == 0) && (chance >= (func_150ADA20() & 0x5F))) {
                        if (arg0->kind == 0x80) {
                            if ((mode == 0x23) && !(func_150ADA20() & 7)) {
                                func_15060A30(0x586, arg0);
                            } else {
                                func_15060A30(func_1000F568(0x574, (mode == 0x23) ? 4 : 5), arg0);
                            }
                        } else if ((D_800CC284->buttons & 8) && !(func_150ADA20() & 1)) {
                            func_15060A30(0x532, arg0);
                        } else if ((arg0->unk_31C->unk_109 == 3) && (arg0->unk_31C->unk_108 == 0xA) && !(func_150ADA20() & 3)) {
                            func_15060A30(0x533, arg0);
                        } else {
                            func_15060A30((func_150ADA20() & 3) + 0x534, arg0);
                        }
                    }
                    arg0->unk_31C->unk_AF = 0x78;
                }
                if (arg0->unk_31C->unk_AF != 0) {
                    if (D_800BE9E4 < arg0->unk_31C->unk_AF) {
                        arg0->unk_31C->unk_AF -= D_800BE9E4;
                    } else {
                        arg0->unk_31C->unk_AF = 0;
                    }
                }
            } else {
                arg0->unk_31C->unk_AF = 0;
            }
            if (arg0->unk_31C->unk_48 > 0) {
                arg0->unk_31C->unk_48 -= D_800CC264;
                heading = arg0->unk_76 - D_800CC280;
            }
            if (arg0->unk_31C->unk_46 > 0) {
                arg0->unk_31C->unk_46 -= D_800CC264;
                if (D_800CC288 & 0xC000) {
                    if (arg0->height == 0.0f) {
                        D_800D1580 = -0xFCFE90;
                        arg0->speed *= 0.4f;
                        arg0->unk_20 = 10.0f;
                        arg0->unk_24 = 5.0f;
                    }
                    arg0->unk_31C->unk_46 -= 0x190;
                }
                if (arg0->state == 0) {
                    f32 wave;

                    wave = ((D_800CC250 * 0xC) & 0xFF) * 0.024543693f;
                    if (speed < 5.0f) {
                        heading = arg0->unk_76 - D_800CC280;
                    }
                    speed = 28.0f;
                    arg0->unk_31C->unk_3C = 4;
                    wave = func_150AD78C(wave) * 10240.0f;
                    arg0->unk_31C->unk_B += 0x10;
                    arg0->unk_31C->unk_10 = wave;
                }
            }
            if ((arg0->unk_84 == 0xBF) || (arg0->unk_84 == 0xC1)) {
                tilt = D_800CC284->stickY / 2;
            }
            if (arg0->unk_31C->unk_78 == 0x38) {
                tilt -= arg0->unk_31C->unk_1A2 >> 8;
            }
        } else {
            heading = 0;
            speed = 0.0f;
            D_800CC2BC |= 0x20;
            if ((arg0->unk_31C->unk_78 == 2) || (arg0->unk_31C->unk_78 == 0x12) || (arg0->unk_31C->unk_78 == 0x13) ||
                (arg0->unk_31C->unk_78 == 0x10) || (arg0->unk_31C->unk_78 == 0xA) || (arg0->unk_31C->unk_78 == 0x34) ||
                ((D_800CC284->buttons & 0x10) && (arg0->unk_31C->unk_78 == 0x16)) || (arg0->unk_31C->unk_78 == 9) ||
                (arg0->unk_31C->unk_78 == 0x38) || (arg0->unk_31C->unk_78 == 0x39) || (arg0->unk_31C->unk_78 == 0x37) ||
                (arg0->unk_31C->unk_78 == 0x3B) || (arg0->unk_31C->unk_78 == 0x15) || (arg0->unk_31C->unk_78 == 0x26) ||
                (arg0->unk_31C->unk_78 == 0x3A)) {
                if ((arg0->unk_31C->unk_78 == 0x10) || (arg0->unk_31C->unk_78 == 0x14) || (arg0->unk_31C->unk_78 == 0x3F)) {
                    tilt = D_800CC284->stickY / 2;
                }
                if ((arg0->unk_31C->unk_78 == 0xC) || (arg0->unk_31C->unk_78 == 0x16) || (arg0->unk_31C->unk_78 == 0x15) ||
                    (arg0->unk_31C->unk_78 == 0x38) || (arg0->unk_31C->unk_78 == 0x39) || (arg0->unk_31C->unk_78 == 0x37) ||
                    (arg0->unk_31C->unk_78 == 0x3B) || (arg0->unk_31C->unk_78 == 0x12) || (arg0->unk_31C->unk_78 == 9)) {
                    f32 yaw;

                    yaw = arg0->unk_31C->unk_170;
                    if (yaw > 180.0f) {
                        yaw -= 360.0f;
                    }
                    yaw *= 0.91022223f;
                    tilt = yaw;
                    if (arg0->unk_31C->unk_78 == 0x38) {
                        tilt -= arg0->unk_31C->unk_1A2 >> 8;
                    }
                }
                if ((arg0->unk_31C->unk_78 != 9) && (arg0->unk_31C->unk_78 != 0x38) && (arg0->unk_31C->unk_78 != 0x39) &&
                    (arg0->unk_31C->unk_78 != 0x37) && (arg0->unk_31C->unk_78 != 0x3B) && (arg0->unk_31C->unk_78 != 0x15) &&
                    (arg0->unk_31C->unk_78 != 0x26) && (arg0->unk_31C->unk_78 != 0x3A)) {
                    arg0->unk_7A = (s32) ((arg0->unk_31C->unk_16C + 90.0f) * 182.04445f);
                    arg0->unk_76 = arg0->unk_7A;
                }
            } else if ((arg0->unk_31C->unk_78 != 0x14) && (arg0->unk_31C->unk_78 != 0x3F)) {
                D_800CC2BC |= 0x100;
                D_800CC284->buttons &= ~0x2000;
                D_800CC288 &= ~0x2000;
            }
            if (arg0->unk_31C->unk_78 != 9) {
                D_800CC2BC |= 0x200;
                D_800CC284->buttons &= ~0x8000;
                D_800CC288 &= ~0x8000;
            }
        }
    }
    if (!(arg0->unk_31C->unk_4E & 0xF) && (arg0->unk_1CA != 0) && (arg0->unk_104 == 0) && (arg0->height == 0.0f) &&
        ((D_800BE616 != 0) || ((arg0->unk_31C->unk_78 == 9) && (arg0->unk_31C->unk_7D == 0)) ||
         (arg0->unk_31C->unk_78 == 0x16) || (arg0->unk_31C->unk_78 == 0x3B)) &&
        ((arg0->unk_31C->unk_11A == 2) || (arg0->unk_31C->unk_11A == 0))) {
        s32 mask;
        s32 direction;
        u16 angle;

        mask = (arg0->unk_31C->unk_78 && ((arg0->unk_31C->unk_197 == 0) || (arg0->unk_31C->unk_78 == 0x16)) &&
            (arg0->unk_31C->unk_19B == 0)) ? 0xF : 3;
        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no
        // separate test here, so its wording and position are a guess. The only effect is a stack slot: without it the
        // value saved at 0x1504FDDC and 0x1504FE40 goes to 0x5C(sp) instead of 0x60(sp).
        if (D_800CC284->buttons) {
        }
        if (D_800CC284->buttons & mask) {
            direction = D_800CC284->buttons & mask;
            if ((arg0->unk_31C->unk_197 == 0) && (arg0->unk_31C->unk_198 == 0)) {
                if (D_800CC284->stickY > 5) {
                    direction |= 8;
                } else if (D_800CC284->stickY < -5) {
                    direction |= 4;
                }
            }
            angle = D_8009917C[direction];
            arg0->unk_31C->unk_52 = 2;
            if (angle != 0xFFFF) {
                if ((arg0->unk_AA == 0) || (arg0->unk_AA > 0x41)) {
                    arg0->unk_AA = 0x41;
                }
                if (arg0->speed > 12.0f) {
                    arg0->unk_31C->unk_3C = 4;
                }
                if (arg0->unk_76 != arg0->unk_7A) {
                    arg0->unk_31C->unk_3C = 0;
                }
                arg0->unk_7A -= (D_800CC284->stickX * D_800CC264) >> 4;
                heading = arg0->unk_7A + angle - arg0->unk_31C->unk_12 - D_800CC280;
                speed = 34.0f;
                if (arg0->unk_31C->unk_197 != 0) {
                    arg0->unk_76 = heading + D_800CC280;
                }
                arg0->unk_31C->unk_1B3 = 1;
            } else {
                arg0->speed = 0.0f;
            }
        } else if (arg0->unk_31C->unk_52 != 0) {
            arg0->unk_76 = arg0->unk_7A;
            if (arg0->unk_31C->unk_197 != 0) {
                arg0->speed = 0.0f;
            }
        }
    }
    if (arg0->unk_31C->unk_23 > 0) {
        arg0->state = 0;
        arg0->unk_83 = 0;
        speed = 18.0f;
        heading = arg0->unk_76 - D_800CC280;
        D_800CC284->stickX = 0;
        D_800CC284->stickY = 0;
        D_800CC284->buttons = 0;
        D_800CC288 = 0;
        inputBlocked = 1;
        arg0->unk_31C->unk_23 -= D_800BE9A0;
        D_800CC2BC |= 0x40;
    }
    if (arg0->unk_31C->unk_6B != 0) {
        func_15052260(arg0);
    }
    dip = arg0->unk_118 - arg0->unk_11C;
    if (fabsf(dip) > 30.0f) {
        dip = 0.0f;
    }
    arg0->unk_11C = arg0->unk_118;
    if (arg0->unk_31C->unk_84 == 0) {
        arg0->unk_31C->unk_8A = D_800CC284->buttons;
        arg0->unk_31C->unk_8C = D_800CC288;
    }
    if ((arg0->unk_84 == 0) && (arg0->unk_4C == 0.0f)) {
        func_1505E650(arg0, 0x24, 1.0f, 1.0f, 0.0f, 0.0f, 0);
    }
    if (D_800CC284->stickY == 0) {
        arg0->unk_31C->unk_53 = 0;
    }
    if (arg0->unk_137 == 0xFF) {
        arg0->unk_137 = 0;
    }
    turnMode = 0xC;
    if ((arg0->unk_31C->unk_8 > 0) || (arg0->unk_31C->unk_78 == 3)) {
        func_1504BE2C(arg0, &heading, &speed, &tilt);
    }
    func_1504C9E4(arg0, tilt, arg0->unk_31C->unk_78);
    if (arg0->unk_104 == 0) {
        if (arg0->unk_31C->unk_84 != 0) {
            heading = arg0->unk_78;
            speed = arg0->unk_44;
        }
        if (speed > 0.0f) {
            arg0->unk_31C->unk_4C = heading + D_800CC280;
            if (arg0->unk_31C->unk_32 & 2) {
                if (!((arg0->unk_31C->unk_34 - arg0->unk_31C->unk_4C + 0x2000) & 0xC000)) {
                    arg0->unk_31C->unk_4C = arg0->unk_31C->unk_34;
                }
                if (!((arg0->unk_31C->unk_34 - arg0->unk_31C->unk_4C + 0xA000) & 0xC000)) {
                    arg0->unk_31C->unk_4C = arg0->unk_31C->unk_34 + 0x8000;
                }
                heading = arg0->unk_31C->unk_4C - D_800CC280;
            }
        } else {
            arg0->unk_31C->unk_4C = arg0->unk_7A;
        }
        if (arg0->unk_AD != 0) {
            f32 swimSpeed;

            swimSpeed = func_1504B0FC(arg0, dip);
            heading = arg0->unk_31C->unk_4C;
            if (arg0->unk_31C->unk_22 >= 0) {
                arg0->unk_31C->unk_22 -= D_800BE9A0;
                if ((arg0->unk_31C->unk_22 > 90) && (arg0->unk_31C->unk_22 < 100)) {
                    arg0->unk_31C->unk_22 = 0;
                }
            }
            if (arg0->unk_31C->unk_21 == 0) {
                speed = swimSpeed;
                heading = arg0->unk_76;
                if (!(D_800CC284->buttons & 0x4000)) {
                    if ((arg0->unk_31C->unk_22 <= 0) && (((arg0->unk_118 - 60.0f) - 30.0f) < arg0->unk_18)) {
                        arg0->unk_31C->unk_21 = 1;
                        arg0->state = 0xC;
                    }
                }
            } else {
                if ((D_800CC288 & 0x4000) && (D_800BE616 == 0) && (D_800BE9F0 != 0x29)) {
                    if ((arg0->unk_318 != NULL) && (arg0->unk_318->unk_2C != 0x100) && !(arg0->unk_31C->unk_20 & 1)) {
                        arg0->unk_31C->unk_21 = 0;
                        arg0->unk_31C->unk_22 = 0x76;
                        if (((arg0->unk_118 - 60.0f) - 30.0f) < arg0->unk_18) {
                            arg0->pitch = 20.0f;
                        }
                        func_15060A30(0x66F, arg0);
                    }
                }
                arg0->unk_31C->unk_3C = 4;
                arg0->unk_AA = 0x28;
            }
        } else {
            heading += D_800CC280;
        }
        D_800CC27E = heading;
        arg0->unk_44 = speed;
        if (arg0->unk_AA != 0) {
            speed *= (u32) arg0->unk_AA * 0.01f;
        }
        if (arg0->unk_13C >= 100) {
            speed *= 0.8f;
        }
        if ((arg0->state != 0) || (arg0->unk_81 > 120)) {
            speed = 0.0f;
        }
        func_1504BC38(arg0);
        divisor = 4.0f;
        limit = 0.0f;
        if ((arg0->unk_AD != 0) && (arg0->unk_31C->unk_21 == 0)) {
            if ((arg0->unk_104 == 0) && (arg0->unk_84 != 0x262)) {
                limit = D_800CC284->stickX / 2;
            }
        } else if ((arg0->unk_31C->unk_78 == 2) || (arg0->unk_31C->unk_78 == 0x13) || (arg0->unk_31C->unk_78 == 0xA) ||
                   (arg0->unk_31C->unk_78 == 0x34)) {
            if (arg0->unk_31C->unk_198 != 0) {
                f32 roll;
                s8 bank;
                roll = -arg0->unk_31C->unk_170;
                if ((arg0->unk_31C->unk_78 == 2) || (arg0->unk_31C->unk_78 == 0x13)) {
                    roll += 30.0f;
                } else {
                    roll = -roll;
                }
                bank = roll;
                limit = bank;
            } else {
                limit = D_800CC284->stickY / 2;
            }
        } else {
            if (arg0->state != 0xFF) {
                s32 change;
                f32 leanChange;

                change = (s16) (heading - prevHeading);
                if ((arg0->height < 20.0f) && (arg0->speed < 1.5f)) {
                    limit = arg0->unk_44 * 0.3f;
                } else {
                    limit = arg0->unk_44 * 1.75f;
                    leanChange = change * 0.00390625f * 5.0f;
                    maxLean = fabsf(leanChange);
                    if (maxLean > 50.0f) {
                        maxLean = 50.0f;
                    }
                    if (maxLean < limit) {
                        limit = maxLean;
                    }
                    if (arg0->height > 30.0f) {
                        limit *= 0.6f;
                    }
                    if (change >= 0) {
                        limit = 0.0f - limit;
                    }
                }
            }
            if (((arg0->unk_13C != 0) && (D_800CC2D0[D_800D154C->unk_13C - 100].kind != 0x57)) || (arg0->unk_31C->unk_198 != 0) ||
                (D_800CC284->buttons & 0x2000)) {
                limit = 0.0f;
            }
        }
        if (arg0->unk_31C->unk_17 != 0) {
            if (arg0->unk_84 == 0x279) {
                if (arg0->state == 0) {
                    if (D_800CC284->buttons & 0x8000) {
                        arg0->unk_24 = 1.1f;
                    } else {
                        if (arg0->unk_20 > 0.0f) {
                            arg0->unk_20 *= 0.85f;
                        }
                        arg0->unk_24 = 2.5f;
                    }
                }
                if (arg0->height > 0.0f) {
                    arg0->roll += ((arg0->unk_54 * 4.0f) - arg0->roll) * 0.15f;
                    arg0->pitch = arg0->speed * 1.5f;
                }
                arg0->unk_AA = 0x3C;
                arg0->unk_80 = 1;
                arg0->unk_83 = 0xFF;
            }
            limit *= 0.6f;
            divisor = 12.0f;
        }
        if ((arg0->unk_110 == 2) || (arg0->unk_84 == 0xCD)) {
            limit = -limit;
        }
        limit = (limit - arg0->unk_54) / (divisor / D_800D1550);
        if ((arg0->height < 30.0f) || (arg0->unk_31C->unk_17 != 0)) {
            if (((limit > 0.0f) && (arg0->unk_31C->unk_40 < 0.0f)) || ((limit < 0.0f) && (arg0->unk_31C->unk_40 > 0.0f))) {
                limit = 0.0f;
            } else if (fabsf(limit - arg0->unk_31C->unk_40) > 2.0f) {
                if (limit > arg0->unk_31C->unk_40) {
                    limit = arg0->unk_31C->unk_40 + 2.0f;
                } else {
                    limit = arg0->unk_31C->unk_40 - 2.0f;
                }
            }
        }
        arg0->unk_31C->unk_40 = limit;
        if ((D_800BEAC0 == 0) && (D_800BEA0C == 0)) {
            arg0->unk_54 += limit;
        }
        if (speed != 0.0f) {
            if (heading != arg0->unk_76) {
                s8 step;

                if (arg0->speed < 5.0f) {
                    step = 25;
                } else {
                    step = (64.0f - arg0->speed) * 0.25f;
                    if (arg0->unk_31C->unk_31 >= 3) {
                        step++;
                    } else if (arg0->unk_81 > 0) {
                        step = (51.0f - arg0->speed) / 13.0f;
                        if (arg0->unk_20 < -10.0f) {
                            step = 0;
                        }
                    }
                }
                slope = (heading - arg0->unk_76) >> 8;
                side = slope & 0x80;
                if (slope >= 0x80) {
                    slope = -slope;
                }
                if (arg0->unk_102 != 0) {
                    step = 5;
                } else if ((slope > 80) && !arg0->unk_AD && (arg0->unk_31C->unk_46 <= 0) && (arg0->unk_31C->unk_8 <= 0)) {
                    if ((arg0->unk_31C->unk_4E & 0xF) == 1) {
                        if (arg0->speed > 7.0f) {
                            step = 0;
                            arg0->speed -= 3.5f;
                        } else {
                            step = 6;
                        }
                    } else if (arg0->speed < 7.0f) {
                        if (arg0->speed > 3.0f) {
                            step = 12;
                            arg0->speed = 0.0f;
                            if ((arg0->unk_83 >= 5) && (arg0->unk_31C->unk_11A != 1) && (arg0->unk_31C->unk_11A != 3)) {
                                arg0->unk_83 = 4;
                            }
                        }
                    } else {
                        speed = 0.0f;
                        step = 0;
                        if (arg0->unk_AE == 0) {
                            arg0->speed -= 2.0f;
                        }
                    }
                }
                step = (step * D_800CC264) / 100;
                if (arg0->unk_13C >= 100) {
                    step = (step * 2) / 3;
                } else if (arg0->unk_110 != 0) {
                    step = 2;
                }
                if (arg0->unk_AD != 0) {
                    step /= 4;
                }
                if (arg0->unk_31C->unk_3C != 0) {
                    step = (arg0->unk_31C->unk_3C * D_800CC264) / 100;
                }
                if (slope < step) {
                    step = slope;
                }
                if (side != 0) {
                    arg0->unk_76 -= step << 8;
                } else {
                    arg0->unk_76 += step << 8;
                }
            }
        }
        arg0->unk_31C->unk_3C = 0;
        if (arg0->unk_110 != 0) {
            turnMode = 0x10;
            if (arg0->unk_110 & 1) {
                heading = arg0->unk_31C->unk_3E;
            } else {
                heading = arg0->unk_31C->unk_3E ^ 0x8000;
            }
        } else if ((speed == 0.0f) || (arg0->unk_AD != 0) || (arg0->unk_31C->unk_17 != 0) || (arg0->height < 50.0f)) {
            heading = arg0->unk_76;
        }
        slope = 0;
        if (arg0->unk_31C->unk_7D != 0) {
            heading = 0x4000;
            turnMode = 0x14;
        } else if ((arg0->unk_31C->unk_17 != 0) && (arg0->unk_13C == 0)) {
            f32 deltaX;
            Game79F10Actor *target;
            target = func_15083E90(6);
            if (target != NULL) {
                distance = func_1505A6F8(target, arg0);
                if (distance < 600.0f) {
                    deltaX = target->unk_14 - arg0->unk_14;
                    heading = func_1505A630(deltaX, arg0->unk_1C - target->unk_1C, 0);
                } else {
                    arg0->unk_31C->unk_3C = 5;
                }
            }
        }
        if (arg0->unk_31C->unk_52 == 0) {
            slope = func_150599C8(arg0, turnMode, heading);
        }
        if ((slope > 90) && (arg0->speed > 12.0f) && (arg0->unk_AD == 0) && (arg0->unk_81 == 0)) {
            speed = 0.0f;
        }
        if (arg0->unk_76 == arg0->unk_7A) {
            arg0->unk_80 = 0;
        }
        accel = 0.0f;
        if ((arg0->unk_31C->unk_4E & 0xF) == 1) {
            if (arg0->unk_31C->unk_4F != 0) {
                accel = 0.27f;
            } else {
                accel = 0.8f;
                if (arg0->unk_31C->unk_4E == 0x81) {
                    accel = 0.2f;
                }
            }
            limit = 0.65f;
        } else {
            limit = 2.5f;
            if (arg0->unk_84 == 0x16) {
                limit = 3.2f;
                if (D_800CC284->buttons & 0x2000) {
                    speed = 0.0f;
                }
            } else if (arg0->unk_13C != 0) {
                if (arg0->kind == 0x13) {
                    limit = 0.75f;
                }
                accel = 0.75f;
            } else if (arg0->unk_110 != 0) {
                speed = 0.0f;
                limit = 2.0f;
            } else if (arg0->unk_31C->unk_46 > 0) {
                accel = 4.0f;
            } else {
                accel = 1.0f;
            }
            if (arg0->unk_31C->unk_8 > 0) {
                accel = 1.0f;
                limit = 2.0f;
            }
        }
        if (arg0->unk_31C->unk_7D != 0) {
            limit = 0.0f;
        }
        func_1505A3A8(speed, arg0, accel, limit, slope);
        func_1505F298(arg0, D_800CC284);
    } else {
        if (arg0->unk_AD != 0) {
            func_1504B0FC(arg0, dip);
        }
        if (arg0->unk_104 != 0xFF) {
            func_1506045C(arg0, D_800CC284->buttons, D_800CC288, arg0->height, 0);
            arg0->unk_54 = 0.0f;
            arg0->state = 0;
            arg0->unk_83 = 0;
            if (((arg0->unk_84 == 0xF1) || (arg0->unk_84 == 0xF6)) && (arg0->height == 0.0f)) {
                arg0->unk_20 = 0.0f;
                arg0->unk_24 = 0.0f;
                arg0->flags |= 0x01008000;
            }
            if (!(arg0->unk_10B & 1) && (arg0->speed < 2.0f) && (arg0->unk_104 < 210) && (arg0->height < 10.0f) && (arg0->unk_20 < 0.5f)) {
                arg0->unk_104 = 1;
                arg0->unk_10C = 1;
                arg0->unk_105 = 3;
            }
            func_150585F0((u8 *) arg0, 0.1f);
            if (arg0->unk_10B & 0x40) {
                f32 drop;

                drop = arg0->unk_18 - D_800CC278;
                if (drop < 400.0f) {
                    f32 bounce;
                    f32 dropX;
                    f32 dropZ;
                    f32 dropY;

                    if (drop < 10.0f) {
                        drop = 10.0f;
                    }
                    arg0->unk_76 += (D_800CC264 * 0x1400) / 100;
                    bounce = (drop * 0.06f) + 6.0f;
                    arg0->unk_20 = bounce;
                    arg0->speed = 3.0f;
                    func_1505A184(arg0->unk_76, drop, 0.0f, &dropX, &dropZ, &dropY);
                    arg0->unk_31C->unk_28 = dropX + D_800CC270;
                    arg0->unk_31C->unk_2C = dropZ + D_800CC274;
                    arg0->unk_31C->unk_30 = 2;
                } else {
                    arg0->unk_10B &= 0xFFBF;
                    arg0->speed = 30.0f;
                    arg0->unk_20 = 90.0f;
                    arg0->unk_24 = 4.0f;
                }
            }
            if (arg0->unk_10B & 0x80) {
                arg0->unk_228 = 0;
                arg0->unk_125 = 0x5A;
                if ((arg0->height == 0.0f) && (arg0->unk_20 < 24.0f)) {
                    arg0->unk_10C = 0;
                    if (arg0->unk_10B & 0x20) {
                        arg0->unk_31C->unk_46 = 4000;
                    }
                }
                if (speed > 5.0f) {
                    f32 moveX;
                    f32 moveZ;
                    f32 moveY;

                    // RULE-EXCEPTION: eight compiler-deleted tests (maintainer ruling 2026-12-22, MATCH-PENDING): they
                    // have no ROM trace of their own. The ROM has no instruction for them and does not show their
                    // number, wording or position. They are here because the ROM keeps the address of D_800CC280 in a2
                    // from 0x1504E098 to 0x1504E33C. With bare address tests here, eight or nine give the ROM bytes;
                    // none, one to seven, ten and twelve do not, and neither do eight tests that read the value.
                    if (&D_800CC280) {
                    }
                    if (&D_800CC280) {
                    }
                    if (&D_800CC280) {
                    }
                    if (&D_800CC280) {
                    }
                    if (&D_800CC280) {
                    }
                    if (&D_800CC280) {
                    }
                    if (&D_800CC280) {
                    }
                    if (&D_800CC280) {
                    }
                    heading += D_800CC280;
                    arg0->unk_80 = 1;
                    func_150599C8(arg0, 6, heading);
                    func_1505A184(heading, speed, 0.0f, &moveX, &moveZ, &moveY);
                    arg0->unk_16C += (moveX - arg0->unk_16C) * 0.1f;
                    arg0->unk_170 += (moveZ - arg0->unk_170) * 0.1f;
                    arg0->unk_76 = arg0->unk_7A;
                }
            }
        }
    }
    if ((arg0->unk_31C->unk_98 != 0) && (arg0->unk_104 == 0)) {
        s32 climbAnimation;
        f32 rate;
        f32 stickY;
        s16 stickX;
        f32 length;
        struct Game79F10Motion *motion;

        stickX = D_800CC284->stickX;
        stickY = D_800CC284->stickY;
        arg0->unk_31C->unk_31 = 0;
        arg0->unk_54 = 0.0f;
        arg0->state = 0xFF;
        arg0->speed *= 0.95f;
        arg0->unk_20 = 0.0f;
        arg0->unk_24 = 0.0f;
        arg0->unk_81 = 1;
        if ((arg0->unk_318 != NULL) && (arg0->unk_318->unk_2C == 0x100)) {
            stickY = 0.0f;
            stickX = 0;
        }
        rate = stickY;
        if ((stickY == 0.0f) || (stickY < -40.0f)) {
            rate = 40.0f;
            climbAnimation = 0xA4;
            if (stickY < -40.0f) {
                stickY *= 2.0f;
            }
        } else {
            climbAnimation = 0x16A;
            if (stickY > 0.0f) {
                climbAnimation = 0x98;
            } else {
                rate = -stickY;
            }
        }
        motion = arg0->unk_31C->unk_9C;
        length = motion->unk_2C;
        length = 0.08f / length;
        arg0->unk_31C->unk_A0 += stickY * length * D_800D1550;
        if (arg0->unk_31C->unk_A0 > 1.0f) {
            arg0->unk_31C->unk_A0 = 1.0f;
        } else if (arg0->unk_31C->unk_A0 < 0.0f) {
            func_151AE264(arg0);
            arg0->unk_24 = 5.0f;
        }
        arg0->unk_1CC = arg0->unk_18;
        arg0->unk_31C->unk_54 = 8;
        arg0->unk_76 = arg0->unk_7A = arg0->unk_78 = arg0->unk_76 + ((stickX * D_800CC264) / 5);
        func_1505E650(arg0, (u16) climbAnimation, rate * 0.025f, 6.0f, 0.0f, 0.0f, 0);
    }
    if ((arg0->unk_31C->unk_95 != 0) && (arg0->unk_104 == 0) && (arg0->unk_318 != NULL) && (arg0->unk_318->unk_2C != 0x100)) {
        s32 index;
        Game79F10Spawn *point;
        f32 climb;

        climb = D_800CC284->stickY;
        index = (arg0->unk_31C->unk_95 & ~0x80) - 1;
        point = &D_800D3098[index];
        if ((arg0->unk_AD != 0) && (arg0->unk_18 < arg0->unk_118)) {
            arg0->unk_31C->unk_96 = 8;
        }
        if (arg0->unk_31C->unk_96 != 0) {
            arg0->unk_31C->unk_96--;
            climb = 60.0f;
        }
        arg0->unk_31C->unk_28 = point->unk_0;
        arg0->unk_31C->unk_2C = point->unk_4;
        arg0->unk_31C->unk_30 = 0xA;
        arg0->unk_31C->unk_31 = 0;
        arg0->speed = 0.0f;
        arg0->unk_54 = 0.0f;
        arg0->state = 0xFF;
        arg0->unk_24 = 0.0f;
        arg0->unk_81 = 1;
        arg0->unk_80 = 1;
        arg0->unk_76 = (s32) (point->unk_10 * 182.04445f) - 0x4000;
        arg0->unk_20 = climb * 0.14f;
        if (arg0->unk_31C->unk_97 != 0) {
            arg0->unk_20 = 0.0f;
        }
        arg0->unk_1CC = arg0->unk_18;
        arg0->unk_31C->unk_54 = 8;
    }
    if (arg0->unk_31C->unk_6B == 0) {
        func_15059C84(arg0);
        if (arg0->unk_31C->unk_30 > 0) {
            arg0->unk_31C->unk_30 -= D_800BE9A0;
            arg0->unk_14 += (arg0->unk_31C->unk_28 - arg0->unk_14) * 0.2f;
            arg0->unk_1C += (arg0->unk_31C->unk_2C - arg0->unk_1C) * 0.2f;
        }
        func_1502178C(arg0, 0, -1);
        func_1505A770(arg0);
        func_1505D6F0(arg0, D_800C3E78);
        if ((D_800CC26C != 0) && (arg0->unk_31C->unk_8 <= 0) && (arg0->unk_13C == 0)) {
            u16 angle;

            angle = func_1505A630(D_800CC2D0[D_800CC26C].unk_14 - arg0->unk_14, arg0->unk_1C - D_800CC2D0[D_800CC26C].unk_1C, 0);
            if ((arg0->height == 0.0f) && (speed > 15.0f) && ((D_800CC27E - angle - 0x4000) & 0x8000)) {
                f32 offsetX;
                f32 offsetZ;
                f32 offsetY;
                f32 blend;
                u8 follow;

                // RULE-EXCEPTION: second spelling of 0.1f, see the note at speed above.
                blend = 0.1;
                follow = 1;
                if (D_800CC2D0[D_800CC26C].kind == 0x61) {
                    if (arg0->unk_84 == 0x7A) {
                        u16 quarter;

                        quarter = (arg0->unk_76 - D_800CC2D0[D_800CC26C].unk_7A + 0x2000) & 0xC000;
                        if (quarter & 0x4000) {
                            D_800CC2D0[D_800CC26C].unk_218 = 0;
                            D_800CC2D0[D_800CC26C].unk_232 = 2;
                            D_800CC2D0[D_800CC26C].unk_76 = D_800CC2D0[D_800CC26C].unk_7A + quarter;
                            arg0->unk_76 = D_800CC2D0[D_800CC26C].unk_76;
                            arg0->unk_31C->unk_3C = 1;
                            arg0->unk_54 *= 0.4f;
                        }
                    }
                } else {
                    f32 push;
                    f32 gain;

                    // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): offsetX holds the
                    // height difference, the reach, the X offset func_1505A184 writes and the push speed; offsetZ holds
                    // the followed actor's speed, then the Z offset. The ROM shows both homes: it stores the first
                    // values to 0xD8(sp) at 0x1504F888, 0x1504F89C and 0x1504F8C8 and to 0xD4(sp) at
                    // 0x1504F918-0x1504F924, the slots it reads the two offsets from below.
                    push = 0.3f;
                    gain = 0.5f;
                    offsetX = fabsf(arg0->unk_18 - D_800CC2D0[D_800CC26C].unk_18);
                    if (offsetX > 30.0f) {
                        offsetX = 30.0f;
                    }
                    offsetX = (2.0f * D_800CC2D0[D_800CC26C].unk_E4) - offsetX;
                    arg0->unk_54 *= 0.6f;
                    arg0->speed = D_800CC2D0[D_800CC26C].unk_44;
                    if (D_800CC2D0[D_800CC26C].unk_44 < D_800CC2D0[D_800CC26C].speed) {
                        offsetZ = D_800CC2D0[D_800CC26C].speed;
                    } else {
                        offsetZ = D_800CC2D0[D_800CC26C].unk_44;
                    }
                    arg0->unk_31C->unk_3C = (32.0f - offsetZ) * 0.125f;
                    if (D_800CC2D0[D_800CC26C].kind == 0x34) {
                        if (D_800CC2D0[D_800CC26C].unk_251 != 1) {
                            follow = 0;
                        }
                        animation = 0x23;
                        arg0->unk_31C->unk_3C = 2;
                        blend = 0.3f;
                        if (arg0->speed > 5.0f) {
                            blend = 0.6f;
                        }
                    } else {
                        animation = 0x18;
                    }
                    if ((animation != arg0->unk_84) && (D_800CC2D0[D_800CC26C].kind != 0x17)) {
                        D_800D1580 = -0xF7FED5;
                        func_1506E8D8();
                    }
                    if (D_800CC2D0[D_800CC26C].unk_224 != 0) {
                        push = D_800CC2D0[D_800CC26C].unk_224 * 0.01f;
                    }
                    if (follow != 0) {
                        func_1505A184(arg0->unk_76, offsetX, 0.0f, &offsetX, &offsetZ, &offsetY);
                        arg0->unk_14 += (D_800CC2D0[D_800CC26C].unk_14 - offsetX + D_800CC2D0[D_800CC26C].unk_BC - arg0->unk_14) * blend;
                        arg0->unk_1C += (D_800CC2D0[D_800CC26C].unk_1C - offsetZ + D_800CC2D0[D_800CC26C].unk_148 - arg0->unk_1C) * blend;
                        D_800CC2D0[D_800CC26C].unk_76 = arg0->unk_76;
                    }
                    D_800CC2D0[D_800CC26C].unk_87 = 1;
                    offsetX = arg0->unk_44 * push;
                    if (D_800CC2D0[D_800CC26C].kind == 0x25) {
                        offsetX = arg0->unk_44 * 0.6f;
                        arg0->speed += 2.0f;
                        gain = 1.0f;
                        arg0->unk_31C->unk_3C += 3;
                    }
                    if (D_800CC2D0[D_800CC26C].kind != 0x34) {
                        if (D_800CC2D0[D_800CC26C].speed < offsetX) {
                            D_800CC2D0[D_800CC26C].speed += gain * D_800BE9A4;
                        }
                    } else {
                        arg0->speed = D_800CC2D0[D_800CC26C].speed;
                    }
                }
            }
        }
    }
    if ((D_800BE616 != 0) && (D_800CC268 != 0) && (arg0->unk_31C->unk_1AC != 0)) {
        func_15063168(arg0);
    }
    arg0->unk_40 = (arg0->unk_7A + 0x4000) * 0.005493164f;
    func_1502178C(arg0, 0, -1);
    startX = arg0->unk_14;
    startZ = arg0->unk_1C;
    if (!(arg0->flags & 0x8000)) {
        f32 ground;
        f32 margin;

        func_15055E50(arg0, arg0->unk_1E4);
        if (arg0->unk_F4 & 0x100000) {
            ceiling = 30000.0f;
        } else {
            ceiling = arg0->unk_30;
        }
        if ((arg0->unk_118 != -10000.0f) || !(arg0->flags & 2) ||
            (func_150A3FC4(arg0->unk_14, arg0->unk_1C, arg0->surface, arg0->position, &ground) == 0)) {
            func_1510E8BC((s32) &arg0->surface, (s32) arg0->position, (s32) &ground, (s32) &arg0->unk_118, (s32) &arg0->unk_184,
                          (s32) &arg0->unk_1A2, arg0->unk_14, arg0->unk_18, arg0->unk_1C, ceiling, 0, (s32) arg0, -10000.0f,
                          arg0->unk_18, arg0->flags & 0x04000000);
            if (arg0->unk_118 < arg0->unk_120) {
                arg0->unk_118 = arg0->unk_120;
            }
        }
        if (arg0->unk_18 < ground) {
            margin = 30.0f;
        } else {
            margin = 15.0f;
        }
        if ((arg0->flags & 4) && (arg0->unk_31C->unk_54 <= 0) && (arg0->unk_31C->unk_6B == 0) && (arg0->unk_137 == 0) &&
            (arg0->unk_65 == 0) && ((arg0->unk_31C->unk_84 == 0) || (arg0->unk_14 != arg0->unk_2C) ||
                                    (arg0->unk_18 != arg0->unk_30) || (arg0->unk_1C != arg0->unk_34))) {
            if (arg0->flags & 0x08000000) {
                D_800CBDD3 = 1;
            }
            if (arg0->unk_31C->unk_4E == 2) {
                D_800CBDD4 = 1;
            }
            func_15044380(arg0->unk_2C, arg0->unk_30, arg0->unk_34, arg0, 1, 1);
            D_800CBDD4 = 0;
            D_800CBDD3 = 0;
        } else {
            D_800CBDF4 = D_800CBDF8 = -32768.0f;
        }
        if ((startX != arg0->unk_14) || (startZ != arg0->unk_1C)) {
            u16 angle;
            u16 difference;
            u16 turn;
            u16 deflect;

            arg0->unk_F4 |= 0x10000;
            if ((arg0->unk_118 != -10000.0f) || (ground != -10000.0f) || !(arg0->flags & 2) ||
                (func_150A3FC4(arg0->unk_14, arg0->unk_1C, arg0->surface, arg0->position, &ground) == 0)) {
                func_1510E8BC((s32) &arg0->surface, (s32) arg0->position, (s32) &ground, (s32) &arg0->unk_118, (s32) &arg0->unk_184,
                              (s32) &arg0->unk_1A2, arg0->unk_14, arg0->unk_18, arg0->unk_1C, ceiling, 0, (s32) arg0, -10000.0f,
                              arg0->unk_18, arg0->flags & 0x04000000);
                if (arg0->unk_118 < arg0->unk_120) {
                    arg0->unk_118 = arg0->unk_120;
                }
            }
            angle = func_1505A630(arg0->unk_14 - startX, startZ - arg0->unk_1C, 0);
            difference = arg0->unk_76 - angle;
            if (arg0->unk_31C->unk_4E == 2) {
                if ((difference > 0x1E00) && (difference < 0xE200)) {
                    turn = arg0->unk_76 - angle - 0x8000;
                    if (turn & 0x8000) {
                        deflect = (turn >> 2) + 0x9800;
                    } else {
                        deflect = (turn >> 2) + 0x2800;
                    }
                    arg0->unk_76 = angle - deflect;
                    if (arg0->unk_31C->unk_44 <= 0) {
                        if ((arg0->unk_1CA == 1) || ((difference > 0x5E00) && (difference < 0xA200))) {
                            arg0->unk_1CA = 0;
                            func_150D5A6C(arg0, 0xFF, 1);
                            func_1507CD64(arg0, 8);
                        } else if (arg0->unk_1CA != 0) {
                            if (D_800BE616 == 0) {
                                D_800D1580 = -0xFDFE2A;
                                func_1506E9D8();
                            }
                            arg0->unk_1CA -= 1;
                        }
                        arg0->unk_31C->unk_44 = 0x14;
                        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM
                        // shows no test here, but it saves difference to 0x58(sp) before the calls above (0x150501D8,
                        // 0x1505021C) and never reads it back, so some later use was deleted. Its wording is a guess
                        // (a comparison or a mask of difference gives the same bytes, a bare `if (difference)` does
                        // not); without it both stores are missing and the function is 8 bytes short.
                        if (difference != 0) {
                        }
                    }
                }
                if (arg0->speed > 30.0f) {
                    arg0->speed *= 0.7f;
                    arg0->state = 0xC;
                }
                if ((arg0->unk_1CA != 0) && (func_100107F8(arg0) == 0)) {
                    D_800D1580 = -0xF7FCF6;
                    func_1506E5FC();
                }
            } else if (arg0->unk_AD == 0) {
                if (arg0->height > 60.0f) {
                    if ((difference > 0x5E00) && (difference < 0xA200) && (arg0->unk_AD != 100) && (arg0->speed > 14.0f)) {
                        arg0->speed = 14.0f;
                    }
                } else if ((arg0->unk_31C->unk_17 == 0) && (arg0->unk_31C->unk_1B3 == 0) && (arg0->unk_13C == 0) &&
                           (difference > 0x5E00) && (difference < 0xA200) &&
                           ((arg0->speed > 10.0f) || ((arg0->unk_31C->unk_4 == 0) && (arg0->speed > 2.0f)))) {
                    if (arg0->speed > 14.0f) {
                        arg0->speed = 14.0f;
                    }
                    if (!arg0->unk_31C->unk_4E && (arg0->unk_31C->unk_11A == 0)) {
                        animation = 0x7A;
                        if ((arg0->unk_81 == 0) && (arg0->unk_83 == 0)) {
                            arg0->unk_40 = (angle - 0x4000) * 0.005493164f;
                        }
                    }
                }
            }
        }
        D_800CC27C = (arg0->unk_184 >> 28) & 7;
        if (D_800CC27C >= 7) {
            D_800CC27C = 0;
        }
        arg0->unk_180 = ground;
        arg0->unk_31C->unk_4F = 0;
        if ((arg0->unk_31C->unk_4E & 0xF) == 1) {
            if (arg0->unk_24 < 1.0f) {
                arg0->unk_24 = 5.0f;
            }
            if ((ground + 45.0f) < arg0->unk_118) {
                arg0->unk_31C->unk_4F = 1;
                margin = 0.0f;
            }
        } else if (arg0->unk_31C->unk_4E == 2) {
            if (ground == -10000.0f) {
                arg0->unk_1CA = 0;
                func_150D5A6C(arg0, 0xFF, 1);
                func_1507CD64(arg0, 8);
            }
            if (arg0->unk_31C->unk_50 <= 0) {
                func_1504CA60((u8 *) arg0);
            }
            arg0->unk_CC = 0x1E;
            arg0->unk_CE = arg0->unk_CC;
            if ((D_800BE9E4 < arg0->unk_31C->unk_12C) && (arg0->unk_1CA != 0)) {
                arg0->unk_31C->unk_12C -= D_800BE9E4;
                arg0->speed = 254.0f;
            } else {
                arg0->unk_31C->unk_12C = 0;
            }
            if ((arg0->unk_31C->unk_8C & 0x2000) && (arg0->unk_1CA != 0)) {
                func_150D7790((u8 *) arg0, arg0->unk_31C->unk_75 & 0x7F);
            }
        }
        if ((arg0->unk_18 < (ground + margin)) && (arg0->unk_20 < 0.0f) && ((margin > 20.0f) || (arg0->height == 0.0f))) {
            arg0->unk_18 = ground - 1.0f;
        }
        if ((arg0->unk_31C->unk_4E == 2) || (arg0->unk_31C->unk_7D != 0)) {
            func_1505B5F8((u8 *) arg0, arg0->unk_180);
        } else {
            func_1505A9AC(arg0, arg0->unk_180);
        }
        if (arg0->unk_31C->unk_95 != 0) {
            arg0->pitch = 0.0f;
            if ((arg0->unk_104 == 0) && (arg0->unk_318 != NULL) && (arg0->unk_318->unk_2C != 0x100)) {
                s32 index;
                s32 climbAnimation;
                Game79F10Spawn *point;
                f32 climb;
                f32 top;
                f32 edge;
                f32 rate;

                climb = D_800CC284->stickY;
                index = (arg0->unk_31C->unk_95 & ~0x80) - 1;
                point = &D_800D3098[index];
                if (arg0->unk_31C->unk_96 != 0) {
                    climb = 60.0f;
                }
                top = point->unk_2 + point->unk_8;
                rate = climb * 0.025f;
                arg0->unk_1CC = arg0->unk_18;
                if (arg0->unk_31C->unk_97 != 0) {
                    arg0->unk_83 = 0xFF;
                    arg0->state = 0xC;
                    rate = 1.0f;
                    arg0->unk_100 |= 0x20;
                    climbAnimation = 0x31A;
                } else {
                    if ((arg0->unk_18 >= top) && (climb >= 0.0f)) {
                        rate = 1.0f;
                        climbAnimation = 0x206;
                    } else {
                        climbAnimation = 0x297;
                        if (climb >= 0.0f) {
                            climbAnimation = 0x193;
                        } else {
                            rate = -rate;
                        }
                    }
                    arg0->unk_184 &= ~0x1F;
                    if (D_800BE9F0 == 0x23) {
                        arg0->unk_184 |= 9;
                    } else {
                        arg0->unk_184 |= 3;
                    }
                    edge = top - 80.0f;
                    if (arg0->unk_18 >= edge) {
                        if (!(arg0->unk_31C->unk_95 & 0x80)) {
                            arg0->unk_137 = 2;
                            rate = 3.0f;
                            climbAnimation = 0x262;
                            arg0->unk_31C->unk_95 = 0;
                        } else if (arg0->unk_18 >= top) {
                            rate = 1.0f;
                            climbAnimation = 0x206;
                            arg0->unk_20 = 0.0f;
                            arg0->unk_18 = top;
                        }
                    } else if (arg0->unk_18 < point->unk_2) {
                        arg0->state = 0;
                        arg0->unk_31C->unk_95 = 0;
                        arg0->unk_24 = 4.0f;
                    }
                    if ((arg0->unk_31C->unk_95 == 0) && (arg0->unk_AD != 0)) {
                        arg0->unk_24 = 0.0f;
                    }
                }
                if (climbAnimation != -1) {
                    func_1505E650(arg0, (u16) climbAnimation, rate, 6.0f, 0.0f, 0.0f, 0);
                }
            }
            if ((arg0->height == 0.0f) && (arg0->unk_31C->unk_97 == 0)) {
                arg0->unk_31C->unk_95 = 0;
                arg0->state = 6;
                arg0->unk_24 = 4.0f;
            }
        }
    }
    if ((arg0->height == 0.0f) && (arg0->unk_31C->unk_4E != 2) && (arg0->unk_1CA != 0) && ((arg0->unk_184 & 0x1F) == 0xE)) {
        func_1505D024(arg0, 1, arg0->unk_7A, -1);
        arg0->unk_10B |= 0x80;
    }
    if ((arg0->unk_180 < -9000.0f) && (arg0->unk_20 < -120.0f)) {
        arg0->unk_31C->unk_36 += D_800BE9A0;
        if (arg0->unk_31C->unk_36 > 35) {
            func_1506D538();
        }
    } else {
        arg0->unk_31C->unk_36 = 0;
    }
    func_15051558(arg0, startX, startZ, heading);
    if (!arg0->unk_31C->unk_4E) {
        if ((arg0->height > 5.0f) && (arg0->unk_137 == 0) && (arg0->state == 0) && (arg0->unk_31C->unk_78 == 0) &&
            (arg0->unk_31C->unk_17 == 0) && (arg0->unk_104 == 0) && (arg0->unk_31C->unk_46 == 0) && (arg0->unk_AD == 0) &&
            (arg0->unk_13C == 0) && (arg0->unk_180 != -10000.0f) && (arg0->unk_1CA != 0) && (arg0->unk_31C->unk_8 == 0) &&
            (arg0->unk_31C->unk_4E == 0) && (arg0->unk_110 == 0) && ((arg0->unk_1CC - arg0->unk_18) < 450.0f)) {
            s16 ledgeAngle;
            s32 ledge;
            f32 ledgeY;

            ledge = 0;
            if (D_800CBDF4 != -32768.0f) {
                ledgeAngle = ((arg0->unk_40 + D_800CBD94) - 90.0f) / 1.40625f;
                ledgeY = D_800CBDF4;
                ledge = 1;
            } else if ((D_800CBDF8 != -32768.0f) && (arg0->speed < 10.0f)) {
                ledgeAngle = (arg0->unk_40 + D_800CBD98 + 90.0f) / 1.40625f;
                ledgeY = D_800CBDF8;
                ledge = 2;
            }
            if (ledge != 0) {
                arg0->unk_76 = ledgeAngle << 8;
                arg0->unk_7A = arg0->unk_76;
                arg0->unk_18 = ledgeY - 25.0f;
                arg0->unk_14 = D_800CBDFC;
                arg0->unk_1C = D_800CBD90;
                arg0->unk_31C->unk_53 = 1;
                arg0->unk_31C->unk_55 = 0;
                arg0->state = 0xFF;
                arg0->unk_137 = 1;
                arg0->unk_81 = 1;
                arg0->speed = 0.0f;
                arg0->unk_20 = 0.0f;
                arg0->unk_24 = 0.0f;
                arg0->unk_1CC = arg0->unk_18;
                func_1505E650(arg0, 0x42, 1.0f, 1.0f, 0.0f, 0.0f, 0);
                arg0->unk_31C->unk_44 = 0xC;
            }
        }
        if ((arg0->unk_20 < 5.0f) && (arg0->unk_118 != -10000.0f) && (arg0->unk_18 < (arg0->unk_118 - 60.0f)) && (arg0->unk_AD != 1)) {
            f32 splash;

            splash = 4.0f;
            arg0->unk_31C->unk_55 = 0;
            arg0->unk_31C->unk_31 = 0;
            arg0->unk_AD = 1;
            arg0->tiltX = 0.0f;
            arg0->tiltZ = 0.0f;
            arg0->unk_162 = 0;
            arg0->unk_1CC = arg0->unk_18;
            arg0->speed *= 0.5f;
            arg0->unk_76 = arg0->unk_7A;
            arg0->unk_31C->unk_22 = 0;
            if (D_800BE9B4 == 0) {
                arg0->unk_31C->unk_21 = 1;
                arg0->unk_B2 = 0;
            }
            if ((arg0->unk_31C->unk_20 & 1) && (D_800BE616 == 0)) {
                func_15083568((s32) arg0, 0x38, 0.0f, 0);
            }
            if (arg0->unk_110 == 2) {
                arg0->unk_7A = arg0->unk_76 ^= 0x8000;
                arg0->speed = 20.0f;
                arg0->pitch = -30.0f;
            }
            arg0->unk_110 = 0;
            if ((arg0->unk_84 == 0x3C) || (arg0->unk_84 == 0x3B)) {
                splash = 0.0f;
                arg0->unk_20 *= 0.5f;
                arg0->unk_24 = -2.4f;
                arg0->pitch = 89.0f;
            } else {
                arg0->unk_20 *= 0.4f;
                arg0->unk_24 = -3.0f;
            }
            arg0->unk_104 = 0;
            arg0->unk_C0 = 0.0f;
            arg0->unk_81 = 0;
            arg0->unk_A9 = 0;
            if ((arg0->unk_31C->unk_95 == 0) && (arg0->unk_1CA != 0)) {
                func_1506B100(0xD1, 2.0f, splash);
                arg0->state = 0;
            }
            if (arg0->unk_1CA == 0) {
                arg0->state = 0xFF;
                func_1507CD64(arg0, 4);
                arg0->unk_104 = 0xFF;
            }
        }
    }
    func_1505250C(arg0, 1);
    if (arg0->unk_CC < -93) {
        arg0->unk_1CA = 0;
        func_1507CD64(arg0, 3);
    }
    if (arg0->unk_D0 != 0) {
        func_1505C7D8(arg0, D_800C3E78);
    }
    if (arg0->unk_7F > 8) {
        arg0->unk_80 = 1;
    }
    if (arg0->unk_83 != 0) {
        if (arg0->unk_83 != 0xFF) {
            if (D_800BE9A0 >= arg0->unk_83) {
                arg0->unk_83 = 0;
            } else {
                arg0->unk_83 -= D_800BE9A0;
            }
        }
        if ((arg0->unk_84 == 0x36) || (arg0->unk_84 == 0x19D)) {
            if ((arg0->speed > 8.0f) && (arg0->state == 0)) {
                arg0->unk_83 = 0;
                speed = arg0->speed;
            }
        }
    } else {
        arg0->unk_AA = 0;
    }
    if (arg0->unk_A8 != 0) {
        arg0->unk_A8--;
    }
    if (arg0->unk_102 != 0) {
        arg0->unk_102--;
        arg0->unk_24 = 5.0f;
        if (arg0->unk_102 == 0) {
            func_1506AF74();
        }
    }
    if ((arg0->unk_100 & 1) && (arg0->unk_31C->unk_78 == 0) && (arg0->unk_31C->unk_11A != 1) && (arg0->unk_31C->unk_11A != 3) &&
        (arg0->unk_AD == 0) && (arg0->unk_104 == 0) && (D_800CC2B1 == 0) && ((arg0->state == 0) || (arg0->unk_84 == 0x279)) &&
        (arg0->unk_31C->unk_8 <= 0) && (arg0->height == 0.0f) && (D_800CC284->buttons & 0x2000)) {
        arg0->unk_81 = 0;
        arg0->unk_83 = 0;
        arg0->unk_100 &= 0xFE;
        arg0->unk_76 = arg0->unk_7A;
    }
    if (((arg0->unk_1CC - arg0->unk_18) > 600.0f) && (arg0->unk_31C->unk_120 == 0) && (arg0->unk_31C->unk_11A != 1) &&
        (arg0->unk_31C->unk_11A != 3) && (arg0->unk_118 == -10000.0f) && (arg0->unk_84 != 0x101) && (arg0->unk_AD == 0)) {
        if (arg0->unk_84 != 0xCF) {
            s32 sound;

            sound = 0x2007E5;
            if (func_1506E46C(arg0, &sound, 1) != 0) {
                func_15060A30(sound, arg0);
            }
        }
        arg0->unk_31C->unk_31 = 0;
        func_1505E650(arg0, 0xCF, 1.0f, 2.0f, 0.0f, 0.0f, 0);
        arg0->unk_83 = 0xC8;
    }
    arg0->unk_31C->unk_4 = 0;
    func_1504C0E8((u8 *) arg0, animation, speed);
    {
        f32 dx;
        f32 dz;

        dx = arg0->unk_14 - arg0->unk_2C;
        dz = arg0->unk_1C - arg0->unk_34;
        arg0->unk_31C->unk_0 = 2.0f * sqrtf((dx * dx) + (dz * dz));
        arg0->unk_31C->unk_32 = 0;
        if ((arg0->unk_31C->unk_84 != 0) || (inputBlocked != 0)) {
            *D_800CC284 = savedInput;
        }
        arg0->unk_31C->unk_88 = heldButtons;
    }
}

void func_1510F820(void *, void *, f32 *, f32 *, f32 *, f32 *, f32 *);
f32 func_1505210C(void *, f32, f32, f32 *, f32);
void func_1505A250(f32, f32, f32, f32 *, f32 *);
f32 fabsf(f32);
f32 sqrtf(f32);
#pragma intrinsic(fabsf, sqrtf)

/* Tilts an actor standing on a surface: samples the surface slope, eases the
 * actor's pitch and roll toward it, then turns the clamped slope into the
 * tiltX/tiltZ heading. Two constants are written in two ways because the ROM
 * keeps them apart: 0.7 has a separate pool word for gain (0x800992D8) and for
 * rise (0x800992E0), and the 1 compared with |x| and |z| stays in $f16 while
 * the 1.0f stored to x and z is built again. Equal spellings merge them; which
 * use had which spelling is not known. */
void func_150511E8(Game79F10Actor *arg0) {
    f32 x;
    f32 z;
    f32 normalX;
    f32 normalZ;
    f32 length;

    if (arg0->height <= 0.0f) {
        f32 result;
        f32 gain;
        f32 damping;
        f32 scale;
        f32 rise;
        u32 tilt;

        gain = 0.7f;
        damping = 0.3f;
        scale = 35.0f;
        rise = 0.7;
        if (arg0->kind == 0x28 || arg0->kind == 0x77) {
            gain = 0.9f;
            damping = 0.2f;
            scale = 7.0f;
            rise = 0.6f;
        }
        func_1510F820(arg0->surface, arg0->position, &normalX, &normalZ, &length, &x, &z);
        if (arg0->flags & 0x100000) {
            f32 pitch;

            func_1510F820(arg0->surface, arg0->position, &normalX, &normalZ, &length, &x, &z);
            result = func_1505210C(arg0, x, z, &pitch, 50.0f);
            pitch *= gain;
            arg0->pitch += (pitch - arg0->pitch) * damping;
            arg0->roll += (result * gain - arg0->roll) * damping;
        }
        if (!(arg0->flags & 0x80000)) {
            return;
        }
        tilt = arg0->tiltScale;
        if (tilt != 0) {
            scale = tilt;
        }
        if (fabsf(x) < 0.09f && fabsf(z) < 0.09f) {
            x = 0.0f;
            length = 0.2f;
            z = 0.0f;
        } else {
            s32 clamped;

            clamped = 0;
            if (fabsf(x) > 1) {
                if (x < 0.0f) {
                    x = -1.0f;
                } else {
                    x = 1.0f;
                }
                clamped = 1;
            }
            if (fabsf(z) > 1) {
                if (z < 0.0f) {
                    z = -1.0f;
                } else {
                    z = 1.0f;
                }
                clamped = 1;
            }
            if (clamped && arg0->kind == 0x77) {
                if (arg0->speed > 15.0f) {
                    arg0->speed *= 0.8f;
                }
                if (arg0->state < 8) {
                    arg0->state = 6;
                }
            }
            length = sqrtf(x * x + z * z);
            x *= scale;
            z *= scale;
            length = length * rise + 0.05f;
        }
    } else {
        x = 0.0f;
        length = 0.1f;
        z = 0.0f;
    }
    func_1505A250(-x, -z, length, &arg0->tiltX, &arg0->tiltZ);
}
u16 func_1505A630(f32, f32, s32);
// RULE-EXCEPTION: prototype, the callee definition (game_83300) takes u16 arg1 (lhu a3,78(sp) reload at 0x1505E65C), but func_15051558 passes anim un-narrowed (li a1,0xD0/0x101 then jal); a u16 prototype here scores 1520 (u16 anim too: 769)
void func_1505E650(void *, s32, f32, f32, f32, f32, s32);
void func_1506E8D8(void);
void func_15087EF0(s32, u8 *);
extern f32 D_800990C0[];
extern f32 D_800990E0[];
extern u8 D_800BE616;
extern u8 D_800BE9A0;
extern f32 D_800BE9A8;
extern u8 D_800C3E78;
extern u8 D_800CBFA8[][0x32C];
extern s32 D_800CC250;
extern u8 D_800CC27C;
extern s32 D_800D1580;

void func_15051558(Game79F10Actor *arg0, f32 arg1, f32 arg2, u16 arg3) {
    f32 x;
    f32 z;
    f32 rate;
    f32 height;
    u8 flag;

    x = 0.0f;
    flag = 0;
    rate = 0.2f;
    height = arg0->height;
    z = 0.0f;
    if (arg0->unk_AD == 0) {
        s32 prev;
        f32 dx;
        f32 dy;
        f32 dz;
        f32 dist;
        f32 nx;
        f32 nz;
        f32 len;
        s32 angle;
        f32 speed;
        s32 kind;
        f32 bonus;
        s32 anim;
        u16 dir;
        s32 cur;

        prev = arg0->unk_162;
        nx = 0.0f;
        nz = 0.0f;
        len = 3.0f;
        if (arg0->unk_31C->unk_4E == 2) {
            func_1510F820(arg0->surface, arg0->position, &nx, &nz, &len, &x, &z);
            if (1.4f < x * x + z * z && x * x + z * z < 1000.0f) {
                arg0->unk_8A = 6;
                if (height < 80.0f && arg0->state == 0) {
                    func_15087EF0(D_800C3E78, (u8 *)arg0);
                }
            }
            if (height >= 0.0f) {
                nx = 0.0f;
                nz = 0.0f;
                x = 0.0f;
                z = 0.0f;
                len = 3.0f;
            }
        } else if ((height <= 0.0f || arg0->unk_110 != 0) && arg0->unk_31C->unk_4F == 0) {
            func_1510F820(NULL, arg0->position, &nx, &nz, &len, &x, &z);
        }
        if (arg0->unk_31C->unk_4E == 0 && arg0->unk_31C->unk_84 == 0 &&
            ((D_800CC27C == 0 && (x * x + z * z > 1.0f || ((arg0->unk_184 >> 12) & 0xF) == 4)) ||
             (D_800CC27C != 0 && arg0->unk_31C->unk_17 != 0)) &&
            ((arg0->unk_184 >> 12) & 0xF) != 3) {
            D_800CC27C = 1;
            flag = 1;
        }
        if (arg0->unk_274 != 0) {
            kind = D_800CBFA8[arg0->unk_274][0];
        } else {
            kind = -1;
        }
        if (D_800CC27C == 0) {
            nx = 0.0f;
            nz = 0.0f;
            len = 3.0f;
        }
        switch (kind) {
            case 8:
                flag = 0;
                break;
            case 0x49:
                flag = 0;
                break;
        }
        if (D_800CC27C != 0 && arg0->height < 5.0f && arg0->unk_110 != 0) {
            arg0->unk_162 = 1;
            if (arg0->state != 0xFE) {
                arg0->state = D_800BE9A0 + 1;
            }
        } else {
            arg0->unk_162 = 0;
        }
        dx = arg1 - arg0->unk_2C;
        dy = arg0->unk_18 - arg0->unk_30;
        dz = arg2 - arg0->unk_34;
        dist = 2.0f * sqrtf(dx * dx + dy * dy + dz * dz) * D_800BE9A8;
        cur = arg0->unk_162;
        if (cur != prev) {
            if (cur != 0) {
                arg0->tiltX = dx * D_800BE9A8;
                arg0->tiltZ = dz * D_800BE9A8;
                arg0->speed = 0.0f;
            } else {
                arg0->speed = dist;
                if (dist < 22.0f) {
                    arg0->speed = 22.0f;
                }
                // RULE-EXCEPTION: redundant mask, the compiler deletes the AND but its temp keeps the reference temp ring from 0x1505195C (lbu $t9,0x110($s0), not $t8); without it 745; & 0xFFFF also scores 0
                if ((arg0->unk_110 & 0xFF) == 3) {
                    arg0->unk_110 = 0;
                    if (arg0->state != 0xFE) {
                        arg0->state = 0;
                    }
                    arg0->speed = 17.9f;
                }
                arg0->unk_76 = func_1505A630(arg1 - arg0->unk_2C, arg0->unk_34 - arg2, 0);
                arg0->tiltX = 0.0f;
                arg0->tiltZ = 0.0f;
                arg0->unk_16C = 0.0f;
                arg0->unk_170 = 0.0f;
            }
        }
        if (D_800CC27C != 0 && arg0->height < 5.0f) {
            speed = 1.0f;
            arg0->unk_8A = D_800BE9A0 + 8;
            arg0->unk_112 = func_1505A630(-nx, nz, 0);
            angle = func_1505A630(arg0->unk_14 - arg0->unk_2C, arg0->unk_34 - arg0->unk_1C, 0);
            D_800CC27C = 1;
            if (arg0->unk_110 == 0) {
                len = D_800990C0[D_800CC27C];
                if ((u8)(((s32)(arg0->unk_112 - angle) >> 8) + 0x30) < 0x60) {
                    if (arg0->unk_44 > 8.0f) {
                        dir = arg3;
                    } else {
                        dir = arg0->unk_7A;
                    }
                    if (flag != 0) {
                        arg0->unk_110 = 3;
                        anim = 0x28E;
                        speed = 2.0f;
                    } else {
                        anim = 0xD0;
                        if ((u8)(((s32)(arg0->unk_112 - dir) >> 8) + 0x58) < 0xB0) {
                            arg0->unk_110 = 1;
                            anim = 0x101;
                        } else {
                            arg0->unk_110 = 2;
                        }
                    }
                    if (arg0->unk_104 == 0 && arg0->unk_13C == 0 && arg0->state != 0xFF && arg0->unk_83 < 0xFA &&
                        arg0->unk_31C->unk_11A != 1 && arg0->unk_31C->unk_11A != 3 &&
                        arg0->unk_31C->unk_120 == 0 && arg0->unk_31C->unk_19B == 0) {
                        func_1505E650(arg0, anim, speed, 6.0f, 0.0f, 0.0f, 0);
                    }
                }
            } else {
                len = D_800990E0[D_800CC27C];
            }
        }
        func_1505A250(-nx, -nz, len, &arg0->tiltX, &arg0->tiltZ);
        arg0->unk_16C += (0.0f - arg0->unk_16C) * 0.15f;
        arg0->unk_170 += (0.0f - arg0->unk_170) * 0.15f;
        if (arg0->unk_110 != 0) {
            arg0->unk_31C->unk_3E = func_1505A630(arg0->unk_14 - arg0->unk_2C, arg0->unk_34 - arg0->unk_1C, 0);
            if (arg0->unk_84 == 0x28E || arg0->unk_84 == 0x101 || arg0->unk_84 == 0xD0) {
                if (arg0->unk_31C->unk_11A != 1 && arg0->unk_31C->unk_11A != 3) {
                    arg0->unk_83 = D_800BE9A0 + 1;
                }
            }
            if (D_800CC27C == 0) {
                if (arg0->unk_110 == 2) {
                    arg0->unk_76 = arg0->unk_112;
                    arg0->unk_31C->unk_3E = arg0->unk_112;
                    if (arg0->speed < 2.0f && arg0->height == 0.0f) {
                        if (arg0->unk_104 == 0) {
                            func_1505E650(arg0, 0xA5, 1.4f, 5.0f, 0.0f, 0.0f, 0);
                            arg0->unk_83 = 0x3C;
                            arg0->state = 0x3C;
                            arg0->unk_8A = 0x1E;
                            arg0->unk_76 ^= 0x8000;
                            arg0->unk_7A = arg0->unk_76;
                            arg0->unk_100 |= 0x20;
                        }
                        arg0->unk_110 = 0;
                    }
                } else if (arg0->speed < 12.0f) {
                    arg0->unk_110 = 0;
                }
            }
        }
        if (height <= 0.0f) {
            x = func_1505210C(arg0, x, z, &z, 50.0f);
            if (arg0->unk_31C->unk_4E != 2) {
                if (arg0->unk_31C->unk_4 == 0 && arg0->unk_110 == 0 && (arg0->unk_31C->unk_4E & 0xF) != 1) {
                    x *= arg0->unk_31C->unk_0 * 0.009f + 0.2f;
                    z *= arg0->unk_31C->unk_0 * 0.014f + 0.2f;
                } else {
                    x *= 0.8f;
                    z *= 0.8f;
                    if ((arg0->unk_31C->unk_4E & 0xF) == 1) {
                        x *= 0.5f;
                        z = 0.0f;
                    }
                }
            }
        }
        if (arg0->unk_31C->unk_4E == 2) {
            s16 w;

            bonus = arg0->unk_54 * 6.0f;
            if (arg0->unk_20 < -30.0f) {
                z -= -30.0f;
            } else {
                z -= arg0->unk_20;
            }
            rate = 0.4f;
            if (arg0->unk_31C->unk_44 > 0) {
                // RULE-EXCEPTION: in-place update, the two statements consume the temps the reference shows (0x15051F0C lui $t8, 0x15051F30 andi $t2,$v0,0x4); w = (D_800CC250 & 4) - 2 shifts them (150)
                w = D_800CC250 & 4;
                w -= 2;
                w = w * (arg0->unk_31C->unk_44 << 1);
                bonus += w;
                rate = 0.25f;
            }
            if (fabsf(arg0->roll) > 70.0f && D_800BE616 == 0 && arg0->unk_1CA != 0 && arg0->unk_31C->unk_24 == 0) {
                D_800D1580 = 0xFF020146;
                func_1506E8D8();
                arg0->unk_31C->unk_24 = 1;
            }
            if (fabsf(arg0->roll) < 20.0f) {
                arg0->unk_31C->unk_24 = 0;
            }
            x += bonus;
        }
        arg0->pitch += (z - arg0->pitch) * rate;
    } else {
        f32 drop;

        drop = arg0->unk_118 - 30.0f - arg0->unk_18;
        drop += arg0->speed * 6.0f;
        if (drop > 250.0f) {
            drop = 2.5f;
        } else {
            drop *= 0.01f;
        }
        if (fabsf(arg0->pitch) < 35.0f && drop > 0.0f) {
            x += arg0->unk_54 * drop;
        }
        func_1505A250(0.0f, 0.0f, 0.3f, &arg0->tiltX, &arg0->tiltZ);
    }
    arg0->roll += (x - arg0->roll) * rate;
}
/* Call context: func_150484A0: unique active project prototype */
f32 func_150484A0(f32, f32);
f32 func_150AD780(f32);                             /* extern */
f32 func_150AD78C(f32);                             /* extern */
extern f32 D_80099330;
extern f32 D_80099334;
extern f32 D_80099338;

f32 func_1505210C(void *arg0, f32 arg1, f32 arg2, f32 *arg3, f32 arg4) {
    f32 sp34;
    f32 sp2C;
    f32 temp_fa0;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv1;
    f32 rotated_x;

    arg2 = -arg2;
    temp_fa0 = *(f32 *)((u8 *)arg0 + 0x40) * D_80099330;
    sp2C = temp_fa0;
    sp34 = func_150AD780(temp_fa0);
    temp_fv0 = func_150AD78C(temp_fa0);
    rotated_x = (arg1 * sp34) + (arg2 * temp_fv0);
    arg2 = (-arg1 * temp_fv0) + (arg2 * sp34);
    arg1 = func_150484A0(rotated_x, 1.0f) * D_80099334;
    temp_fv1 = func_150484A0(arg2, 1.0f) * D_80099338;
    arg2 = temp_fv1;
    if (arg1 >= 180.0f) {
        arg1 -= 360.0f;
    }
    if (temp_fv1 >= 180.0f) {
        arg2 = temp_fv1 - 360.0f;
    }
    temp_fv0_2 = -arg4;
    if (arg4 < arg1) {
        arg1 = arg4;
    }
    if (arg1 < temp_fv0_2) {
        arg1 = temp_fv0_2;
    }
    if (arg4 < arg2) {
        arg2 = arg4;
    }
    if (arg2 < temp_fv0_2) {
        arg2 = temp_fv0_2;
    }
    *arg3 = arg2;
    return arg1;
}
