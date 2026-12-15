#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_E8C10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150BD070
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct GameE8C10Particle {
    f32 field0;
    f32 field4;
    f32 field8;
    f32 fieldC;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    f32 field2C;
    f32 field30;
    f32 field34;
    f32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
    f32 field48;
    f32 field4C;
    s32 field50;
    s16 field54;
    s16 field56;
    u8 field58;
    u8 pad59[0x3];
    s32 field5C;
    u8 field60;
    u8 field61;
    u8 field62;
    u8 field63;
    u8 field64;
    u8 field65;
    u8 field66;
    u8 field67;
    u8 field68;
    u8 pad69[0x1];
    u8 field6A;
    u8 pad6B[0x1];
    s32 field6C;
    u8 field70;
    u8 pad71[0x1];
    s16 field72;
    s16 field74;
    u8 pad76[0x6];
} GameE8C10Particle;

f32 func_150ADA68(void);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
extern f32 D_8009FE94;
extern f32 D_8009FE98;
extern f32 D_8009FE9C;
extern f32 D_8009FEA0;
extern f32 D_8009FEA4;

s32 func_150BB760(u8 *arg0) {
    GameE8C10Particle particle;
    f32 width;
    f32 height;
    f32 sine;
    f32 cosine;
    f32 offsetX;
    f32 offsetZ;

    if (arg0[4] != 0x20) {
        return 1;
    }
    if (arg0 != NULL && *(s32 *)arg0 != 0 && *(s32 *)(arg0 + 0x1D4) != 0) {
        width = *(s16 *)(arg0 + 0xE4);
        height = *(s16 *)(arg0 + 0xE6);
        sine = func_151423D8(*(u16 *)(arg0 + 0x76) >> 8);
        cosine = func_151423D8((*(u16 *)(arg0 + 0x76) >> 8) + 0x40);
        offsetX = *(f32 *)(arg0 + 0x3C) * sine * 0.5f;
        offsetZ = *(f32 *)(arg0 + 0x3C) * cosine * 0.5f;
        particle.field56 = 1;
        particle.field50 = 0x29E9;
        particle.field58 = 0;
        particle.field5C = 0;
        particle.field60 = 0xFF;
        particle.field61 = 1;
        particle.field62 = 0;
        particle.field63 = 2;
        particle.field64 = 0;
        particle.field65 = 0;
        particle.field66 = 0;
        particle.field67 = 0;
        particle.field68 = 0;
        particle.field6A = 1;
        particle.field6C = (s32)arg0;
        particle.field1C = 1.0f;
        particle.field20 = 1.0f;
        particle.field24 = 1.0f;
        particle.field48 = 0.0f;
        particle.field4C = -1.0f;
        particle.field70 = arg0[0x3B];
        particle.field72 = 0x20;
        particle.field74 = 7;
        {
            u8 angle;
            f32 spreadSine;
            f32 spreadCosine;
            f32 distance;
            f32 spreadX;
            f32 spreadZ;
            u8 heading;
            f32 headingSine;
            f32 headingCosine;
            f32 speed;
            f32 velocityX;
            f32 velocityZ;
            f32 size;

            angle = func_150ADA20();
            spreadSine = func_151423D8(angle);
            spreadCosine = func_151423D8(angle - 0x40);
            distance = func_150ADA68() * width;
            spreadX = spreadSine * distance;
            spreadZ = -spreadCosine * distance;
            heading = (*(u16 *)(arg0 + 0x76) >> 8) - (func_150ADA20() & 0x3F) - 0x20;
            headingSine = func_151423D8(heading);
            headingCosine = func_151423D8(heading - 0x40);
            speed = func_150ADA68() * 5.0f + 3.0f;
            velocityX = headingCosine * speed;
            velocityZ = headingSine * speed;
            size = func_150ADA68() * D_8009FE94 + D_8009FE98;
            distance = func_150ADA68() * D_8009FE9C + D_8009FEA0;
            particle.field8 = size;
            particle.fieldC = distance;
            particle.field0 = (size + distance) * 0.5f;
            particle.field10 = func_150ADA68() * 360.0f;
            particle.field14 = func_150ADA68() * 360.0f;
            particle.field18 = func_150ADA68() * 360.0f;
            particle.field28 = *(f32 *)(arg0 + 0x14) + spreadX;
            particle.field2C = *(f32 *)(arg0 + 0x18) + func_150ADA68() * height + 4.0f;
            particle.field30 = *(f32 *)(arg0 + 0x1C) + spreadZ;
            particle.field34 = velocityX + offsetX;
            particle.field38 = func_150ADA68() * 5.0f + 3.0f;
            particle.field3C = velocityZ + offsetZ;
            particle.field40 = 25.0f - func_150ADA68() * 50.0f;
            particle.field44 = 25.0f - func_150ADA68() * 50.0f;
            particle.field54 = (func_150ADA20() & 0x1F) + 0x3C;
            particle.field4 = func_150ADA68() * D_8009FEA4 + 0.25f;
            func_15132A4C(&particle, 3, 0xFF, 0, 0xFF, 0);
        }
    }
}
typedef struct GameE8C10Object {
    s32 unk_00;
    u8 unk_04;
    u8 unk_05[0xF];
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    u8 unk_20[0x1C];
    f32 unk_3C;
    f32 unk_40;
    u8 unk_44[0x32];
    u16 unk_76;
    u8 unk_78[0x40];
    f32 unk_B8;
    u8 unk_BC[0x8];
    f32 unk_C4;
    u8 unk_C8[0x1C];
    s16 unk_E4;
    s16 unk_E6;
    u8 unk_E8[0x64];
    f32 unk_14C;
    f32 unk_150;
    u8 unk_154[0x2C];
    f32 unk_180;
    u32 unk_184;
    u8 unk_188[0x4C];
    s32 unk_1D4;
} GameE8C10Object;

