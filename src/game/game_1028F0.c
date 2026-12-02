#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1028F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150D5A6C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void *func_10022EC0(void *, const void *, u32);
typedef struct Game1028F0D5440Packet {
    void *owner;
    u8 type;
    u8 pad5[3];
    f32 value;
} Game1028F0D5440Packet;

void func_150D5440(void *arg0, u8 arg1, s32 arg2) {
    Game1028F0D5440Packet packet;
    u8 *temp_v0;

    packet.owner = arg0;
    packet.type = *(u8 *)((u8 *)arg0 + 0x3B);
    packet.value = 0.0f;
    temp_v0 = func_15149130(0x12C, -1, 0x38, -1, 0, 0x28, 0xC, (s32)arg1, arg2);
    if (temp_v0 != 0) {
        func_10022EC0((void *)(temp_v0 + 0x28), &packet, 0xC);
    }
}
typedef struct Game1028F0Owner {
    s32 active;
    u8 unk_04[0x10];
    Vec3f position;
    u8 unk_20[8];
    f32 height;
    u8 unk_2C[0xF];
    u8 type;
    u8 unk_3C[4];
    f32 yaw;
    u8 unk_44[0x13C];
    f32 groundY;
    s32 flags;
} Game1028F0Owner;

typedef struct Game1028F0Effect {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02[0xA];
    u8 unk_0C;
    u8 unk_0D;
    s16 unk_0E;
    u8 unk_10[0x18];
    Game1028F0D5440Packet state;
} Game1028F0Effect;

typedef struct Game1028F0Particle {
    s32 config;
    s32 mode;
    s16 kind;
    s16 lifetime;
    s32 unk_0C;
    s32 unk_10;
    u8 colors[10];
    s16 unk_1E;
    s16 unk_20;
    s16 unk_22;
    f32 scale;
    f32 width;
    f32 height;
    Vec3f position;
    Vec3f vector1;
    Vec3f velocity;
    f32 unk_54;
    u32 flags;
    s32 unk_5C;
    s8 bytes[6];
    u8 unk_66;
    u8 unk_67;
    s16 unk_68;
    u8 unk_6A[2];
    f32 unk_6C;
} Game1028F0Particle;

f32 func_150ADA68(void);
#define RAND_RANGE(min, range) ((min) + func_150ADA68() * (range))
void func_1514373C(f32, f32, f32 *, f32 *);
extern f32 D_800BE9A4;
extern Vec3f D_800A5480;

