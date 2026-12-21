#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_79F10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_beta_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1504CB98
 * - func_150511E8
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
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
    s16 unk_3E;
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

typedef struct Game79F10Pad {
    s16 unk_0;
    s8 unk_2;
    s8 unk_3;
} Game79F10Pad;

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
extern Game79F10Pad D_800D0000;
extern Game79F10Spawn D_800D3098[];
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
s32 func_1505A630(f32, f32, s32);
void func_1505A770(void *);
void func_1505B5F8(u8 *, f32);
s32 func_1505D024(void *, s32, u16, s32);
void func_1505D6F0(u8 *, s32);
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
void func_15044380(f32, f32, f32, void *, s32, s32);
f32 func_1504B0FC(void *, f32);
void func_1504BC38(void *);
void func_1504BE2C(f32, void *, u16 *, f32 *, s8 *);
void func_15052260(void *);
void func_15055E50(void *, u8);
void func_15056B08(void *, f32 *);
s32 func_150599C8(void *, u8, u16);
void func_1505A184(u16, f32, s32, f32 *, f32 *, f32 *);
void func_1505A9AC(void *, f32);
void func_1505C7D8(void *, u8);
void func_1505F298(void *, u16 *);
void func_15060A30(s32, void *);
void func_15063168(void *);
s32 func_1506E46C(void *, s32 *, s32);
void func_1507CD64(void *, s32);
void func_1507FEA0(void *);
void func_150D5A6C(void *, u8, s32);
void func_15121490(void *, u16 *);
void func_151279A0(void *, u16 *);
extern s32 D_80082FA0;
extern f32 D_80099204;
extern f32 D_80099208;
extern f32 D_8009920C;
extern f32 D_80099210;
extern f32 D_80099214;
extern f32 D_80099218;
extern f32 D_8009921C;
extern f32 D_80099220;
extern f32 D_80099224;
extern f32 D_80099228;
extern f32 D_8009922C;
extern f32 D_80099230;
extern f32 D_80099234;
extern f32 D_80099238;
extern f32 D_8009923C;
extern f32 D_80099240;
extern f32 D_80099244;
extern f32 D_80099248;
extern f32 D_8009924C;
extern f32 D_80099250;
extern f32 D_80099254;
extern f32 D_80099258;
extern f32 D_8009925C;
extern f32 D_80099260;
extern f32 D_80099264;
extern f32 D_80099268;
extern f32 D_8009926C;
extern f32 D_80099270;
extern f32 D_80099274;
extern f32 D_80099278;
extern f32 D_8009927C;
extern f32 D_80099280;
extern f32 D_80099284;
extern f32 D_80099288;
extern f32 D_8009928C;
extern f32 D_80099290;
extern f32 D_80099294;
extern f32 D_80099298;
extern f32 D_8009929C;
extern f32 D_800992A0;
extern f32 D_800992A4;
extern f32 D_800992A8;
extern f32 D_800992AC;
extern f32 D_800992B0;
extern f32 D_800992B4;
extern f32 D_800992B8;
extern f32 D_800992BC;
extern f32 D_800992C0;
extern f32 D_800992C4;
extern f32 D_800992C8;
extern f32 D_800992CC;
extern f32 D_800992D0;
extern f32 D_800992D4;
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

/*
 * TODO (func_1504CB98, p3 session 2026-12-17): compiles under the unit's -Olimit 2000 directive; frame 0x1C0 = ROM.
 * - typed: Game79F10Actor / Game79F10ActorState (extended in place), Game79F10Input (D_800CC284, sp180 copy),
 *   Game79F10Link (arg0->unk_318), Game79F10Motion (state->unk_9C), Game79F10Spawn (0x34-byte D_800D3098
 *   records), Game79F10Pad (D_800D0000), other actors as D_800CC2D0[...]; no M2C_ macros left.
 * - done (FF4): single-use temporaries inlined, non-overlapping same-type temporaries coalesced (frame 0x4B8 -> 0x1A8),
 *   six of the eight m2c gotos restructured, byte-offset pointer arithmetic on arg0 replaced by field addresses.
 * - done (GG4): temporaries placed in the ROM stack gaps between the sp-named homes, two more merged (frame matches),
 *   block_606 restructured.
 * - done (HH4): callee prototypes follow their matched definitions (func_1504B0FC(actor, f32),
 *   func_1507CD64(actor, s32), func_150D5A6C(owner, u8, s32)); m2c had read live registers as extra arguments.
 * - done: var_a1_2 split back out of the coalesced temp_v0_2 (it is assigned only on some paths, so merging it made
 *   temp_v0_2 live from the entry and callee-saved); arg0 now gets s0 as in the ROM.
 * - left: the block_589 goto; renaming the remaining m2c temporaries; float literals still read as externs
 *   D_8009xxxx where m2c named them.
 */