typedef struct GameE8C10EffectPacket {
    u8 pad0[0x80];
    s32 field80;
    u8 pad84[4];
    s16 field88;
    s16 field8A;
    s16 field8C;
    s16 field8E;
    s16 field90;
    s16 field92;
    s16 field94;
    s16 field96;
    s16 field98;
    u8 pad9A[6];
    s8 fieldA0;
    s8 fieldA1;
    s8 fieldA2;
    u8 padA3[5];
} GameE8C10EffectPacket;

void func_1516865C(u8 *, u8, u8, u8, u8);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void *func_151DA6F8(f32 *, f32 *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);

s32 func_150BBB5C(GameE8C10Object *arg0) {
    GameE8C10Particle particle;
    s32 count;
    GameE8C10EffectPacket packet;
    f32 width;
    f32 height;
    s32 total;
    f32 sine;
    f32 cosine;
    s32 alpha;
    s8 j;
    f32 offsetX;
    f32 offsetZ;

    if (arg0->unk_04 != 0x20) {
        return 1;
    }
    if (arg0 != NULL && arg0->unk_00 != 0) {
        width = arg0->unk_E4;
        height = arg0->unk_E6;
        count = (func_150ADA20() & 3) + 6;
        total = (func_150ADA20() & 3) + 0xA;
        sine = func_151423D8(arg0->unk_76 >> 8);
        cosine = func_151423D8((arg0->unk_76 >> 8) + 0x40);
        offsetX = arg0->unk_3C * sine * 0.5f;
        offsetZ = arg0->unk_3C * cosine * 0.5f;
        if (arg0->unk_1D4 != 0) {
            alpha = (u8)(0xFF - ((u8)(arg0->unk_184 >> 5) << 6));
        } else {
            alpha = 0xFF;
        }
        packet.field8A = 0x80;
        packet.field88 = 0;
        packet.field8C = arg0->unk_14;
        packet.field8E = arg0->unk_180 + 60.0f;
        packet.field90 = arg0->unk_1C;
        packet.field92 = width;
        packet.field94 = height;
        packet.field96 = arg0->unk_180;
        packet.fieldA2 = -1;
        packet.fieldA0 = 0x2E;
        packet.field98 = 0x34;
        packet.field80 = alpha;
        packet.fieldA1 = 0;
        func_1516865C((u8 *)&packet, 0xFF, 0xFF, 0xFF, 0xFF);
        func_15168800(&packet, 0xFF, 0);
        particle.field56 = 1;
        particle.field54 = 0x78;
        particle.field50 = 0x29E9;
        particle.field58 = 0;
        particle.field5C = 0;
        particle.field60 = 0xFF;
        particle.field61 = 1;
        particle.field62 = 0;
        particle.field63 = 2;
        particle.field64 = 0;
        particle.field65 = 0;
        particle.field66 = 0;
        particle.field67 = 0;
        particle.field68 = 0;
        particle.field6A = 0;
        particle.field6C = 0;
        particle.field70 = 0;
        particle.field72 = 0x20;
        particle.field74 = 7;
        particle.field4 = 0.4f;
        particle.field1C = 1.0f;
        particle.field20 = 1.0f;
        particle.field24 = 1.0f;
        particle.field48 = 0.0f;
        particle.field4C = -1.5f;
        while (count > 0) {
            u8 angle;
            f32 spreadSine;
            f32 spreadCosine;
            f32 distance;
            f32 spreadX;
            f32 spreadZ;
            u8 heading;
            f32 headingSine;
            f32 headingCosine;
            f32 speed;
            f32 velocityX;
            f32 velocityZ;
            f32 sizeA;
            f32 sizeB;

            angle = func_150ADA20();
            spreadSine = func_151423D8(angle);
            spreadCosine = func_151423D8(angle - 0x40);
            distance = func_150ADA68() * width;
            spreadX = spreadSine * distance;
            spreadZ = -spreadCosine * distance;
            heading = func_150ADA20();
            headingSine = func_151423D8(heading);
            headingCosine = func_151423D8(heading - 0x40);
            speed = func_150ADA68() * 4.0f + 2.0f;
            velocityX = headingCosine * speed;
            velocityZ = headingSine * speed;
            sizeA = func_150ADA68() * 0.03f + 0.03f;
            sizeB = func_150ADA68() * 0.03f + 0.03f;
            particle.field8 = sizeA;
            particle.fieldC = sizeB;
            particle.field0 = (sizeA + sizeB) * 0.5f;
            particle.field10 = func_150ADA68() * 360.0f;
            particle.field14 = func_150ADA68() * 360.0f;
            particle.field18 = func_150ADA68() * 360.0f;
            particle.field28 = arg0->unk_14 + spreadX;
            particle.field2C = arg0->unk_18 + func_150ADA68() * height + 5.0f;
            particle.field30 = arg0->unk_1C + spreadZ;
            particle.field34 = offsetX + velocityX;
            particle.field38 = func_150ADA68() * 7.0f + 13.0f;
            particle.field3C = offsetZ + velocityZ;
            particle.field40 = 25.0f - func_150ADA68() * 50.0f;
            particle.field44 = 25.0f - func_150ADA68() * 50.0f;
            func_15132A4C(&particle, 3, 0xFF, 0, 0xFF, 0);
            count--;
        }
        while (total > 0) {
            f32 position[3];
            f32 velocity[3];
            f32 distance;
            f32 speed;
            s16 angle;
            f32 sine2;
            f32 cosine2;

            distance = func_150ADA68() * width;
            speed = func_150ADA68() * 7.0f + 7.0f;
            angle = func_150ADA20() & 0xFF;
            sine2 = func_151423D8(angle);
            cosine2 = func_151423D8(angle - 0x40);
            position[0] = arg0->unk_14 + sine2 * distance;
            position[1] = arg0->unk_18 + func_150ADA68() * height + 5.0f;
            position[2] = arg0->unk_1C - cosine2 * distance;
            velocity[0] = cosine2 * speed + offsetX;
            velocity[1] = func_150ADA68() * 9.0f + 15.0f;
            velocity[2] = sine2 * speed + offsetZ;
            func_151DA6F8(position, velocity, 1.6f, (func_150ADA20() & 7) + 0x19,
                          (func_150ADA20() & 0x7F) + 0x80,
                          func_150ADA68() * 0.2f * width + 13.0f, (func_150ADA20() & 3) + 2, 0,
                          1.0f, 1.0f, 1, 1, 0, 0x10, 0xF, 0, 0xFF, 0);
            total--;
        }
        particle.field56 = 0;
        particle.field54 = (func_150ADA20() & 0xF) + 0x10;
        particle.field4 = 0.6f;
        particle.field10 = arg0->unk_B8;
        particle.field14 = arg0->unk_40;
        particle.field18 = arg0->unk_C4;
        particle.field50 = 0x39E8;
        particle.field1C = 1.0f;
        particle.field20 = 1.0f;
        particle.field24 = 1.0f;
        particle.field48 = 0.0f;
        particle.field4C = -1.6f;
        particle.field28 = arg0->unk_14;
        particle.field2C = arg0->unk_18;
        particle.field30 = arg0->unk_1C;
        particle.field0 = arg0->unk_14C * 20.0f;
        particle.field8 = arg0->unk_14C * 2.0f;
        particle.field58 = 0;
        particle.field5C = 0;
        particle.field60 = 0xFF;
        particle.field61 = 1;
        particle.field62 = 0;
        particle.fieldC = particle.field8;
        particle.field63 = 0;
        particle.field64 = 0;
        particle.field65 = 0;
        particle.field66 = 0;
        particle.field67 = 0;
        particle.field68 = 0;
        particle.field6A = 0;
        particle.field6C = 0;
        particle.field70 = 0;
        particle.field72 = 0x10;
        particle.field74 = 0xF;
        for (j = 0; j < 2; j++) {
            f32 speed;
            s16 heading;
            s16 pitch;
            f32 headingSine;
            f32 headingCosine;
            f32 pitchSine;
            f32 pitchCosine;
            f32 horizontal;

            speed = arg0->unk_150 * (func_150ADA68() * 30.0f) + 10.0f;
            heading = func_150ADA20() & 0x7F;
            pitch = -0x20 - (func_150ADA20() & 0x1F);
            headingSine = func_151423D8(heading);
            headingCosine = func_151423D8(heading - 0x40);
            pitchSine = func_151423D8(pitch);
            pitchCosine = func_151423D8(pitch - 0x40);
            horizontal = speed * pitchSine;
            particle.field34 = horizontal * headingCosine + offsetX;
            particle.field38 = -speed * pitchCosine;
            particle.field3C = horizontal * headingSine + offsetZ;
            particle.field40 = 30.0f - func_150ADA68() * 60.0f;
            particle.field44 = 30.0f - func_150ADA68() * 60.0f;
            func_15132A4C(&particle, 3, 0xFF, 0, 0xFF, 0);
        }
        func_10010F88(0xAA, 0x6590, 0, 0, 0, arg0->unk_14, arg0->unk_18,
                      arg0->unk_1C, 0xC8, 0x7D0);
    }
}
void *func_151DA6F8(f32 *, f32 *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);

