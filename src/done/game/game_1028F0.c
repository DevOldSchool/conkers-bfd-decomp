#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1028F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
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
    Vec3f prevPosition;
    u8 unk_38[3];
    u8 type;
    u8 unk_3C[4];
    f32 yaw;
    u8 unk_44[0x30];
    u8 unk_74;
    u8 unk_75[0xD7];
    f32 unk_14C;
    f32 unk_150;
    u8 unk_154[0x2C];
    f32 groundY;
    s32 flags;
    u8 unk_188[0x4C];
    s32 unk_1D4;
    u8 unk_1D8[0x140];
    struct Game1028F0Rider *rider;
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
typedef struct Game1028F0Rider {
    u8 unk_000[0x23D];
    u8 unk_23D;
} Game1028F0Rider;

typedef struct Game1028F0HitInfo {
    s16 unk_00;
    u8 unk_02[0x11];
    u8 hit;
} Game1028F0HitInfo;

typedef struct Game1028F0FragmentKinds {
    s32 kinds[3];
} Game1028F0FragmentKinds;

typedef struct Game1028F0Fragment {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    Vec3f angles;
    Vec3f scale;
    Vec3f position;
    Vec3f velocity;
    f32 unk_40;
    f32 unk_44;
    f32 unk_48;
    f32 unk_4C;
    s32 unk_50;
    s16 unk_54;
    s16 unk_56;
    u8 unk_58;
    s32 unk_5C;
    u8 unk_60;
    u8 unk_61;
    u8 unk_62;
    u8 unk_63;
    u8 unk_64;
    u8 unk_65;
    u8 unk_66;
    u8 unk_67;
    u8 unk_68;
    u8 unk_69;
    u8 unk_6A;
    u8 unk_6B;
    void *owner;
    u8 type;
    s16 unk_72;
    s16 unk_74;
    s32 unk_78;
} Game1028F0Fragment;

s32 func_15134070(void *);
void func_10010630(u16, void *, s32, s32, s32);
void func_15145A50(u8 *);
s32 func_15145128(Vec3f *, Vec3f *, f32 *, f32 *);
s32 func_15144E80(void *, void *, void *, void *);
s32 func_15146078(f32 *, Vec3f *, Vec3f *);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
void func_151C0360(s32, s32, u8, s32);
void func_150D6388(f32 *, u8, s32);
void func_150D6434(s32, u8, s32);
void func_150D65F0(s32, s32, u8, s32);
void func_150D66A4(u8, u8, s32);
extern s32 *D_80089A20[];
extern s32 D_800A3F14[];
extern s32 D_80082FA0;
extern const Game1028F0FragmentKinds D_800A0A30;

