#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1F2730.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

/* Three points relative to the weapon attachment (attachment kind 0x46). func_151C5280 has
 * func_1514654C transform the first and the third; func_151C5588 hands the first and the second to
 * func_15102B38; game_50D80 transforms the first.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_800AAA90 = { -113.8288f, -14.082394f, 14.5422f };
const Vec3f D_800AAA9C = { -124.648605f, -14.082394f, 14.5422f };
const Vec3f D_800AAAA8 = { 7.3199987f, -14.082394f, 4.5422006f };

typedef struct Game1F2730PointPair {
    void *points[2];
} Game1F2730PointPair;

typedef struct Game1F2730InputPair {
    const Vec3f *points[2];
} Game1F2730InputPair;

void func_15145740(void *, void *, void *, void *, f32);
s32 func_1514654C(void *, s32, s32, const Vec3f **, void **, s32);
void *actor_find_attachment(void *, s32, s32);
void func_151C56A4(Vec3f *, u8, s32);
void func_151C5588(s32, s32, s16, u8, s32);
s32 func_151C229C(f32 *, f32 *, s32, s32, u8, void *, f32, f32, f32, f32, f32, u8, void *, u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);
f32 func_150ADA68(void);

void func_151C5280(struct127 *owner, u8 arg1, s32 group) {
    Vec3f position;
    Vec3f endpoint;
    Vec3f direction;
    Vec3f side;
    void *model;
    Game1F2730InputPair inputs;
    Game1F2730PointPair outputs;
    s32 mode;
    s32 alpha;
    u32 random;
    f32 random2;
    f32 random1;

    if (owner != 0) {
        func_15145740(owner, &direction, &side, 0, 0.0f);
        direction.x *= 0.001f;
        direction.y *= 0.001f;
        direction.z *= 0.001f;
        if (owner->jointMatrices != 0) {
            inputs.points[0] = &D_800AAA90;
            inputs.points[1] = &D_800AAAA8;
            outputs.points[0] = &position;
            outputs.points[1] = &endpoint;
            model = actor_find_attachment(owner, 0x46, 0);
            if (model == 0) {
                return;
            }
            if (func_1514654C(owner, (s32)model, 0, inputs.points, outputs.points, 2) == 0) {
                return;
            }
            func_151C56A4(&position, arg1, group);
            if (func_150ADA20() & 1) {
                func_151C5588((s32)owner, (s32)&position, 0x46, arg1, group);
            }
        } else {
            position.x = owner->x_position;
            position.y = owner->y_position + 106.0f;
            position.z = owner->z_position;
            endpoint.x = direction.x * -82.0f + position.x;
            endpoint.y = direction.y * -82.0f + position.y;
            endpoint.z = direction.z * -82.0f + position.z;
            position.x -= direction.x * -120.0f;
            position.y -= direction.y * -120.0f;
            position.z -= direction.z * -120.0f;
        }
        random1 = func_150ADA68();
        random2 = func_150ADA68();
        random = func_150ADA20();
        if (owner->jointMatrices != 0) {
            alpha = 0xFF;
        } else {
            alpha = 0x80;
        }
        if (D_800BE616 != 0) {
            mode = -1;
        } else {
            mode = 2;
        }
        func_151C229C((f32 *)&position, 0, (s32)&endpoint, (s32)&direction, 1, 0,
                      300.0f, 0.0033333334f, random1 * 10.0f + 25.0f,
                      random2 * 150.0f + 400.0f, 80.0f, random % 56U + 0xC8,
                      owner, 1, 1, 0, alpha, 0, 1, 0, 0x1A, 0.0f,
                      0xFF, mode, 0, arg1, group);
    }
}
void *func_15102B38(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
f32 func_150ADA68(void);

void func_151C5588(s32 actor, s32 arg1, s16 part, u8 arg3, s32 group) {
    f32 scale[2];
    f32 random_angle;
    u32 random[2];

    scale[1] = ((func_150ADA68() * 1001.0f) + 604.0f) * 0.01f;
    scale[0] = ((func_150ADA68() * 59.0f) + 141.0f) * 0.1f;
    random[0] = func_150ADA20();
    random[1] = func_150ADA20();
    random_angle = func_150ADA68();
    func_15102B38(actor, 0, (s32)&D_800AAA90, (s32)&D_800AAA9C,
                  scale, (random[0] & 3) + 6, 0xFF, (random_angle * 270.0f) + 359.0f,
                  arg1, 0xFF, 0, part, arg3, group);
}

void func_151C56A4(Vec3f *arg0, u8 arg1, s32 group) {
    LightSettings descriptor;
    s32 position[3];

    descriptor.flags = 3;
    descriptor.updateCallback = -1;
    descriptor.timer = (func_150ADA20() % 3U) + 3;
    descriptor.callbackSet = 0;
    position[0] = (s32)arg0->x;
    position[1] = (s32)arg0->y;
    position[2] = (s32)arg0->z;
    light_effect_create(&descriptor, position,
                  (func_150ADA20(arg0) & 1) + 6,
                  0xFF, 0xE8, 0xAB, 0xFF, 0, 0, arg1, group);
}
typedef struct {
    s32 field00, field04;
    s16 field08, lifetime;
    s32 field0C, field10;
    u8 colors[8];
    u8 field1C, field1D;
    s16 field1E, field20, field22;
    f32 field24, field28, field2C;
    Vec3f position, velocity, direction;
    f32 field54;
    s32 flags, field5C;
    s8 controls[6];
    u8 pad66[0xA];
} Game1F2730Spawn577C;

s32 func_15137C64(void *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, s32, s32, s32);
void func_151DC034(void *, f32, u8, s16, u8, u8, s32);
void *func_151DA6F8(void *, Vec3f *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);
void *func_151D9014(f32 *, f32 *, u8, f32, s16, s32, f32, u8, f32,
                   f32, u8, s32, u8, u8, u8, s32);
void math_spherical_to_vector(s16, s16, f32, void *);
void *memcpy(void *, const void *, u32);

void func_151C577C(s32 arg0, s32 arg1, s32 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6, s32 group) {
    u8 handle[0xC];
    Vec3f origin;
    Vec3f forward;
    Vec3f right;
    Vec3f up;
    f32 dist;

    if (func_15137C64(handle, &origin, &forward, &right, &up, arg0, arg1, arg2) == 0) {
        return;
    }
    func_151DC034(handle, func_150ADA68() * 24.0f + 168.0f, func_150ADA20() % 101U + 0x9B,
                  (func_150ADA20() & 7) + 0xF, 1, arg6, group);
    if (arg4 != 0) {
        /* These stand in the block, not above it: with them the compiler writes the unread 0.1f
         * at 0x800AAAD8. Evidence: docs/evidence/data-layout/game_rodata_literal_sub_pools.md */
        f32 sinv;
        f32 cosv;
        Vec3f offset;
        s16 i;

        i = func_150ADA20() % 3U + 5;
        while (i != 0) {
            dist = (func_150ADA68() * 33.0f + 60.0f) * 0.1f;
            math_polar_to_xy(func_150ADA20() & 0xFF, dist, &cosv, &sinv);
            offset.x = right.x * cosv + up.x * sinv;
            offset.y = right.y * cosv + up.y * sinv;
            offset.z = right.z * cosv + up.z * sinv;
            func_151DA6F8(handle, &offset, func_150ADA68() * 0.162f + 0.193f, func_150ADA20() % 9U + 0x12,
                          func_150ADA20() % 156U + 100, func_150ADA68() * 4.0f + 4.0f, 3, func_150ADA20() % 1U, 1.0f, 1.0f, 1, 1, 0,
                          0x10, 0xF, 0, arg6, group);
            i--;
        }
    }
    if (arg3 != 0) {
        s32 j;
        Vec3f velocity;

        for (j = func_150ADA20() % 6U + 5; j != 0; j--) {
            dist = (func_150ADA68() * 150.0f + 200.0f) * 0.1f;
            velocity.x = forward.x * dist;
            velocity.y = forward.y * dist;
            velocity.z = forward.z * dist;
            func_151D9014(&origin.x, &velocity.x, 1, func_150ADA68() * 0.68200004f + -0.41200003f, func_150ADA20() % 11U + 5,
                          func_150ADA20() % 156U + 100, func_150ADA68() * 60.0f + 80.0f, 0, 1.0f, 1.0f,
                          1, 0, 1, 0, arg6, group);
        }
    }
    if (arg5 != 0) {
        s32 k;
        Game1F2730Spawn577C packet;
        f32 value;
        SpriteEffect *result;
        s32 bits;

        k = func_150ADA20() % 7U + 3;
        value = 0.950865f;
        packet.field1D = 0x6C;
        packet.field08 = 0x5103;
        packet.field00 = 0x200005;
        packet.field1E = 0x14;
        packet.field20 = 0xC;
        packet.flags = 0x80D207;
        packet.controls[0] = 8;
        packet.controls[1] = 6;
        packet.controls[2] = 0x10;
        packet.field04 = 0;
        packet.field0C = 0;
        packet.field10 = 0;
        packet.controls[3] = -1;
        packet.controls[4] = -1;
        packet.controls[5] = 0;
        packet.field22 = 1;
        packet.field24 = 1.0f;
        packet.colors[0] = 0xE2;
        packet.colors[1] = 0xB2;
        packet.colors[2] = 0x60;
        packet.colors[3] = 0xFF;
        packet.colors[4] = 0x39;
        packet.colors[5] = 0xF;
        packet.colors[6] = 0;
        packet.field1C = 0xFF;
        packet.position = origin;
        packet.velocity.x = 0.0f;
        packet.velocity.y = 0.0f;
        packet.velocity.z = 0.0f;
        for (; k > 0; k--) {
            math_spherical_to_vector(func_150ADA20() & 0xFF, -(func_150ADA20() & 0x3F), func_150ADA68() * 7.0f + 2.0f, &packet.direction);
            packet.field54 = (func_150ADA68() * 117.0f + -197.0f) * 0.001f;
            packet.flags &= ~0xC0;
            bits = ((func_150ADA20() & 1) ? 0x80 : 0) | ((func_150ADA20() & 1) ? 0x40 : 0);
            packet.flags |= bits;
            packet.colors[7] = func_150ADA20() % 66U + 0xBE;
            packet.lifetime = func_150ADA20() % 45U + 0x2C;
            packet.field28 = packet.field2C = func_150ADA68() * 122.0f + 77.0f;
            result = func_15130280(&packet, 1, NULL, 4, arg6, group);
            if (result != NULL) {
                memcpy(result + 1, &value, 4U);
            }
        }
    }
}
void func_15137F30(void *, void *, void *, void *, f32, void *, void *, void *,
                   void *, f32 *, s16 *, s8 *, f32 *);