s32 func_150BC488(u8 *arg0) {
    f32 width;
    s32 count;
    s32 ok;
    s32 total;
    s32 n;
    GameE8C10Particle particle;

    if (arg0[4] != 0x20) {
        return 1;
    }
    if (arg0 != NULL && *(s32 *)arg0 != 0) {
        width = *(s16 *)(arg0 + 0xE4);
        count = (func_150ADA20() & 3) + 6;
        particle.field56 = 1;
        particle.field50 = 0x29E9;
        particle.field58 = 0;
        particle.field5C = 0;
        particle.field60 = 0xFF;
        particle.field61 = 1;
        particle.field62 = 0;
        particle.field63 = 2;
        particle.field64 = 0;
        particle.field65 = 0;
        particle.field66 = 0;
        particle.field67 = 0;
        particle.field68 = 0;
        particle.field6A = 0;
        particle.field6C = 0;
        particle.field70 = 0;
        particle.field72 = 0x20;
        particle.field74 = 7;
        ok = 1;
        particle.field1C = 1.0f;
        particle.field20 = 1.0f;
        particle.field24 = 1.0f;
        particle.field4 = 0.4f;
        particle.field48 = 0.0f;
        particle.field4C = -1.5f;
        while (count != 0 && ok != 0) {
            u8 angle;
            f32 spreadSine;
            f32 spreadCosine;
            f32 distance;
            f32 spreadX;
            f32 spreadZ;
            u8 heading;
            f32 headingSine;
            f32 headingCosine;
            f32 speed;
            f32 velocityX;
            f32 velocityZ;
            f32 velocityY;
            f32 sizeA;
            f32 sizeB;

            angle = func_150ADA20();
            spreadSine = func_151423D8(angle);
            spreadCosine = func_151423D8(angle - 0x40);
            distance = func_150ADA68() * width;
            spreadX = spreadSine * distance;
            spreadZ = -spreadCosine * distance;
            heading = func_150ADA20();
            headingSine = func_151423D8(heading);
            headingCosine = func_151423D8(heading - 0x40);
            speed = func_150ADA68() * 4.0f + 4.0f;
            velocityX = headingCosine * speed;
            velocityZ = headingSine * speed;
            velocityY = *(f32 *)(arg0 + 0x20) * 0.05f;
            sizeA = func_150ADA68() * 0.04f + 0.02f;
            sizeB = func_150ADA68() * 0.04f + 0.02f;
            particle.field8 = sizeA;
            particle.fieldC = sizeB;
            particle.field0 = (sizeA + sizeB) * 0.5f;
            particle.field10 = func_150ADA68() * 360.0f;
            particle.field14 = func_150ADA68() * 360.0f;
            particle.field18 = func_150ADA68() * 360.0f;
            particle.field28 = *(f32 *)(arg0 + 0x14) + spreadX;
            particle.field2C = *(f32 *)(arg0 + 0x18);
            particle.field30 = *(f32 *)(arg0 + 0x1C) + spreadZ;
            particle.field34 = velocityX;
            particle.field38 = velocityY;
            particle.field3C = velocityZ;
            particle.field40 = 25.0f - func_150ADA68() * 50.0f;
            particle.field44 = 25.0f - func_150ADA68() * 50.0f;
            particle.field54 = (func_150ADA20() & 0x3F) + 0x64;
            if (func_15132A4C(&particle, 3, 0xFF, 0, 0xFF, 0) == NULL) {
                ok = 0;
            }
            count--;
        }
        {
            n = (func_150ADA20() & 3) + 2;
            for (; n > 0; n--) {
                f32 position[3];
                f32 velocity[3];
                f32 speed;
                s16 angle;
                f32 sine;
                f32 cosine;

                speed = func_150ADA68() * 7.0f + 7.0f;
                angle = func_150ADA20() & 0xFF;
                sine = func_151423D8(angle);
                cosine = func_151423D8(angle - 0x40);
                position[0] = *(f32 *)(arg0 + 0x14);
                position[1] = *(f32 *)(arg0 + 0x18) + func_150ADA68() * 5.0f;
                position[2] = *(f32 *)(arg0 + 0x1C);
                velocity[0] = cosine * speed;
                velocity[1] = 0.0f;
                velocity[2] = sine * speed;
                func_151DA6F8(position, velocity, 1.6f, (func_150ADA20() & 7) + 0x19,
                              (func_150ADA20() & 0x7F) + 0x80,
                              func_150ADA68() * 0.2f * width + 5.0f, (func_150ADA20() & 1) + 2, 0,
                              1.0f, 1.0f, 1, 1, 0, 0x10, 0xF, 0, 0xFF, 0);
            }
        }
        total = (func_150ADA20() & 1) + (func_150ADA20() & 1);
        if (total != 0) {
            s8 j;

            particle.field56 = 0;
            particle.field54 = (func_150ADA20() & 0xF) + 0x10;
            particle.field4 = 0.6f;
            particle.field10 = *(f32 *)(arg0 + 0xB8);
            particle.field14 = *(f32 *)(arg0 + 0x40);
            particle.field18 = *(f32 *)(arg0 + 0xC4);
            particle.field50 = 0x39E8;
            particle.field1C = 1.0f;
            particle.field20 = 1.0f;
            particle.field24 = 1.0f;
            particle.field48 = 0.0f;
            particle.field4C = -1.6f;
            particle.field28 = *(f32 *)(arg0 + 0x14);
            particle.field2C = *(f32 *)(arg0 + 0x18);
            particle.field30 = *(f32 *)(arg0 + 0x1C);
            particle.field0 = *(f32 *)(arg0 + 0x14C) * 20.0f;
            particle.field8 = *(f32 *)(arg0 + 0x14C) * 2.0f;
            particle.field58 = 0;
            particle.field5C = 0;
            particle.field60 = 0xFF;
            particle.field61 = 1;
            particle.field62 = 0;
            particle.fieldC = particle.field8;
            particle.field63 = 0;
            particle.field64 = 0;
            particle.field65 = 0;
            particle.field66 = 0;
            particle.field67 = 0;
            particle.field68 = 0;
            particle.field6A = 0;
            particle.field6C = 0;
            particle.field70 = 0;
            particle.field72 = 0x10;
            particle.field74 = 0xF;
            for (j = 0; j < total; j++) {
                f32 speed;
                s16 heading;
                s16 pitch;
                f32 headingSine;
                f32 headingCosine;
                f32 pitchSine;
                f32 pitchCosine;
                f32 horizontal;

                speed = func_150ADA68() * 5.0f + 8.0f;
                heading = func_150ADA20() & 0x7F;
                pitch = 0x20 - (func_150ADA20() & 0x3F);
                headingSine = func_151423D8(heading);
                headingCosine = func_151423D8(heading - 0x40);
                pitchSine = func_151423D8(pitch);
                pitchCosine = func_151423D8(pitch - 0x40);
                horizontal = speed * pitchSine;
                particle.field34 = horizontal * headingCosine;
                particle.field38 = -speed * pitchCosine;
                particle.field3C = horizontal * headingSine;
                particle.field40 = 30.0f - func_150ADA68() * 60.0f;
                particle.field44 = 30.0f - func_150ADA68() * 60.0f;
                func_15132A4C(&particle, 3, 0xFF, 0, 0xFF, 0);
            }
        }
    }
}
s32 func_150BCBBC(u8 *arg0) {
    f32 width;
    f32 height;
    s32 count;
    s32 ok;
    GameE8C10Particle particle;

    if (arg0[4] != 0x20) {
        return 1;
    }
    if (arg0 != NULL && *(s32 *)arg0 != 0) {
        width = *(s16 *)(arg0 + 0xE4);
        height = *(s16 *)(arg0 + 0xE6);
        count = func_150ADA20() & 1;
        particle.field56 = 1;
        particle.field54 = 0x96;
        particle.field50 = 0x29E9;
        particle.field58 = 0;
        particle.field5C = 0;
        particle.field60 = 0xFF;
        particle.field61 = 1;
        particle.field62 = 0;
        particle.field63 = 2;
        particle.field64 = 0;
        particle.field65 = 0;
        particle.field66 = 0;
        particle.field67 = 0;
        particle.field68 = 0;
        particle.field6A = 0;
        particle.field6C = 0;
        particle.field70 = 0;
        particle.field72 = 0x20;
        particle.field74 = 7;
        ok = 1;
        particle.field1C = 1.0f;
        particle.field20 = 1.0f;
        particle.field24 = 1.0f;
        particle.field4 = 0.3f;
        particle.field48 = 0.0f;
        particle.field4C = -1.0f;
        while (count != 0 && ok != 0) {
            u8 angle;
            f32 spreadSine;
            f32 spreadCosine;
            f32 distance;
            f32 spreadX;
            f32 spreadZ;
            f32 sizeA;
            s32 heading;
            f32 headingSine;
            f32 headingCosine;
            f32 speed;
            f32 velocityX;
            f32 velocityZ;

            angle = func_150ADA20();
            spreadSine = func_151423D8(angle);
            spreadCosine = func_151423D8(angle - 0x40);
            distance = func_150ADA68() * width;
            spreadX = spreadSine * distance;
            spreadZ = -spreadCosine * distance;
            distance = func_150ADA68() * 0.03f + 0.01f;
            sizeA = func_150ADA68() * 0.03f + 0.01f;
            if (func_150ADA20() & 1) {
                heading = (u8)((*(u16 *)(arg0 + 0x76) >> 8) + (s32)(8 - (func_150ADA20() & 0xF)));
            } else {
                heading = (u8)((*(u16 *)(arg0 + 0x76) >> 8) + (s32)(8 - (func_150ADA20() & 0xF)) - 0x80);
            }
            headingSine = func_151423D8(heading);
            headingCosine = func_151423D8(heading - 0x40);
            speed = func_150ADA68() * 5.0f + 3.0f;
            velocityX = headingCosine * speed;
            velocityZ = headingSine * speed;
            particle.field8 = distance;
            particle.fieldC = sizeA;
            particle.field0 = (distance + sizeA) * 0.5f;
            particle.field10 = func_150ADA68() * 360.0f;
            particle.field14 = func_150ADA68() * 360.0f;
            particle.field18 = func_150ADA68() * 360.0f;
            particle.field28 = *(f32 *)(arg0 + 0x14) + spreadX;
            particle.field2C = *(f32 *)(arg0 + 0x18) + func_150ADA68() * height + 4.0f;
            particle.field30 = *(f32 *)(arg0 + 0x1C) + spreadZ;
            particle.field34 = velocityX;
            particle.field38 = func_150ADA68() * 5.0f + 3.0f;
            particle.field3C = velocityZ;
            particle.field40 = 25.0f - func_150ADA68() * 50.0f;
            particle.field44 = 25.0f - func_150ADA68() * 50.0f;
            if (func_15132A4C(&particle, 3, 0xFF, 0, 0xFF, 0) == NULL) {
                ok = 0;
            }
            count--;
        }
    }
}
extern f32 D_8009FEF8;

