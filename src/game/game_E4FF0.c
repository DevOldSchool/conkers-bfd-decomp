#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_E4FF0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_radial_queue_render_groups.md
 */

typedef struct GameE4FF0Owner {
    u8 pad0[0x14];
    Vec3f position;
    u8 pad20[0x1C];
    f32 field3C;
    f32 field40;
    u8 pad44[0x32];
    u16 field76;
    u8 pad78[0x40];
    f32 fieldB8;
    u8 padBC[8];
    f32 fieldC4;
    u8 padC8[0x84];
    f32 field14C;
    f32 field150;
    u8 pad154[0x30];
    s32 field184;
    u8 pad188[0x4C];
    s32 field1D4;
} GameE4FF0Owner;

typedef struct GameE4FF0Particle {
    f32 size;
    f32 field4;
    f32 width;
    f32 height;
    Vec3f angles;
    Vec3f scale;
    Vec3f position;
    Vec3f velocity;
    Vec3f acceleration;
    f32 field4C;
    s32 flags;
    s16 life;
    s16 kind;
    u8 field58;
    u8 pad59[3];
    s32 field5C;
    u8 bytes60[9];
    u8 pad69;
    u8 field6A;
    u8 pad6B;
    s32 field6C;
    u8 field70;
    u8 pad71;
    s16 field72;
    s16 field74;
    u8 pad76[6];
} GameE4FF0Particle;

typedef struct GameE4FF0Packet {
    Vec3f position;
    f32 floats[6];
    s16 shorts[10];
    u8 bytes38[4];
    s32 words3C[6];
    u8 bytes54[4];
    s32 words58[9];
    u8 bytes7C[4];
    s16 shorts80[2];
    s32 field84;
} GameE4FF0Packet;

void func_150B82D0(f32 *, f32 *, f32 *, f32 *, u8, s32);
void func_150B85C0(Vec3f *, f32 *, f32 *, u8, s32);
void func_15143134(f32 *, f32 *, s32);
void func_1504715C(void *, void *);
s32 func_15046C80(Vec3f *, u16, f32, void *);
void func_1514C678(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, s32, u8);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
void func_15151A38(GameE4FF0Packet *, u8, s32);
f32 func_150ADA68(void);
f32 sqrtf(f32);
f32 fabsf(f32);
#pragma intrinsic(sqrtf, fabsf)
extern Vec3f D_8009FD30;
extern Vec3f D_8009FD3C;
extern Vec3f D_8009FD48;
extern f32 D_8009FD54;
extern f32 D_8009FD58;
extern f32 D_8009FD5C;
extern f32 D_8009FD60;
extern f32 D_8009FD64;