void func_151C5E74(void *arg0, void *arg1, void *arg2, void *arg3, f32 arg4,
                   u8 *arg5) {
    f32 position[3];
    f32 direction[3];
    f32 vector[3];
    f32 value;
    s16 count;
    s8 alpha;
    f32 scale;

    func_15137F30(arg0, arg1, arg2, arg3, arg4, arg5, position, direction,
                  vector, &value, &count, &alpha, &scale);
    func_151D9014(position, vector, 1, value, count, (u8)alpha, scale, 0,
                  1.0f, 1.0f, 1, 0, 1, 0, arg5[0xC], arg5[1]);
}

typedef struct {
    s32 field00, field04;
    s16 field08, lifetime;
    s32 field0C, field10;
    u8 colors[8];
    u8 field1C, field1D;
    s16 field1E, field20, field22;
    f32 field24, field28, field2C;
    Vec3f position, velocity, direction;
    f32 field54;
    s32 flags, field5C;
    s8 controls[6];
    u8 pad66[0xA];
} Game1F2730SpawnInit;

void *memcpy(void *, const void *, u32);

s32 func_151C5F44(Vec3f *arg0, Vec3f *arg1,
                   f32 arg2, f32 arg3, u8 arg4, s16 lifetime,
                   f32 arg6, u8 arg7, s32 arg8, u8 arg9, s32 group) {
    Game1F2730SpawnInit packet;
    f32 value;
    s32 result;
    Game15D730Bounce extra;
    s32 second_flag;
    s32 has_lifetime;
    s32 first_flag;

    value = arg3;
    packet.field1D = 0x6C;
    packet.field08 = 0x5103;
    packet.field00 = 0x200005;
    packet.field04 = 0;
    packet.field0C = 0;
    packet.field10 = 0;
    packet.field1E = 0x14;
    packet.field20 = 0xC;
    first_flag = (func_150ADA20() & 1) ? 0x40 : 0;
    has_lifetime = (lifetime == -1) ? 0 : 1;
    second_flag = (func_150ADA20() & 1) ? 0x80 : 0;
    packet.flags = second_flag | has_lifetime | 2 | 4 | first_flag | 0x8000 | 0x4000 | 0x200 | 0x800000;
    packet.controls[0] = 8;
    packet.controls[1] = 6;
    if (arg7 != 0) {
        packet.controls[2] = 0x1D;
    } else {
        packet.controls[2] = 0xA;
    }
    packet.controls[3] = -1;
    packet.controls[4] = -1;
    packet.field22 = 1;
    packet.controls[5] = 0;
    extra.flags = 1;
    extra.callback = 0;
    packet.colors[0] = 0xE2;
    packet.colors[1] = 0xB2;
    packet.colors[2] = 0x60;
    packet.colors[3] = 0xFF;
    packet.colors[4] = 0x39;
    packet.colors[5] = 0xF;
    packet.colors[6] = 0;
    packet.field1C = 0xFF;
    packet.field24 = 1.0f;
    extra.speed = 0.703f;
    packet.position = *arg0;
    packet.velocity.x = 0.0f;
    packet.velocity.y = 0.0f;
    packet.velocity.z = 0.0f;
    packet.direction = *arg1;
    packet.field54 = arg2;
    packet.colors[7] = arg4;
    if (lifetime == -1) {
        packet.lifetime = 0x12C;
    } else {
        packet.lifetime = lifetime;
    }
    packet.field2C = arg6;
    packet.field28 = arg6;
    result = func_15130280(&packet, 1, arg8, 0x10, arg9, group);
    if (result != 0) {
        memcpy(&((Game15D730FallPayload *)((SpriteEffect *)result + 1))->damping, &value, 4U);
        memcpy(&((Game15D730FallPayload *)((SpriteEffect *)result + 1))->landing, &extra, 8U);
    }
    return result;
}