s32 func_150BCFB8(void *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4) {
    f32 temp_fv0;
    f32 temp_fv1;

    *(f32 *)((u8 *)arg0 + 0x3C) = (f32) ((*(f32 *)((u8 *)arg0 + 0x10) * D_8009FEF8) + arg4);
    if (-2.0f < (temp_fv0 = *(f32 *)((u8 *)arg0 + 0x48))) {
        *(f32 *)((u8 *)arg0 + 0x44) = 0.0f;
        *(s32 *)((u8 *)arg0 + 0x60) = (s32) (*(s32 *)((u8 *)arg0 + 0x60) & ~0x6F);
        *(f32 *)((u8 *)arg0 + 0x48) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x4C) = 0.0f;
    } else {
        temp_fv1 = *(f32 *)((u8 *)arg0 + 0x14);
        *(f32 *)((u8 *)arg0 + 0x44) = (f32) (*(f32 *)((u8 *)arg0 + 0x44) * temp_fv1);
        *(f32 *)((u8 *)arg0 + 0x48) = (f32) (-temp_fv0 * temp_fv1);
        *(f32 *)((u8 *)arg0 + 0x4C) = (f32) (*(f32 *)((u8 *)arg0 + 0x4C) * temp_fv1);
        *(f32 *)((u8 *)arg0 + 0x50) = (f32) (*(f32 *)((u8 *)arg0 + 0x50) * temp_fv1);
        *(f32 *)((u8 *)arg0 + 0x54) = (f32) (*(f32 *)((u8 *)arg0 + 0x54) * temp_fv1);
        *(f32 *)((u8 *)arg0 + 0x58) = (f32) (*(f32 *)((u8 *)arg0 + 0x58) * temp_fv1);
    }
    return 1;
}
typedef struct GameE8C10Zone {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0x2E];
} GameE8C10Zone;

