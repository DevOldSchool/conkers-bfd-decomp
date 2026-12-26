#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_E4FF0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_radial_queue_render_groups.md
 */

/* Three points in a model joint's own space that the unit turns into world positions to measure the joint's height and radius.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_8009FD30 = { 0.0f, 0.0f, 0.0f };
const Vec3f D_8009FD3C = { 0.0f, 83.0f, 0.0f };
const Vec3f D_8009FD48 = { 136.0f, -88.0f, 0.0f };

typedef struct GameE4FF0Particle {
    f32 size;
    f32 field4;
    f32 width;
    f32 height;
    Vec3f angles;
    Vec3f scale;
    Vec3f position;
    Vec3f velocity;
    Vec3f rotationSpeed;
    f32 gravity;
    s32 flags;
    s16 life;
    s16 kind;
    u8 callbackSet;
    u8 pad59[3];
    s32 visibility;
    u8 bytes60[9];
    u8 pad69;
    u8 field6A;
    u8 pad6B;
    s32 actor;
    u8 actorKey;
    u8 pad71;
    s16 fadeTime;
    s16 fadeRate;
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
    s32 groundMaterial;
} GameE4FF0Packet;

void func_150B82D0(f32 *, f32 *, f32 *, f32 *, u8, s32);
void func_150B85C0(Vec3f *, f32 *, f32 *, u8, s32);
void func_15143134(const f32 *, f32 *, s32);
void func_1504715C(void *, void *);
s32 func_15046C80(Vec3f *, u16, f32, void *);
void func_1514C678(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, s32, u8);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
void func_15151A38(GameE4FF0Packet *, u8, s32);
f32 func_150ADA68(void);
f32 sqrtf(f32);
f32 fabsf(f32);
#pragma intrinsic(sqrtf, fabsf)

void func_150B7B40(struct127 *arg0, u8 arg1, s32 group) {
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
    if (arg0->jointMatrices != NULL) {
        func_15142314((void *)(s32)arg0->jointMatrices, 4, &targets[0].x);
        func_15142314((void *)(s32)arg0->jointMatrices, 5, &targets[1].x);
        func_15142314((void *)(s32)arg0->jointMatrices, 0, &origin.x);
    } else {
        origin.x = arg0->x_position;
        origin.y = arg0->y_position;
        origin.z = arg0->z_position;
        targets[0].x = origin.x + 20.0f;
        targets[0].y = origin.y + 130.0f;
        targets[0].z = origin.z;
        targets[1].x = origin.x - 20.0f;
        targets[1].y = origin.y + 130.0f;
        targets[1].z = origin.z;
    }
    sinA = effect_cos_byte(arg0->moveAngle >> 8);
    cosA = effect_cos_byte((arg0->moveAngle >> 8) + 0x40);
    offsetX = arg0->xz_velocity * sinA;
    offsetZ = arg0->xz_velocity * cosA;
    {
        s32 matrix;

        if (arg0->jointMatrices != NULL) {
            matrix = (s32)&arg0->jointMatrices[2];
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
    if (radius) {
        ratio = height / radius;
    } else {
        ratio = 1.0f;
    }
    func_150B82D0(&pos, &height, &radius, &ratio, arg1, group);
    func_150B85C0(&pos, &height, &radius, arg1, group);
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
        particle.field4 = 0.6f;
        particle.angles.x = arg0->pitch;
        particle.angles.y = arg0->yaw;
        particle.angles.z = arg0->roll;
        particle.scale.x = 1.0f;
        particle.scale.y = 1.0f;
        particle.scale.z = 1.0f;
        particle.flags = 0x197D;
        particle.callbackSet = 0;
        particle.visibility = 0;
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
        particle.actor = 0;
        particle.actorKey = 0;
        particle.fadeTime = 1;
        particle.fadeRate = 0xFF;
        particle.rotationSpeed.z = 0.0f;
        particle.gravity = -1.6f;
        scaleA = arg0->xz_scale;
        if (scaleA > 1.0f) {
            scaleA = 1.0f;
        }
        if (scaleA < 0.5f) {
            scaleA = 0.5f;
        }
        scaleB = arg0->y_scale;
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
            speed = func_150ADA68() * 30.0f * arg0->y_scale + 10.0f;
            yaw = func_150ADA20() & 0x7F;
            pitch = -0x20 - (func_150ADA20() & 0x1F);
            sinYaw = effect_cos_byte(yaw);
            cosYaw = effect_cos_byte(yaw - 0x40);
            sinPitch = effect_cos_byte(pitch);
            cosPitch = effect_cos_byte(pitch - 0x40);
            horiz = speed * sinPitch;
            particle.position = targets[i];
            particle.velocity.x = horiz * cosYaw + offsetX;
            particle.velocity.y = -speed * cosPitch;
            particle.velocity.z = horiz * sinYaw + offsetZ;
            particle.rotationSpeed.x = 30.0f - func_150ADA68() * 60.0f;
            particle.rotationSpeed.y = 30.0f - func_150ADA68() * 60.0f;
            func_15132A4C(&particle, 3, 2, 0, arg1, 0);
            scale = ((arg0->xz_scale + arg0->y_scale) * 0.5f) / 0.96f;
            packet.position = targets[i];
            packet.floats[0] = 3.0f * scale;
            packet.floats[1] = 3.0f * scale;
            packet.floats[2] = 0.6f;
            packet.floats[3] = 0.231f;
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
            packet.groundMaterial = arg0->groundMaterial;
            func_15151A38(&packet, arg1, group);
        }
    }
}
f32 func_150ADA68(void);
void math_spherical_to_vector(s16, s16, f32, void *);
void *func_1518A3C0(Vec3f *, Vec3f *, f32, Vec3f *, Vec3f *, f32, f32, u8, s16, u8, s32, u8, s32);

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
            math_spherical_to_vector(yaw, pitch, *arg2, position);
            position[1] *= *arg3;
            position[0] += arg0[0];
            position[1] += arg0[1];
            position[2] += arg0[2];
            rotation[0] = func_150ADA68() * 360.0f;
            rotation[1] = func_150ADA68() * 360.0f;
            rotation[2] = func_150ADA68() * 360.0f;
            math_spherical_to_vector(yaw, pitch,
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
    s32 geometrySet;
    s32 geometryClear;
    s16 modes;
    s16 timer;
    s32 frame;
    s32 frameSpeed;
    u8 color14[4];
    u8 color18[4];
    u8 intensity;
    u8 texture;
    s16 fadeTime;
    s16 fadeRate;
    s16 field22;
    f32 field24;
    f32 halfWidth;
    f32 halfHeight;
    Vec3f position;
    Vec3f offset;
    Vec3f velocity;
    f32 gravity;
    s32 flags;
    s32 visibility;
    u8 field60;
    u8 field61;
    s8 updateCallback;
    s8 expiredCallback;
    s8 drawCallback;
    s8 callbackSet;
    u8 pad66[0xA];
} GameE4FF0Descriptor;

void *func_15130374(s32, u8, s32, u8, s32);

void func_150B85C0(Vec3f *arg0, f32 *arg1, f32 *arg2, u8 arg3, s32 group) {
    GameE4FF0Descriptor descriptor;
    s32 second;
    s32 first;

    descriptor.texture = 0x29;
    descriptor.modes = 0xE03;
    descriptor.geometrySet = 0x200005;
    descriptor.geometryClear = 0;
    descriptor.timer = (func_150ADA20() % 11U) + 0x23;
    descriptor.frame = 0;
    descriptor.frameSpeed = 0;
    descriptor.color18[0] = 0xB0;
    descriptor.color18[1] = 0xA0;
    descriptor.color18[2] = 0x2A;
    descriptor.color14[0] = 0x40;
    descriptor.color14[1] = 0xB;
    descriptor.color14[2] = 0x6A;
    descriptor.color14[3] = 0xFF;
    descriptor.color18[3] = (func_150ADA20() % 51U) + 0x64;
    descriptor.intensity = 0xFF;
    descriptor.field60 = 3;
    descriptor.field61 = 3;
    descriptor.halfWidth = *arg2 * 20.0f;
    descriptor.halfHeight = *arg1 * 20.0f;
    descriptor.position = *arg0;
    descriptor.offset.x = 0.0f;
    descriptor.offset.y = 0.0f;
    descriptor.offset.z = 0.0f;
    descriptor.velocity.x = 0.0f;
    descriptor.velocity.y = 0.0f;
    descriptor.velocity.z = 0.0f;
    descriptor.gravity = 0.0f;
    first = (func_150ADA20() & 1) ? 0x40 : 0;
    second = (func_150ADA20() & 1) ? 0x80 : 0;
    descriptor.flags = second | 0xE01 | first | 0x8000 | 0x4000;
    descriptor.updateCallback = -1;
    descriptor.expiredCallback = -1;
    descriptor.fadeTime = 0x19;
    descriptor.fadeRate = 0xA;
    descriptor.field22 = 0x28;
    descriptor.drawCallback = -1;
    descriptor.callbackSet = 0;
    descriptor.field24 = 1.009518f;
    func_15130374((s32)&descriptor, 1, 0, arg3, group);
}
f32 func_150ADA68(void);
void *memcpy(void *, const void *, u32);

s32 func_150B879C(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                  s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                  s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14) {
    f32 extra;
    s16 angle;
    GameE4FF0Descriptor descriptor;
    SpriteEffect *object;
    s32 second;
    s32 first;

    descriptor.texture = 0x29;
    descriptor.modes = 0xE03;
    descriptor.geometrySet = 0x200005;
    descriptor.geometryClear = 0;
    extra = 0.917241f;
    descriptor.timer = (func_150ADA20() & 0xF) + 0x19;
    descriptor.frame = 0;
    descriptor.frameSpeed = 0;
    descriptor.color18[0] = 0xB0;
    descriptor.color18[1] = 0xA0;
    descriptor.color18[2] = 0x2A;
    descriptor.color14[0] = 0x40;
    descriptor.color14[1] = 0xB;
    descriptor.color14[2] = 0x6A;
    descriptor.color14[3] = 0xFF;
    descriptor.color18[3] = (func_150ADA20() % 71U) + 0x3C;
    descriptor.intensity = 0xFF;
    descriptor.field60 = 3;
    descriptor.field61 = 3;
    descriptor.halfWidth = descriptor.halfHeight = (func_150ADA68() * 15738.0f + 24699.0f) * 0.01f;
    descriptor.position.x = arg2;
    descriptor.position.y = arg3;
    descriptor.position.z = arg4;
    descriptor.offset.x = 0.0f;
    descriptor.offset.y = 0.0f;
    descriptor.offset.z = 0.0f;
    angle = arg8;
    math_polar_to_xy(angle, (func_150ADA68() * 154.0f + 205.0f) * 0.1f,
                   &descriptor.velocity.x, &descriptor.velocity.z);
    descriptor.velocity.y = 0.0f;
    descriptor.gravity = 0.0f;
    first = (func_150ADA20() & 1) ? 0x40 : 0;
    if (func_150ADA20() & 1) {
        second = 0x80;
    } else {
        second = 0;
    }
    descriptor.flags = second | 0xE05 | first | 0x8000 | 0x4000;
    descriptor.updateCallback = 0xA;
    descriptor.expiredCallback = -1;
    descriptor.fadeTime = 0x1C;
    descriptor.fadeRate = 9;
    descriptor.field22 = 0x19;
    descriptor.drawCallback = -1;
    descriptor.callbackSet = 0;
    descriptor.field24 = 1.033333f;
    object = func_15130374((s32)&descriptor, 1, 4, (u8)arg14, 1);
    if (object != 0) {
        memcpy(object + 1, &extra, 4);
    }
    return 1;
}