void func_150D5A6C(Game1028F0Owner *arg0, u8 arg1, s32 arg2) {
    Vec3f pos;
    Vec3f delta;
    Vec3f hitPos;
    Game1028F0HitInfo info;
    f32 magnitude;
    f32 inverse;
    s32 surface;
    s32 kind;
    f32 dist;
    Vec3f normal;
    Vec3f axisA;
    Vec3f axisB;
    s32 found;
    Game1028F0Fragment spawn;
    f32 magnitudeA;
    f32 inverseA;
    f32 magnitudeB;
    f32 inverseB;
    f32 magnitudeN;
    f32 inverseN;
    Game1028F0FragmentKinds types;

    info.hit = 0;
    pos.x = arg0->position.x;
    pos.y = arg0->position.y + 50.0f;
    pos.z = arg0->position.z;
    delta.x = arg0->position.x - arg0->prevPosition.x;
    delta.y = arg0->position.y - arg0->prevPosition.y;
    delta.z = arg0->position.z - arg0->prevPosition.z;
    kind = func_15134070(arg0);
    if (kind == 0x63) {
        return;
    }
    if ((arg0->flags & 0x1F) == 0xE) {
        func_10010630(0x434, arg0, 0x7D00, 0x2BC, 0x7D0);
    } else {
        func_10010630(0x4C8, arg0, -0x7D00, 0x2BC, 0x7D0);
    }
    func_10010630((func_150ADA20() & 1) + 0x2B6, arg0, 0x7D00, 0x3E8, 0xBB8);
    func_10010630((func_150ADA20() & 3) + 0x2B1, arg0, 0x7D00, 0x2BC, 0x7D0);
    func_151C05A4(&pos.x, arg1, arg2);
    func_151C05F0(&pos.x, arg1, arg2);
    func_15145A50((u8 *)arg0);
    if (arg0->unk_1D4 == 0) {
        return;
    }
    if ((arg0->unk_74 & 0xF) == 0xF) {
        return;
    }
    found = func_15145128(&delta, &delta, &magnitude, &inverse) ? 1 : 0;
    if (found != 0) {
        // RULE-EXCEPTION: block, declaring func_150AC9C0 here opens a -g3 block that keeps mtc1 $zero,$f20 at 0x150D5C34 ahead of the call; the file-scope prototype scores 589
        s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);

        if (func_150AC9C0(arg0->prevPosition.x, arg0->prevPosition.y, arg0->prevPosition.z,
                          delta.x, delta.y, delta.z, NULL, &info.unk_00, &hitPos.x, &hitPos.y,
                          &hitPos.z, &dist, NULL, &surface, 0.0f) != 0 && dist < 397.0f) {
            info.hit = 1;
        }
    }
    // RULE-EXCEPTION: block, fallback is block-scoped from here; a function-scope fallback scores 815 (0x150D5C30 mtc1 $zero,$f20 becomes lbu $t4,0x19B($sp))
    {
        s32 fallback;

        fallback = 1;
        if (info.hit != 0) {
            fallback = 0;
            if (func_15144E80(&info, &axisA, &axisB, &normal) != 0) {
                // RULE-EXCEPTION: block, declaring func_15144A74 here closes a -g3 block after the negation, leaving the nop in the delay slot of b at 0x150D5D68; the file-scope prototype scores 265
                f32 func_15144A74(void *, void *);

                func_15145128(&axisA, &axisA, &magnitudeA, &inverseA);
                func_15145128(&axisB, &axisB, &magnitudeB, &inverseB);
                func_15145128(&normal, &normal, &magnitudeN, &inverseN);
                if (func_15144A74(&normal, &delta) > 0.0f) {
                    normal.x = -normal.x;
                    normal.y = -normal.y;
                    normal.z = -normal.z;
                }
            } else {
                fallback = 1;
            }
        }
        if (fallback != 0) {
            if (found != 0) {
                normal.x = -delta.x;
                normal.y = -delta.y;
                normal.z = -delta.z;
                func_15146078(&normal.x, &axisA, &axisB);
            } else {
                normal.x = 0.0f;
                normal.z = 0.0f;
                axisA.y = 0.0f;
                axisA.z = 0.0f;
                axisB.x = 0.0f;
                axisB.y = 0.0f;
                normal.y = 1.0f;
                axisA.x = 1.0f;
                axisB.z = 1.0f;
            }
        }
        spawn.unk_00 = 1.0f;
        spawn.unk_04 = 1.0f;
        normal.x *= 1000.0f;
        normal.y *= 1000.0f;
        normal.z *= 1000.0f;
        spawn.unk_08 = arg0->unk_14C;
        spawn.unk_0C = arg0->unk_150;
        spawn.scale.x = 1.0f;
        spawn.scale.y = 1.0f;
        spawn.scale.z = 1.0f;
        spawn.position = pos;
        spawn.unk_50 = 0x21E8;
        spawn.unk_58 = 0;
        spawn.unk_5C = 0;
        spawn.unk_60 = 0xFF;
        spawn.unk_61 = 8;
        spawn.unk_62 = 0;
        spawn.unk_63 = 0;
        spawn.unk_64 = 0;
        spawn.unk_65 = 0;
        spawn.unk_66 = 0;
        spawn.unk_67 = 0;
        spawn.unk_68 = 2;
        spawn.unk_6A = 1;
        spawn.owner = arg0;
        spawn.type = arg0->type;
        spawn.unk_78 = 0;
        spawn.unk_44 = 0.0f;
        // RULE-EXCEPTION: block, the loop locals' block starts at the types copy so lui $t5,%hi(D_800A0A30) stays after sb $t8,0x140($sp) at 0x150D5EC8; one block from fallback = 1 scores 120, starting it at spawn.unk_72 or the first loop scores 180/300
        {
            f32 second;
            f32 first;
            s32 j;
            f32 speed;
            f32 second2;
            f32 first2;
            s32 i;
            types = D_800A0A30;
            spawn.unk_72 = 12;
            spawn.unk_74 = 21;
            for (j = 0; j < 3; j++) {
                speed = func_150ADA68() * 0.0132f + 0.0298f;
                func_15143874(func_150ADA20() & 0xFF, func_150ADA68() * 759.0f, &first, &second);
                spawn.velocity.x = (axisA.x * first + axisB.x * second + normal.x) * speed;
                spawn.velocity.y = (axisA.y * first + axisB.y * second + normal.y) * speed;
                spawn.velocity.z = (axisA.z * first + axisB.z * second + normal.z) * speed;
                spawn.angles.x = func_150ADA68() * 360.0f;
                spawn.angles.y = func_150ADA68() * 360.0f;
                spawn.angles.z = func_150ADA68() * 360.0f;
                spawn.unk_40 = func_150ADA68() * 38.444f + -19.222f;
                spawn.unk_48 = func_150ADA68() * 38.444f + -19.222f;
                spawn.unk_4C = func_150ADA68() * 0.648f + -1.3970001f;
                spawn.unk_54 = func_150ADA20() % 21 + 30;
                spawn.unk_56 = types.kinds[j];
                func_15132A4C(&spawn, 0, 0, 0, arg1, arg2);
            }
            spawn.unk_72 = 12;
            spawn.unk_74 = 21;
            for (i = 2; i < D_800A3F14[kind]; i++) {
                speed = func_150ADA68() * 0.02f + 0.0052f;
                func_15143874(func_150ADA20() & 0xFF, func_150ADA68() * 723.0f, &first2, &second2);
                spawn.velocity.x = (axisA.x * first2 + axisB.x * second2 + normal.x) * speed;
                spawn.velocity.y = (axisA.y * first2 + axisB.y * second2 + normal.y) * speed;
                spawn.velocity.z = (axisA.z * first2 + axisB.z * second2 + normal.z) * speed;
                spawn.angles.x = func_150ADA68() * 360.0f;
                spawn.angles.y = func_150ADA68() * 360.0f;
                spawn.angles.z = func_150ADA68() * 360.0f;
                spawn.unk_40 = func_150ADA68() * 40.45f + -20.225f;
                spawn.unk_48 = func_150ADA68() * 40.45f + -20.225f;
                spawn.unk_4C = func_150ADA68() * 0.62600005f + -1.0890001f;
                spawn.unk_54 = func_150ADA20() % 41 + 40;
                spawn.unk_56 = D_80089A20[kind][i];
                func_15132A4C(&spawn, 0, 0, 0, arg1, arg2);
            }
            if (arg0->rider != NULL && D_80082FA0 <= 0) {
                func_150D66A4(arg0->rider->unk_23D, arg1, arg2);
            }
            if (info.hit != 0 && arg0->rider != NULL) {
                if ((surface & 0x1F) == 0xE) {
                    func_150D65F0((s32)&info, (s32)&hitPos, arg1, arg2);
                } else {
                    func_151C0360((s32)&info, (s32)&hitPos, arg1, arg2);
                }
            }
            func_150D6434((s32)&pos, arg1, arg2);
            func_150D6388(&pos.x, arg1, arg2);
        }
    }
}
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
