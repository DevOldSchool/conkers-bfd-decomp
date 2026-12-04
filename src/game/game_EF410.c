#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_EF410.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

typedef struct {
    s32 w0;
    s32 w1;
} Gwords;
typedef union {
    Gwords words;
    s64 force_structure_alignment;
} Gfx;

typedef struct GameC2290Packet {
    f32 floats[9];
    s16 shorts[10];
    u8 bytes50[4];
    s32 words54[6];
    u8 bytes6C[4];
    s32 words70[9];
    u8 bytes94[4];
    s16 shorts98[2];
    s32 field84;
} GameC2290Packet;

typedef struct {
    s16 field00;
    s16 field02;
    s16 field04;
    s16 field06;
    f32 position[3];
    s16 field14;
    s16 field16;
    f32 field18;
    f32 field1C;
    s16 field20;
    s16 field22;
    f32 field24;
    f32 field28;
    s8 field2C;
    s8 field2D;
    u8 pad2E[2];
    f32 field30;
    f32 field34;
    s8 field38;
    s8 field39;
    u8 pad3A[2];
    f32 field3C;
    s8 field40;
    u8 pad41[3];
    f32 field44;
} GameEF410Spawn;

void func_15150178(s16 *, f32 *, s32, u8, s32);
void func_15151A38(f32 *, u8, s32);
extern f32 D_800A0230;
extern f32 D_800A0234;
extern f32 D_800A0238;
extern f32 D_800A023C;
extern f32 D_800A0240;
extern f32 D_800A0244;
extern f32 D_800A0248;
extern f32 D_800A024C;
extern f32 D_800A0250;
extern f32 D_800A0254;

void func_150C1F60(u8 arg0) {
    GameC2290Packet packet;

    packet.floats[0] = D_800A0230;
    packet.floats[1] = 40.0f;
    packet.floats[2] = D_800A0234;
    packet.floats[7] = D_800A0238;
    packet.floats[8] = D_800A023C;
    packet.floats[3] = 9.0f;
    packet.floats[4] = D_800A0240;
    packet.shorts[0] = 0xC;
    packet.shorts[1] = 0xD;
    packet.shorts[2] = -0xA0;
    packet.shorts[4] = -0x3C;
    packet.shorts[3] = 0x45;
    packet.shorts[5] = 0x43;
    packet.shorts[6] = 3;
    packet.shorts[7] = 5;
    packet.shorts[8] = 0x32;
    packet.shorts[9] = 0x1F;
    packet.floats[5] = D_800A0244;
    packet.floats[6] = 0.5f;
    packet.bytes50[0] = 0xB;
    packet.bytes50[1] = 1;
    packet.bytes50[2] = 0x28;
    packet.words54[0] = 1;
    packet.words54[1] = 4;
    packet.words54[2] = 0;
    packet.words54[3] = 0;
    packet.words54[4] = 0;
    packet.words54[5] = 0;
    packet.bytes6C[0] = 0xFF;
    packet.bytes6C[1] = 0xFF;
    packet.bytes6C[2] = 0;
    packet.words70[0] = 3;
    packet.words70[1] = 0xFF;
    packet.words70[2] = 0;
    packet.words70[3] = 0x220005;
    packet.words70[4] = 0x1D0600;
    packet.words70[5] = 1;
    packet.words70[6] = 0x3B;
    packet.words70[7] = 0x80;
    packet.words70[8] = 0x20;
    packet.bytes94[0] = 0;
    packet.bytes94[1] = 7;
    packet.shorts98[0] = 0xC;
    packet.shorts98[1] = 0x15;
    func_15151A38(packet.floats, arg0, 1);
    packet.floats[7] = 100.0f;
    packet.floats[8] = 57.5f;
    packet.floats[3] = D_800A0248;
    packet.floats[4] = 39.0f;
    packet.shorts[0] = 2;
    packet.shorts[1] = 3;
    packet.shorts[2] = -0x6C;
    packet.shorts[4] = -0x16;
    packet.shorts[3] = 0x15;
    packet.shorts[5] = 0x16;
    packet.shorts[6] = 7;
    packet.shorts[7] = 0;
    packet.shorts[8] = 0x30;
    packet.shorts[9] = 0x15;
    packet.floats[5] = D_800A024C;
    packet.floats[6] = 1.0f;
    func_15151A38(packet.floats, arg0, 1);
    {
        GameEF410Spawn spawn;

        *(Vec3f *)spawn.position = *(Vec3f *)packet.floats;
        spawn.field14 = 0x19;
        spawn.field16 = 0x12;
        spawn.field00 = -0x9F;
        spawn.field02 = 0x44;
        spawn.field04 = -0x34;
        spawn.field06 = 0x26;
        spawn.field20 = 0x19;
        spawn.field22 = 0x19;
        *(u8 *)&spawn.field2C = 0x9B;
        spawn.field2D = 0x64;
        spawn.field38 = 1;
        spawn.field39 = 6;
        spawn.field3C = 0.0f;
        spawn.field40 = 1;
        spawn.field44 = 0.0f;
        spawn.field18 = 40.0f;
        spawn.field1C = 35.0f;
        spawn.field24 = D_800A0250;
        spawn.field28 = D_800A0254;
        spawn.field30 = 1152.0f;
        spawn.field34 = 848.0f;
        func_15150178(&spawn.field00, spawn.position, 0, arg0, 1);
    }
}