typedef struct GameE8C10Spawn {
    f32 field00;
    f32 field04;
    f32 field08;
    f32 field0C;
    Vec3f angles;
    Vec3f scale;
    Vec3f position;
    Vec3f velocity;
    Vec3f field40;
    f32 field4C;
    s32 field50;
    s16 field54;
    s16 field56;
    u8 field58;
    u8 pad59[0x3];
    s32 field5C;
    u8 field60;
    u8 field61;
    u8 field62;
    u8 field63;
    u8 field64;
    u8 field65;
    u8 field66;
    u8 field67;
    u8 field68;
    s8 field69;
    u8 field6A;
    u8 pad6B;
    s32 field6C;
    u8 field70;
    u8 pad71;
    s16 field72;
    s16 field74;
    u8 pad76[0x2];
    s32 field78;
    u8 pad7C[0x4];
} GameE8C10Spawn;

typedef struct GameE8C10Smoke {
    s32 field00;
    s32 field04;
    s16 field08;
    s16 field0A;
    s32 field0C;
    s32 field10;
    u8 field14;
    u8 field15;
    u8 field16;
    u8 field17;
    u8 field18;
    u8 field19;
    u8 field1A;
    u8 field1B;
    u8 field1C;
    u8 field1D;
    s16 field1E;
    s16 field20;
    s16 field22;
    f32 field24;
    f32 field28;
    f32 field2C;
    Vec3f position;
    Vec3f field3C;
    Vec3f velocity;
    f32 field54;
    s32 flags;
    s32 field5C;
    u8 field60;
    u8 field61;
    u8 field62;
    s8 field63;
    s8 field64;
    u8 field65;
    u8 field66;
    u8 pad67;
    s16 field68;
    u8 pad6A[0x2];
    f32 field6C;
} GameE8C10Smoke;