typedef struct {
    s16 field00;
    s16 field02;
    s32 field04;
    s16 field08;
    s16 field0A;
    s16 field0C;
    s16 field0E;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    u8 field24;
    s8 field25;
    s16 field26;
    s16 field28;
    u8 pad2A[2];
    f32 field2C;
    f32 field30;
    f32 field34;
    s32 field38;
} Game1F2730Packet;

void func_15154684(s16 *, u8, s32);

void func_151C61A0(s32 arg0, s32 arg1, u8 arg2, s32 group) {
    Game1F2730Packet packet;

    packet.field10 = 5.0f;
    packet.field00 = 0xA;
    packet.field14 = 7.0f;
    packet.field02 = 4;
    packet.field04 = arg0;
    packet.field08 = 0;
    packet.field0C = 0xFF;
    packet.field0A = -0x18;
    packet.field0E = 0x19;
    packet.field24 = 0xBE;
    packet.field25 = 0x41;
    packet.field26 = 0xC8;
    packet.field28 = 0x96;
    packet.field18 = -0.208f;
    packet.field1C = 0.085f;
    packet.field20 = 0.970632f;
    packet.field2C = 96.0f;
    packet.field30 = 109.0f;
    packet.field34 = 1.0f;
    packet.field38 = arg1;
    func_15154684(&packet.field00, arg2, group);
}