void func_150D54C8(Game1028F0Effect *arg0) {
    Game1028F0D5440Packet *state;
    Game1028F0Owner *owner;
    Game1028F0Particle particle;
    f32 cosA;
    f32 sinA;
    f32 px;
    f32 pz;
    Vec3f *wind;
    u8 side;
    f32 t;
    f32 dir;
    f32 speed;
    s32 flags2;
    s32 flags1;

    owner = arg0->state.owner;
    state = &arg0->state;
    if (owner->active == 0 || owner->type != state->type) {
        arg0->unk_0E = -1;
        return;
    }
    if (owner->height < 8.0f && (owner->flags & 0x1F) == 0xE) {
        state->value += RAND_RANGE(3.0000002f, 1) * D_800BE9A4;
        if (state->value > 1.0f) {
            if (func_1515C0F8((struct Game1890A0State *)owner, (u8 **)&wind) == 0) {
                wind = &D_800A5480;
            }
            func_1514373C(owner->yaw * 0.017453292f, 1.0f, &sinA, &cosA);
            px = cosA;
            pz = -sinA;
            particle.colors[9] = 0x28;
            particle.kind = 0x2203;
            particle.config = 0x200005;
            particle.colors[0] = 0xFF;
            particle.colors[1] = 0xFF;
            particle.colors[2] = 0xFF;
            particle.colors[3] = 0xFF;
            particle.colors[4] = 0xFF;
            particle.colors[5] = 0xFF;
            particle.colors[6] = 0xFF;
            particle.mode = 0;
            particle.unk_0C = 0;
            particle.unk_10 = 0;
            particle.colors[8] = 0xFF;
            particle.unk_1E = 5;
            particle.unk_20 = 0x33;
            particle.unk_22 = 1;
            particle.flags = 0x84C207;
            particle.bytes[0] = 6;
            particle.bytes[1] = 8;
            particle.bytes[2] = -1;
            particle.bytes[3] = -1;
            particle.bytes[4] = -1;
            particle.bytes[5] = 0;
            particle.unk_5C = 0;
            particle.unk_66 = 0xFF;
            particle.scale = 1.0f;
            particle.vector1.x = 0.0f;
            particle.vector1.y = 0.0f;
            particle.vector1.z = 0.0f;
            for (;;) {
                side = func_150ADA20() & 1;
                t = func_150ADA68();
                speed = RAND_RANGE(6.0000005f, 2.907f);
                if (side) {
                    dir = 35.0f;
                } else {
                    dir = -35.0f;
                }
                particle.position.x = owner->position.x + px * dir - sinA * 180.0f * 0.5f + sinA * 180.0f * t;
                particle.position.y = owner->groundY;
                particle.position.z = owner->position.z + pz * dir - cosA * 180.0f * 0.5f + cosA * 180.0f * t;
                particle.velocity.x = (side ? speed : -speed) * px - wind->x * 0.564f;
                particle.velocity.y = 3.1560001f * speed;
                particle.velocity.z = (side ? speed : -speed) * pz - wind->z * 0.564f;
                particle.lifetime = func_150ADA20() % 10U + 0x1F;
                particle.colors[7] = func_150ADA20() % 76U + 0xB4;
                particle.width = particle.height = RAND_RANGE(111.0f, 364.0f);
                particle.unk_54 = RAND_RANGE(-2.111f, 0.157f);
                particle.flags &= ~0xC0;
                flags2 = (func_150ADA20() & 1) ? 0x80 : 0;
                flags1 = (func_150ADA20() & 1) ? 0x40 : 0;
                particle.flags |= flags1 | flags2;
                func_15130280(&particle, 1, NULL, 0, arg0->unk_0C, arg0->unk_01);
                state->value -= 1.0f;
                if (!(state->value > 1.0f)) {
                    break;
                }
            }
        }
    }
}
void func_150D596C(void *arg0, void *arg1, u8 arg2) {
    u8 *state;
    s32 other;

    state = (u8 *)arg0 + 0x28;
    if ((arg2 == 0) || (arg2 == 0x2F) || (arg2 == 3)) {
        other = *(s32 *)arg1;
        if ((other == *(s32 *)state) || (*(u8 *)(state + 4) == *(u8 *)((u8 *)arg1 + 4))) {
            func_1516972C(arg0);
        }
    } else if (arg2 == 0x2D) {
        if (*(s32 *)arg1 == *(s32 *)state) {
            *(s32 *)state = *(s32 *)((u8 *)arg1 + 4);
            *(u8 *)(state + 4) = *(u8 *)((u8 *)arg1 + 9);
        } else if (*(s32 *)((u8 *)arg1 + 4) == *(s32 *)state) {
            *(s32 *)state = *(s32 *)arg1;
            *(u8 *)(state + 4) = *(u8 *)((u8 *)arg1 + 8);
        }
    }
}
void func_150D5A2C(void *arg0) {
    func_1514933C(arg0);
}
void func_150D5A4C(void *arg0) {
    func_15149368(arg0);
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_1028F0/func_150D5A6C.s")
void *func_151541B8(void *, f32, f32, f32, f32, u8, s32);
f32 func_150ADA68();

void func_150D6388(f32 *arg0, u8 arg1, s32 arg2) {
    struct {
        f32 value;
        u32 random;
    } locals;

    locals.value = func_150ADA68();
    locals.random = func_150ADA20();
    func_151541B8(arg0, (locals.value * 4.0f) + 15.0f, 1.37457f,
                 (f32)((locals.random % 56U) + 0xC8), 0.0f, arg1, arg2);
}
void *func_15154884(void *, f32, f32, f32, u8, s32);
extern f32 D_800A0AB0;
extern f32 D_800A0AB4;

void func_150D6434(s32 arg0, u8 arg1, s32 arg2) {
    f32 rand3;
    f32 rand2;
    f32 rand1;

    rand1 = func_150ADA68();
    rand2 = func_150ADA68();
    rand3 = func_150ADA68();
    func_15154884((void *)arg0, (rand1 * 3.0f) + 8.0f,
                  (rand2 * D_800A0AB0) + D_800A0AB4,
                  (rand3 * 50.0f) + 100.0f, arg1, arg2);
}
extern s32 D_80082FA0;
extern s8 D_8008FD8C;
extern f32 D_800A0AB8;
extern f32 D_800A0ABC;
extern f32 D_800A0AC0;
extern f32 D_800A0AC4;
extern f32 D_800A0AC8;

void func_150D64E8(void *arg0, f32 *arg1) {
    *(s32 *)((u8 *)arg0 + 0) = 6;
    *(s32 *)((u8 *)arg0 + 4) = 3;
    *arg1 = D_800A0AB8;
    *(f32 *)((u8 *)arg0 + 0x14) = (f32) D_800A0ABC;
    *(f32 *)((u8 *)arg0 + 0x18) = (f32) D_800A0AC0;
    *(f32 *)((u8 *)arg0 + 0x1C) = 150.0f;
    *(f32 *)((u8 *)arg0 + 0x20) = 105.0f;
    *(f32 *)((u8 *)arg0 + 0x24) = 396.0f;
    *(f32 *)((u8 *)arg0 + 0x28) = 612.0f;
    *(s32 *)((u8 *)arg0 + 0x2C) = 4;
    *(s32 *)((u8 *)arg0 + 0x30) = 3;
    *(f32 *)((u8 *)arg0 + 0x34) = 25.0f;
    *(f32 *)((u8 *)arg0 + 0x38) = (f32) D_800A0AC4;
    *(f32 *)((u8 *)arg0 + 0x3C) = -2.0f;
    *(f32 *)((u8 *)arg0 + 0x40) = (f32) D_800A0AC8;
    *(s16 *)((u8 *)arg0 + 0x44) = 0x14;
    *(s16 *)((u8 *)arg0 + 0x46) = 0x1E;
    *(s16 *)((u8 *)arg0 + 0x48) = 0x64;
    *(s16 *)((u8 *)arg0 + 0x4A) = 0x64;
    *(s16 *)((u8 *)arg0 + 0x4C) = 0xC;
    *(s16 *)((u8 *)arg0 + 0x4E) = 0x14;
    if ((D_80082FA0 >= 2) || (D_8008FD8C >= 8)) {
        *(s8 *)((u8 *)arg0 + 0x50) = -1;
        return;
    }
    *(s8 *)((u8 *)arg0 + 0x50) = 0;
}
void *func_151A5D58(f32, u8, s32, f32 *, s16, u8, u8, u8, s32);

void func_150D65F0(s32 arg0, s32 arg1, u8 arg2, s32 arg3) {
    struct {
        f32 value;
        u32 random_value;
        u32 final_random;
    } locals;

    locals.value = func_150ADA68();
    locals.random_value = func_150ADA20();
    locals.final_random = func_150ADA20();
    func_151A5D58((locals.value * 100.0f) + 150.0f,
                  (locals.random_value % 71U) + 0x82,
                  arg0, (f32 *)arg1, (locals.final_random % 31U) + 0x32,
                  0, 1, (u32)arg2, arg3);
}
void func_15182670(s32, s32, s32, s32, s32, s32, s32, s32);

void func_150D66A4(u8 arg0, u8 arg1, s32 arg2) {
    u32 time;
    u32 value;

    value = func_150ADA20();
    time = func_150ADA20();
    func_15182670(0xFF, 0xFF, 0xFF, ((value % 56U) + 0xC8) & 0xFF, (time % 6U) + 0x19, (s32) arg0, (s32) arg1, arg2);
}