void func_15151A38(f32 *, u8, s32);
extern f32 D_800A0258;
extern f32 D_800A025C;
extern f32 D_800A0260;
extern f32 D_800A0264;

void func_150C2290(u8 arg0) {
    GameC2290Packet packet;

    packet.floats[0] = D_800A0258;
    packet.floats[1] = 40.0f;
    packet.floats[2] = D_800A025C;
    packet.floats[7] = 100.0f;
    packet.floats[8] = 57.5f;
    packet.floats[3] = D_800A0260;
    packet.floats[4] = 39.0f;
    packet.shorts[0] = 2;
    packet.shorts[1] = 3;
    packet.shorts[2] = -0x29;
    packet.shorts[4] = -0x16;
    packet.shorts[3] = 0x15;
    packet.shorts[5] = 0x16;
    packet.shorts[6] = 7;
    packet.shorts[7] = 0;
    packet.shorts[8] = 0x30;
    packet.shorts[9] = 0x15;
    packet.floats[5] = D_800A0264;
    packet.floats[6] = 1.0f;
    packet.bytes50[0] = 0xB;
    packet.bytes50[1] = 1;
    packet.bytes50[2] = 0x28;
    packet.words54[0] = 1;
    packet.words54[1] = 4;
    packet.words54[2] = 0;
    packet.words54[3] = 0;
    packet.words54[4] = 0;
    packet.words54[5] = 0;
    packet.bytes6C[0] = 0xFF;
    packet.bytes6C[1] = 0xFF;
    packet.bytes6C[2] = 0;
    packet.words70[0] = 3;
    packet.words70[1] = 0xFF;
    packet.words70[2] = 0;
    packet.words70[3] = 0x220005;
    packet.words70[4] = 0x1D0600;
    packet.words70[5] = 1;
    packet.words70[6] = 0x3B;
    packet.words70[7] = 0x80;
    packet.words70[8] = 0x20;
    packet.bytes94[0] = 0;
    packet.bytes94[1] = 7;
    packet.shorts98[0] = 0xC;
    packet.shorts98[1] = 0x15;
    func_15151A38(packet.floats, arg0, 1);
}
f32 func_150ADA68(void);
void func_1514C470(f32, f32, f32, f32, f32, f32, f32, s32, s32, f32, s32, u8);
extern f32 D_800A0268;
extern f32 D_800A026C;

void func_150C2424(u8 arg0) {
    f32 *p = &D_800A0268;

    func_1514C470(
        *p,
        -490.0f,
        -328.0f,
        *p,
        -490.0f,
        328.0f,
        (func_150ADA68() * 8.0f) + 8.0f,
        1,
        0,
        0.0f,
        0,
        arg0
    );
    func_1514C470(
        D_800A026C,
        -560.0f,
        -580.0f,
        8117.0f,
        -560.0f,
        -580.0f,
        (func_150ADA68() * 3.0f) + 4.0f,
        3,
        0,
        0.0f,
        0,
        arg0
    );
}

s32 func_150C251C(void *arg0) {
    typedef struct {
        u8 pad0[0x1C];
        s16 unk1C;
        u8 pad1E[0x7A];
        void *unk98;
    } Local;
    typedef struct {
        u8 pad[0x1B];
        u8 unk1B;
    } Inner;
    Local *a = arg0;
    Inner *p = a->unk98;
    s32 v = a->unk1C * 8;

    if (v >= 0x100) {
        v = 0xFF;
    }
    p->unk1B = v;
    if ((u8)v < 0) {
        return 0;
    }
    return 1;
}
extern f32 D_800A0270;

s32 func_150C2558(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                   s32 arg10, s32 arg11, s32 arg12, s32 arg13, u8 arg14) {
    GameC2290Packet packet;

    packet.floats[0] = arg2;
    packet.floats[1] = arg3;
    packet.floats[2] = (arg4 + 15.0f) - func_150ADA68() * 30.0f;
    packet.shorts[0] = 1;
    packet.shorts[1] = 0;
    packet.shorts[2] = (s32)(packet.floats[2] * D_800A0270) - 0x40;
    packet.shorts[4] = 0;
    packet.shorts[3] = 9;
    packet.shorts[5] = 0;
    packet.shorts[6] = 3;
    packet.shorts[7] = 3;
    packet.shorts[8] = 0x28;
    packet.shorts[9] = 0x15;
    packet.floats[7] = 200.0f;
    packet.floats[8] = 150.0f;
    packet.floats[3] = 22.0f;
    packet.floats[4] = 44.0f;
    packet.floats[5] = 0.0f;
    packet.floats[6] = 0.0f;
    packet.bytes50[0] = 0xB;
    packet.bytes50[1] = 1;
    packet.bytes50[2] = 0x28;
    packet.words54[0] = 1;
    packet.words54[1] = 4;
    packet.words54[2] = 0;
    packet.words54[3] = 0;
    packet.words54[4] = 0;
    packet.words54[5] = 0;
    packet.bytes6C[0] = 0xFF;
    packet.bytes6C[1] = 0xFF;
    packet.bytes6C[2] = 0;
    packet.words70[0] = 3;
    packet.words70[1] = 0xFF;
    packet.words70[2] = 0;
    packet.words70[3] = 0x220005;
    packet.words70[4] = 0x1D0600;
    packet.words70[5] = 1;
    packet.words70[6] = 0x3B;
    packet.words70[7] = 0x80;
    packet.words70[8] = 0x20;
    packet.bytes94[0] = 0;
    packet.bytes94[1] = 7;
    packet.shorts98[0] = 0xC;
    packet.shorts98[1] = 0x15;
    func_15151A38(packet.floats, arg14, 1);
    return 1;
}