void func_150B7B40(GameE4FF0Owner *arg0, u8 arg1, s32 arg2) {
    Vec3f targets[2];
    Vec3f origin;
    f32 speed;
    f32 sinYaw;
    f32 cosYaw;
    f32 sinPitch;
    f32 cosPitch;
    GameE4FF0Particle particle;
    f32 sinA;
    f32 cosA;
    f32 scaleA;
    f32 scaleB;
    f32 offsetX;
    f32 offsetZ;
    Vec3f pos;
    f32 height;
    f32 radius;
    f32 ratio;
    Vec3f b;
    Vec3f c;
    f32 hit[12];
    Vec3f probe;

    if (arg0 == NULL) {
        return;
    }
    if (arg0->field1D4 != 0) {
        func_15142314((void *)arg0->field1D4, 4, &targets[0].x);
        func_15142314((void *)arg0->field1D4, 5, &targets[1].x);
        func_15142314((void *)arg0->field1D4, 0, &origin.x);
    } else {
        origin.x = arg0->position.x;
        origin.y = arg0->position.y;
        origin.z = arg0->position.z;
        targets[0].x = origin.x + 20.0f;
        targets[0].y = origin.y + 130.0f;
        targets[0].z = origin.z;
        targets[1].x = origin.x - 20.0f;
        targets[1].y = origin.y + 130.0f;
        targets[1].z = origin.z;
    }
    sinA = func_151423D8(arg0->field76 >> 8);
    cosA = func_151423D8((arg0->field76 >> 8) + 0x40);
    offsetX = arg0->field3C * sinA;
    offsetZ = arg0->field3C * cosA;
    {
        s32 matrix;

        if (arg0->field1D4 != 0) {
            matrix = arg0->field1D4 + 0x80;
            func_15143134(&D_8009FD30.x, &pos.x, matrix);
            func_15143134(&D_8009FD3C.x, &b.x, matrix);
            func_15143134(&D_8009FD48.x, &c.x, matrix);
            {
                f32 dx;
                f32 dz;

                height = fabsf(pos.y - b.y);
                dx = c.x - b.x;
                dz = c.z - b.z;
                radius = sqrtf(dx * dx + dz * dz);
            }
        } else {
            func_1515C244(arg0, &pos, &radius, &height);
        }
    }
    if (radius != 0) {
        ratio = height / radius;
    } else {
        ratio = 1.0f;
    }
    func_150B82D0(&pos, &height, &radius, &ratio, arg1, arg2);
    func_150B85C0(&pos, &height, &radius, arg1, arg2);
    {
        s16 yaw;
        s16 pitch;
        f32 horiz;
        s8 i;
        f32 scale;
        GameE4FF0Packet packet;

        probe.x = pos.x;
        probe.y = pos.y + 100.0f;
        probe.z = pos.z;
        func_1504715C(hit, arg0);
        if (func_15046C80(&probe, 0, pos.y - 2000.0f, hit) != 0) {
            probe.y = hit[0];
            func_1514C678(probe.x, probe.y + 31.0f, probe.z, radius, 0, 0xFF, (func_150ADA20() % 11U) + 30, 0x19, 0, 0.0f, 0, arg1);
        }
        particle.kind = 0;
        particle.life = 300;
        particle.field4 = D_8009FD54;
        particle.angles.x = arg0->fieldB8;
        particle.angles.y = arg0->field40;
        particle.angles.z = arg0->fieldC4;
        particle.scale.x = 1.0f;
        particle.scale.y = 1.0f;
        particle.scale.z = 1.0f;
        particle.flags = 0x197D;
        particle.field58 = 0;
        particle.field5C = 0;
        particle.bytes60[0] = 0xFF;
        particle.bytes60[1] = 1;
        particle.bytes60[2] = 0;
        particle.bytes60[3] = 1;
        particle.bytes60[4] = 0;
        particle.bytes60[5] = 1;
        particle.bytes60[6] = 0;
        particle.bytes60[7] = 0;
        particle.bytes60[8] = 0;
        particle.field6A = 0;
        particle.field6C = 0;
        particle.field70 = 0;
        particle.field72 = 1;
        particle.field74 = 0xFF;
        particle.acceleration.z = 0.0f;
        particle.field4C = D_8009FD58;
        scaleA = arg0->field14C;
        if (scaleA > 1.0f) {
            scaleA = 1.0f;
        }
        if (scaleA < 0.5f) {
            scaleA = 0.5f;
        }
        scaleB = arg0->field150;
        if (scaleB > 1.0f) {
            scaleB = 1.0f;
        }
        if (scaleB < 0.5f) {
            scaleB = 0.5f;
        }
        particle.size = (28.0f * scaleB + 28.0f * scaleA) * 0.5f;
        particle.width = 3.0f * scaleA;
        particle.height = 3.0f * scaleB;
        for (i = 0; i < 2; i++) {
            speed = func_150ADA68() * 30.0f * arg0->field150 + 10.0f;
            yaw = func_150ADA20() & 0x7F;
            pitch = -0x20 - (func_150ADA20() & 0x1F);
            sinYaw = func_151423D8(yaw);
            cosYaw = func_151423D8(yaw - 0x40);
            sinPitch = func_151423D8(pitch);
            cosPitch = func_151423D8(pitch - 0x40);
            horiz = speed * sinPitch;
            particle.position = targets[i];
            particle.velocity.x = horiz * cosYaw + offsetX;
            particle.velocity.y = -speed * cosPitch;
            particle.velocity.z = horiz * sinYaw + offsetZ;
            particle.acceleration.x = 30.0f - func_150ADA68() * 60.0f;
            particle.acceleration.y = 30.0f - func_150ADA68() * 60.0f;
            func_15132A4C(&particle, 3, 2, 0, arg1, 0);
            scale = ((arg0->field14C + arg0->field150) * 0.5f) / D_8009FD5C;
            packet.position = targets[i];
            packet.floats[0] = 3.0f * scale;
            packet.floats[1] = 3.0f * scale;
            packet.floats[2] = D_8009FD60;
            packet.floats[3] = D_8009FD64;
            packet.floats[4] = 15.0f * scale;
            packet.floats[5] = 10.0f * scale;
            packet.shorts[0] = 4;
            packet.shorts[1] = 4;
            packet.shorts[2] = 0;
            packet.shorts[3] = 0xFF;
            packet.shorts[4] = -0x3F;
            packet.shorts[5] = 0x4B;
            packet.shorts[6] = 3;
            packet.shorts[7] = 3;
            packet.shorts[8] = 0x32;
            packet.shorts[9] = 0x14;
            packet.bytes38[0] = 1;
            packet.bytes38[1] = 0x21;
            packet.bytes38[2] = 0x48;
            packet.words3C[0] = 1;
            packet.words3C[1] = 0;
            packet.words3C[2] = 0;
            packet.words3C[3] = 0;
            packet.words3C[4] = 0;
            packet.words3C[5] = 0;
            packet.bytes54[0] = 0;
            packet.bytes54[1] = 0x9B;
            packet.bytes54[2] = 0x64;
            packet.words58[0] = 3;
            packet.words58[1] = 0xFF;
            packet.words58[2] = 0;
            packet.words58[3] = 0x220005;
            packet.words58[4] = 0x1D0600;
            packet.words58[5] = 1;
            packet.words58[6] = 0x3B;
            packet.words58[7] = 0x80;
            packet.words58[8] = 0x20;
            packet.bytes7C[0] = 0;
            packet.bytes7C[1] = 7;
            packet.shorts80[0] = 0xA;
            packet.shorts80[1] = 0x19;
            packet.field84 = arg0->field184;
            func_15151A38(&packet, arg1, arg2);
        }
    }
}
f32 func_150ADA68(void);
void func_15143794(s16, s16, f32, void *);
struct Game1B7870Vector;
void *func_1518A3C0(struct Game1B7870Vector *, struct Game1B7870Vector *, f32, struct Game1B7870Vector *, struct Game1B7870Vector *, f32, f32, u8, s16, u8, s32, u8, s32);