typedef struct GameE8C10SmokeObject {
    u8 padding[0xA8];
    f32 scale;
} GameE8C10SmokeObject;

extern GameE8C10Zone *D_800D3098;
extern Vec3f D_800A5480;
void *func_10022EC0(void *, const void *, u32);
void func_15143794(s16, s16, f32, void *);
void func_1514470C(void *, Vec3f *);
void *func_1513264C(void *, s32, s32, void *, s32, u8, s32);
void func_151D5334(void *, f32, f32, f32, u8, u8, s32);

#if 0 /* CONKER_DEFERRED_CANDIDATE func_150BD070 CURRENT (325) */
void func_150BD070(u8 owner, s32 list) {
    GameE8C10Zone *zones[2];
    const u8 ids[2] = { 0x4C, 0x4D };

    zones[0] = &D_800D3098[ids[0]];
    zones[1] = &D_800D3098[ids[1]];
    {
        GameE8C10Spawn spark;
        s16 count;

        count = (func_150ADA20() % 9) + 13;
        spark.field00 = 1.0f;
        spark.field04 = 1.0f;
        spark.scale.x = 1.0f;
        spark.scale.y = 1.0f;
        spark.scale.z = 1.0f;
        spark.field40.y = 0.0f;
        spark.field50 = 0x12DE8;
        spark.field56 = 1;
        spark.field58 = 0;
        spark.field5C = 0;
        spark.field60 = 0xFF;
        spark.field61 = 8;
        spark.field62 = 0;
        spark.field63 = 0;
        spark.field64 = 0;
        spark.field65 = 0;
        spark.field66 = 0;
        spark.field67 = 0;
        spark.field68 = 2;
        spark.field69 = -1;
        spark.field6A = 2;
        spark.field6C = 0;
        spark.field70 = 0;
        spark.field72 = 0xC;
        spark.field74 = 0x15;
        spark.field78 = 0;
        while (count > 0) {
            spark.field54 = (func_150ADA20() % 26) + 40;
            spark.field08 = spark.field0C = (func_150ADA68() * 0.24700001f) + 0.20300001f;
            spark.angles.x = func_150ADA68() * 360.0f;
            spark.angles.y = func_150ADA68() * 360.0f;
            spark.angles.z = func_150ADA68() * 360.0f;
            spark.field40.x = (func_150ADA68() * 45.466003f) + -22.733002f;
            spark.field40.z = (func_150ADA68() * 45.466003f) + -22.733002f;
            func_1514470C(zones[func_150ADA20() & 1], &spark.position);
            func_15143794((func_150ADA20() % 31) - 84, (func_150ADA20() % 26) - 45,
                          (func_150ADA68() * 21.800001f) + 30.2f, &spark.velocity);
            spark.field4C = (func_150ADA68() * 1.1290001f) + -1.909f;
            func_1513264C(&spark, 3, 0xFF, NULL, 0, owner, list);
            count--;
        }
        {
            GameE8C10Smoke smoke;
            f32 scale;
            GameE8C10SmokeObject *object;
            Vec3f position;
            Vec3f origin;

            count = (func_150ADA20() % 9) + 17;
            smoke.field00 = 0x200005;
            smoke.field04 = 0;
            smoke.field08 = 0x5103;
            smoke.field0C = 0;
            smoke.field10 = 0;
            smoke.field14 = 0xD4;
            smoke.field15 = 0xAA;
            smoke.field16 = 8;
            smoke.field17 = 0xFF;
            smoke.field18 = 0x15;
            smoke.field19 = 4;
            smoke.field1A = 0;
            smoke.field1C = 0xFF;
            smoke.field1D = 0x6C;
            smoke.field1E = 0x23;
            smoke.field20 = 7;
            smoke.field24 = 1.012537f;
            smoke.field3C = D_800A5480;
            smoke.flags = 7 | ((func_150ADA20() & 1) ? 0x40 : 0) | ((func_150ADA20() & 1) ? 0x80 : 0) | 0xCE00 | 0x20000 | 0x800000;
            smoke.field5C = 0;
            smoke.field60 = 8;
            smoke.field61 = 6;
            smoke.field62 = 0x10;
            smoke.field63 = -1;
            smoke.field64 = -1;
            smoke.field65 = 0;
            smoke.field66 = 0xFF;
            smoke.field68 = 0;
            smoke.field6C = 0.0f;
            scale = 0.917015f;
            while (count > 0) {
                smoke.field22 = smoke.field0A = (func_150ADA20() % 31) + 30;
                smoke.field1B = (func_150ADA20() % 101) + 155;
                smoke.field28 = smoke.field2C = (func_150ADA68() * 755.0f) + 1262.0f;
                func_1514470C(zones[func_150ADA20() & 1], &smoke.position);
                func_15143794((func_150ADA20() % 41) - 89, (func_150ADA20() % 51) - 64,
                              (func_150ADA68() * 45.600002f) + 18.800001f, &smoke.velocity);
                smoke.field54 = (func_150ADA68() * 0.559f) + -0.777f;
                object = func_15130280(&smoke, 1, NULL, 4, owner, list);
                if (object != NULL) {
                    func_10022EC0(&object->scale, &scale, sizeof(scale));
                }
                count--;
            }
            position.x = zones[0]->x;
            position.y = zones[0]->y;
            position.z = zones[0]->z;
            func_151D5334(&position, 0.0f, 1000.0f, 0.001f, 5, owner, list);
            origin.x = zones[0]->x;
            origin.y = zones[0]->y;
            origin.z = zones[0]->z;
            func_151D5404(&origin, 506.0f, 1013.0f, 0.0009871669f, 15, 20, owner, list);
        }
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_150BD070 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_E8C10/func_150BD070.s")
f32 func_150ADA68(void);
void func_15143134(f32 *, f32 *, s32);
void func_1514C470(f32, f32, f32, f32, f32, f32, f32, s32, s32, f32, s32, u8);
extern f32 D_8009FF40[12];
extern f32 D_8009FF70[12];
extern f32 D_8009FFA0[12];

void func_150BD740(u8 *arg0, u8 arg1, s32 arg2) {
    f32 pointsA[12];
    f32 pointsB[12];
    f32 pointsC[12];
    s32 i;
    f32 direction1[3];
    f32 direction0[3];
    f32 *start0;
    f32 *end0;
    f32 width0;
    f32 *start1;
    f32 *end1;
    f32 width1;

    if (arg0 != 0) {
        if (*(s32 *)(arg0 + 0x1D4) != 0) {
            for (i = 0; i < 4; i++) {
                func_15143134(&D_8009FF40[i * 3], &pointsA[i * 3], *(s32 *)(arg0 + 0x1D4));
                func_15143134(&D_8009FF70[i * 3], &pointsB[i * 3], *(s32 *)(arg0 + 0x1D4));
                func_15143134(&D_8009FFA0[i * 3], &pointsC[i * 3], *(s32 *)(arg0 + 0x1D4));
            }
            direction0[0] = pointsC[6] - pointsB[6];
            direction0[1] = pointsC[7] - pointsB[7];
            direction0[2] = pointsC[8] - pointsB[8];
            start0 = &pointsA[6];
            end0 = &pointsA[9];
            width0 = (func_150ADA68() * 6.0f) + 14.0f;
            func_1514C470(start0[0], start0[1], start0[2], end0[0], end0[1], end0[2],
                           width0, 0xD, 0, 0.0f, (s32)direction0, arg1);
            direction1[0] = pointsC[9] - pointsB[9];
            direction1[1] = pointsC[10] - pointsB[10];
            direction1[2] = pointsC[11] - pointsB[11];
            start1 = &pointsA[9];
            end1 = &pointsA[0];
            width1 = (func_150ADA68() * 6.0f) + 14.0f;
            func_1514C470(start1[0], start1[1], start1[2], end1[0], end1[1], end1[2],
                           width1, 0xD, 0, 0.0f, (s32)direction1, arg1);
        }
    }
}
f32 func_150ADA68(void);
extern f32 D_8009FFD0, D_8009FFD4, D_8009FFD8, D_8009FFDC, D_8009FFE0, D_8009FFE4;

typedef struct GameE8C10Emission {
    s32 zero, enabled, flags, kind, field10, field14, field18;
    u8 byte1C, byte1D;
    u8 pad1E[6];
    f32 angle, dx, dy, dz, speed, height;
    u8 mode, category, alpha, random;
    u8 pad40[4];
    f32 x, y, z;
    s16 count, one;
    s32 active;
    u8 pad58;
    u8 variant;
} GameE8C10Emission;

s32 func_150BD954(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   f32 arg5, f32 arg6, f32 arg7, s32 arg8, s32 arg9,
                   f32 arg10, s32 arg11, f32 arg12, f32 *arg13, u8 arg14) {
    f32 *direction;
    f32 scale;
    GameE8C10Emission emission;

    emission.enabled = 1;
    emission.flags = 0x160600;
    emission.zero = 0;
    emission.kind = 3;
    emission.field10 = 0x10;
    emission.field14 = 0x80;
    emission.field18 = 0x20;
    emission.byte1C = 0;
    emission.byte1D = 9;
    emission.active = 1;
    emission.one = 1;
    emission.x = arg2;
    emission.y = arg3;
    emission.height = arg3;
    emission.category = 9;
    emission.alpha = 0xFF;
    emission.mode = 8;
    emission.z = arg4;
    direction = arg13;
    scale = ((func_150ADA68() * 127.0f) + 85.0f) * D_8009FFD0;
    emission.dx = direction[0] * scale;
    emission.dy = direction[1] * scale;
    emission.dz = direction[2] * scale;
    emission.random = (func_150ADA20() % 86U) + 0xB4;
    emission.variant = (func_150ADA20() & 3) + 3;
    emission.count = (func_150ADA20() % 31U) + 0x27;
    emission.angle = ((func_150ADA68() * D_8009FFD4) + D_8009FFD8) * D_8009FFDC;
    emission.speed = ((func_150ADA68() * 356.0f) + D_8009FFE0) * D_8009FFE4;
    func_15147DA0(&emission.x, &emission.angle, 0, 1, 0xB, 0, 0, 0, 0, 0, 0, &emission.zero, 0, arg14, 1);
    return 1;
}
s32 func_150BDB3C(void *arg0) {
    s32 temp_t6;
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)arg0 + 0x98);
    temp_t6 = *(s16 *)((u8 *)arg0 + 0x1C) * 8;
    if (temp_t6 < (s32) *(u8 *)((u8 *)temp_v0 + 0x1B)) {
        *(u8 *)((u8 *)temp_v0 + 0x1B) = (u8) temp_t6;
    }
    return 1;
}