void func_15150178(s16 *, f32 *, s32, u8, s32);
extern f32 D_800A0274;
extern f32 D_800A0278;
extern f32 D_800A027C;

s32 func_150C2700(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                   s32 arg10, s32 arg11, s32 arg12, s32 arg13, u8 arg14) {
    GameEF410Spawn spawn;

    spawn.position[0] = arg2;
    spawn.position[1] = arg3;
    spawn.position[2] = arg4;
    spawn.field14 = 6;
    spawn.field16 = 5;
    spawn.field00 = 0x6B;
    spawn.field02 = 0x46;
    spawn.field04 = -0x1F;
    spawn.field06 = 0x2E;
    spawn.field20 = 0x64;
    spawn.field22 = 0;
    *(u8 *)&spawn.field2C = 0x9B;
    spawn.field2D = 0x64;
    spawn.field34 = 0.0f;
    spawn.field38 = 1;
    spawn.field39 = 6;
    spawn.field3C = 0.0f;
    spawn.field40 = 1;
    spawn.field44 = 0.0f;
    spawn.field18 = 30.0f;
    spawn.field1C = 35.0f;
    spawn.field24 = D_800A0274;
    spawn.field28 = D_800A0278;
    spawn.field30 = D_800A027C;
    func_15150178(&spawn.field00, spawn.position, 0, arg14, 1);
    return 1;
}
extern f32 D_800A0280;
extern f32 D_800A0284;

typedef struct {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    f32 field_C;
    f32 field_10;
    s16 field_14;
    s8 field_16;
    s8 field_17;
    s8 field_18;
    s8 field_19;
} GameEF410Params;

void func_150C2804(s32 arg0, s32 arg1, s32 arg2, s16 arg3, u8 arg4, s32 arg5) {
    GameEF410Params sp1C;

    sp1C.field_C = D_800A0280;
    sp1C.field_0 = arg0;
    sp1C.field_4 = arg1;
    sp1C.field_8 = arg2;
    sp1C.field_10 = D_800A0284;
    sp1C.field_14 = arg3;
    sp1C.field_16 = 5;
    sp1C.field_17 = 6;
    sp1C.field_18 = 3;
    sp1C.field_19 = -1;
    func_15134908(&sp1C, 0, arg4, arg5);
}
void func_151D9014(f32 *, f32 *, s32, f32, s32, s32, f32, s32, f32, f32,
                   s32, s32, s32, s32, s32, s32);
extern f32 D_800A0288;
extern f32 D_800A028C;
extern f32 D_800A0290;

void func_150C2898(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   f32 arg5, void *arg6) {
    f32 sp6C[3];
    f32 sp60[3];
    f32 temp_fv1;
    f32 random_float;
    u32 sp54;
    u32 sp50;
    f32 sp4C;

    sp6C[0] = arg0;
    sp6C[1] = arg1;
    sp6C[2] = arg2;
    temp_fv1 = ((func_150ADA68() * 112.0f) + 247.0f) * D_800A0288;
    sp60[0] = -arg3 * temp_fv1;
    sp60[1] = -arg4 * temp_fv1;
    sp60[2] = -arg5 * temp_fv1;
    sp4C = func_150ADA68();
    sp50 = func_150ADA20();
    sp54 = func_150ADA20();
    random_float = func_150ADA68();
    func_151D9014(sp6C, sp60, 6, (sp4C * D_800A028C) + D_800A0290,
                   (sp50 & 0xF) + 0x19, (sp54 % 101U) + 0x9B,
                   (random_float * 119.0f) + 129.0f, 0, 1.0f, 1.0f,
                   1, 0, 1, 0, *(u8 *)((u8 *)arg6 + 0xC),
                   *(u8 *)((u8 *)arg6 + 1));
}
typedef struct GameEF410Particle {
    f32 position[3];
    f32 field0C;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    s16 field20;
    s16 field22;
    s16 field24;
    u8 color26[4];
    s16 field2A;
    u8 field2C;
    u8 field2D;
    u8 field2E;
    u8 field2F;
    s32 field30;
    u8 field34;
    u8 pad35[3];
    f32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
} GameEF410Particle;

typedef struct GameEF410Emitter {
    u8 pad0;
    u8 field1;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD;
    s16 timerE;
    u8 pad10[0x18];
    f32 field28[4];
} GameEF410Emitter;

