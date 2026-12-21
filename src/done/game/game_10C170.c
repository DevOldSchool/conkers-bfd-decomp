#include "types.h"
#include "game_functions.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_10C170.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct Game10C170Smoke {
    s16 count;
    u8 unk_2[2];
    Vec3f position;
    s16 unk_10;
    u8 unk_12[2];
    f32 unk_14;
    s16 unk_18, unk_1A, unk_1C, unk_1E;
    f32 unk_20, unk_24, unk_28, unk_2C;
    f32 unk_30, unk_34, unk_38, unk_3C;
    f32 unk_40, unk_44, unk_48, unk_4C, unk_50;
    s8 unk_54, unk_55;
    s16 unk_56, unk_58;
    u8 unk_5A[2];
} Game10C170Smoke;

typedef struct Game10C170Copy3 {
    s32 words[3];
} Game10C170Copy3;

typedef struct Game10C170Packet {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    Game10C170Copy3 unk_10;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    Vec3f position;
    f32 unk_34;
    f32 unk_38;
    f32 unk_3C;
    f32 unk_40;
    f32 unk_44;
    f32 unk_48;
    f32 unk_4C;
    s32 unk_50;
    s16 unk_54;
    s16 unk_56;
    u8 unk_58;
    u8 unk_59[3];
    s32 unk_5C;
    u8 unk_60[9];
    u8 unk_69;
    u8 unk_6A;
    u8 unk_6B;
    s32 unk_6C;
    u8 unk_70;
    u8 unk_71;
    s16 unk_72;
    s16 unk_74;
    u8 unk_76[2];
    s32 unk_78;
} Game10C170Packet;

typedef struct Game10C170Effect {
    u8 unk_0[0x28];
    Vec3f position;
} Game10C170Effect;

