#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_EE710.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

typedef struct {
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
    u8 pad6B;
    void *owner;
    u8 field70;
    u8 pad71[0x1];
    s16 field72;
    s16 field74;
    u8 pad76[0x6];
} FootParticle;

typedef struct {
    u8 pad0[0x3B];
    u8 channel;
    u8 pad3C[0x110];
    f32 scaleX, scaleY;
    u8 pad154[0x2C];
    f32 height;
    u8 pad184[0x50];
    s32 transform;
} FootActor;

typedef struct {
    u8 unk_0[0x170];
    f32 groundHeight;
} FootDust;

void *func_15132A4C(void *, s32, s32, s32, u8, s32);
void func_1514C2F0(f32, f32, f32, f32, u8, s8, s16, u8, s32, f32, s32, u8);
f32 func_150ADA68(void);

/* Raw callers select foot 0 or 1 and supply the active actor. */
void func_150C1260(FootActor *arg0, u8 arg1) {
    Vec3f position;
    s32 index;
    f32 average;
    FootParticle particle;
    f32 speed;
    f32 cosine;
    f32 sine;
    f32 size;
    s32 count;
    s32 direction;
    FootDust *result;
    u8 angle;

    average = (arg0->scaleX + arg0->scaleY) * 0.5f;
    if (arg0 != NULL && arg0->transform != 0) {
        switch (arg1) {
        case 0:
            index = 0xD;
            break;
        case 1:
            index = 0x11;
            break;
        }
        func_15142314((void *)arg0->transform, index, &position.x);
        func_1514C2F0(position.x, arg0->height, position.z, average * 80.0f, 0, 0x10, 0x10, 0, 0, average * 80.0f * 4.0f, 0, 0xFF);
        func_15165F80(-1, (s32)position.x, (s32)((f32)(s32)arg0->height + 2.0f), (s32)position.z, 0xB, 0x13, 0, 0xFF, 0);
        particle.field56 = 5;
        particle.field50 = 0x29E8;
        particle.field58 = 0;
        particle.field5C = 0;
        particle.field60 = 0xFF;
        particle.field61 = 1;
        particle.field62 = 0;
        particle.field63 = 0;
        particle.field64 = 0;
        particle.field65 = 0;
        particle.field66 = 0;
        particle.field67 = 0;
        particle.field68 = 0;
        particle.field6A = 1;
        particle.owner = arg0;
        particle.field1C = 1.0f;
        particle.field20 = 1.0f;
        particle.field24 = 1.0f;
        particle.field4 = 0.4f;
        particle.field48 = 0.0f;
        particle.field4C = -0.9f;
        particle.field70 = arg0->channel;
        particle.field72 = 0x10;
        particle.field74 = 0xF;
        count = (func_150ADA20() & 7) + 5;
        direction = count - 1;
        if (count != 0) {
            do {
                angle = func_150ADA20() & 0xFF;
                speed = (func_150ADA68() * 0.9f + 0.1f) * 18.0f * average;
                cosine = func_151423D8(angle - 0x40);
                sine = func_151423D8(angle);
                particle.field54 = (func_150ADA20() & 0x1F) + 0xF;
                particle.field28 = average * 80.0f * cosine + position.x;
                particle.field2C = arg0->height + 2.0f;
                particle.field30 = average * 80.0f * sine + position.z;
                particle.field34 = speed * cosine;
                particle.field38 = speed;
                particle.field3C = speed * sine;
                size = (func_150ADA68() * 0.9f + 0.1f) * average * 2.23f;
                particle.field8 = size;
                particle.fieldC = size;
                particle.field0 = size;
                particle.field10 = func_150ADA68() * 360.0f;
                particle.field14 = func_150ADA68() * 360.0f;
                particle.field18 = func_150ADA68() * 360.0f;
                particle.field40 = 25.0f - func_150ADA68() * 50.0f;
                particle.field44 = 25.0f - func_150ADA68() * 50.0f;
                result = func_15132A4C(&particle, 3, 0xFF, 4, 0xFF, 0);
                if (result != NULL) {
                    result->groundHeight = arg0->height;
                }
            } while (direction--);
        }
    }
}