void *func_15149550(f32 *, u8, u8, u8, u8, s32);
extern f32 D_800A02A0;
extern f32 D_800A02A4;
extern f32 D_800A02A8;
extern f32 D_800A02AC;
extern f32 D_800A02B0;
extern f32 D_800A02B4;
extern f32 D_800A02B8;
extern f32 D_800A02BC;

void func_150C29F0(GameEF410Emitter *arg0) {
    f32 *position;
    GameEF410Particle packet;
    f32 firstScale;
    f32 secondScale;
    u8 angle;
    f32 waveX;
    f32 waveZ;
    f32 radius;

    angle = func_150ADA20() & 0xFF;
    waveX = func_151423D8(angle - 0x40);
    waveZ = func_151423D8(angle);
    position = arg0->field28;
    radius = position[2] * func_150ADA68();
    packet.field20 = 0x6231; packet.field22 = 0x1A4D;
    packet.color26[0] = 0;
    packet.color26[1] = 0;
    packet.color26[2] = 0;
    packet.color26[3] = 0xFF;
    packet.field2C = 0xFF;
    packet.field2D = 0xFF;
    packet.field30 = 0;
    packet.field2A = 1;
    packet.field2E = 0;
    packet.field2F = 1;
    packet.field24 = (func_150ADA20() % 201U) + 100;
    packet.field34 = 0xF;
    packet.field38 = 0.0f;
    packet.field40 = D_800A02A0;
    packet.field44 = D_800A02A4;
    packet.position[0] = position[0] + radius * waveX;
    packet.position[1] = position[3];
    packet.position[2] = position[1] + radius * waveZ;
    packet.field3C = D_800A02A8;
    firstScale = func_150ADA68() * 0.5f + 1.0f;
    secondScale = func_150ADA68() * 0.5f + 1.0f;
    packet.field0C = D_800A02AC * firstScale;
    packet.field14 = D_800A02B0 * firstScale;
    packet.field10 = D_800A02B4 * secondScale;
    packet.field18 = D_800A02B8 * secondScale;
    packet.field1C = D_800A02BC * secondScale;
    func_15149550(packet.position, 0xA, 1, 0, arg0->fieldC, arg0->field1);
    arg0->timerE = (func_150ADA20() % 51U) + 25;
}
extern f32 D_800BE9A4;
f32 func_150484A0(f32, f32);
s32 func_15144B34(s32);
f32 func_15144C8C(f32, f32);
extern s32 D_80082FA4;
void *func_10022EC0(void *, const void *, u32);
void func_1514373C(f32, f32, f32 *, f32 *);
typedef struct GameEF410Spawned {
    u8 unk_0[0x160];
    f32 unk_160;
} GameEF410Spawned;

void func_150C2C00(GameEF410Emitter *arg0) {
    f32 *timer;
    Vec3f *vector;
    GameEF410Spawned *created;
    GameEF410Particle packet;
    f32 distance;
    f32 angle;

    timer = &arg0->field28[0];
    *timer += func_150ADA68() * 20.0f * 1.0e-09f * D_800BE9A4 * 36447764.0f;
    if (*timer > 1.0f) {
        vector = (Vec3f *)func_15144B34(D_80082FA4);
        distance = vector->x * vector->x + vector->z * vector->z;
        if (2500000.0f < distance) {
            packet.field20 = 0x6231;
            packet.field22 = 0x1A4D;
            packet.position[1] = -390.0f;
            packet.color26[0] = 0;
            packet.color26[1] = 0;
            packet.color26[2] = 0;
            packet.color26[3] = 255;
            packet.field2D = 255;
            packet.field2E = 20;
            packet.field2F = 1;
            packet.field30 = 4;
            packet.field2A = 1;
            packet.field34 = 25;
            packet.field3C = 0.0f;
            packet.field40 = 0.045f;
            packet.field44 = 0.7f;
            do {
                angle = func_150ADA68() * 5.8659425f + 0.957204f;
                if (func_15144C8C(func_150484A0(vector->x, vector->z), angle) < 0.4f) {
                    f32 firstScale;
                    f32 secondScale;

                    func_1514373C(angle, func_150ADA68() * 1278.0f + 3900.0f,
                                  &packet.position[0], &packet.position[2]);
                    firstScale = (func_150ADA68() * 1991.0f + 1985.0f) * 0.001f;
                    secondScale = (func_150ADA68() * 1493.0f + 3000.0f) * 0.001f;
                    packet.field0C = 22.6f * firstScale;
                    packet.field14 = 13.786f * firstScale;
                    packet.field10 = 57.969f * secondScale;
                    packet.field18 = 42.714f * secondScale;
                    packet.field1C = 118.763f * secondScale;
                    packet.field24 = func_150ADA20() % 151U + 50;
                    packet.field38 = func_150ADA68() * 500.0f * 0.001f;
                    packet.field2C = func_150ADA20() % 156U + 100;
                    created = func_15149550(packet.position, 10, 1, 0, arg0->fieldC, arg0->field1);
                    if (created != 0) {
                        func_10022EC0(&created->unk_160, &angle, 4U);
                    }
                }
                *timer -= 1.0f;
            } while (*timer > 1.0f);
        } else {
            do {
                *timer -= 1.0f;
            } while (*timer > 1.0f);
        }
    }
}