#if 0 /* CONKER_DEFERRED_CANDIDATE func_1504CB98 CURRENT (76261) */
void func_1504CB98(Game79F10Actor *arg0) {
    u16 sp1BE;
    u16 sp1BC;
    u8 sp1BA;
    u8 sp1B9;
    f32 sp1B4;
    f32 temp_fv0_16;
    f32 temp_fv0_2;
    f32 sp1A8;
    f32 temp_fv1_2;
    f32 temp_fv1_5;
    f32 var_fa0;
    s32 sp198;
    s8 sp197;
    f32 sp190;
    f32 sp18C;
    s32 sp188;
    Game79F10Input sp180;
    s32 sp17C;
    f32 sp178;
    s32 sp174;
    f32 var_fa1;
    f32 var_fv0;
    f32 var_fv0_4;
    f32 var_fv1_3;
    Game79F10Spawn *temp_a0_5;
    s32 *var_a2;
    u32 sp158;
    s32 temp_a0_7;
    s32 temp_t0_2;
    s32 temp_t1;
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v0_11;
    s32 temp_v0_2;
    s32 var_a1_2;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v1;
    s32 var_a2_2;
    s32 var_t1;
    Game79F10Actor *sp124;
    u32 var_v1;
    void *temp_a1_2;
    f32 sp118;
    f32 sp114;
    f32 sp110;
    f32 sp10C;
    f32 sp108;
    f32 sp104;
    s32 sp100;
    f32 spFC;
    void *temp_a3;
    s16 spF6;
    Game79F10ActorState *temp_t0;
    Game79F10ActorState *temp_t0_3;
    Game79F10ActorState *temp_t5_2;
    Game79F10Link *temp_v0_15;
    Game79F10Actor *temp_v0_22;
    Game79F10Actor *temp_v0_35;
    f32 spD8;
    f32 spD4;
    f32 spD0;
    f32 spCC;
    u8 spCB;
    f32 spC4;
    f32 spC0;
    f32 spBC;
    f32 spB8;
    Game79F10ActorState *var_t0;
    Game79F10ActorState *var_t0_10;
    Game79F10ActorState *var_t0_16;
    Game79F10ActorState *var_t0_17;
    Game79F10ActorState *var_t0_4;
    Game79F10ActorState *var_t0_5;
    s16 sp92;
    f32 sp88;
    f32 sp84;
    s32 sp80;
    void *sp60;
    s32 sp58;
    s16 var_v0_2;
    u8 temp_t9_2;
    s8 var_a1_3;
    s8 var_v1_3;
    u16 temp_t5_3;
    u16 temp_t8;
    u8 var_a2_3;
    u8 var_a2_4;
    u8 var_v0;
    u8 var_v0_3;

    sp1B4 = 0.0f;
    sp198 = 0;
    sp197 = 0;
    D_800CC28C = (s32) D_800BE710[D_800C3E78];
    D_800CC290 = (s32) D_800CC284->buttons;
    D_800CC2B1 = 0;
    D_800CC2B2 = 0;
    D_800CC2B4 = 4.0f;
    sp17C = 0;
    sp1BE = arg0->unk_76;
    sp180 = *D_800CC284;
    D_800CC2BC = 1;
    arg0->unk_31C->unk_1B3 = 0U;
    temp_t0 = arg0->unk_31C;
    if (temp_t0->unk_84 != 0) {
        if (arg0->unk_104 == 0) {
            func_15056B08(arg0, (u8 *) D_800BE710);
        }
        sp180 = *D_800CC284;
        D_800CC284->stickX = (s8) (arg0->unk_31C)->unk_85;
        D_800CC284->stickY = (s8) (arg0->unk_31C)->unk_86;
        D_800CC284->buttons = (arg0->unk_31C)->unk_8A;
        D_800CC288 = (s32) (arg0->unk_31C)->unk_8C;
        sp188 = (s32) (arg0->unk_31C)->unk_8A;
        if (arg0->unk_318 == NULL) {
            func_151279A0(arg0, D_800CC284);
            func_15121490(arg0, D_800CC284);
        }
        func_1504C854(arg0);
    } else {
        temp_t0->unk_8A = (u16) D_800CC284->buttons;
        D_800CC288 = (s32) D_800BE710[D_800C3E78];
        sp188 = (s32) (arg0->unk_31C)->unk_8A;
    }
    if ((D_80082FA0 >= (s32) D_800C3E78) && (D_800DDE3C[D_800C3E78] != 0) && (D_800DDDC8[D_800C3E78] > 0.75f) && (D_800E0B94 != 2)) {
        D_800CC284->stickX = 0;
        D_800CC284->stickY = 0;
        D_800CC284->buttons = 0;
        D_800CC288 = 0;
        sp17C = 1;
        D_800CC2BC |= 2;
    }
    if ((arg0->unk_104 != 0) && (arg0->unk_1CA != 0) && (((temp_t5_2 = arg0->unk_31C, temp_v0 = temp_t5_2->unk_26, ((temp_v0 & 1) != 0)) && (D_800CC288 & 0x8000)) || ((temp_v0 & 2) && (func_1505A5CC(D_800CC284) > 15.0f)))) {
        arg0->unk_10C = 0;
        arg0->unk_105 = 3;
        func_150585F0((u8 *) arg0, 0.05f);
    }
    var_t0 = arg0->unk_31C;
    if (D_800BE616 != 0) {
        temp_v0_2 = D_800BE9A0;
        temp_v1 = var_t0->unk_1B1;
        if ((s32) temp_v0_2 < (s32) temp_v1) {
            var_t0->unk_1B1 = (u8) (temp_v1 - temp_v0_2);
            if (arg0->unk_A4 != 4) {
                func_1502EA0C((u8 *) arg0, 0xFF, 0xFF, 0xFF, 0xBF, 4);
            }
            var_t0 = arg0->unk_31C;
        } else if (arg0->unk_A4 == 4) {
            var_t0->unk_1B1 = 0U;
            func_1502EA50((u8 *) arg0);
            var_t0 = arg0->unk_31C;
        }
        if (((D_800BE9F0 == 0x2D) || (D_800BE9F0 == 0x30) || (D_800BE9F0 == 0x34) || (D_800BE9F0 == 0x1A) || (D_800BE9F0 == 0x3F)) && (D_800CC288 & 4) && !(D_800CC288 & 0xC000) && ((s32) arg0->height == 0) && (arg0->unk_20 < 0.0f) && (arg0->state == 0) && (arg0->unk_13C == 0) && (var_t0->unk_19B == 0) && (var_t0->unk_78 == 0) && ((var_t0->unk_75 & ~0x80) != 3) && (var_t0->unk_19A != 0)) {
            if ((arg0->kind == 0x3B) || (D_800BE9F0 == 0x1A) || (D_800BE9F0 == 0x3F)) {
                var_t0->unk_19B = 5U;
            } else {
                var_t0->unk_19B = 1U;
            }
            var_t0 = arg0->unk_31C;
        }
    }
    var_t0->unk_38 = (s32) D_800CC284->buttons;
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
        D_800D0000.unk_2 = 0;
        D_800D0000.unk_3 = 0;
        D_800D0000.unk_0 = 0;
        D_800CC288 = 0;
        sp17C = 1;
        D_800CC2BC |= 8;
    }
    var_a2 = &D_800CC2BC;
    if (arg0->unk_1CA == 0) {
        arg0->state = 0x14U;
        if (arg0->unk_104 == 0) {
            if ((arg0->unk_31C)->unk_120 == 0) {
                temp_v0_2 = arg0->unk_184 & 0x1F;
                if (temp_v0_2 == 0xE) {
                    func_1507CD64(arg0, 0xD);
                } else if (temp_v0_2 == 0x13) {
                    func_1507CD64(arg0, 0xD);
                } else {
                    func_1507CD64(arg0, 0);
                }
                var_a2 = &D_800CC2BC;
            }
        }
    }
    var_t0 = arg0->unk_31C;
    temp_v0_2 = var_t0->unk_78;
    if (temp_v0_2 != 0x1B) {
        if (((var_t0->unk_198 == 0) || (temp_v0_2 == 3)) && (temp_v0_2 != 0x12) && (temp_v0_2 != 2) && (temp_v0_2 != 0x13) && (temp_v0_2 != 0xA) && (temp_v0_2 != 0x34)) {
            sp174 = (s32) temp_v0_2;
            D_800CC2BC |= 0x10;
            sp1BC = func_1505A630((f32) D_800CC284->stickX, (f32) D_800CC284->stickY, 0);
            sp1B4 = func_1505A5CC(D_800CC284);
            temp_t0 = arg0->unk_31C;
            var_v0 = temp_t0->unk_4E;
            if (var_v0 == 2) {
                var_fv0 = (f32) D_800CC284->stickY * D_80099204;
                var_v0_2 = D_800CC284->stickX * D_800CC264;
                if (var_fv0 > 45.0f) {
                    var_fv0 = 45.0f;
                }
                if (var_fv0 < -35.0f) {
                    var_fv0 = -35.0f;
                }
                temp_v0_2 = temp_t0->unk_50;
                if (temp_v0_2 > 0) {
                    temp_t0->unk_50 = (s8) (temp_v0_2 - D_800BE9A0);
                    var_v0_2 = (s16) (var_v0_2 / 3);
                    arg0->unk_8A = 6;
                    var_fv0 -= 60.0f;
                } else if ((arg0->height > 100.0f) || (arg0->unk_83 != 0)) {
                    var_v0_2 = (s16) (var_v0_2 / 2);
                }
                sp1B4 = 135.0f + var_fv0;
                temp_t0 = arg0->unk_31C;
                arg0->unk_239 = 0x29;
                if (temp_t0->unk_84 == 0) {
                    if (arg0->state == 0) {
                        arg0->unk_76 = (u16) (arg0->unk_76 - (var_v0_2 / 9));
                    } else {
                        sp1B4 = 0.0f;
                    }
                    func_15087E54((s32) D_800C3E78, (u8 *) arg0);
                    sp1BC = arg0->unk_76 - D_800CC280;
                    temp_t0 = arg0->unk_31C;
                }
                var_v0 = temp_t0->unk_4E;
            }
            if (var_v0 == 0x81) {
                temp_v0_2 = 0x6000;
                arg0->unk_76 = (u16) (arg0->unk_76 - ((s16) (D_800CC284->stickX * D_800CC264) / 8));
                if (D_800BE9F0 == 6) {
                    sp1B4 = 42.0f;
                    temp_v0_2 = func_1505A630(D_80099208 - arg0->unk_14, arg0->unk_1C - -160.0f, 0) & 0xFFFF;
                    temp_v1 = 0xF000;
                    var_a2_2 = 0x8000;
                } else {
                    temp_v1 = 0xB000;
                    var_a2_2 = 0x2000;
                    sp1B4 = 65.0f;
                }
                temp_t0_2 = (arg0->unk_76 - temp_v0_2) & 0xFFFF;
                if (temp_v1 < temp_t0_2) {
                    arg0->unk_76 = (u16) (temp_v0_2 + temp_v1);
                }
                if (temp_t0_2 < var_a2_2) {
                    arg0->unk_76 = (u16) (temp_v0_2 + var_a2_2);
                }
                sp1BC = arg0->unk_76 - D_800CC280;
                temp_v0_2 = arg0->unk_76;
                arg0->unk_78 = temp_v0_2;
                arg0->unk_7A = temp_v0_2;
                temp_t0 = arg0->unk_31C;
            }
            if (temp_t0->unk_197 != 0) {
                sp1B4 = D_8009920C;
                temp_v0_2 = (s32) ((arg0->unk_31C)->unk_16C * D_80099210);
                arg0->unk_7A = (u16) temp_v0_2;
                sp1BC = temp_v0_2 - D_800CC280;
                var_t0_4 = arg0->unk_31C;
                if (var_t0_4->unk_84 != 0) {
                    var_t0_4 = arg0->unk_31C;
                    arg0->unk_76 = (u16) arg0->unk_7A;
                }
                var_fv0 = var_t0_4->unk_170;
                if (var_fv0 > 180.0f) {
                    var_fv0 -= 360.0f;
                }
                sp197 = (s8) (s32) (var_fv0 * D_80099214);
                if ((D_800BE616 != 0) && ((temp_v0_5 = arg0->kind, (temp_v0_5 == 0x3B)) || (temp_v0_5 == 0x80)) && ((sp174 == 0x18) || (sp174 == 0x41) || (sp174 == 0x23) || (sp174 == 0x24)) && (D_800CC284->buttons & 0x2000) && ((temp_t0_3 = arg0->unk_31C, temp_v0_6 = temp_t0_3->unk_109, (temp_v0_6 == 3)) || (temp_v0_6 == 2))) {
                    var_v1 = 0;
                    if ((s32) temp_t0_3->unk_AF < 0x3C) {
                        var_v1 = 0x30;
                    }
                    sp158 = var_v1;
                    if (func_10010894(arg0, sp174) == 0) {
                        sp158 = var_v1;
                        if (var_v1 >= (u32) (func_150ADA20() & 0x5F)) {
                            if (arg0->kind == 0x80) {
                                if ((sp174 == 0x23) && !(func_150ADA20() & 7)) {
                                    func_15060A30(0x586, arg0);
                                } else {
                                    var_a1_2 = 5;
                                    if (sp174 == 0x23) {
                                        var_a1_2 = 4;
                                    }
                                    func_15060A30(func_1000F568(0x574, var_a1_2), arg0);
                                }
                            } else if ((D_800CC284->buttons & 8) && !(func_150ADA20() & 1)) {
                                func_15060A30(0x532, arg0);
                            } else {
                                var_t0_4 = arg0->unk_31C;
                                if ((var_t0_4->unk_109 == 3) && (var_t0_4->unk_108 == 0xA) && !(func_150ADA20() & 3)) {
                                    func_15060A30(0x533, arg0);
                                } else {
                                    func_15060A30((func_150ADA20() & 3) + 0x534, arg0);
                                }
                            }
                        }
                    }
                    arg0->unk_31C->unk_AF = 0x78U;
                }
                var_t0_5 = arg0->unk_31C;
                temp_v0_2 = var_t0_5->unk_AF;
                if (temp_v0_2 != 0) {
                    if (D_800BE9E4 < (s32) temp_v0_2) {
                        var_t0_5->unk_AF = (u8) (temp_v0_2 - D_800BE9E4);
                    } else {
                        var_t0_5->unk_AF = 0U;
                    }
                    var_t0_5 = arg0->unk_31C;
                }
            } else {
                temp_t0->unk_AF = 0;
                var_t0_5 = arg0->unk_31C;
            }
            temp_v0_2 = var_t0_5->unk_48;
            if (temp_v0_2 > 0) {
                var_t0_5->unk_48 = (s16) (temp_v0_2 - D_800CC264);
                sp1BC = arg0->unk_76 - D_800CC280;
                var_t0_5 = arg0->unk_31C;
            }
            temp_v0_2 = var_t0_5->unk_46;
            if (temp_v0_2 > 0) {
                var_t0_5->unk_46 = (s16) (temp_v0_2 - D_800CC264);
                if (D_800CC288 & 0xC000) {
                    if (arg0->height == 0.0f) {
                        D_800D1580 = -0xFCFE90;
                        arg0->unk_20 = 10.0f;
                        arg0->unk_24 = 5.0f;
                        arg0->speed = (f32) (arg0->speed * D_80099218);
                    }
                    temp_t0 = arg0->unk_31C;
                    temp_t0->unk_46 = (s16) (temp_t0->unk_46 - 0x190);
                }
                if (arg0->state == 0) {
                    if (sp1B4 < 5.0f) {
                        sp1BC = arg0->unk_76 - D_800CC280;
                    }
                    sp1B4 = 28.0f;
                    arg0->unk_31C->unk_3C = 4U;
                    temp_t0 = arg0->unk_31C;
                    var_fv0 = func_150AD78C((f32) ((D_800CC250 * 0xC) & 0xFF) * D_8009921C) * 10240.0f;
                    temp_t0->unk_B = (s8) (temp_t0->unk_B + 0x10);
                    arg0->unk_31C->unk_10 = (s16) (s32) var_fv0;
                }
            }
            temp_v0_2 = arg0->unk_84;
            if ((temp_v0_2 == 0xBF) || (temp_v0_2 == 0xC1)) {
                sp197 = (s8) ((s8) D_800CC284->stickY / 2);
            }
            var_t0 = arg0->unk_31C;
            if (var_t0->unk_78 == 0x38) {
                sp197 -= (s32) var_t0->unk_1A2 >> 8;
                var_t0 = arg0->unk_31C;
            }
        } else {
            sp1BC = 0;
            sp1B4 = 0.0f;
            *var_a2 |= 0x20;
            var_t0 = arg0->unk_31C;
            var_v0_3 = var_t0->unk_78;
            if ((var_v0_3 == 2) || (var_v0_3 == 0x12) || (var_v0_3 == 0x13) || (var_v0_3 == 0x10) || (var_v0_3 == 0xA) || (var_v0_3 == 0x34) || ((D_800CC284->buttons & 0x10) && (var_v0_3 == 0x16)) || (var_v0_3 == 9) || (var_v0_3 == 0x38) || (var_v0_3 == 0x39) || (var_v0_3 == 0x37) || (var_v0_3 == 0x3B) || (var_v0_3 == 0x15) || (var_v0_3 == 0x26) || (var_v0_3 == 0x3A)) {
                if ((var_v0_3 == 0x10) || (var_v0_3 == 0x14) || (var_v0_3 == 0x3F)) {
                    sp197 = (s8) ((s8) D_800CC284->stickY / 2);
                    var_t0 = arg0->unk_31C;
                    var_v0_3 = var_t0->unk_78;
                }
                if ((var_v0_3 == 0xC) || (var_v0_3 == 0x16) || (var_v0_3 == 0x15) || (var_v0_3 == 0x38) || (var_v0_3 == 0x39) || (var_v0_3 == 0x37) || (var_v0_3 == 0x3B) || (var_v0_3 == 0x12) || (var_v0_3 == 9)) {
                    var_fv0 = var_t0->unk_170;
                    if (var_fv0 > 180.0f) {
                        var_fv0 -= 360.0f;
                    }
                    sp197 = (s8) (s32) (var_fv0 * D_80099220);
                    var_t0 = arg0->unk_31C;
                    var_v0_3 = var_t0->unk_78;
                    if (var_v0_3 == 0x38) {
                        sp197 -= (s32) var_t0->unk_1A2 >> 8;
                        var_t0 = arg0->unk_31C;
                        var_v0_3 = var_t0->unk_78;
                    }
                }
                if ((var_v0_3 != 9) && (var_v0_3 != 0x38) && (var_v0_3 != 0x39) && (var_v0_3 != 0x37) && (var_v0_3 != 0x3B) && (var_v0_3 != 0x15) && (var_v0_3 != 0x26) && (var_v0_3 != 0x3A)) {
                    temp_v0_2 = (s32) ((var_t0->unk_16C + 90.0f) * D_80099224);
                    arg0->unk_7A = (u16) temp_v0_2;
                    arg0->unk_76 = (u16) temp_v0_2;
                    var_v0_3 = var_t0->unk_78;
                }
            } else if ((var_v0_3 != 0x14) && (var_v0_3 != 0x3F)) {
                D_800CC2BC |= 0x100;
                D_800CC284->buttons &= 0xDFFF;
                D_800CC288 &= ~0x2000;
                var_t0 = arg0->unk_31C;
                var_v0_3 = var_t0->unk_78;
            }
            if (var_v0_3 != 9) {
                D_800CC2BC |= 0x200;
                D_800CC284->buttons &= 0x7FFF;
                D_800CC288 &= 0xFFFF7FFF;
                var_t0 = arg0->unk_31C;
            }
        }
    }
    if (!(var_t0->unk_4E & 0xF) && (arg0->unk_1CA != 0) && (arg0->unk_104 == 0) && (arg0->height == 0.0f) && ((D_800BE616 != 0) || ((temp_v0_10 = var_t0->unk_78, (temp_v0_10 == 9)) && (var_t0->unk_7D == 0)) || (temp_v0_10 == 0x16) || (temp_v0_10 == 0x3B)) && ((temp_v0_11 = var_t0->unk_11A, (temp_v0_11 == 2)) || (temp_v0_11 == 0))) {
        temp_v0_2 = var_t0->unk_78;
        temp_v1 = 3;
        if ((temp_v0_2 != 0) && ((var_t0->unk_197 == 0) || (temp_v0_2 == 0x16)) && (var_t0->unk_19B == 0)) {
            temp_v1 = 0xF;
        }
        temp_v0_2 = D_800CC284->buttons & temp_v1;
        if (temp_v0_2 != 0) {
            temp_v1 = temp_v0_2;
            if ((var_t0->unk_197 == 0) && (var_t0->unk_198 == 0)) {
                temp_v0_2 = D_800CC284->stickY;
                if (temp_v0_2 >= 6) {
                    temp_v1 |= 8;
                } else if (temp_v0_2 < -5) {
                    temp_v1 |= 4;
                }
            }
            temp_v0_2 = D_8009917C[temp_v1];
            var_t0->unk_52 = 2U;
            if (temp_v0_2 != 0xFFFF) {
                temp_v1 = arg0->unk_AA;
                if ((temp_v1 == 0) || ((s32) temp_v1 >= 0x42)) {
                    arg0->unk_AA = 0x41U;
                }
                if (arg0->speed > 12.0f) {
                    arg0->unk_31C->unk_3C = 4U;
                }
                if (arg0->unk_7A != arg0->unk_76) {
                    arg0->unk_31C->unk_3C = 0U;
                }
                temp_t0 = arg0->unk_31C;
                temp_t5_3 = arg0->unk_7A - ((s32) (D_800CC284->stickX * D_800CC264) >> 4);
                arg0->unk_7A = temp_t5_3;
                temp_t8 = (((temp_t5_3 & 0xFFFF) + temp_v0_2) - temp_t0->unk_12) - D_800CC280;
                sp1BC = temp_t8;
                sp1B4 = 34.0f;
                temp_t0 = arg0->unk_31C;
                if (temp_t0->unk_197 != 0) {
                    arg0->unk_76 = (u16) (temp_t8 + D_800CC280);
                    temp_t0 = arg0->unk_31C;
                }
                temp_t0->unk_1B3 = 1;
            } else {
                arg0->speed = 0.0f;
            }
            var_t0 = arg0->unk_31C;
        } else if (var_t0->unk_52 != 0) {
            arg0->unk_76 = (u16) arg0->unk_7A;
            if (var_t0->unk_197 != 0) {
                arg0->speed = 0.0f;
                var_t0 = arg0->unk_31C;
            }
        }
    }
    if (var_t0->unk_23 > 0) {
        arg0->state = 0U;
        arg0->unk_83 = 0U;
        sp1B4 = 18.0f;
        sp1BC = arg0->unk_76 - D_800CC280;
        D_800CC284->stickX = 0;
        D_800CC284->stickY = 0;
        D_800CC284->buttons = 0;
        D_800CC288 = 0;
        sp17C = 1;
        temp_t0 = arg0->unk_31C;
        temp_t0->unk_23 = (s8) (temp_t0->unk_23 - D_800BE9A0);
        D_800CC2BC |= 0x40;
        var_t0 = arg0->unk_31C;
    }
    if (var_t0->unk_6B != 0) {
        func_15052260(arg0);
        var_t0 = arg0->unk_31C;
    }
    var_fv0 = arg0->unk_118;
    var_fa0 = var_fv0 - arg0->unk_11C;
    if (fabsf(var_fa0) > 30.0f) {
        var_fa0 = 0.0f;
    }
    arg0->unk_11C = var_fv0;
    if (var_t0->unk_84 == 0) {
        var_t0->unk_8A = (u16) D_800CC284->buttons;
        arg0->unk_31C->unk_8C = (u16) D_800CC288;
    }
    if ((arg0->unk_84 == 0) && (arg0->unk_4C == 0.0f)) {
        sp1A8 = var_fa0;
        func_1505E650(arg0, 0x24, 1.0f, 1.0f, 0.0f, 0.0f, 0);
    }
    if (D_800CC284->stickY == 0) {
        arg0->unk_31C->unk_53 = 0;
    }
    if (arg0->unk_137 == 0xFF) {
        arg0->unk_137 = 0U;
    }
    sp1B9 = 0xC;
    temp_t0 = arg0->unk_31C;
    if ((temp_t0->unk_8 > 0) || (var_a2_3 = temp_t0->unk_78, (var_a2_3 == 3))) {
        sp1A8 = var_fa0;
        func_1504BE2C(var_fa0, arg0, &sp1BC, &sp1B4, &sp197);
        temp_t0 = arg0->unk_31C;
        var_fa0 = sp1A8;
        var_a2_3 = temp_t0->unk_78;
    }
    sp1A8 = var_fa0;
    func_1504C9E4(arg0, sp197, var_a2_3);
    if (arg0->unk_104 == 0) {
        temp_t0 = arg0->unk_31C;
        if (temp_t0->unk_84 != 0) {
            sp1BC = arg0->unk_78;
            sp1B4 = arg0->unk_44;
            temp_t0 = arg0->unk_31C;
        }
        if (sp1B4 > 0.0f) {
            temp_t0->unk_4C = (u16) (sp1BC + D_800CC280);
            var_t0_4 = arg0->unk_31C;
            if (var_t0_4->unk_32 & 2) {
                temp_v0_2 = var_t0_4->unk_34;
                temp_t5_3 = var_t0_4->unk_4C;
                temp_t8 = temp_v0_2;
                temp_v1 = temp_v0_2 - temp_t5_3;
                if (!((temp_v1 + 0x2000) & 0xC000)) {
                    var_t0_4->unk_4C = temp_v0_2;
                    var_t0_4 = arg0->unk_31C;
                    temp_t8 = var_t0_4->unk_34;
                    temp_t5_3 = var_t0_4->unk_4C;
                    temp_v1 = temp_t8 - temp_t5_3;
                }
                if (!((temp_v1 + 0xA000) & 0xC000)) {
                    var_t0_4->unk_4C = (s16) (temp_t8 + 0x8000);
                    temp_t5_3 = (arg0->unk_31C)->unk_4C;
                }
                sp1BC = temp_t5_3 - D_800CC280;
            }
        } else {
            temp_t0->unk_4C = (u16) arg0->unk_7A;
        }
        if (arg0->unk_AD != 0) {
            var_fv0 = func_1504B0FC(arg0, var_fa0);
            sp1BC = (arg0->unk_31C)->unk_4C;
            temp_t0 = arg0->unk_31C;
            temp_v0_2 = temp_t0->unk_22;
            if (temp_v0_2 >= 0) {
                temp_t0->unk_22 = (s8) (temp_v0_2 - D_800BE9A0);
                temp_t0 = arg0->unk_31C;
                temp_v0_2 = temp_t0->unk_22;
                if ((temp_v0_2 >= 0x5B) && (temp_v0_2 < 0x64)) {
                    temp_t0->unk_22 = 0;
                    temp_t0 = arg0->unk_31C;
                }
            }
            if (temp_t0->unk_21 == 0) {
                sp1B4 = var_fv0;
                sp1BC = arg0->unk_76;
                if (!(D_800CC284->buttons & 0x4000)) {
                    var_t0_4 = arg0->unk_31C;
                    if ((var_t0_4->unk_22 <= 0) && (((arg0->unk_118 - 60.0f) - 30.0f) < arg0->unk_18)) {
                        var_t0_4->unk_21 = 1;
                        arg0->state = 0xCU;
                    }
                }
            } else {
                if ((D_800CC288 & 0x4000) && (D_800BE616 == 0) && (D_800BE9F0 != 0x29)) {
                    temp_v0_15 = arg0->unk_318;
                    if ((temp_v0_15 != NULL) && (temp_v0_15->unk_2C != 0x100) && !(temp_t0->unk_20 & 1)) {
                        temp_t0->unk_21 = 0U;
                        arg0->unk_31C->unk_22 = 0x76;
                        if (((arg0->unk_118 - 60.0f) - 30.0f) < arg0->unk_18) {
                            arg0->pitch = 20.0f;
                        }
                        func_15060A30(0x66F, arg0);
                        temp_t0 = arg0->unk_31C;
                    }
                }
                temp_t0->unk_3C = 4;
                arg0->unk_AA = 0x28U;
            }
        } else {
            sp1BC += D_800CC280;
        }
        D_800CC27E = sp1BC;
        temp_v0_2 = arg0->unk_AA;
        arg0->unk_44 = sp1B4;
        if (temp_v0_2 != 0) {
            var_fv0 = (f32) temp_v0_2;
            if ((s32) temp_v0_2 < 0) {
                var_fv0 += 4294967296.0f;
            }
            sp1B4 *= var_fv0 * D_80099228;
        }
        if ((s32) arg0->unk_13C >= 0x64) {
            sp1B4 *= D_8009922C;
        }
        if ((arg0->state != 0) || ((s32) arg0->unk_81 >= 0x79)) {
            sp1B4 = 0.0f;
        }
        func_1504BC38(arg0);
        var_fv0 = 4.0f;
        var_fa1 = 0.0f;
        if ((arg0->unk_AD != 0) && (var_t0_10 = arg0->unk_31C, (var_t0_10->unk_21 == 0))) {
            if ((arg0->unk_104 == 0) && (arg0->unk_84 != 0x262)) {
                var_fa1 = (f32) ((s8) D_800CC284->stickX / 2);
            }
        } else {
            var_t0_10 = arg0->unk_31C;
            temp_v0_2 = var_t0_10->unk_78;
            if ((temp_v0_2 == 2) || (temp_v0_2 == 0x13) || (temp_v0_2 == 0xA) || (temp_v0_2 == 0x34)) {
                if (var_t0_10->unk_198 != 0) {
                    temp_fv0_2 = -var_t0_10->unk_170;
                    if ((temp_v0_2 == 2) || (temp_v0_2 == 0x13)) {
                        var_fv0_4 = temp_fv0_2 + 30.0f;
                    } else {
                        var_fv0_4 = -temp_fv0_2;
                    }
                    var_fa1 = (f32) (s8) (s32) var_fv0_4;
                } else {
                    var_fa1 = (f32) ((s8) D_800CC284->stickY / 2);
                }
            } else {
                if (arg0->state != 0xFF) {
                    temp_fv0_2 = arg0->height;
                    var_v0_2 = sp1BC - sp1BE;
                    if ((temp_fv0_2 < 20.0f) && (arg0->speed < 1.5f)) {
                        var_fa1 = arg0->unk_44 * D_80099230;
                    } else {
                        var_fa1 = arg0->unk_44 * 1.75f;
                        var_fv0_4 = fabsf((f32) var_v0_2 * 0.00390625f * 5.0f);
                        if (var_fv0_4 > 50.0f) {
                            var_fv0_4 = 50.0f;
                        }
                        if (var_fv0_4 < var_fa1) {
                            var_fa1 = var_fv0_4;
                        }
                        if (temp_fv0_2 > 30.0f) {
                            var_fa1 *= D_80099234;
                        }
                        if (var_v0_2 >= 0) {
                            var_fa1 = 0.0f - var_fa1;
                        }
                    }
                }
                if (((arg0->unk_13C != 0) && (D_800CC2D0[D_800D154C->unk_13C - 100].kind != 0x57)) || (var_t0_10->unk_198 != 0) || (D_800CC284->buttons & 0x2000)) {
                    var_fa1 = 0.0f;
                }
            }
        }
        if (var_t0_10->unk_17 != 0) {
            if (arg0->unk_84 == 0x279) {
                if (arg0->state == 0) {
                    if (D_800CC284->buttons & 0x8000) {
                        arg0->unk_24 = (f32) D_80099238;
                    } else {
                        temp_fv0_2 = arg0->unk_20;
                        if (temp_fv0_2 > 0.0f) {
                            arg0->unk_20 = (f32) (temp_fv0_2 * D_8009923C);
                        }
                        arg0->unk_24 = 2.5f;
                    }
                }
                if (arg0->height > 0.0f) {
                    temp_fv0_2 = arg0->roll;
                    arg0->roll = (f32) (temp_fv0_2 + (((arg0->unk_54 * 4.0f) - temp_fv0_2) * D_80099240));
                    arg0->pitch = (f32) (arg0->speed * 1.5f);
                }
                arg0->unk_AA = 0x3CU;
                arg0->unk_80 = 1;
                arg0->unk_83 = 0xFFU;
                var_t0_10 = arg0->unk_31C;
            }
            var_fv0 = 12.0f;
            var_fa1 *= D_80099244;
        }
        if ((arg0->unk_110 == 2) || (arg0->unk_84 == 0xCD)) {
            var_fa1 = -var_fa1;
        }
        temp_fv0_2 = (var_fa1 - arg0->unk_54) / (var_fv0 / D_800D1550);
        if ((arg0->height < 30.0f) || (var_t0_10->unk_17 != 0)) {
            if (((temp_fv0_2 > 0.0f) && (var_t0_10->unk_40 < 0.0f)) || ((temp_fv1_2 = var_t0_10->unk_40, (temp_fv0_2 < 0.0f)) && (temp_fv1_2 > 0.0f))) {
                temp_fv0_2 = 0.0f;
            } else if (fabsf(temp_fv0_2 - temp_fv1_2) > 2.0f) {
                if (temp_fv1_2 < temp_fv0_2) {
                    temp_fv0_2 = temp_fv1_2 + 2.0f;
                } else {
                    temp_fv0_2 = temp_fv1_2 - 2.0f;
                }
            }
        }
        var_t0_10->unk_40 = temp_fv0_2;
        if ((D_800BEAC0 == 0) && (D_800BEA0C == 0)) {
            arg0->unk_54 = (f32) (arg0->unk_54 + temp_fv0_2);
        }
        if (sp1B4 != 0.0f) {
            temp_v0_2 = arg0->unk_76;
            if (temp_v0_2 != sp1BC) {
                var_fv0 = arg0->speed;
                if (var_fv0 < 5.0f) {
                    var_v1_3 = 0x19;
                } else {
                    temp_t0 = arg0->unk_31C;
                    temp_v1 = (s32) ((64.0f - var_fv0) * 0.25f);
                    var_v1_3 = (s8) temp_v1;
                    if ((s32) temp_t0->unk_31 >= 3) {
                        var_v1_3 = (s8) temp_v1 + 1;
                    } else if ((s32) arg0->unk_81 > 0) {
                        var_v1_3 = (s8) (s32) ((51.0f - var_fv0) / 13.0f);
                        if (arg0->unk_20 < -10.0f) {
                            var_v1_3 = 0;
                        }
                    }
                }
                temp_t9_2 = ((s32) (sp1BC - temp_v0_2) >> 8) & 0xFF;
                var_a1_3 = temp_t9_2;
                if (temp_t9_2 >= 0x80) {
                    var_a1_3 = -temp_t9_2 & 0xFF;
                }
                if (arg0->unk_102 != 0) {
                    var_v1_3 = 5;
                } else if ((var_a1_3 >= 0x51) && (arg0->unk_AD == 0)) {
                    temp_t0 = arg0->unk_31C;
                    if ((temp_t0->unk_46 <= 0) && (temp_t0->unk_8 <= 0)) {
                        if ((temp_t0->unk_4E & 0xF) == 1) {
                            if (var_fv0 > 7.0f) {
                                var_v1_3 = 0;
                                arg0->speed = (f32) (var_fv0 - 3.5f);
                            } else {
                                var_v1_3 = 6;
                            }
                        } else if (var_fv0 < 7.0f) {
                            if (var_fv0 > 3.0f) {
                                var_v1_3 = 0xC;
                                arg0->speed = 0.0f;
                                if ((s32) arg0->unk_83 >= 5) {
                                    temp_v0_2 = (arg0->unk_31C)->unk_11A;
                                    if ((temp_v0_2 != 1) && (temp_v0_2 != 3)) {
                                        arg0->unk_83 = 4U;
                                    }
                                }
                            }
                        } else {
                            sp1B4 = 0.0f;
                            var_v1_3 = 0;
                            if (arg0->unk_AE == 0) {
                                arg0->speed = (f32) (arg0->speed - 2.0f);
                            }
                        }
                    }
                }
                temp_v0_2 = D_800CC264;
                temp_t0 = arg0->unk_31C;
                temp_v1 = arg0->unk_76;
                var_a2_2 = (s32) (var_v1_3 * temp_v0_2) / 100;
                var_v1_3 = (s8) var_a2_2;
                if ((s32) arg0->unk_13C >= 0x64) {
                    var_v1_3 = (s8) ((s32) ((s8) var_a2_2 * 2) / 3);
                } else if (arg0->unk_110 != 0) {
                    var_v1_3 = 2;
                }
                if (arg0->unk_AD != 0) {
                    var_v1_3 = (s8) (var_v1_3 / 4);
                }
                var_a2_2 = temp_t0->unk_3C;
                if (var_a2_2 != 0) {
                    var_v1_3 = (s8) ((s32) (var_a2_2 * temp_v0_2) / 100);
                }
                if (var_a1_3 < var_v1_3) {
                    var_v1_3 = var_a1_3;
                }
                if (temp_t9_2 & 0x80) {
                    arg0->unk_76 = (u16) (temp_v1 - (var_v1_3 << 8));
                } else {
                    arg0->unk_76 = (u16) (temp_v1 + (var_v1_3 << 8));
                }
            }
        }
        arg0->unk_31C->unk_3C = 0U;
        temp_v0_2 = arg0->unk_110;
        if (temp_v0_2 != 0) {
            sp1B9 = 0x10;
            if (temp_v0_2 & 1) {
                sp1BC = (arg0->unk_31C)->unk_3E;
            } else {
                sp1BC = (arg0->unk_31C)->unk_3E ^ 0x8000;
            }
            var_t0 = arg0->unk_31C;
        } else if ((sp1B4 == 0.0f) || (arg0->unk_AD != 0) || (var_t0 = arg0->unk_31C, (var_t0->unk_17 != 0)) || (arg0->height < 50.0f)) {
            sp1BC = arg0->unk_76;
            var_t0 = arg0->unk_31C;
        }
        var_t1 = 0;
        if (var_t0->unk_7D != 0) {
            sp1BC = 0x4000;
            sp1B9 = 0x14;
            var_t0 = arg0->unk_31C;
        } else if ((var_t0->unk_17 != 0) && (arg0->unk_13C == 0)) {
            sp1BA = 0;
            temp_v0_22 = func_15083E90(6U);
            var_t1 = 0;
            if (temp_v0_22 != NULL) {
                sp124 = temp_v0_22;
                sp1BA = 0;
                var_t1 = 0;
                if (func_1505A6F8(temp_v0_22, arg0) < 600.0f) {
                    sp1BA = 0;
                    var_t1 = 0;
                    sp1BC = func_1505A630(sp124->unk_14 - arg0->unk_14, arg0->unk_1C - sp124->unk_1C, 0);
                } else {
                    arg0->unk_31C->unk_3C = 5U;
                }
            }
            var_t0 = arg0->unk_31C;
        }
        if (var_t0->unk_52 == 0) {
            var_t1 = func_150599C8(arg0, sp1B9, sp1BC) & 0xFF;
        }
        if ((var_t1 >= 0x5B) && (arg0->speed > 12.0f) && (arg0->unk_AD == 0) && (arg0->unk_81 == 0)) {
            sp1B4 = 0.0f;
        }
        if (arg0->unk_7A == arg0->unk_76) {
            arg0->unk_80 = 0;
        }
        temp_t0 = arg0->unk_31C;
        var_fv0 = 0.0f;
        temp_v0_2 = temp_t0->unk_4E;
        if ((temp_v0_2 & 0xF) == 1) {
            var_v0 = temp_t0->unk_7D;
            if (temp_t0->unk_4F != 0) {
                var_fv0 = D_80099248;
            } else {
                var_fv0 = D_8009924C;
                if (temp_v0_2 == 0x81) {
                    var_fv0 = D_80099250;
                }
            }
            var_fa1 = D_80099254;
        } else {
            var_fa1 = 2.5f;
            if (arg0->unk_84 == 0x16) {
                var_fa1 = D_80099258;
                if (D_800CC284->buttons & 0x2000) {
                    sp1B4 = 0.0f;
                    temp_t0 = arg0->unk_31C;
                }
                var_v0 = temp_t0->unk_7D;
            } else if (arg0->unk_13C != 0) {
                var_v0 = temp_t0->unk_7D;
                if (arg0->kind == 0x13) {
                    var_fa1 = 0.75f;
                }
                var_fv0 = 0.75f;
            } else if (arg0->unk_110 != 0) {
                sp1B4 = 0.0f;
                temp_t0 = arg0->unk_31C;
                var_fa1 = 2.0f;
                var_v0 = temp_t0->unk_7D;
            } else {
                var_v0 = temp_t0->unk_7D;
                if (temp_t0->unk_46 > 0) {
                    var_fv0 = 4.0f;
                } else {
                    var_fv0 = 1.0f;
                }
            }
            if (temp_t0->unk_8 > 0) {
                var_fv0 = 1.0f;
                var_fa1 = 2.0f;
            }
        }
        if (var_v0 != 0) {
            var_fa1 = 0.0f;
        }
        func_1505A3A8(sp1B4, arg0, var_fv0, var_fa1, (u8) var_t1);
        func_1505F298(arg0, D_800CC284);
    } else {
        if (arg0->unk_AD != 0) {
            func_1504B0FC(arg0, var_fa0);
        }
        if (arg0->unk_104 != 0xFF) {
            func_1506045C(arg0, (s32) D_800CC284->buttons, D_800CC288, arg0->height, 0);
            temp_v0_2 = arg0->unk_84;
            arg0->unk_54 = 0.0f;
            arg0->state = 0U;
            arg0->unk_83 = 0U;
            if (((temp_v0_2 == 0xF1) || (temp_v0_2 == 0xF6)) && (arg0->height == 0.0f)) {
                arg0->unk_20 = 0.0f;
                arg0->unk_24 = 0.0f;
                arg0->flags = (s32) (arg0->flags | 0x01008000);
            }
            if (!(arg0->unk_10B & 1) && (arg0->speed < 2.0f) && ((s32) arg0->unk_104 < 0xD2) && (arg0->height < 10.0f) && (arg0->unk_20 < 0.5f)) {
                arg0->unk_104 = 1U;
                arg0->unk_10C = 1;
                arg0->unk_105 = 3;
            }
            func_150585F0((u8 *) arg0, 0.1f);
            temp_v0_2 = arg0->unk_10B;
            if (temp_v0_2 & 0x40) {
                var_fv0 = arg0->unk_18 - D_800CC278;
                if (var_fv0 < 400.0f) {
                    if (var_fv0 < 10.0f) {
                        var_fv0 = 10.0f;
                    }
                    temp_t5_3 = arg0->unk_76 + ((s32) (D_800CC264 * 0x1400) / 100);
                    arg0->unk_76 = temp_t5_3;
                    arg0->speed = 3.0f;
                    arg0->unk_20 = (f32) ((var_fv0 * D_8009925C) + 6.0f);
                    func_1505A184(temp_t5_3 & 0xFFFF, var_fv0, 0, &sp118, &sp114, &sp110);
                    arg0->unk_31C->unk_28 = (f32) (sp118 + D_800CC270);
                    arg0->unk_31C->unk_2C = (f32) (sp114 + D_800CC274);
                    arg0->unk_31C->unk_30 = 2;
                } else {
                    arg0->unk_10B = (u8) (temp_v0_2 & 0xFFBF);
                    arg0->speed = 30.0f;
                    arg0->unk_20 = 90.0f;
                    arg0->unk_24 = 4.0f;
                }
            }
            if (arg0->unk_10B & 0x80) {
                var_fv0 = arg0->height;
                arg0->unk_228 = 0U;
                arg0->unk_125 = 0x5A;
                if ((var_fv0 == 0.0f) && (arg0->unk_20 < 24.0f)) {
                    arg0->unk_10C = 0;
                    if (arg0->unk_10B & 0x20) {
                        arg0->unk_31C->unk_46 = 0xFA0;
                    }
                }
                if (sp1B4 > 5.0f) {
                    sp1BC += D_800CC280;
                    arg0->unk_80 = 1;
                    func_150599C8(arg0, 6U, sp1BC);
                    func_1505A184(sp1BC, sp1B4, 0, &sp10C, &sp108, &sp104);
                    var_fv0 = arg0->unk_16C;
                    var_fa1 = arg0->unk_170;
                    arg0->unk_16C = (f32) (var_fv0 + ((sp10C - var_fv0) * D_80099260));
                    arg0->unk_76 = (u16) arg0->unk_7A;
                    arg0->unk_170 = (f32) (var_fa1 + ((sp108 - var_fa1) * D_80099260));
                }
            }
        }
    }
    temp_t0 = arg0->unk_31C;
    if ((temp_t0->unk_98 != 0) && (arg0->unk_104 == 0)) {
        var_v1_3 = D_800CC284->stickX;
        temp_t0->unk_31 = 0U;
        arg0->unk_54 = 0.0f;
        arg0->state = 0xFFU;
        temp_v0_15 = arg0->unk_318;
        var_fv0 = arg0->speed * D_80099264;
        arg0->unk_20 = 0.0f;
        arg0->unk_24 = 0.0f;
        arg0->unk_81 = 1U;
        var_fa1 = (f32) D_800CC284->stickY;
        arg0->speed = var_fv0;
        if ((temp_v0_15 != NULL) && (temp_v0_15->unk_2C == 0x100)) {
            var_fa1 = 0.0f;
            var_v1_3 = 0;
        }
        var_fv0 = var_fa1;
        if ((var_fa1 == 0.0f) || (var_fa1 < -40.0f)) {
            var_fv0 = 40.0f;
            temp_v0_2 = 0xA4;
            if (var_fa1 < -40.0f) {
                var_fa1 *= 2.0f;
            }
        } else {
            temp_v0_2 = 0x16A;
            if (var_fa1 > 0.0f) {
                temp_v0_2 = 0x98;
            } else {
                var_fv0 = -var_fa1;
            }
        }
        var_t0_4 = arg0->unk_31C;
        var_t0_4->unk_A0 = (f32) (var_t0_4->unk_A0 + (var_fa1 * (D_80099268 / (var_t0_4->unk_9C)->unk_2C) * D_800D1550));
        var_t0_4 = arg0->unk_31C;
        var_fa1 = var_t0_4->unk_A0;
        if (var_fa1 > 1.0f) {
            var_t0_4->unk_A0 = 1.0f;
            var_t0_4 = arg0->unk_31C;
        } else if (var_fa1 < 0.0f) {
            sp100 = temp_v0_2;
            spF6 = (s16) var_v1_3;
            spFC = var_fv0;
            func_151AE264(arg0);
            var_t0_4 = arg0->unk_31C;
            arg0->unk_24 = 5.0f;
        }
        arg0->unk_1CC = (f32) arg0->unk_18;
        var_t0_4->unk_54 = 8;
        temp_t5_3 = arg0->unk_76 + ((s32) (var_v1_3 * D_800CC264) / 5);
        arg0->unk_78 = temp_t5_3;
        arg0->unk_7A = temp_t5_3;
        arg0->unk_76 = temp_t5_3;
        func_1505E650(arg0, temp_v0_2 & 0xFFFF, var_fv0 * D_8009926C, 6.0f, 0.0f, 0.0f, 0);
        temp_t0 = arg0->unk_31C;
    }
    temp_v0_2 = temp_t0->unk_95;
    if ((temp_v0_2 != 0) && (arg0->unk_104 == 0)) {
        temp_v0_15 = arg0->unk_318;
        if ((temp_v0_15 != NULL) && (temp_v0_15->unk_2C != 0x100)) {
            temp_a0_5 = &D_800D3098[(temp_v0_2 & ~0x80) - 1];
            var_fv0 = (f32) D_800CC284->stickY;
            if ((arg0->unk_AD != 0) && (arg0->unk_18 < arg0->unk_118)) {
                temp_t0->unk_96 = 8;
                temp_t0 = arg0->unk_31C;
            }
            temp_v0_2 = temp_t0->unk_96;
            if (temp_v0_2 != 0) {
                temp_t0->unk_96 = (u8) (temp_v0_2 - 1);
                var_fv0 = 60.0f;
                temp_t0 = arg0->unk_31C;
            }
            temp_t0->unk_28 = (f32) temp_a0_5->unk_0;
            arg0->unk_31C->unk_2C = (f32) temp_a0_5->unk_4;
            arg0->unk_31C->unk_30 = 0xA;
            arg0->unk_31C->unk_31 = 0U;
            arg0->speed = 0.0f;
            arg0->unk_54 = 0.0f;
            arg0->state = 0xFFU;
            arg0->unk_24 = 0.0f;
            arg0->unk_81 = 1U;
            arg0->unk_80 = 1;
            var_t0_4 = arg0->unk_31C;
            arg0->unk_76 = (u16) ((s32) (temp_a0_5->unk_10 * D_80099270) - 0x4000);
            arg0->unk_20 = (f32) (var_fv0 * D_80099274);
            if (var_t0_4->unk_97 != 0) {
                arg0->unk_20 = 0.0f;
                var_t0_4 = arg0->unk_31C;
            }
            arg0->unk_1CC = (f32) arg0->unk_18;
            var_t0_4->unk_54 = 8;
            temp_t0 = arg0->unk_31C;
        }
    }
    if (temp_t0->unk_6B == 0) {
        func_15059C84(arg0);
        temp_t0 = arg0->unk_31C;
        temp_v0_2 = temp_t0->unk_30;
        if (temp_v0_2 > 0) {
            temp_t0->unk_30 = (s8) (temp_v0_2 - D_800BE9A0);
            temp_t0 = arg0->unk_31C;
            var_fv0 = arg0->unk_14;
            var_fa1 = arg0->unk_1C;
            arg0->unk_14 = (f32) (var_fv0 + ((temp_t0->unk_28 - var_fv0) * D_80099278));
            arg0->unk_1C = (f32) (var_fa1 + ((temp_t0->unk_2C - var_fa1) * D_8009927C));
        }
        func_1502178C(arg0, 0, -1);
        func_1505A770(arg0);
        func_1505D6F0((u8 *) arg0, (s32) D_800C3E78);
        temp_v0_2 = D_800CC26C;
        if (temp_v0_2 != 0) {
            if (((arg0->unk_31C)->unk_8 <= 0) && (arg0->unk_13C == 0)) {
                temp_v0_22 = &D_800CC2D0[temp_v0_2];
                temp_v0_2 = func_1505A630(temp_v0_22->unk_14 - arg0->unk_14, arg0->unk_1C - temp_v0_22->unk_1C, 0);
                if ((arg0->height == 0.0f) && (sp1B4 > 15.0f) && (((D_800CC27E - temp_v0_2) - 0x4000) & 0x8000)) {
                    var_fv0 = D_80099280;
                    var_v0 = 1;
                    temp_v0_22 = &D_800CC2D0[D_800CC26C];
                    if (temp_v0_22->kind == 0x61) {
                        if (arg0->unk_84 == 0x7A) {
                            temp_v0_2 = temp_v0_22->unk_7A;
                            temp_v1 = ((arg0->unk_76 - temp_v0_2) + 0x2000) & 0xC000;
                            temp_t5_3 = temp_v0_2 + temp_v1;
                            if (temp_v1 & 0x4000) {
                                temp_v0_22->unk_218 = 0;
                                temp_v0_22->unk_232 = 2;
                                temp_v0_22->unk_76 = temp_t5_3;
                                temp_t0 = arg0->unk_31C;
                                arg0->unk_76 = temp_t5_3;
                                temp_t0->unk_3C = 1;
                                arg0->unk_54 = (f32) (arg0->unk_54 * D_80099284);
                            }
                        }
                    } else {
                        var_fa1 = D_80099288;
                        temp_fv0_2 = 0.5f;
                        var_fv0_4 = fabsf(arg0->unk_18 - temp_v0_22->unk_18);
                        spD8 = var_fv0_4;
                        if (var_fv0_4 > 30.0f) {
                            spD8 = 30.0f;
                        }
                        spD8 = (2.0f * (f32) temp_v0_22->unk_E4) - spD8;
                        arg0->unk_54 = (f32) (arg0->unk_54 * D_8009928C);
                        arg0->speed = (f32) D_800CC2D0[D_800CC26C].unk_44;
                        temp_v0_22 = &D_800CC2D0[D_800CC26C];
                        var_fv0_4 = temp_v0_22->unk_44;
                        temp_fv1_5 = temp_v0_22->speed;
                        if (var_fv0_4 < temp_fv1_5) {
                            spD4 = temp_fv1_5;
                        } else {
                            spD4 = var_fv0_4;
                        }
                        arg0->unk_31C->unk_3C = (u8) (u32) ((32.0f - spD4) * 0.125f);
                        temp_v0_22 = &D_800CC2D0[D_800CC26C];
                        if (temp_v0_22->kind == 0x34) {
                            if (temp_v0_22->unk_251 != 1) {
                                var_v0 = 0;
                            }
                            sp198 = 0x23;
                            arg0->unk_31C->unk_3C = 2U;
                            var_fv0 = D_80099290;
                            if (arg0->speed > 5.0f) {
                                var_fv0 = D_80099294;
                            }
                            temp_v0_22 = &D_800CC2D0[D_800CC26C];
                        } else {
                            sp198 = 0x18;
                        }
                        if ((sp198 != arg0->unk_84) && (temp_v0_22->kind != 0x17)) {
                            D_800D1580 = -0xF7FED5;
                            spCB = var_v0;
                            spCC = var_fv0;
                            spC4 = var_fa1;
                            spC0 = 0.5f;
                            func_1506E8D8();
                            temp_v0_22 = &D_800CC2D0[D_800CC26C];
                            temp_fv0_2 = 0.5f;
                        }
                        temp_v0_2 = temp_v0_22->unk_224;
                        if (temp_v0_2 != 0) {
                            var_fa1 = (f32) temp_v0_2 * D_80099298;
                        }
                        if (var_v0 != 0) {
                            spC0 = 0.5f;
                            spC4 = var_fa1;
                            spCC = var_fv0;
                            func_1505A184(arg0->unk_76, spD8, 0, &spD8, &spD4, &spD0);
                            var_fv0 = arg0->unk_14;
                            var_fa1 = spC4;
                            temp_fv0_2 = spC0;
                            var_fv0_4 = arg0->unk_1C;
                            temp_v0_35 = &D_800CC2D0[D_800CC26C];
                            arg0->unk_14 = (f32) (var_fv0 + ((((temp_v0_35->unk_14 - spD8) + temp_v0_35->unk_BC) - var_fv0) * spCC));
                            temp_v0_35 = &D_800CC2D0[D_800CC26C];
                            arg0->unk_1C = (f32) (var_fv0_4 + ((((temp_v0_35->unk_1C - spD4) + temp_v0_35->unk_148) - var_fv0_4) * spCC));
                            temp_v0_22 = &D_800CC2D0[D_800CC26C];
                            temp_v0_22->unk_76 = (u16) arg0->unk_76;
                        }
                        temp_v0_22->unk_87 = 1;
                        var_v0 = temp_v0_22->kind;
                        spD8 = arg0->unk_44 * var_fa1;
                        if (var_v0 == 0x25) {
                            temp_fv0_2 = 1.0f;
                            spD8 = arg0->unk_44 * D_8009929C;
                            temp_t0 = arg0->unk_31C;
                            arg0->speed = (f32) (arg0->speed + 2.0f);
                            temp_t0->unk_3C = (s8) (temp_t0->unk_3C + 3);
                            temp_v0_22 = &D_800CC2D0[D_800CC26C];
                            var_v0 = temp_v0_22->kind;
                        }
                        if (var_v0 != 0x34) {
                            var_fv0 = temp_v0_22->speed;
                            if (var_fv0 < spD8) {
                                temp_v0_22->speed = (f32) (var_fv0 + (temp_fv0_2 * D_800BE9A4));
                            }
                        } else {
                            arg0->speed = (f32) temp_v0_22->speed;
                        }
                    }
                }
            }
        }
    }
    if ((D_800BE616 != 0) && (D_800CC268 != 0)) {
        if ((arg0->unk_31C)->unk_1AC != 0) {
            func_15063168(arg0);
        }
    }
    arg0->unk_40 = (f32) ((f32) (arg0->unk_7A + 0x4000) * 0.005493164f);
    func_1502178C(arg0, 0, -1);
    sp190 = arg0->unk_14;
    sp18C = arg0->unk_1C;
    if (!(arg0->flags & 0x8000)) {
        func_15055E50(arg0, arg0->unk_1E4);
        if (arg0->unk_F4 & 0x100000) {
            sp178 = D_800992A0;
        } else {
            sp178 = arg0->unk_30;
        }
        if ((D_800992A4 != arg0->unk_118) || (temp_a3 = arg0->position, ((arg0->flags & 2) == 0)) || (sp60 = temp_a3, (func_150A3FC4(arg0->unk_14, arg0->unk_1C, arg0->surface, temp_a3, &spBC) == 0))) {
            var_fv0 = arg0->unk_18;
            temp_a1_2 = arg0->position;
            sp60 = temp_a1_2;
            func_1510E8BC((s32) &arg0->surface, (s32) temp_a1_2, (s32) &spBC, (s32) &arg0->unk_118, (s32) &arg0->unk_184, (s32) &arg0->unk_1A2, arg0->unk_14, var_fv0, arg0->unk_1C, sp178, 0U, (s32) arg0, D_800992A8, var_fv0, arg0->flags & 0x04000000);
            var_fv0 = (f32) arg0->unk_120;
            if (arg0->unk_118 < var_fv0) {
                arg0->unk_118 = var_fv0;
            }
        }
        var_fv0 = arg0->unk_18;
        if (var_fv0 < spBC) {
            spB8 = 30.0f;
        } else {
            spB8 = 15.0f;
        }
        temp_v0_2 = arg0->flags;
        if ((temp_v0_2 & 4) && (var_t0_16 = arg0->unk_31C, (var_t0_16->unk_54 <= 0)) && (var_t0_16->unk_6B == 0) && (arg0->unk_137 == 0) && (arg0->unk_65 == 0) && ((var_t0_16->unk_84 == 0) || (arg0->unk_2C != arg0->unk_14) || (arg0->unk_30 != var_fv0) || (arg0->unk_34 != arg0->unk_1C))) {
            if (temp_v0_2 & 0x08000000) {
                D_800CBDD3 = 1;
                var_t0_16 = arg0->unk_31C;
            }
            if (var_t0_16->unk_4E == 2) {
                D_800CBDD4 = 1;
            }
            func_15044380(arg0->unk_2C, arg0->unk_30, arg0->unk_34, arg0, 1, 1);
            D_800CBDD4 = 0;
            D_800CBDD3 = 0;
        } else {
            D_800CBDF8 = -32768.0f;
            D_800CBDF4 = -32768.0f;
        }
        if ((sp190 != arg0->unk_14) || (sp18C != arg0->unk_1C)) {
            var_fv1_3 = D_800992AC;
            arg0->unk_F4 = (s32) (arg0->unk_F4 | 0x10000);
            if ((var_fv1_3 == arg0->unk_118) && (spBC == var_fv1_3) && (arg0->flags & 2)) {
                if (func_150A3FC4(arg0->unk_14, arg0->unk_1C, arg0->surface, sp60, &spBC) == 0) {
                    var_fv1_3 = D_800992B0;
                    goto block_589;
                }
            } else {
block_589:
                var_fv0 = arg0->unk_18;
                func_1510E8BC((s32) &arg0->surface, (s32) sp60, (s32) &spBC, (s32) &arg0->unk_118, (s32) &arg0->unk_184, (s32) &arg0->unk_1A2, arg0->unk_14, var_fv0, arg0->unk_1C, sp178, 0U, (s32) arg0, var_fv1_3, var_fv0, arg0->flags & 0x04000000);
                var_fv0 = (f32) arg0->unk_120;
                if (arg0->unk_118 < var_fv0) {
                    arg0->unk_118 = var_fv0;
                }
            }
            temp_v0_2 = func_1505A630(arg0->unk_14 - sp190, sp18C - arg0->unk_1C, 0);
            var_t0_17 = arg0->unk_31C;
            var_a2_4 = var_t0_17->unk_4E;
            temp_v1 = arg0->unk_76 - temp_v0_2;
            temp_a0_7 = temp_v1 & 0xFFFF;
            temp_t1 = temp_v0_2;
            if (var_a2_4 == 2) {
                if ((temp_a0_7 >= 0x1E01) && (temp_a0_7 < 0xE200)) {
                    temp_v0_2 = (temp_v1 - 0x8000) & 0xFFFF;
                    if (temp_v0_2 & 0x8000) {
                        temp_v1 = ((temp_v0_2 >> 2) + 0x9800) & 0xFFFF;
                    } else {
                        temp_v1 = ((temp_v0_2 >> 2) + 0x2800) & 0xFFFF;
                    }
                    arg0->unk_76 = (u16) (temp_t1 - temp_v1);
                    if (var_t0_17->unk_44 <= 0) {
                        temp_v0_2 = arg0->unk_1CA;
                        if ((temp_v0_2 == 1) || ((temp_a0_7 >= 0x5E01) && (temp_a0_7 < 0xA200))) {
                            arg0->unk_1CA = 0U;
                            sp58 = temp_a0_7;
                            func_150D5A6C(arg0, 0xFF, 1);
                            func_1507CD64(arg0, 8);
                            var_t0_17 = arg0->unk_31C;
                        } else if (temp_v0_2 != 0) {
                            if (D_800BE616 == 0) {
                                D_800D1580 = -0xFDFE2A;
                                sp58 = temp_a0_7;
                                func_1506E9D8();
                            }
                            arg0->unk_1CA = (u8) (arg0->unk_1CA - 1);
                            var_t0_17 = arg0->unk_31C;
                        }
                        var_t0_17->unk_44 = 0x14;
                    }
                }
                var_fv0 = arg0->speed;
                if (var_fv0 > 30.0f) {
                    arg0->state = 0xCU;
                    arg0->speed = (f32) (var_fv0 * D_800992B4);
                }
                if ((arg0->unk_1CA != 0) && (func_100107F8(arg0) == 0)) {
                    D_800D1580 = -0xF7FCF6;
                    func_1506E5FC();
                }
            } else {
                temp_v0_2 = arg0->unk_AD;
                if (temp_v0_2 == 0) {
                    if (arg0->height > 60.0f) {
                        if ((temp_a0_7 >= 0x5E01) && (temp_a0_7 < 0xA200) && (temp_v0_2 != 0x64) && (arg0->speed > 14.0f)) {
                            arg0->speed = 14.0f;
                        }
                    } else if ((var_t0_17->unk_17 == 0) && (var_t0_17->unk_1B3 == 0) && (arg0->unk_13C == 0) && (temp_a0_7 >= 0x5E01) && (temp_a0_7 < 0xA200) && ((temp_fv0_16 = arg0->speed, (temp_fv0_16 > 10.0f)) || ((var_t0_17->unk_4 == 0) && (temp_fv0_16 > 2.0f)))) {
                        if (temp_fv0_16 > 14.0f) {
                            var_t0_17 = arg0->unk_31C;
                            arg0->speed = 14.0f;
                            var_a2_4 = var_t0_17->unk_4E;
                        }
                        if ((var_a2_4 == 0) && (var_t0_17->unk_11A == 0)) {
                            sp198 = 0x7A;
                            if ((arg0->unk_81 == 0) && (arg0->unk_83 == 0)) {
                                arg0->unk_40 = (f32) ((f32) (temp_t1 - 0x4000) * 0.005493164f);
                            }
                        }
                    }
                }
            }
        }
        var_v0 = ((u32) arg0->unk_184 >> 0x1C) & 7;
        D_800CC27C = var_v0;
        if ((var_v0 & 0xFF) >= 7) {
            D_800CC27C = 0;
        }
        arg0->unk_180 = spBC;
        arg0->unk_31C->unk_4F = 0U;
        temp_t0 = arg0->unk_31C;
        temp_v0_2 = temp_t0->unk_4E;
        if ((temp_v0_2 & 0xF) == 1) {
            if (arg0->unk_24 < 1.0f) {
                arg0->unk_24 = 5.0f;
            }
            if ((spBC + 45.0f) < arg0->unk_118) {
                arg0->unk_31C->unk_4F = 1U;
                spB8 = 0.0f;
            }
        } else if (temp_v0_2 == 2) {
            if (spBC == D_800992B8) {
                arg0->unk_1CA = 0U;
                func_150D5A6C(arg0, 0xFF, 1);
                func_1507CD64(arg0, 8);
                temp_t0 = arg0->unk_31C;
            }
            if (temp_t0->unk_50 <= 0) {
                func_1504CA60((u8 *) arg0);
                temp_t0 = arg0->unk_31C;
            }
            arg0->unk_CC = 0x1E;
            arg0->unk_CE = (s16) arg0->unk_CC;
            temp_v0_2 = temp_t0->unk_12C;
            if ((D_800BE9E4 < (s32) temp_v0_2) && (arg0->unk_1CA != 0)) {
                temp_t0->unk_12C = (u16) (temp_v0_2 - D_800BE9E4);
                arg0->speed = 254.0f;
            } else {
                temp_t0->unk_12C = 0U;
            }
            temp_t0 = arg0->unk_31C;
            if ((temp_t0->unk_8C & 0x2000) && (arg0->unk_1CA != 0)) {
                func_150D7790((u8 *) arg0, temp_t0->unk_75 & 0x7F);
            }
        }
        if ((arg0->unk_18 < (spBC + spB8)) && (arg0->unk_20 < 0.0f) && ((spB8 > 20.0f) || (arg0->height == 0.0f))) {
            arg0->unk_18 = (f32) (spBC - 1.0f);
        }
        temp_t0 = arg0->unk_31C;
        if ((temp_t0->unk_4E == 2) || (temp_t0->unk_7D != 0)) {
            func_1505B5F8((u8 *) arg0, arg0->unk_180);
        } else {
            func_1505A9AC(arg0, arg0->unk_180);
        }
        if ((arg0->unk_31C)->unk_95 != 0) {
            arg0->pitch = 0.0f;
            if (arg0->unk_104 == 0) {
                temp_v0_15 = arg0->unk_318;
                if ((temp_v0_15 != NULL) && (temp_v0_15->unk_2C != 0x100)) {
                    temp_t0 = arg0->unk_31C;
                    temp_a0_5 = &D_800D3098[(temp_t0->unk_95 & ~0x80) - 1];
                    var_fv0 = (f32) D_800CC284->stickY;
                    if (temp_t0->unk_96 != 0) {
                        var_fv0 = 60.0f;
                    }
                    var_fa1 = arg0->unk_18;
                    temp_fv0_2 = var_fv0 * D_800992BC;
                    arg0->unk_1CC = var_fa1;
                    var_fv0_4 = temp_fv0_2;
                    temp_fv1_5 = (f32) (temp_a0_5->unk_2 + temp_a0_5->unk_8);
                    if (temp_t0->unk_97 != 0) {
                        var_fv0_4 = 1.0f;
                        arg0->unk_83 = 0xFFU;
                        arg0->state = 0xCU;
                        arg0->unk_100 = (u8) (arg0->unk_100 | 0x20);
                        temp_v0_2 = 0x31A;
                    } else {
                        if ((temp_fv1_5 <= var_fa1) && (var_fv0 >= 0.0f)) {
                            var_fv0_4 = 1.0f;
                            temp_v0_2 = 0x206;
                        } else {
                            temp_v0_2 = 0x297;
                            if (var_fv0 >= 0.0f) {
                                temp_v0_2 = 0x193;
                            } else {
                                var_fv0_4 = -temp_fv0_2;
                            }
                        }
                        var_v1 = arg0->unk_184 & ~0x1F;
                        arg0->unk_184 = var_v1;
                        if (D_800BE9F0 == 0x23) {
                            arg0->unk_184 = (u32) (var_v1 | 9);
                        } else {
                            arg0->unk_184 = (u32) (arg0->unk_184 | 3);
                        }
                        var_fv0 = arg0->unk_18;
                        if ((temp_fv1_5 - 80.0f) <= var_fv0) {
                            temp_t0 = arg0->unk_31C;
                            if (!(temp_t0->unk_95 & 0x80)) {
                                arg0->unk_137 = 2U;
                                var_fv0_4 = 3.0f;
                                temp_v0_2 = 0x262;
                                temp_t0->unk_95 = 0;
                            } else if (temp_fv1_5 <= var_fv0) {
                                var_fv0_4 = 1.0f;
                                temp_v0_2 = 0x206;
                                arg0->unk_20 = 0.0f;
                                arg0->unk_18 = temp_fv1_5;
                            }
                        } else if (var_fv0 < (f32) temp_a0_5->unk_2) {
                            temp_t0 = arg0->unk_31C;
                            arg0->state = 0U;
                            temp_t0->unk_95 = 0;
                            arg0->unk_24 = 4.0f;
                        }
                        if (((arg0->unk_31C)->unk_95 == 0) && (arg0->unk_AD != 0)) {
                            arg0->unk_24 = 0.0f;
                        }
                    }
                    if (temp_v0_2 != -1) {
                        func_1505E650(arg0, temp_v0_2 & 0xFFFF, var_fv0_4, 6.0f, 0.0f, 0.0f, 0);
                    }
                }
            }
            if (arg0->height == 0.0f) {
                temp_t0 = arg0->unk_31C;
                if (temp_t0->unk_97 == 0) {
                    temp_t0->unk_95 = 0;
                    arg0->state = 6U;
                    arg0->unk_24 = 4.0f;
                }
            }
        }
    }
    temp_t0 = arg0->unk_31C;
    if ((arg0->height == 0.0f) && (temp_t0->unk_4E != 2) && (arg0->unk_1CA != 0) && ((arg0->unk_184 & 0x1F) == 0xE)) {
        func_1505D024(arg0, 1, arg0->unk_7A, -1);
        temp_t0 = arg0->unk_31C;
        arg0->unk_10B = (u8) (arg0->unk_10B | 0x80);
    }
    if ((arg0->unk_180 < D_800992C0) && (arg0->unk_20 < -120.0f)) {
        temp_t0->unk_36 = (u8) (temp_t0->unk_36 + D_800BE9A0);
        if ((s32) (arg0->unk_31C)->unk_36 >= 0x24) {
            func_1506D538();
        }
    } else {
        temp_t0->unk_36 = 0U;
    }
    func_15051558((Game79F10Actor *) arg0, sp190, sp18C, sp1BC);
    temp_t0 = arg0->unk_31C;
    temp_v0_2 = temp_t0->unk_4E;
    if (temp_v0_2 == 0) {
        if ((arg0->height > 5.0f) && (arg0->unk_137 == 0) && (arg0->state == 0) && (temp_t0->unk_78 == 0) && (temp_t0->unk_17 == 0) && (arg0->unk_104 == 0) && (temp_t0->unk_46 == 0) && (arg0->unk_AD == 0) && (arg0->unk_13C == 0) && (D_800992C4 != arg0->unk_180) && (arg0->unk_1CA != 0) && (temp_t0->unk_8 == 0) && (temp_v0_2 == 0) && (arg0->unk_110 == 0) && ((arg0->unk_1CC - arg0->unk_18) < 450.0f)) {
            temp_v0_2 = 0;
            if (D_800CBDF4 != -32768.0f) {
                sp88 = D_800CBDF4;
                temp_v0_2 = 1;
                sp92 = (s16) (s32) (((arg0->unk_40 + D_800CBD94) - 90.0f) / 1.40625f);
            } else if ((D_800CBDF8 != -32768.0f) && (arg0->speed < 10.0f)) {
                sp88 = D_800CBDF8;
                temp_v0_2 = 2;
                sp92 = (s16) (s32) ((arg0->unk_40 + D_800CBD98 + 90.0f) / 1.40625f);
            }
            if (temp_v0_2 != 0) {
                temp_t5_3 = sp92 << 8;
                arg0->unk_76 = temp_t5_3;
                arg0->unk_7A = temp_t5_3;
                arg0->unk_18 = (f32) (sp88 - 25.0f);
                arg0->unk_14 = (f32) D_800CBDFC;
                arg0->unk_1C = (f32) D_800CBD90;
                temp_t0->unk_53 = 1;
                arg0->unk_31C->unk_55 = 0;
                var_fv0 = arg0->unk_18;
                arg0->state = 0xFFU;
                arg0->unk_137 = 1U;
                arg0->unk_81 = 1U;
                arg0->speed = 0.0f;
                arg0->unk_20 = 0.0f;
                arg0->unk_24 = 0.0f;
                arg0->unk_1CC = var_fv0;
                func_1505E650(arg0, 0x42, 1.0f, 1.0f, 0.0f, 0.0f, 0);
                arg0->unk_31C->unk_44 = 0xC;
            }
        }
        if (arg0->unk_20 < 5.0f) {
            var_fv0 = arg0->unk_118;
            if ((D_800992C8 != var_fv0) && (arg0->unk_18 < (var_fv0 - 60.0f)) && (arg0->unk_AD != 1)) {
                var_fv0 = 4.0f;
                arg0->unk_31C->unk_55 = 0;
                arg0->unk_31C->unk_31 = 0U;
                var_fa1 = arg0->unk_18;
                temp_fv0_2 = arg0->speed * 0.5f;
                temp_t0 = arg0->unk_31C;
                arg0->unk_AD = 1U;
                arg0->tiltX = 0.0f;
                arg0->tiltZ = 0.0f;
                arg0->unk_162 = 0;
                arg0->unk_1CC = var_fa1;
                arg0->speed = temp_fv0_2;
                arg0->unk_76 = (u16) arg0->unk_7A;
                temp_t0->unk_22 = 0;
                if (D_800BE9B4 == 0) {
                    arg0->unk_31C->unk_21 = 1U;
                    arg0->unk_B2 = 0;
                }
                if (((arg0->unk_31C)->unk_20 & 1) && (D_800BE616 == 0)) {
                    sp84 = 4.0f;
                    func_15083568((s32) arg0, 0x38, 0.0f, 0);
                    var_fv0 = 4.0f;
                }
                if (arg0->unk_110 == 2) {
                    temp_t5_3 = arg0->unk_76 ^ 0x8000;
                    arg0->unk_76 = temp_t5_3;
                    arg0->unk_7A = temp_t5_3;
                    arg0->speed = 20.0f;
                    arg0->pitch = -30.0f;
                }
                temp_v0_2 = arg0->unk_84;
                arg0->unk_110 = 0U;
                if ((temp_v0_2 == 0x3C) || (temp_v0_2 == 0x3B)) {
                    var_fv0 = 0.0f;
                    arg0->unk_20 = (f32) (arg0->unk_20 * 0.5f);
                    arg0->unk_24 = (f32) D_800992CC;
                    arg0->pitch = 89.0f;
                } else {
                    arg0->unk_24 = -3.0f;
                    arg0->unk_20 = (f32) (arg0->unk_20 * D_800992D0);
                }
                temp_t0 = arg0->unk_31C;
                arg0->unk_104 = 0U;
                arg0->unk_C0 = 0.0f;
                arg0->unk_81 = 0U;
                arg0->unk_A9 = 0;
                if ((temp_t0->unk_95 == 0) && (arg0->unk_1CA != 0)) {
                    func_1506B100(0xD1, 2.0f, var_fv0);
                    arg0->state = 0U;
                }
                if (arg0->unk_1CA == 0) {
                    arg0->state = 0xFFU;
                    func_1507CD64(arg0, 4);
                    arg0->unk_104 = 0xFFU;
                }
            }
        }
    }
    func_1505250C(arg0, 1);
    if (arg0->unk_CC < -0x5D) {
        arg0->unk_1CA = 0U;
        func_1507CD64(arg0, 3);
    }
    if (arg0->unk_D0 != 0) {
        func_1505C7D8(arg0, D_800C3E78);
    }
    if ((s32) arg0->unk_7F >= 9) {
        arg0->unk_80 = 1;
    }
    temp_v0_2 = arg0->unk_83;
    if (temp_v0_2 != 0) {
        if (temp_v0_2 != 0xFF) {
            temp_v1 = D_800BE9A0;
            if ((s32) temp_v1 >= (s32) temp_v0_2) {
                arg0->unk_83 = 0U;
            } else {
                arg0->unk_83 = (u8) (temp_v0_2 - temp_v1);
            }
        }
        temp_v0_2 = arg0->unk_84;
        if ((temp_v0_2 == 0x36) || (temp_v0_2 == 0x19D)) {
            var_fv0 = arg0->speed;
            if ((var_fv0 > 8.0f) && (arg0->state == 0)) {
                arg0->unk_83 = 0U;
                sp1B4 = var_fv0;
            }
        }
    } else {
        arg0->unk_AA = 0U;
    }
    temp_v0_2 = arg0->unk_A8;
    if (temp_v0_2 != 0) {
        arg0->unk_A8 = (u8) (temp_v0_2 - 1);
    }
    temp_v0_2 = arg0->unk_102;
    var_v0 = temp_v0_2 - 1;
    if (temp_v0_2 != 0) {
        arg0->unk_102 = var_v0;
        arg0->unk_24 = 5.0f;
        if (!(var_v0 & 0xFF)) {
            func_1506AF74();
        }
    }
    temp_v0_2 = arg0->unk_100;
    if (temp_v0_2 & 1) {
        temp_t0 = arg0->unk_31C;
        if (temp_t0->unk_78 == 0) {
            temp_v1 = temp_t0->unk_11A;
            if ((temp_v1 != 1) && (temp_v1 != 3) && (arg0->unk_AD == 0) && (arg0->unk_104 == 0) && (D_800CC2B1 == 0) && ((arg0->state == 0) || (arg0->unk_84 == 0x279)) && (temp_t0->unk_8 <= 0) && (arg0->height == 0.0f) && (D_800CC284->buttons & 0x2000)) {
                arg0->unk_81 = 0U;
                arg0->unk_83 = 0U;
                arg0->unk_100 = (u8) (temp_v0_2 & 0xFE);
                arg0->unk_76 = (u16) arg0->unk_7A;
            }
        }
    }
    temp_t0 = arg0->unk_31C;
    if (((arg0->unk_1CC - arg0->unk_18) > 600.0f) && (temp_t0->unk_120 == 0)) {
        temp_v0_2 = temp_t0->unk_11A;
        if ((temp_v0_2 != 1) && (temp_v0_2 != 3) && (D_800992D4 == arg0->unk_118)) {
            temp_v0_2 = arg0->unk_84;
            if ((temp_v0_2 != 0x101) && (arg0->unk_AD == 0)) {
                if (temp_v0_2 != 0xCF) {
                    sp80 = 0x2007E5;
                    if (func_1506E46C(arg0, &sp80, 1) != 0) {
                        func_15060A30(sp80, arg0);
                    }
                    temp_t0 = arg0->unk_31C;
                }
                temp_t0->unk_31 = 0;
                func_1505E650(arg0, 0xCF, 1.0f, 2.0f, 0.0f, 0.0f, 0);
                arg0->unk_83 = 0xC8U;
                temp_t0 = arg0->unk_31C;
            }
        }
    }
    temp_t0->unk_4 = 0;
    func_1504C0E8((u8 *) arg0, sp198, sp1B4);
    var_fv0 = arg0->unk_14 - arg0->unk_2C;
    var_fa1 = arg0->unk_1C - arg0->unk_34;
    arg0->unk_31C->unk_0 = (f32) (2.0f * sqrtf((var_fv0 * var_fv0) + (var_fa1 * var_fa1)));
    arg0->unk_31C->unk_32 = 0U;
    temp_t0 = arg0->unk_31C;
    if ((temp_t0->unk_84 != 0) || (sp17C != 0)) {
        *D_800CC284 = sp180;
        temp_t0 = arg0->unk_31C;
    }
    temp_t0->unk_88 = (s16) sp188;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1504CB98 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_79F10/func_1504CB98.s")