void func_150B82D0(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, u8 arg4, s32 arg5) {
    s16 yaw;
    s16 pitch;
    f32 position[3];
    f32 rotation[3];
    f32 velocity[3];
    f32 acceleration[3];
    s32 count;

    count = (func_150ADA20() % 26U) + 0x23;
    if (count > 0) {
        do {
            yaw = func_150ADA20() & 0xFF;
            pitch = (func_150ADA20() % 61U) - 0x3F;
            func_15143794(yaw, pitch, *arg2, position);
            position[1] *= *arg3;
            position[0] += arg0[0];
            position[1] += arg0[1];
            position[2] += arg0[2];
            rotation[0] = func_150ADA68() * 360.0f;
            rotation[1] = func_150ADA68() * 360.0f;
            rotation[2] = func_150ADA68() * 360.0f;
            func_15143794(yaw, pitch,
                           (func_150ADA68() * 1221.0f + 1806.0f) * 0.00999999978f,
                           velocity);
            acceleration[0] = (func_150ADA68() * 3140.0f + -1570.0f) * 0.00999999978f;
            acceleration[1] = 0.0f;
            acceleration[2] = (func_150ADA68() * 3140.0f + -1570.0f) * 0.00999999978f;
            func_1518A3C0(position, rotation,
                           (func_150ADA68() * 104.0f + 78.0f) * 0.001f,
                           velocity, acceleration,
                           (func_150ADA68() * 633.0f + -1064.0f) * 0.001f,
                           0.94253397f, 1, (func_150ADA20() % 51U) + 0x4B,
                           0, 0, 0xFF, 1);
            count--;
        } while (count != 0);
    }
}

typedef struct GameE4FF0Descriptor {
    s32 flags;
    s32 field4;
    s16 field8;
    s16 fieldA;
    s32 fieldC;
    s32 field10;
    u8 color14[4];
    u8 color18[4];
    u8 alpha;
    u8 kind;
    s16 field1E;
    s16 field20;
    s16 field22;
    f32 field24;
    f32 field28;
    f32 field2C;
    Vec3f position;
    Vec3f velocity;
    Vec3f acceleration;
    f32 field54;
    s32 field58;
    s32 field5C;
    u8 field60;
    u8 field61;
    s8 field62;
    s8 field63;
    s8 field64;
    s8 field65;
    u8 pad66[0xA];
} GameE4FF0Descriptor;

void *func_15130374(s32, u8, s32, u8, s32);
extern f32 D_8009FD88;