typedef struct T150C { u8 pad0[0x2C]; f32 unk2C, unk30, unk34, unk38; u8 pad3C[0x10]; f32 unk4C, unk50; u8 pad54[0xFC]; f32 unk150; } T150C;

s32 func_150C2FCC(T150C *arg0) {
    f32 *dt = &D_800BE9A4;

    arg0->unk2C = arg0->unk2C - (arg0->unk2C * arg0->unk150);
    arg0->unk30 = arg0->unk30 - (arg0->unk30 * arg0->unk150);
    arg0->unk38 += (arg0->unk50 * *dt) + (((0.5f * arg0->unk4C) * *dt) * *dt);
    arg0->unk50 += arg0->unk4C * *dt;
    if ((arg0->unk2C < 10.0f) || (arg0->unk30 < 10.0f)) {
        return 0;
    }
    return 1;
}
extern f32 D_800A0310;
extern f32 D_800A0314;

s32 func_150C308C(void *arg0) {
    u8 flag;
    f32 tmp1;
    u8 sp1F;
    f32 x;
    f32 z;
    f32 magnitude;
    u8 *vector;

    flag = 0;
    if (*(s16 *)((u8 *)arg0 + 0x1C) >= 6) {
        sp1F = 0;
        vector = (u8 *)func_15144B34(D_80082FA4);
        x = *(f32 *)vector;
        tmp1 = *(f32 *)(vector + 8);
        z = (magnitude = tmp1);
        tmp1 = x;
        magnitude = tmp1 * tmp1 + magnitude * z;
        if (magnitude < D_800A0310) {
            flag = 1;
        } else {
            flag = sp1F;
            magnitude = *(f32 *)vector;
            if (D_800A0314 <
                func_15144C8C(func_150484A0(magnitude,
                                           *(f32 *)(vector + 8)),
                              *(f32 *)((u8 *)arg0 + 0x160))) {
                flag = 1;
            }
        }
    }
    if (flag != 0) {
        *(s16 *)((u8 *)arg0 + 0x1C) = 5;
    }
    return 1;
}
Gfx *func_150C3160(Gfx *gdl, s8 *arg1)
{
  s32 new_var2;
  f32 t;
  s32 v1;
  s32 new_var;
  s32 a0;
  s32 d;
  d = *((s32 *) (arg1 + 0x2E8));
  if (d != 0)
  {
    t = ((f32) (*((s32 *) (arg1 + 0x2E4)))) / ((f32) d);
  }
  else
  {
    t = 1.0f;
  }
  t = 1.0f - t;
  new_var = (s32) ((500.0f * t) + 2.0f);
  a0 = 2 - (*((s32 *) (arg1 + 0x2EC)));
  v1 = new_var;
  *((s32 *) (arg1 + 0x2EC)) = v1 / 3;
  while (a0 < 0)
  {
    a0 += 0x40;
  }

 { Gfx *_g = (Gfx *) (gdl++); _g->words.w0 = ((0xF2 << 24) | ((v1 & 0xFFF) << 12)) | (a0 & 0xFFF);
    new_var2 = 0x1FE;
    _g->words.w1 = ((4 << 24) | (new_var2 << 12)) | 0x3E;
  }
  return gdl;
}
void func_15059C84(void *);
void func_1505A770(void *);
void func_15058898(u8 *, f32);
void func_1505B5F8(u8 *, f32);
void func_1505E650(void *, s32, f32, f32, f32, f32, s32);
void func_1507C324(void *, void *);
void func_1508B20C(f32, f32, f32, f32);
void func_15060F28(u8 *, s32);
void func_1506AC8C(void *, s32, void *);
extern u8 D_800BE616;
extern s32 D_800BE9E4;
extern u8 D_800C35EA;
extern u8 D_800CC028[];
extern u8 D_800CC2D0[];

typedef struct GameEF410Release {
    void *owner;
    Vec3f position;
    s32 index;
} GameEF410Release;

typedef struct GameEF410Actor {
    /* 0x000 */ s32 active;
    /* 0x004 */ u8 unk_004[0x10];
    /* 0x014 */ Vec3f position;
    /* 0x020 */ u8 unk_020[8];
    /* 0x028 */ f32 floor;
    /* 0x02C */ Vec3f target;
    /* 0x038 */ u8 unk_038[4];
    /* 0x03C */ f32 velocity;
    /* 0x040 */ u8 unk_040[0x25];
    /* 0x065 */ u8 linkIndex;
    /* 0x066 */ u8 unk_066[0x1E];
    /* 0x084 */ u16 kind;
    /* 0x086 */ u8 unk_086[0x72];
    /* 0x0F8 */ s32 flags;
    /* 0x0FC */ u8 unk_0FC[8];
    /* 0x104 */ u8 unk_104;
    /* 0x105 */ u8 unk_105[0x1F];
    /* 0x124 */ u8 ownerIndex;
    /* 0x125 */ u8 unk_125;
    /* 0x126 */ u8 unk_126[0x5A];
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ u8 unk_184[0x46];
    /* 0x1CA */ u8 unk_1CA;
    /* 0x1CB */ u8 unk_1CB[0x57];
    /* 0x222 */ u8 lastLink;
    /* 0x223 */ u8 unk_223[0xC1];
    /* 0x2E4 */ s32 timer;
    /* 0x2E8 */ u8 unk_2E8[0x44];
} GameEF410Actor;