void func_1510F820(void *, void *, f32 *, f32 *, f32 *, f32 *, f32 *);
f32 func_1505210C(void *, f32, f32, f32 *, f32);
void func_1505A250(f32, f32, f32, f32 *, f32 *);
f32 fabsf(f32);
f32 sqrtf(f32);
#pragma intrinsic(fabsf, sqrtf)
extern f32 D_800992D8, D_800992DC, D_800992E0;
extern f32 D_800992E4, D_800992E8, D_800992EC;
extern f32 D_800992F0, D_800992F4, D_800992F8, D_800992FC, D_80099300;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_150511E8 CURRENT (4619) */
void func_150511E8(Game79F10Actor *arg0) {
    f32 x;
    f32 z;
    f32 normalX;
    f32 normalZ;
    f32 length;
    f32 result;
    f32 gain;
    f32 damping;
    f32 scale;
    f32 rise;
    f32 absoluteX;
    f32 pitch;
    f32 *position;
    u32 flag;

    position = arg0->position;
    if (arg0->height <= 0.0f) {
        gain = D_800992D8;
        damping = D_800992DC;
        scale = 35.0f;
        flag = arg0->kind;
        rise = D_800992E0;
        if (flag == 0x28 || flag == 0x77) {
            gain = D_800992E4;
            damping = D_800992E8;
            scale = 7.0f;
            rise = D_800992EC;
        }
        func_1510F820(arg0->surface, position, &normalX, &normalZ,
                      &length, &x, &z);
        if (arg0->flags & 0x100000) {
            func_1510F820(arg0->surface, position, &normalX, &normalZ,
                          &length, &x, &z);
            result = func_1505210C(arg0, x, z, &pitch, 50.0f);
            pitch *= gain;
            arg0->pitch = arg0->pitch + (pitch - arg0->pitch) * damping;
            arg0->roll = arg0->roll + (result * gain - arg0->roll) * damping;
        }
        if (arg0->flags & 0x80000) {
            flag = arg0->tiltScale;
            if (flag != 0) {
                scale = (f32)flag;
            }
            absoluteX = fabsf(x);
            if (absoluteX < D_800992F0 && fabsf(z) < D_800992F0) {
                x = 0.0f;
                length = D_800992F4;
                z = 0.0f;
            } else {
                flag = 0;
                gain = fabsf(z);
                if (absoluteX > 1.0f) {
                    flag = 1;
                    if (x < 0.0f) x = -1.0f;
                    else x = 1.0f;
                }
                if (gain > 1.0f) {
                    flag = 1;
                    if (z < 0.0f) z = -1.0f;
                    else z = 1.0f;
                }
                if (flag && arg0->kind == 0x77) {
                    result = arg0->speed;
                    if (result > 15.0f) arg0->speed = result * D_800992F8;
                    if (arg0->state < 8) arg0->state = 6;
                }
                length = sqrtf(x * x + z * z) * rise + D_800992FC;
                x *= scale;
                z *= scale;
            }
            goto apply;
        }
    } else {
        x = 0.0f;
        length = D_80099300;
        z = 0.0f;
apply:
        func_1505A250(-x, -z, length, &arg0->tiltX, &arg0->tiltZ);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_150511E8 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_79F10/func_150511E8.s")
s32 func_1505A630(f32, f32, s32);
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