void func_150B85C0(Vec3f *arg0, f32 *arg1, f32 *arg2, u8 arg3, s32 arg4) {
    GameE4FF0Descriptor descriptor;
    s32 second;
    s32 first;

    descriptor.kind = 0x29;
    descriptor.field8 = 0xE03;
    descriptor.flags = 0x200005;
    descriptor.field4 = 0;
    descriptor.fieldA = (func_150ADA20() % 11U) + 0x23;
    descriptor.fieldC = 0;
    descriptor.field10 = 0;
    descriptor.color18[0] = 0xB0;
    descriptor.color18[1] = 0xA0;
    descriptor.color18[2] = 0x2A;
    descriptor.color14[0] = 0x40;
    descriptor.color14[1] = 0xB;
    descriptor.color14[2] = 0x6A;
    descriptor.color14[3] = 0xFF;
    descriptor.color18[3] = (func_150ADA20() % 51U) + 0x64;
    descriptor.alpha = 0xFF;
    descriptor.field60 = 3;
    descriptor.field61 = 3;
    descriptor.field28 = *arg2 * 20.0f;
    descriptor.field2C = *arg1 * 20.0f;
    descriptor.position = *arg0;
    descriptor.velocity.x = 0.0f;
    descriptor.velocity.y = 0.0f;
    descriptor.velocity.z = 0.0f;
    descriptor.acceleration.x = 0.0f;
    descriptor.acceleration.y = 0.0f;
    descriptor.acceleration.z = 0.0f;
    descriptor.field54 = 0.0f;
    first = (func_150ADA20() & 1) ? 0x40 : 0;
    second = (func_150ADA20() & 1) ? 0x80 : 0;
    descriptor.field58 = second | 0xE01 | first | 0x8000 | 0x4000;
    descriptor.field62 = -1;
    descriptor.field63 = -1;
    descriptor.field1E = 0x19;
    descriptor.field20 = 0xA;
    descriptor.field22 = 0x28;
    descriptor.field64 = -1;
    descriptor.field65 = 0;
    descriptor.field24 = D_8009FD88;
    func_15130374((s32)&descriptor, 1, 0, arg3, arg4);
}
f32 func_150ADA68(void);
void *func_10022EC0(void *, const void *, u32);
extern f32 D_8009FD8C;
extern f32 D_8009FD90;
extern f32 D_8009FD94;
extern f32 D_8009FD98;
extern f32 D_8009FD9C;
extern f32 D_8009FDA0;

s32 func_150B879C(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                  s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                  s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14) {
    f32 extra;
    s16 angle;
    GameE4FF0Descriptor descriptor;
    void *object;
    s32 second;
    s32 first;

    descriptor.kind = 0x29;
    descriptor.field8 = 0xE03;
    descriptor.flags = 0x200005;
    descriptor.field4 = 0;
    extra = D_8009FD8C;
    descriptor.fieldA = (func_150ADA20() & 0xF) + 0x19;
    descriptor.fieldC = 0;
    descriptor.field10 = 0;
    descriptor.color18[0] = 0xB0;
    descriptor.color18[1] = 0xA0;
    descriptor.color18[2] = 0x2A;
    descriptor.color14[0] = 0x40;
    descriptor.color14[1] = 0xB;
    descriptor.color14[2] = 0x6A;
    descriptor.color14[3] = 0xFF;
    descriptor.color18[3] = (func_150ADA20() % 71U) + 0x3C;
    descriptor.alpha = 0xFF;
    descriptor.field60 = 3;
    descriptor.field61 = 3;
    descriptor.field28 = descriptor.field2C = (func_150ADA68() * D_8009FD90 + D_8009FD94) * D_8009FD98;
    descriptor.position.x = arg2;
    descriptor.position.y = arg3;
    descriptor.position.z = arg4;
    descriptor.velocity.x = 0.0f;
    descriptor.velocity.y = 0.0f;
    descriptor.velocity.z = 0.0f;
    angle = arg8;
    func_15143874(angle, (func_150ADA68() * 154.0f + 205.0f) * D_8009FD9C,
                   &descriptor.acceleration.x, &descriptor.acceleration.z);
    descriptor.acceleration.y = 0.0f;
    descriptor.field54 = 0.0f;
    first = (func_150ADA20() & 1) ? 0x40 : 0;
    if (func_150ADA20() & 1) {
        second = 0x80;
    } else {
        second = 0;
    }
    descriptor.field58 = second | 0xE05 | first | 0x8000 | 0x4000;
    descriptor.field62 = 0xA;
    descriptor.field63 = -1;
    descriptor.field1E = 0x1C;
    descriptor.field20 = 9;
    descriptor.field22 = 0x19;
    descriptor.field64 = -1;
    descriptor.field65 = 0;
    descriptor.field24 = D_8009FDA0;
    object = func_15130374((s32)&descriptor, 1, 4, (u8)arg14, 1);
    if (object != 0) {
        func_10022EC0((u8 *)object + 0xA8, &extra, 4);
    }
    return 1;
}