void *func_10022EC0(void *, const void *, u32);
void *func_1513264C(void *, s32, s32, void *, s32, u8, s32);
void *func_151541B8(void *, f32, f32, f32, f32, u8, s32);
void func_151A6F00(s16 *, u8, u8, s32);
void func_151D5334(void *, f32, f32, f32, u8, u8, s32);
void func_151D5514(f32 *, u8, s32);
f32 func_150ADA68(void);
extern s32 D_80082FA4;
extern Game10C170Copy3 D_800A5480;
extern Vec3f D_800A0D60[15];
extern f32 D_800A0E14[15];
extern f32 D_800A0E50[15];
extern f32 D_800A0E8C[15];
extern f32 D_800A0EC8[15];
/* This unit's complete .data section, 0x80088960-0x80088978 plus end-of-object
 * padding to 0x80088980: base and range tables indexed by D_800A0EC8 (0-2).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
f32 D_80088960[] = { 28.0f, 23.0f, 15.0f };
f32 D_8008896C[] = { 4.0f, 5.0f, 4.0f };

void func_150DECC0(f32 *arg0, u8 arg1, s32 arg2) {
    s32 bias;
    Game10C170Effect *result;

    bias = (s32)(D_800DBFF0[D_80082FA4].unk380 * 0.7111111f);
    {
        Game10C170Packet packet;
        s32 i;
        Game10C170Smoke smoke;
        u8 index;

        packet.unk_0 = 15.0f;
        packet.unk_4 = 0.2f;
        packet.unk_C = 1.0f;
        packet.unk_8 = 1.0f;
        packet.unk_10 = D_800A5480;
        packet.unk_1C = 1.0f;
        packet.unk_20 = 1.0f;
        packet.unk_24 = 1.0f;
        packet.unk_44 = 0.0f;
        packet.unk_50 = 0x29E9;
        packet.unk_58 = 0;
        packet.unk_5C = 0;
        packet.unk_60[0] = 0xFF;
        packet.unk_60[1] = 0xD;
        packet.unk_60[2] = 0;
        packet.unk_60[3] = 0xA;
        packet.unk_60[4] = 0;
        packet.unk_60[5] = 0;
        packet.unk_60[6] = 0;
        packet.unk_60[7] = 0;
        packet.unk_60[8] = 2;
        packet.unk_6A = 2;
        packet.unk_6C = 0;
        packet.unk_70 = 0;
        packet.unk_72 = 0x23;
        packet.unk_74 = 7;
        packet.unk_78 = 0;
        packet.unk_34 = 0.0f;
        packet.unk_3C = 0.0f;
        for (i = 0; i < 15; i++) {
            index = D_800A0EC8[i];
            packet.position.x = arg0[0] + D_800A0D60[i].x;
            packet.position.y = arg0[1] + D_800A0D60[i].y;
            packet.position.z = arg0[2] + D_800A0D60[i].z;
            packet.unk_38 = D_80088960[index] + func_150ADA68() * D_8008896C[index];
            packet.unk_40 = D_800A0E8C[i] * D_800A0E50[i] * 0.019000001f;
            packet.unk_48 = D_800A0E8C[i] * D_800A0E14[i] * 0.019000001f;
            packet.unk_4C = func_150ADA68() * 0.208f + -1.0320001f;
            packet.unk_54 = func_150ADA20() % 111U + 0x82;
            if (func_150ADA20() & 1) {
                packet.unk_56 = 0xC4;
            } else {
                packet.unk_56 = 0xC5;
            }
            func_1513264C(&packet, 3, 0xFF, 0, 0, arg1, arg2);
        }
        func_15165F80(-1, arg0[0], arg0[1], arg0[2], 0x1E, 0x32, 0, arg1, arg2);
        func_151D5404(arg0, 506.0f, 1013.0f, 0.0009871669f, 0xF, 0x14, arg1, arg2);
        func_151D5334(arg0, 506.0f, 1013.0f, 0.0009871669f, 5, arg1, arg2);
        func_151D5514(arg0, arg1, arg2);
        func_151D3FF4(arg0, arg1, arg2);
        func_151541B8(arg0, func_150ADA68() * 4.0f + 12.0f, 1.6409999f, func_150ADA20() % 56U + 0xC8, 0.0f, arg1, arg2);
        smoke.count = (func_150ADA20() & 3) + 3;
        smoke.unk_10 = 0xBE;
        smoke.unk_18 = bias - 0x40;
        smoke.unk_1A = 0x80;
        smoke.unk_1C = -0x3F;
        smoke.unk_1E = 0x5A;
        smoke.unk_14 = 250.0f;
        smoke.position = *(Vec3f *)arg0;
        smoke.unk_20 = 5.0f;
        smoke.unk_28 = 15.0f;
        smoke.unk_2C = 15.0f;
        smoke.unk_30 = 0.0f;
        smoke.unk_34 = 0.0f;
        smoke.unk_54 = 1;
        smoke.unk_55 = 1;
        smoke.unk_56 = 0x64;
        smoke.unk_58 = 0x32;
        smoke.unk_24 = 10.0f;
        smoke.unk_50 = 10.0f;
        smoke.unk_38 = 0.0f;
        smoke.unk_3C = 0.25f;
        smoke.unk_40 = 0.5f;
        smoke.unk_44 = -0.7f;
        smoke.unk_48 = -0.62f;
        smoke.unk_4C = -5.0f;
        func_151A6F00(&smoke.count, 0, arg1, arg2);
        {
            Vec3f position;

            position = *(Vec3f *)arg0;
            result = func_15149130(0xF, 8, -1, -1, 1, 0, 0xC, arg1, arg2);
            if (result != NULL) {
                func_10022EC0(&result->position, &position, 0xC);
            }
        }
    }
}

extern s32 func_1504697C(Vec3f *, u16, f32, Game71820Hit *);
extern void func_150E83AC(Vec3f *, s16, u8, s32);
void func_151A9834(Vec3f *, f32, f32, f32 *, s32, u8, s32, u8, s32);

void func_150DF334(void *arg0) {
    Vec3f *position;
    Game71820Hit hit;
    u8 flag;
    Vec3f alternate;
    Vec3f start;
    Vec3f result;

    flag = 0;
    position = (Vec3f *)((u8 *)arg0 + 0x28);
    start.x = position->x;
    start.y = position->y + 500.0f;
    start.z = position->z;
    if (func_1504697C(&start, 0, start.y - 1000.0f, &hit) != 0) {
        alternate.x = position->x;
        alternate.y = hit.height;
        alternate.z = position->z;
        flag = 1;
    }
    func_150E83AC(flag ? &alternate : position, (s16)((func_150ADA20() % 62U) + 0x78),
                  *(u8 *)((u8 *)arg0 + 0xC), *(u8 *)((u8 *)arg0 + 1));
    result = *(flag ? &alternate : position);
    result.y += 500.0f;
    func_151A9834(&result, result.y - 1000.0f, 250.0f, &hit.height, (func_150ADA20() % 3U) + 3, 1, 0,
                  *(u8 *)((u8 *)arg0 + 0xC), *(u8 *)((u8 *)arg0 + 1));
}
typedef struct Game10C170Particle {
    Vec3f position;
    f32 field0C;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    s16 field20;
    s16 field22;
    s16 field24;
    u8 field26;
    u8 field27;
    u8 field28;
    u8 field29;
    s16 field2A;
    u8 field2C;
    u8 field2D;
    u8 field2E;
    u8 field2F;
    s32 field30;
    u8 field34;
    f32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
} Game10C170Particle;

f32 func_150ADA68(void);
void *func_15149550(f32 *, u8, u8, u8, u8, s32);

void func_150DF4B8(Vec3f *arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4) {
    Game10C170Particle particle;
    f32 firstScale;
    f32 secondScale;
    s32 count;

    particle.position = *arg0;
    firstScale = func_150ADA68() * 0.5f + 1.0f;
    secondScale = func_150ADA68() * 0.5f + 1.0f;
    particle.field0C = 22.6f * firstScale;
    particle.field14 = 13.786f * firstScale;
    particle.field10 = 57.969f * secondScale;
    particle.field18 = 42.714f * secondScale;
    particle.field1C = 118.763f * secondScale;
    particle.field20 = 0x6231; particle.field22 = 0x1A4D;
    particle.field24 = func_150ADA20() % 151 + 150;
    particle.field26 = 0;
    particle.field27 = 0;
    particle.field28 = 0;
    particle.field29 = 0xFF;
    particle.field2A = 1;
    particle.field2C = func_150ADA20() % 156 + 100;
    particle.field2D = 0xFF;
    particle.field2E = 0;
    particle.field2F = 1;
    particle.field30 = 0;
    particle.field34 = 0xF;
    particle.field38 = 0.0f;
    particle.field3C = 10000.0f;
    particle.field40 = 0.045f;
    particle.field44 = 0.7f;
    func_15149550(&particle.position.x, 10, 0, 0, arg3, arg4);
    count = func_150ADA20() % 3 + 1;
    for (; count > 0; count--) {
        func_15143874(func_150ADA20() & 0xFF, 30.0f, &particle.position.x, &particle.position.z);
        particle.position.x += arg0->x;
        particle.position.z += arg0->z;
        firstScale = func_150ADA68() * 0.5f + 0.75f;
        secondScale = func_150ADA68() * 0.5f + 0.75f;
        particle.field0C = 22.6f * firstScale;
        particle.field14 = 13.786f * firstScale;
        particle.field10 = 57.969f * secondScale;
        particle.field18 = 42.714f * secondScale;
        particle.field1C = 118.763f * secondScale;
        particle.field24 = func_150ADA20() % 151 + 150;
        particle.field2C = func_150ADA20() % 156 + 100;
        particle.field2F = 0;
        func_15149550(&particle.position.x, 10, 0, 0, arg3, arg4);
    }
}