void func_150C3230(GameEF410Actor *arg0) {
    u32 index;
    s32 mode;
    GameEF410Actor *linked;
    s32 reason;
    GameEF410Release release;

    arg0->flags |= 0x04000000;
    if (arg0->lastLink != 0 && arg0->linkIndex == 0) {
        arg0->target.x = ((GameEF410Actor *)D_800CC2D0)[arg0->ownerIndex - 1].position.x;
        arg0->target.y = ((GameEF410Actor *)D_800CC2D0)[arg0->ownerIndex - 1].position.y;
        arg0->target.z = ((GameEF410Actor *)D_800CC2D0)[arg0->ownerIndex - 1].position.z;
        arg0->lastLink = 0;
    }
    func_15059C84(arg0);
    func_1505A770(arg0);
    func_15058898((u8 *)arg0, arg0->target.y);
    func_1505B5F8((u8 *)arg0, arg0->unk_180);
    if (arg0->floor == 0.0f) {
        arg0->velocity *= 0.5f;
    }
    index = arg0->linkIndex;
    if (index != 0) {
        s32 kind;

        arg0->lastLink = index;
        kind = ((GameEF410Actor *)D_800CC2D0)[index - 1].kind;
        if (kind == 0x1F9) {
            mode = 2;
        } else if (kind == 0x1FB) {
            mode = 3;
        } else {
            mode = 1;
        }
    } else {
        mode = 0;
    }
    func_1505E650(arg0, mode & 0xFFFF, 0.0f, 0.0f, 0.0f, 0.0f, 0);
    if (arg0->linkIndex != 0) {
        func_1507C324(arg0, &((GameEF410Actor *)D_800CC2D0)[arg0->linkIndex - 1]);
    }
    if (arg0->timer != 0) {
        if (arg0->linkIndex != 0) {
            linked = &((GameEF410Actor *)D_800CC2D0)[arg0->linkIndex - 1];
            if (linked->active == 5) {
                arg0->linkIndex = 0;
                arg0->timer = 0;
            }
        } else {
            linked = NULL;
        }
        if (D_800BE616 == 0 && D_800C35EA == 0 && arg0->linkIndex == 0) {
            arg0->timer = 0;
        }
        if (D_800BE9E4 < arg0->timer) {
            arg0->timer -= D_800BE9E4;
            if (D_800BE616 != 0) {
                func_1508B20C(arg0->position.x, arg0->position.y, arg0->position.z, 900.0f);
            }
        } else {
            release.position.x = arg0->position.x;
            release.position.y = arg0->position.y;
            release.position.z = arg0->position.z;
            release.owner = &((GameEF410Actor *)D_800CC2D0)[arg0->ownerIndex - 1];
            release.index = arg0->linkIndex;
            if (linked != NULL) {
                linked->unk_125 = linked->unk_104 = 0;
                if (linked->unk_1CA != 0) {
                    linked->unk_1CA = 1;
                }
            }
            if (D_800BE616 != 0) {
                reason = 0xB;
            } else {
                reason = 0xE;
            }
            func_1506AC8C(arg0, reason, &release);
            func_15060F28((u8 *)arg0, 1);
        }
    }
}

void func_1505A250(f32, f32, f32, f32 *, f32 *);
void func_1505A3A8(f32, void *, f32, f32, u8);
void func_15056B08(u8 *);
void func_150562FC(u8 *);
void func_15059140(u8 *);
s32 func_1505A630(f32, f32, s32);
u8 func_150599C8(u8 *, u8, u16);
void func_15052490(void *, u16, f32, f32);
void func_1506E5FC(void);
void func_1506E8D8(void);
void func_100109D0(s32);
s32 func_100107F8(u8 *);
void func_1001091C(u8 *, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern f32 D_800A0320;
extern f32 D_800A0324;
extern f32 D_800A0328;
extern f32 D_800A032C;
extern f32 D_800A0330;
extern f32 D_800BE9A8;
extern u8 *D_800D154C;
extern s32 D_800D1580;

void func_150C3574(u8 *arg0) {
    f32 speed;
    f32 dist;
    f32 x;
    f32 rate;
    f32 z;
    u16 angle;
    u16 heading;
    s32 volume;

    speed = 0.25f;
    rate = 0.5f;
    arg0[0x80] = 10;
    if (arg0[4] == 0x25) {
        func_1505A250(0.0f, 0.0f, 0.15f, (f32 *)(arg0 + 0x164), (f32 *)(arg0 + 0x168));
        speed = D_800A0320;
        if (arg0[0x87] & 1) {
            *(s16 *)(arg0 + 0x224) = *(f32 *)(arg0 + 0x18);
        }
        *(s16 *)(arg0 + 0x160) = 0;
    }
    func_1505A3A8(0.0f, arg0, 2.0f, speed, 0);
    *(f32 *)(arg0 + 0x24) = 3.0f;
    if (arg0[4] == 0x10) {
        rate = 0.375f;
    }
    if (arg0[4] == 0xAC) {
        rate = 1.5f;
    }
    rate *= 0.75f;
    func_15056B08(arg0);
    if (arg0[0x13D] != 0) {
        func_150562FC(arg0);
    }
    func_15059140(arg0);
    *(f32 *)(arg0 + 0xBC) = (*(f32 *)(arg0 + 0x14) - *(f32 *)(arg0 + 0x2C)) * D_800BE9A8;
    x = *(f32 *)(arg0 + 0xBC);
    *(f32 *)(arg0 + 0x148) = (*(f32 *)(arg0 + 0x1C) - *(f32 *)(arg0 + 0x34)) * D_800BE9A8;
    z = *(f32 *)(arg0 + 0x148);
    dist = sqrtf(x * x + z * z);
    if ((dist + 4.0f) * 2.0f < *(f32 *)(arg0 + 0x3C)) {
        *(f32 *)(arg0 + 0x3C) = dist * 2.0f;
    }
    if (arg0[0x87] == 4) {
        D_800D1580 = 0xFF020133;
        D_800D154C = D_800CC2D0;
        func_1506E8D8();
        D_800D154C = arg0;
        *(f32 *)(arg0 + 0x164) = *(f32 *)(arg0 + 0xBC);
        *(f32 *)(arg0 + 0x168) = *(f32 *)(arg0 + 0x148);
        *(f32 *)(arg0 + 0x3C) = 0.0f;
    }
    arg0[0x87] *= 2;
    if (dist > 0.5f && arg0[0x13D] == 0) {
        *(u16 *)(arg0 + 0x78) = func_1505A630(*(f32 *)(arg0 + 0x14) - *(f32 *)(arg0 + 0x2C),
                                              *(f32 *)(arg0 + 0x34) - *(f32 *)(arg0 + 0x1C), 0);
    }
    angle = *(u16 *)(arg0 + 0x78);
    if ((*(u16 *)(arg0 + 0x7A) - angle - 0x4000) & 0x8000) {
        heading = angle;
    } else {
        heading = angle ^ 0x8000;
    }
    func_150599C8(arg0, 2, heading);
    if (*(f32 *)(arg0 + 0x28) > 30.0f) {
        *(f32 *)(arg0 + 0x44) *= D_800A0324;
    } else {
        *(f32 *)(arg0 + 0x44) = dist * 2.0f;
    }
    if (arg0[0x13D] != 0) {
        *(f32 *)(arg0 + 0x44) = 0.0f;
    }
    func_15052490(arg0, *(u16 *)(arg0 + 0x78), *(f32 *)(arg0 + 0x44),
                  (2.0f - *(f32 *)(arg0 + 0x14C)) * rate);
    if (*(f32 *)(arg0 + 0x44) < D_800A0328) {
        func_100109D0((s32)arg0);
    } else if (func_100107F8(arg0) == 0) {
        if (arg0[4] == 0xAC) {
            D_800D1580 = 0x630;
        } else if (arg0[4] == 0x25) {
            D_800D1580 = 0x67A;
        } else {
            D_800D1580 = 0x62A;
        }
        func_1506E5FC();
    } else {
        volume = *(f32 *)(arg0 + 0x44) * D_800A032C;
        if (volume > 0x6D60) {
            volume = 0x6D60;
        }
        if (arg0[4] == 0x25) {
            volume >>= 1;
        }
        func_1001091C(arg0, volume);
    }
    if (*(f32 *)(arg0 + 0x44) < D_800A0330) {
        func_100109D0((s32)arg0);
    }
}
void func_15059140(u8 *);
void func_15060F28(u8 *, s32);
void func_1506AC8C(void *, s32, void *);
void func_150C1660(f32, f32, f32, u8);
void func_150C3D5C(u8 *);
void func_15188810(u8 *, s32, s32);
void func_151B9BF0(s32, s32, s16, s16, s16, s16, s16, s16, s16, s16, s16, s16, s16, s32, u8, s32);
s32 func_10010344(s32, void *, u32, s16, s32);
void func_10010630(u16, void *, s32, s32, s32);
extern f32 D_800A0334;

void func_150C3994(u8 *arg0) {
    if (*(s32 *)arg0 == 0x14) {
        if (*(s32 *)(arg0 + 0x2E4) == 0) {
            func_151B9BF0(0x2F, 1, *(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x18) + 30.0f,
                          *(f32 *)(arg0 + 0x1C), 0x7D0, 0x3E8, 0x190, 0xC8, 0xC00, 0xC00, 1, 1, 0,
                          0xFF, 0);
        } else {
            func_15188810(arg0, 0x64, 0);
        }
    }
    if (*(f32 *)(arg0 + 0x20) < 0.0f && *(f32 *)(arg0 + 0x28) > 20.0f && arg0[0x136] == 0 &&
        -20.0f * *(f32 *)(arg0 + 0x20) > *(f32 *)(arg0 + 0x28)) {
        func_10010630(0x92, arg0, 0x7D00, 0xC8, 0x9C4);
        arg0[0x136] = 1;
    }
    if (arg0[0x83] == 0) {
        *(f32 *)(arg0 + 0x148) = 70.0f;
        if (*(s32 *)(arg0 + 0x2E4) == 0) {
            func_151B9BF0(0x2F, 1, *(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x18) + 30.0f,
                          *(f32 *)(arg0 + 0x1C), 0x898, 0x500, 0x320, 0x2BC, 0xC00, 0xC00, 0x14, 1,
                          0, 0xFF, 0);
            func_150C1660(*(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x18) + 30.0f,
                          *(f32 *)(arg0 + 0x1C), 0xFF);
            func_1506AC8C(arg0, 6, NULL);
        } else {
            func_15188810(arg0, 0x64, 0);
        }
        func_10010344(0x1A9, arg0, 0x7FFF, 0x3E8, 0x7D0);
        arg0[0xD0] = 1;
        *(f32 *)(arg0 + 0x114) = 500.0f;
        *(s32 *)(arg0 + 0xF8) |= 0x01008000;
    }
    arg0[0x125] = 0xFF;
    if (++arg0[0x83] >= 11) {
        *(s32 *)(arg0 + 0xF8) &= ~0x8000;
    }
    *(f32 *)(arg0 + 0x40) = (*(u16 *)(arg0 + 0x7A) + 0x4000) * 0.005493164f;
    func_15059140(arg0);
    *(f32 *)(arg0 + 0xB8) += *(f32 *)(arg0 + 0x148);
    *(f32 *)(arg0 + 0x148) *= D_800A0334;
    if ((*(f32 *)(arg0 + 0x28) == 0.0f && arg0[0x83] >= 21 && *(s16 *)(arg0 + 0xCC) == 0) ||
        arg0[0x107] != 0 || arg0[0x1CA] == 0) {
        func_150C3D5C(arg0);
        func_10010630(0x93, arg0, 0x7D00, 0xC8, 0x9C4);
        func_15060F28(arg0, 1);
    }
}
s32 func_150C3D48(s32 arg0) {
    return arg0 + 0xEDCBA988;
}
typedef struct GameEF410Light {
    u8 type;
    s8 mode;
    s16 duration;
    u8 flags;
} GameEF410Light;

void func_10004074(void *);
void func_151EF040(s32, s32 *);
void func_151709B4(s32, s32, s32, s32, f32, u8, s32);
void func_15171200(s32, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, f32, u8, s32);
s32 func_151602C0(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_1516D99C(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u8, s32);
extern f32 D_800A0338;

void func_150C3D5C(u8 *arg0) {
    s32 check;
    void (*readCode)(s32, s32 *);
    u32 *code;
    GameEF410Light light;
    s32 position[3];

    func_151B9BF0(0x2F, 1, (s16)(s32)*(f32 *)(arg0 + 0x14),
                  (s16)(s32)*(f32 *)(arg0 + 0x18),
                  (s16)(s32)*(f32 *)(arg0 + 0x1C), 0x578, 0x500, 0x320,
                  0x4B0, 0x200, 0x200, 0x1E, 1, 0, 255, 0);
    check = 0xC23459B8;
    readCode = func_151EF040;
    readCode(func_150C3D48(0xC23459B8), &check);
    if (check != 0x0330C820) {
        code = (u32 *)func_10004074;
        code[0] = 0x03E00008;
        code[1] = 0;
    }
    func_15171200(3, 0xCB, *(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x18),
                   *(f32 *)(arg0 + 0x1C), 10.0f, 1.0f, 2.0f, 60.0f, 3,
                   60, D_800A0338, 255, 0);
    func_151709B4((s32)*(f32 *)(arg0 + 0x14),
                   (s32)(*(f32 *)(arg0 + 0x18) + 20.0f),
                   (s32)*(f32 *)(arg0 + 0x1C), 10, 2000.0f, 255, 0);
    func_1516D99C((s16)(s32)*(f32 *)(arg0 + 0x14),
                   (s16)(s32)*(f32 *)(arg0 + 0x18),
                   (s16)(s32)*(f32 *)(arg0 + 0x1C),
                   0xD, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 255, 0, 0, 0,
                   20, 20, 2, 0, 0, 0, 0, 0x51, 0x51, 0x51, 0x51, 10, 1,
                   0, 255, 10, 0x578, 0x190, 1, 1, 0, 1, 0, 0, 0, 0, 0, 255, 0);
    light.type = 3;
    light.mode = -1;
    light.duration = func_150ADA20() % 11U + 10;
    light.flags = 0;
    position[0] = *(f32 *)(arg0 + 0x14);
    position[1] = *(f32 *)(arg0 + 0x18);
    position[2] = *(f32 *)(arg0 + 0x1C);
    func_151602C0(&light.type, position, func_150ADA20() % 52U + 40,
                   255, 255, 90, 255, 0, 0, 255, 1);
}
