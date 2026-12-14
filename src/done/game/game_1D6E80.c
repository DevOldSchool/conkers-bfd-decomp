#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1D6E80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_table_runs.md
 */

s32 func_15045800(Vec3f *, u16, f32, void *);
void func_151ABE40(Vec3f *, void *, s32, s32, s32);
extern f32 D_800A8F74;

typedef struct Func151A99D0Arg0 {
    /* 0x00 */ u8 unk_00[0x1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[0xA];
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 unk_0D[0xB];
    /* 0x18 */ u8 *unk_18;
    /* 0x1C */ u8 unk_1C[0x18];
    /* 0x34 */ f32 unk_34;
} Func151A99D0Arg0;

typedef struct Func151A99D0Object {
    /* 0x000 */ u8 unk_00[0x14];
    /* 0x014 */ f32 unk_14;
    /* 0x018 */ f32 unk_18;
    /* 0x01C */ f32 unk_1C;
    /* 0x020 */ u8 unk_20[0xF8];
    /* 0x118 */ f32 unk_118;
} Func151A99D0Object;

void func_151A99D0(void *arg0) {
    u8 *object;

    object = ((Func151A99D0Arg0 *)arg0)->unk_18;
    {
        Vec3f position;

        position.x = ((Func151A99D0Object *)object)->unk_14;
        if (D_800A8F74 < ((Func151A99D0Object *)object)->unk_118) {
            position.y = ((Func151A99D0Object *)object)->unk_118 + 100.0f;
        } else {
            position.y = ((Func151A99D0Object *)object)->unk_18 + 150.0f;
        }
        position.z = ((Func151A99D0Object *)object)->unk_1C;
        if (func_15045800(&position, 0, position.y - 300.0f, (u8 *)&((Func151A99D0Arg0 *)arg0)->unk_34) != 0) {
            position.y = ((Func151A99D0Arg0 *)arg0)->unk_34;
            func_151ABE40(&position, (u8 *)&((Func151A99D0Arg0 *)arg0)->unk_34, 3, ((Func151A99D0Arg0 *)arg0)->unk_0C,
                          ((Func151A99D0Arg0 *)arg0)->unk_01);
        }
    }
}
void func_10010FFC(s32, s32, s32, s32, s32, void *);
void func_151ABE00(void *);
extern f32 D_800A8F78;

void func_151A9AA4(void *arg0) {
    u8 *object;

    object = ((Func151A99D0Arg0 *)arg0)->unk_18;
    {
        Vec3f position;
        f32 height;

        position.x = ((Func151A99D0Object *)object)->unk_14;
        height = ((Func151A99D0Object *)object)->unk_118;
        if (D_800A8F78 < height) {
            position.y = height + 100.0f;
        } else {
            position.y = ((Func151A99D0Object *)object)->unk_18 + 150.0f;
        }
        position.z = ((Func151A99D0Object *)object)->unk_1C;
        if (func_15045800(&position, 0, position.y - 300.0f, (u8 *)&((Func151A99D0Arg0 *)arg0)->unk_34) != 0) {
            position.y = ((Func151A99D0Arg0 *)arg0)->unk_34;
            func_151ABE40(&position, (u8 *)&((Func151A99D0Arg0 *)arg0)->unk_34, 3, ((Func151A99D0Arg0 *)arg0)->unk_0C,
                          ((Func151A99D0Arg0 *)arg0)->unk_01);
            func_10010FFC(0, 0x11, 0x5208, 0, 0, object);
        }
    }
    func_151ABE00(object);
}
extern f32 D_800A8F7C;

void func_151A9BA0(void *arg0) {
    u8 *object;

    object = ((Func151A99D0Arg0 *)arg0)->unk_18;
    {
        Vec3f position;
        f32 height;

        position.x = ((Func151A99D0Object *)object)->unk_14;
        height = ((Func151A99D0Object *)object)->unk_118;
        if (D_800A8F7C < height) {
            position.y = height + 100.0f;
        } else {
            position.y = ((Func151A99D0Object *)object)->unk_18 + 150.0f;
        }
        position.z = ((Func151A99D0Object *)object)->unk_1C;
        if (func_15045800(&position, 0, position.y - 300.0f, (u8 *)&((Func151A99D0Arg0 *)arg0)->unk_34) != 0) {
            position.y = ((Func151A99D0Arg0 *)arg0)->unk_34;
            func_151ABE40(&position, (u8 *)&((Func151A99D0Arg0 *)arg0)->unk_34, 1, ((Func151A99D0Arg0 *)arg0)->unk_0C,
                          ((Func151A99D0Arg0 *)arg0)->unk_01);
            func_10010FFC(0, 0x11, 0x5208, 0, 0, object);
        }
    }
}
void func_151AA264(void *, void *);
extern f32 D_800A8F80;

typedef struct Func151A9CA0Object {
    /* 0x000 */ u8 unk_00[0x14];
    /* 0x014 */ f32 unk_14;
    /* 0x018 */ f32 unk_18;
    /* 0x01C */ f32 unk_1C;
    /* 0x020 */ u8 unk_20[0xF8];
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ u8 unk_11C[0x200];
    /* 0x31C */ u8 *unk_31C;
} Func151A9CA0Object;

typedef struct Func151A9CA0ObjectUnk31C {
    /* 0x00 */ u8 unk_00[0x95];
    /* 0x95 */ u8 unk_95;
} Func151A9CA0ObjectUnk31C;

void func_151A9CA0(void *arg0) {
    u8 *object;
    Vec3f position;

    object = ((Func151A99D0Arg0 *)arg0)->unk_18;
    if ((((Func151A9CA0Object *)object)->unk_31C == 0) || (((Func151A9CA0ObjectUnk31C *)((Func151A9CA0Object *)object)->unk_31C)->unk_95 == 0)) {
        position.x = ((Func151A9CA0Object *)object)->unk_14;
        if (D_800A8F80 < ((Func151A9CA0Object *)object)->unk_118) {
            position.y = ((Func151A9CA0Object *)object)->unk_118 + 100.0f;
        } else {
            position.y = ((Func151A9CA0Object *)object)->unk_18 + 150.0f;
        }
        position.z = ((Func151A9CA0Object *)object)->unk_1C;
        if (func_15045800(&position, 0, position.y - 300.0f, (u8 *)&((Func151A99D0Arg0 *)arg0)->unk_34) != 0) {
            position.y = ((Func151A99D0Arg0 *)arg0)->unk_34;
            func_151ABE40(&position, (u8 *)&((Func151A99D0Arg0 *)arg0)->unk_34, 1,
                          ((Func151A99D0Arg0 *)arg0)->unk_0C,
                          ((Func151A99D0Arg0 *)arg0)->unk_01);
            func_10010FFC(0, 8, 0x6978, 0, 0, object);
        }
        func_151AA264(object, (u8 *)&((Func151A99D0Arg0 *)arg0)->unk_34);
        func_151ABE00(object);
    }
}
extern f32 D_800A8F84;

void func_151A9DC0(void *arg0) {
    u8 *object;

    object = ((Func151A99D0Arg0 *)arg0)->unk_18;
    {
        Vec3f position;
        f32 height;

        position.x = ((Func151A99D0Object *)object)->unk_14;
        height = ((Func151A99D0Object *)object)->unk_118;
        if (D_800A8F84 < height) {
            position.y = height + 100.0f;
        } else {
            position.y = ((Func151A99D0Object *)object)->unk_18 + 150.0f;
        }
        position.z = ((Func151A99D0Object *)object)->unk_1C;
        if (func_15045800(&position, 0, position.y - 300.0f, (u8 *)&((Func151A99D0Arg0 *)arg0)->unk_34) != 0) {
            position.y = ((Func151A99D0Arg0 *)arg0)->unk_34;
            func_151ABE40(&position, (u8 *)&((Func151A99D0Arg0 *)arg0)->unk_34, 2, ((Func151A99D0Arg0 *)arg0)->unk_0C,
                          ((Func151A99D0Arg0 *)arg0)->unk_01);
            func_10010FFC(0, 0x11, 0x5208, 0, 0, object);
        }
    }
}
void func_151AA264(void *, void *);
extern f32 D_800A8F88;

void func_151A9EC0(void *arg0) {
    u8 *object;

    object = ((Func151A99D0Arg0 *)arg0)->unk_18;
    {
        Vec3f position;
        f32 height;

        position.x = ((Func151A99D0Object *)object)->unk_14;
        height = ((Func151A99D0Object *)object)->unk_118;
        if (D_800A8F88 < height) {
            position.y = height + 100.0f;
        } else {
            position.y = ((Func151A99D0Object *)object)->unk_18 + 150.0f;
        }
        position.z = ((Func151A99D0Object *)object)->unk_1C;
        if (func_15045800(&position, 0, position.y - 300.0f, (u8 *)&((Func151A99D0Arg0 *)arg0)->unk_34) != 0) {
            position.y = ((Func151A99D0Arg0 *)arg0)->unk_34;
            func_151ABE40(&position, (u8 *)&((Func151A99D0Arg0 *)arg0)->unk_34, 2, ((Func151A99D0Arg0 *)arg0)->unk_0C,
                          ((Func151A99D0Arg0 *)arg0)->unk_01);
            func_10010FFC(0, 8, 0x6978, 0, 0, object);
        }
    }
    func_151AA264(object, (u8 *)&((Func151A99D0Arg0 *)arg0)->unk_34);
    func_151ABE00(object);
}
extern f32 D_800A8F8C;

void func_151A9FC8(void *arg0) {
    u8 *object;

    object = ((Func151A99D0Arg0 *)arg0)->unk_18;
    {
        Vec3f position;

        position.x = ((Func151A99D0Object *)object)->unk_14;
        if (D_800A8F8C < ((Func151A99D0Object *)object)->unk_118) {
            position.y = ((Func151A99D0Object *)object)->unk_118 + 100.0f;
        } else {
            position.y = ((Func151A99D0Object *)object)->unk_18 + 150.0f;
        }
        position.z = ((Func151A99D0Object *)object)->unk_1C;
        if (func_15045800(&position, 0, position.y - 300.0f, (u8 *)&((Func151A99D0Arg0 *)arg0)->unk_34) != 0) {
            position.y = ((Func151A99D0Arg0 *)arg0)->unk_34;
            func_151ABE40(&position, (u8 *)&((Func151A99D0Arg0 *)arg0)->unk_34, 4, ((Func151A99D0Arg0 *)arg0)->unk_0C,
                          ((Func151A99D0Arg0 *)arg0)->unk_01);
        }
    }
}
extern f32 D_800A8F90;

void func_151AA09C(void *arg0) {
    u8 *object;

    object = ((Func151A99D0Arg0 *)arg0)->unk_18;
    {
        Vec3f position;

        position.x = ((Func151A99D0Object *)object)->unk_14;
        if (D_800A8F90 < ((Func151A99D0Object *)object)->unk_118) {
            position.y = ((Func151A99D0Object *)object)->unk_118 + 100.0f;
        } else {
            position.y = ((Func151A99D0Object *)object)->unk_18 + 150.0f;
        }
        position.z = ((Func151A99D0Object *)object)->unk_1C;
        if (func_15045800(&position, 0, position.y - 300.0f, (u8 *)&((Func151A99D0Arg0 *)arg0)->unk_34) != 0) {
            position.y = ((Func151A99D0Arg0 *)arg0)->unk_34;
            func_151ABE40(&position, (u8 *)&((Func151A99D0Arg0 *)arg0)->unk_34, 4, ((Func151A99D0Arg0 *)arg0)->unk_0C,
                          ((Func151A99D0Arg0 *)arg0)->unk_01);
        }
    }
}
void func_151AA170(s32 arg0) {

}
typedef struct {
    u8 pad_0[0x18];
    s32 field_18;
    u8 field_1C;
} Game1D6E80State;

void func_15147D64(void *, u8);
void func_1519F3B8(void *);

void func_151AA17C(Game1D6E80State *arg0) {
    s32 value;
    struct { s32 value; u8 selector; } message;

    value = arg0->field_18;
    message.value = value;
    message.selector = arg0->field_1C;
    func_15147D64((s32 *)(s32)&message, 0xA);
    func_151494E0((s32 *)(s32)&message, 0xA);
    func_1519F3B8(arg0);
}
void func_151AA1D0(void) {
    func_1519F400();
}
void func_151AA1F0(void) {
    func_1519F400();
}
void func_151AA210(Game1D6E80State *arg0) {
    s32 value;
    struct { s32 value; u8 selector; } message;

    value = arg0->field_18;
    message.value = value;
    message.selector = arg0->field_1C;
    func_15147D64((s32 *)(s32)&message, 0xA);
    func_151494E0((s32 *)(s32)&message, 0xA);
    func_1519F3B8(arg0);
}
extern f32 D_800A8F94;

typedef struct Func151AA264Arg1 {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ u8 unk_1C;
} Func151AA264Arg1;

typedef struct Func151AA264Arg0 {
    /* 0x00 */ u8 unk_00[0x3B];
    /* 0x3B */ u8 unk_3B;
} Func151AA264Arg0;

void func_151AA264(void *arg0, void *arg1) {
    struct {
        s32 field00;
        s32 field04;
        u8 field08;
        void *owner;
        s8 field10;
        Vec3f vector14;
        f32 field20;
        f32 field24;
        s16 field28;
        s8 field2A;
        s8 field2B;
        s8 field2C;
        s8 field2D;
    } packet;

    if (((Func151AA264Arg1 *)arg1)->unk_1C & 1) {
        packet.field00 = 0;
        packet.field04 = 0;
        packet.field08 = ((Func151AA264Arg0 *)arg0)->unk_3B;
        packet.owner = arg0;
        packet.field10 = 1;
        packet.vector14.x = 0.0f;
        packet.vector14.y = 0.0f;
        packet.vector14.z = 0.0f;
        packet.field20 = 25.0f;
        packet.field24 = D_800A8F94;
        packet.field28 = 0x1E;
        packet.field2A = 0xE;
        packet.field2B = 2;
        packet.field2C = -1;
        packet.field2D = 0;
        func_1513418C(&packet, 0, 0xFFU, 0);
    }
}
void *func_1515A238(f32 *, f32 *, f32, s32, s32, f32, s32, s32, s32, s32, s32);
f32 func_150ADA68();
extern f32 D_800A8F98;
extern f32 D_800A8F9C;
extern f32 D_800A8FA0;

typedef struct Func151AA30CObject {
    /* 0x000 */ u8 unk_00[0x118];
    /* 0x118 */ f32 unk_118;
} Func151AA30CObject;

typedef struct Func151AA30CArg6 {
    /* 0x00 */ u8 unk_00[0x1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[0xA];
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 unk_0D[0xF];
    /* 0x1C */ void *unk_1C;
} Func151AA30CArg6;

void func_151AA30C(f32 arg0, f32 arg1, f32 arg2, s32 arg3,
                   f32 arg4, s32 arg5, void *arg6) {
    f32 position[3];
    f32 velocity[3];
    void *object;
    s32 reference;

    object = ((Func151AA30CArg6 *)arg6)->unk_1C;
    if (((Func151AA30CObject *)object)->unk_118 < arg1) {
        return;
    }
    if (func_1515A920(object, &reference) == 0) {
        reference = 0;
    }
    velocity[0] = 0.0f;
    velocity[1] = -(((func_150ADA68() * 196.0f) + 199.0f) * D_800A8F98 * arg4);
    velocity[2] = 0.0f;
    position[0] = arg0;
    position[1] = arg1;
    position[2] = arg2;
    func_1515A238(position, velocity, ((func_150ADA68() * D_800A8F9C) + 454.0f) * D_800A8FA0, 0x3F7901C1,
                   reference, (func_150ADA68() * 101.0f) + 101.0f,
                   (func_150ADA20() % 31U) + 0x32,
                   (func_150ADA20() % 101U) + 0x64, 1,
                   ((Func151AA30CArg6 *)arg6)->unk_0C, ((Func151AA30CArg6 *)arg6)->unk_01);
}
typedef struct {
    void *link;
    s8 active;
    u8 pad05[3];
    s32 field08;
    s32 field0C;
    f32 field10;
    f32 field14;
} Game1D6E80SpawnLocals;

typedef struct {
    u8 id;
    u8 pad01[3];
    void *object;
    s8 field08;
    u8 pad09[3];
    f32 field0C;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    s8 field24;
    u8 pad25;
    s16 field26;
    s16 field28;
    s16 field2A;
    u8 pad2C[2];
    s8 field2E;
    s8 field2F;
    s8 field30;
    u8 pad31[3];
    f32 field34;
    s8 field38;
    s8 field39;
} Game1D6E80SpawnDesc;


void *func_10022EC0(void *, const void *, u32);
void *func_15134DAC(void *, s32);
extern f32 D_800A8FA4;
extern f32 D_800A8FA8;

typedef struct Func151AA48CResult {
    /* 0x00 */ u8 unk_00[0x80];
    /* 0x80 */ u8 unk_80[0x4];
} Func151AA48CResult;

void *func_151AA48C(u8 *arg0, void *arg1) {
    Game1D6E80SpawnDesc desc;
    void *result;
    Game1D6E80SpawnLocals link;

    link.link = arg1;
    link.active = 1;
    desc.id = arg0[0x3B];
    desc.object = arg0;
    desc.field08 = 0xF;
    desc.field0C = -11.0f;
    desc.field10 = -2.0f;
    desc.field18 = -11.0f;
    desc.field1C = -2.0f;
    desc.field24 = 0;
    desc.field26 = 0x3C;
    desc.field28 = 0x3C;
    desc.field2A = 0x12C;
    desc.field2E = 1;
    desc.field2F = 0;
    desc.field30 = 1;
    desc.field38 = 1;
    desc.field39 = 0;
    link.field08 = 0;
    link.field0C = 0x11111;
    desc.field14 = 8.0f;
    desc.field20 = 20.0f;
    desc.field34 = 0.5f;
    link.field10 = D_800A8FA4;
    link.field14 = D_800A8FA8;
    result = func_15134DAC(&desc, 0x18);
    if (result != 0) {
        func_10022EC0(((Func151AA48CResult *)result)->unk_80, &link, 0x18);
    }
    return result;
}

s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_151EF610(void);

typedef struct Func151AA5A4Object {
    /* 0x00 */ u8 unk_00[0x58];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 unk_64[0x24];
    /* 0x88 */ s32 unk_88;
} Func151AA5A4Object;

s32 func_151AA5A4(void *arg0) {
    register u8 *object;

    object = arg0;
    ((Func151AA5A4Object *)object)->unk_88 = 0;
    if (func_150ADA20() & 1) {
        func_10010F88(0xA, 0x55F0,
                      (s16)((func_151EF610() % 1200) - 0x258), 0, 0,
                      (s32)((Func151AA5A4Object *)object)->unk_58,
                      (s32)((Func151AA5A4Object *)object)->unk_5C,
                      (s32)((Func151AA5A4Object *)object)->unk_60, 0x1F4, 0x9C4);
    } else {
        func_10010F88(0xB, 0x55F0,
                      (s16)((func_151EF610() % 1200) - 0x258), 0, 0,
                      (s32)((Func151AA5A4Object *)object)->unk_58,
                      (s32)((Func151AA5A4Object *)object)->unk_5C,
                      (s32)((Func151AA5A4Object *)object)->unk_60, 0x1F4, 0x9C4);
    }
    return 1;
}
typedef struct {
    s32 flags, field04;
    s16 kind, life;
    s32 field0C, field10;
    u8 bytes14[9];
    u8 mode;
    s16 size0, size1, field22;
    f32 field24, scale0, scale1;
    Vec3f position, rotation, velocity;
    f32 field54;
    s32 flags58;
    u8 pad5C[4];
    s8 modes[4];
    u8 pad64[0xC];
} Game1D6E80Particle;
typedef struct {
    f32 scale;
    u8 modes0[4];
    f32 values0[4];
    u8 modes1[4];
    f32 values1[2];
    u8 pad24[4];
} Game1D6E80Extra;

void *func_151303BC(s32, u8, s32);
f32 func_150ADA68(void);
extern f32 D_800A8FAC, D_800A8FB0, D_800A8FB4, D_800A8FB8;
extern f32 D_800A8FBC, D_800A8FC0, D_800A8FC4, D_800A8FC8;

typedef struct { u8 pad00[0x74]; f32 speed; } Game1D6E80Emitter;
typedef struct Func151AA6D8Result {
    /* 0x00 */ u8 unk_00[0xA8];
    /* 0xA8 */ u8 unk_A8[0x4];
} Func151AA6D8Result;

void func_151AA6D8(Vec3f *arg0, Vec3f *arg1,
                   s32 arg2, s32 arg3, f32 arg4, Game1D6E80Emitter *arg5) {
    Game1D6E80Particle particle;
    void *result;
    Game1D6E80Extra extra;

    particle.mode = 0x2F;
    particle.kind = 0xC01;
    particle.flags = 0x200005;
    particle.field04 = 0;
    particle.bytes14[6] = 0;
    particle.bytes14[5] = 0;
    particle.bytes14[4] = 0;
    particle.bytes14[3] = 0;
    particle.bytes14[2] = 0;
    particle.bytes14[1] = 0;
    particle.bytes14[0] = 0;
    particle.field10 = 0;
    particle.field0C = 0;
    particle.bytes14[8] = 0xFF;
    particle.field22 = 0;
    particle.field24 = 0.0f;
    particle.flags58 = 0x1207;
    particle.modes[0] = 5;
    particle.modes[1] = 5;
    particle.modes[2] = 4;
    particle.modes[3] = -1;
    particle.rotation.x = 0.0f;
    particle.rotation.y = 0.0f;
    particle.rotation.z = 0.0f;
    particle.size0 = 0x14;
    particle.size1 = 0xC;
    extra.modes0[0] = 0;
    extra.modes0[1] = 0;
    extra.modes1[0] = 0;
    extra.modes1[1] = 0;
    extra.values0[2] = 3.5f;
    extra.values0[3] = D_800A8FAC;
    particle.velocity.x = (arg1->x - arg0->x) * arg5->speed;
    particle.velocity.y = (arg1->y - arg0->y) * arg5->speed;
    particle.velocity.z = (arg1->z - arg0->z) * arg5->speed;
    particle.position = *arg0;
    particle.position.x += particle.velocity.x * arg4;
    particle.position.y += particle.velocity.y * arg4;
    particle.position.z += particle.velocity.z * arg4;
    if (func_150ADA20() & 1) particle.flags58 |= 0x40;
    if (func_150ADA20() & 1) particle.flags58 |= 0x80;
    particle.life = (func_150ADA20() % 51U) + 0x32;
    particle.bytes14[7] = (func_150ADA20() % 101U) + 0x64;
    extra.scale = particle.scale0 = particle.scale1 = func_150ADA68() * 39.0f + 31.0f;
    extra.modes0[2] = (func_150ADA20() % 5U) + 4;
    extra.modes0[3] = (func_150ADA20() % 5U) + 4;
    extra.values0[0] = (func_150ADA68() * 0.25f + D_800A8FB0) * extra.scale;
    extra.values0[1] = (func_150ADA68() * 0.25f + D_800A8FB4) * extra.scale;
    extra.modes1[2] = (func_150ADA20() % 5U) + 4;
    extra.modes1[3] = (func_150ADA20() % 5U) + 4;
    extra.values1[0] = (func_150ADA68() * D_800A8FB8 + D_800A8FBC) * extra.scale;
    extra.values1[1] = (func_150ADA68() * D_800A8FC0 + D_800A8FC4) * extra.scale;
    particle.field54 = (func_150ADA68() * 70.0f + 73.0f) * D_800A8FC8;
    result = func_151303BC((s32)&particle, 2U, 0x28);
    if (result != 0) {
        func_10022EC0(((Func151AA6D8Result *)result)->unk_A8, &extra, 0x28U);
    }
}
/* Call context: func_151423D8: unique active project prototype */
extern s32 D_800BE9E4;

typedef struct Func151AAA4CState {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
} Func151AAA4CState;

f32 func_151AAA4C(u8 *arg0) {
    u8 *state = arg0 + 0x80;
    f32 result;

    result = ((Func151AAA4CState *)state)->unk_10 + (((Func151AAA4CState *)state)->unk_14 * func_151423D8((((Func151AAA4CState *)state)->unk_08 >> 16) - 0x40));
    ((Func151AAA4CState *)state)->unk_08 += ((Func151AAA4CState *)state)->unk_0C * (u32)D_800BE9E4;
    return result;
}
void *func_151AA48C(u8 *, void *);
s32 func_151AB2C4(s32, void *);

typedef struct Game1D6E80Slot {
    u8 pad00[0x14];
    u8 *effectA;
    u8 pad18[4];
    u8 *effectB;
} Game1D6E80Slot;

typedef struct Func151AAABCArg0 {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x3C];
    /* 0x58 */ Game1D6E80Slot unk_58;
} Func151AAABCArg0;

void func_151AAABC(void *arg0) {
    s32 id;
    Game1D6E80Slot *slot;

    id = ((Func151AAABCArg0 *)arg0)->unk_18;
    slot = &((Func151AAABCArg0 *)arg0)->unk_58;
    if (slot->effectA != NULL) {
        Game1D6E80SpawnLocals *spawn = (Game1D6E80SpawnLocals *)(slot->effectA + 0x80);

        spawn->active = 1;
    } else {
        slot->effectA = func_151AA48C((u8 *)id, arg0);
    }
    if (slot->effectB != NULL) {
        Game1D6E80SpawnLocals *effect = (Game1D6E80SpawnLocals *)(slot->effectB + 0x58);

        effect->active = 1;
    } else {
        slot->effectB = (u8 *)func_151AB2C4(id, arg0);
    }
}

typedef struct Func151AAB50TempV0 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 unk_14;
} Func151AAB50TempV0;

typedef struct Func151AAB50Arg0 {
    /* 0x00 */ u8 unk_00[0x80];
    /* 0x80 */ u8 *unk_80;
} Func151AAB50Arg0;

void func_151AAB50(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = ((Func151AAB50Arg0 *)arg0)->unk_80 + 0x58;
    ((Func151AAB50TempV0 *)temp_v0)->unk_14 = 0;
    func_151352EC(arg0);
}

typedef struct Func151AAB78TempV0 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 unk_14;
} Func151AAB78TempV0;

typedef struct Func151AAB78Arg0 {
    /* 0x00 */ u8 unk_00[0x80];
    /* 0x80 */ u8 *unk_80;
} Func151AAB78Arg0;

void func_151AAB78(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = ((Func151AAB78Arg0 *)arg0)->unk_80 + 0x58;
    ((Func151AAB78TempV0 *)temp_v0)->unk_14 = 0;
    func_1513530C(arg0);
}
typedef struct Func151AABA0Arg0 {
    /* 0x00 */ u8 unk_00[0x84];
    /* 0x84 */ u8 unk_84;
} Func151AABA0Arg0;

s32 func_151AABA0(void *arg0) {
    s32 var_v1;

    var_v1 = 1;
    if (((Func151AABA0Arg0 *)arg0)->unk_84 == 0) {
        var_v1 = 0;
    }
    ((Func151AABA0Arg0 *)arg0)->unk_84 = 0U;
    return var_v1;
}
typedef struct Game1D6E80ImpactPacket {
    s16 type;
    s16 alpha;
    s16 angle;
    s16 variant;
    Vec3f position;
    f32 scale;
    f32 value18;
    f32 value1C;
    f32 value20;
    f32 value24;
    f32 value28;
    s16 value2C;
    s16 value2E;
    s16 value30;
    s16 value32;
    s16 value34;
    s16 value36;
    s16 value38;
    s16 value3A;
    u8 color;
    u8 pad3D[3];
    f32 value40;
    s16 value44;
    s16 value46;
    s32 value48;
} Game1D6E80ImpactPacket;

typedef struct Game1D6E80ImpactOwner {
    u8 unk_0[0x1D4];
    void *unk_1D4;
} Game1D6E80ImpactOwner;

typedef struct Game1D6E80ImpactHit {
    f32 height;
    u8 geometry[0x20];
} Game1D6E80ImpactHit;

void func_15153F18(s16 *, void *, void *, u8, s32);
u8 func_151D8E20(void);
s32 func_1504697C(void *, u16, f32, void *);
void func_1504715C(void *, void *);
void func_151DBCBC(u8, f32, s16, s32, f32 *, u8, s32);
extern u8 D_800A8F70[];
extern f32 D_800A8FCC;
extern f32 D_800A8FD0;
extern f32 D_800A8FD4;
extern f32 D_800A8FD8;
extern f32 D_800A8FDC;

void func_151AABC4(Game1D6E80ImpactOwner *arg0, s32 arg1) {
    Vec3f joint;
    Game1D6E80ImpactHit hit;
    f32 height;
    Vec3f query;
    u8 color;
    Vec3f position;

    if (arg0 != 0 && arg0->unk_1D4 != 0) {
        color = func_151D8E20();
        func_15142314(arg0->unk_1D4, D_800A8F70[(u8)arg1], &joint);
        func_1504715C(&hit, arg0);
        query.x = joint.x;
        height = joint.y + 50.0f;
        query.y = height;
        query.z = joint.z;
        if (func_1504697C(&query, 0, height - 100.0f, &hit) != 0) {
            position.x = joint.x;
            position.y = hit.height;
            position.z = joint.z;
            func_151DBCBC(color, 40.0f, 150, (s32)hit.geometry, &position.x, 255, 1);
            {
                Game1D6E80ImpactPacket packet;

                packet.position = position;
                packet.scale = 2.5f;
                packet.value18 = D_800A8FCC;
                packet.value1C = D_800A8FD0;
                packet.value20 = D_800A8FD4;
                packet.value24 = D_800A8FD8;
                packet.value28 = D_800A8FDC;
                packet.value2C = 3;
                packet.value2E = 3;
                packet.alpha = 255;
                packet.angle = -64;
                packet.variant = 26;
                packet.type = 0;
                packet.value30 = 3;
                packet.value32 = 1;
                packet.value34 = 30;
                packet.value36 = 20;
                packet.value38 = 155;
                packet.value3A = 100;
                packet.color = color;
                packet.value40 = 0.0f;
                packet.value44 = 16;
                packet.value46 = 15;
                packet.value48 = 0;
                func_15153F18(&packet.type, &packet.position, &hit, 255, 1);
            }
        }
    }
}

typedef struct Func151AADBCArg0 {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ u8 unk_1E[0x7A];
    /* 0x98 */ void *unk_98;
} Func151AADBCArg0;

typedef struct Func151AADBCTempV0 {
    /* 0x00 */ u8 unk_00[0x1B];
    /* 0x1B */ u8 unk_1B;
} Func151AADBCTempV0;

s32 func_151AADBC(void *arg0) {
    s32 var_v1;
    void *temp_v0;

    temp_v0 = ((Func151AADBCArg0 *)arg0)->unk_98;
    var_v1 = ((Func151AADBCArg0 *)arg0)->unk_1C;
    var_v1 *= 0x10;
    if (var_v1 >= 0x100) {
        var_v1 = 0xFF;
    }
    if (var_v1 < (s32) ((Func151AADBCTempV0 *)temp_v0)->unk_1B) {
        ((Func151AADBCTempV0 *)temp_v0)->unk_1B = (u8) var_v1;
    }
    return 1;
}
typedef struct Game1D6E80GlowDescriptor {
    s32 field0;
    s16 field4;
    u8 field6;
    u8 field7;
    s32 field8;
    s32 fieldC;
    u8 field10;
    u8 field11;
    u8 field12;
    u8 field13;
    u8 field14;
    u8 field15;
    u8 field16;
    u8 field17;
    s32 field18;
    u8 pad1C[6];
    s16 field22;
    s16 field24;
} Game1D6E80GlowDescriptor;

typedef struct Game1D6E80GlowState {
    void *owner;
    u8 request;
    f32 base;
    f32 range;
    f32 current;
    s16 timer;
    s16 basePeriod;
    s16 periodRange;
    f32 interpolation;
} Game1D6E80GlowState;

void *func_10022EC0(void *, const void *, u32);
f32 func_150ADA68(void);
extern u8 D_800AB414[][3];

typedef struct Func151AADF8Arg0 {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 *unk_18;
    /* 0x1C */ u8 unk_1C[0x18];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ u8 unk_38[0x20];
    /* 0x58 */ u8 unk_58[0x4];
} Func151AADF8Arg0;

typedef struct Func151AADF8Sub {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void *unk_18;
} Func151AADF8Sub;

typedef struct Func151AADF8SubUnk18 {
    /* 0x00 */ u8 unk_00[0xB0];
    /* 0xB0 */ Game1D6E80GlowState unk_B0;
} Func151AADF8SubUnk18;

void func_151AADF8(void *arg0) {
    u8 *object;
    u8 *sub;

    object = ((Func151AADF8Arg0 *)arg0)->unk_18;
    sub = ((Func151AADF8Arg0 *)arg0)->unk_58;
    if (((Func151AADF8Sub *)sub)->unk_18 != NULL) {
        Game1D6E80GlowState *glow = &((Func151AADF8SubUnk18 *)(*(u8 * *)&((Func151AADF8Sub *)sub)->unk_18))->unk_B0;

        glow->request = 1;
    } else {
        Vec3f position;
        Game1D6E80GlowDescriptor descriptor;
        Game1D6E80GlowState state;
        f32 scale;
        u8 color;
        u32 thirdRandom;
        u32 secondRandom;
        u32 firstRandom;

        position.x = ((Func151A99D0Object *)object)->unk_14;
        if (-9500.0f < ((Func151A99D0Object *)object)->unk_118) {
            position.y = ((Func151A99D0Object *)object)->unk_118 + 100.0f;
        } else {
            position.y = ((Func151A99D0Object *)object)->unk_18 + 150.0f;
        }
        position.z = ((Func151A99D0Object *)object)->unk_1C;
        if (func_15045800(&position, 0, position.y - 300.0f, (u8 *)&((Func151AADF8Arg0 *)arg0)->unk_34) != 0) {
            color = func_151D8E20();
            position.y = ((Func151AADF8Arg0 *)arg0)->unk_34;
            scale = func_150ADA68() * 30.0f + 50.0f;
            state.owner = arg0;
            state.request = 1;
            state.base = 26214.4f;
            state.range = 32768.0f;
            state.current = 0.0f;
            state.timer = 0;
            state.basePeriod = 10;
            state.periodRange = 10;
            state.interpolation = 0.231f;
            descriptor.fieldC = (s32)(state.base + state.range * 0.5f);
            descriptor.field6 = 0x38;
            descriptor.field0 = 0x60300;
            descriptor.field4 = 0x12C;
            descriptor.field8 = 0;
            descriptor.field10 = 0x96;
            descriptor.field11 = 0xFF;
            descriptor.field12 = D_800AB414[color][0];
            descriptor.field13 = D_800AB414[color][1];
            descriptor.field14 = D_800AB414[color][2];
            descriptor.field15 = 0xFF;
            descriptor.field18 = 0x440001;
            descriptor.field16 = 0;
            descriptor.field17 = 6;
            firstRandom = func_150ADA20();
            secondRandom = func_150ADA20();
            thirdRandom = func_150ADA20();
            ((Func151AADF8Sub *)sub)->unk_18 = func_1513C73C((s32)&descriptor, 7, 1, (s32)(((Func151AADF8Arg0 *)arg0)->unk_38),
                                     position.x, position.y, position.z, scale, scale,
                                     (u8)(firstRandom & 0xFF), (u8)(((thirdRandom & 1) * 2) + (secondRandom & 1)),
                                     0x20, 0xFF, 1);
            if (((Func151AADF8Sub *)sub)->unk_18 != NULL) {
                func_10022EC0(*(u8 * *)&((Func151AADF8Sub *)sub)->unk_18 + 0xB0, &state, 0x20);
            }
        }
    }
}
f32 func_150ADA68();                                /* extern */

typedef struct {
    u8 pad0[4];
    u8 unk4;
    u8 pad5[3];
    f32 unk8;
    f32 unkC;
    f32 unk10;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    u8 pad1A[2];
    f32 unk1C;
} Game1D6E80Timer;

typedef struct Func151AB090Arg0 {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[0x88];
    /* 0xB0 */ Game1D6E80Timer unk_B0;
} Func151AB090Arg0;

s8 func_151AB090(u8 *arg0) {
    s8 var_a2;
    Game1D6E80Timer *timer;

    var_a2 = 1;
    timer = &((Func151AB090Arg0 *)arg0)->unk_B0;
    if (timer->unk4 == 0) {
        var_a2 = 0;
    }
    timer->unk4 = 0;
    timer->unk14 = timer->unk14 - D_800BE9E4;
    if (timer->unk14 < 0) {
        timer->unk14 = timer->unk16 + (func_150ADA20() % (u32) (timer->unk18 + 1));
        timer->unk10 = timer->unk8 + (timer->unkC * func_150ADA68());
    }
    ((Func151AB090Arg0 *)arg0)->unk_24 += (s32) ((timer->unk10 - (f32) ((Func151AB090Arg0 *)arg0)->unk_24) * timer->unk1C);
    return var_a2;
}

typedef struct Func151AB180Arg0 {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x94];
    /* 0xB0 */ void *unk_B0;
} Func151AB180Arg0;

s32 func_151AB180(void *arg0) {
    u8 (*temp_v0)[0x58];

    temp_v0 = ((Func151AB180Arg0 *)arg0)->unk_B0;
    *(s32 *)((++temp_v0)[0] + 0x18) = 0;
    ((Func151AB180Arg0 *)arg0)->unk_B0 = 0;
    ((Func151AB180Arg0 *)arg0)->unk_18 |= 2;
    func_1513F6C0(arg0, 0, 0);
    return 0;
}
extern f32 D_800A8FEC;

void func_151AB1C4(void *arg0) {
    u8 *object;

    object = ((Func151A99D0Arg0 *)arg0)->unk_18;
    {
        Vec3f position;
        f32 height;

        position.x = ((Func151A99D0Object *)object)->unk_14;
        height = ((Func151A99D0Object *)object)->unk_118;
        if (D_800A8FEC < height) {
            position.y = height + 100.0f;
        } else {
            position.y = ((Func151A99D0Object *)object)->unk_18 + 150.0f;
        }
        position.z = ((Func151A99D0Object *)object)->unk_1C;
        if (func_15045800(&position, 0, position.y - 300.0f, (u8 *)&((Func151A99D0Arg0 *)arg0)->unk_34) != 0) {
            position.y = ((Func151A99D0Arg0 *)arg0)->unk_34;
            func_151ABE40(&position, (u8 *)&((Func151A99D0Arg0 *)arg0)->unk_34, 3, ((Func151A99D0Arg0 *)arg0)->unk_0C,
                          ((Func151A99D0Arg0 *)arg0)->unk_01);
            func_10010FFC(0, 0x11, 0x5208, 0, 0, object);
        }
    }
    func_151AA264(object, (u8 *)&((Func151A99D0Arg0 *)arg0)->unk_34);
}
void *func_10022EC0(void *, const void *, u32);
extern f32 D_800A8FF0;

typedef struct Game1D6E80SpawnPacket {
    void *field_00;
    s8 field_04;
    u8 pad05;
    s16 field_06;
    f32 field_08;
    s32 field_0C;
    s32 field_10;
    u8 field_14;
    u8 pad15[3];
    s32 field_18;
    s8 field_1C;
    u8 pad1D[3];
    f32 field_20;
    f32 field_24;
    f32 field_28;
    f32 field_2C;
    f32 field_30;
    s16 field_34;
    s8 field_36;
    s8 field_37;
    s8 field_38;
    s8 field_39;
} Game1D6E80SpawnPacket;

typedef struct Func151AB2C4Result {
    /* 0x00 */ u8 unk_00[0x58];
    /* 0x58 */ u8 unk_58[0x4];
} Func151AB2C4Result;

s32 func_151AB2C4(s32 arg0, void *arg1) {
    Game1D6E80SpawnPacket packet;
    void *result;

    packet.field_00 = arg1;
    packet.field_06 = 0;
    packet.field_04 = 1;
    packet.field_08 = *(f32 *)(arg0 + 0x118);
    packet.field_0C = 0;
    packet.field_10 = 0;
    packet.field_14 = *(u8 *)(arg0 + 0x3B);
    packet.field_18 = arg0;
    packet.field_1C = 1;
    packet.field_20 = 0.0f;
    packet.field_24 = 0.0f;
    packet.field_28 = 0.0f;
    packet.field_2C = 25.0f;
    packet.field_30 = D_800A8FF0;
    packet.field_34 = 0x12C;
    packet.field_36 = 0xA;
    packet.field_37 = 3;
    packet.field_38 = 0;
    packet.field_39 = 1;
    result = func_1513418C(&packet.field_0C, 0xC, 0xFFU, 0);
    if (result != NULL) {
        func_10022EC0(((Func151AB2C4Result *)result)->unk_58, &packet, 0xC);
    }
    return (s32)result;
}
typedef struct Game1D6E80Burst {
    s32 flags, zero4;
    s16 texture, lifetime;
    s32 zeroC, zero10;
    u8 zero14, zero15, zero16, zero17, zero18, zero19, zero1A;
    u8 alpha, maximum, kind;
    s16 duration, period, zero22;
    f32 zero24, width, height;
    f32 x, y, z;
    f32 zero3C, zero40, zero44;
    f32 vx, vy, vz, rotation;
    s32 mode, unused5C;
    s8 field60, field61, field62, field63;
    u8 pad64[0xC];
} Game1D6E80Burst;

typedef struct Game1D6E80BurstMotion {
    f32 size;
    u8 mode0, mode1, count0, count1;
    f32 amount0, amount1, speed, damping;
    u8 mode2, mode3, count2, count3;
    f32 amount2, amount3, sourceScale;
} Game1D6E80BurstMotion;

void *func_151303BC(s32, u8, s32);
extern f32 D_800A8FF4, D_800A8FF8, D_800A8FFC, D_800A9000;
extern f32 D_800A9004, D_800A9008, D_800A900C, D_800A9010;

typedef struct Func151AB3A4Spawned {
    /* 0x00 */ u8 unk_00[0xA8];
    /* 0xA8 */ u8 unk_A8[0x4];
} Func151AB3A4Spawned;

typedef struct Func151AB3A4Arg6 {
    /* 0x00 */ u8 unk_00[0x60];
    /* 0x60 */ f32 unk_60;
} Func151AB3A4Arg6;

void func_151AB3A4(f32 arg0, f32 arg1, f32 arg2, f32 arg3,
                  f32 arg4, f32 arg5, void *arg6) {
    Game1D6E80Burst burst;
    void *spawned;
    Game1D6E80BurstMotion motion;
    burst.kind = 0x2F;
    burst.texture = 0xC01;
    burst.flags = 0x200005;
    burst.zero4 = 0;
    burst.zero1A = 0;
    burst.zero19 = 0;
    burst.zero18 = 0;
    burst.zero17 = 0;
    burst.zero16 = 0;
    burst.zero15 = 0;
    burst.zero14 = 0;
    burst.zero10 = 0;
    burst.zeroC = 0;
    burst.maximum = 0xFF;
    burst.zero22 = 0;
    burst.zero24 = 0.0f;
    burst.mode = 0x3207;
    burst.field60 = 5;
    burst.field61 = 5;
    burst.field62 = 4;
    burst.field63 = -1;
    burst.x = arg0;
    burst.y = arg1;
    burst.zero3C = 0.0f;
    burst.zero40 = 0.0f;
    burst.zero44 = 0.0f;
    burst.duration = 30;
    burst.period = 8;
    burst.z = arg2;
    motion.sourceScale = ((Func151AB3A4Arg6 *)arg6)->unk_60;
    motion.speed = 4.0f;
    motion.damping = 0.25f;
    motion.mode0 = 0;
    motion.mode1 = 0;
    motion.mode2 = 0;
    motion.mode3 = 0;
    burst.vx = -arg3 * 0.2f;
    burst.vy = 0.0f;
    burst.vz = -arg5 * 0.2f;
    if (func_150ADA20() & 1) burst.mode |= 0x40;
    if (func_150ADA20() & 1) burst.mode |= 0x80;
    burst.lifetime = func_150ADA20() % 51U + 106;
    burst.alpha = func_150ADA20() % 101U + 100;
    motion.size = burst.width = burst.height = func_150ADA68() * 62.0f + 41.0f;
    motion.count0 = func_150ADA20() % 5U + 4;
    motion.count1 = func_150ADA20() % 5U + 4;
    motion.amount0 = (func_150ADA68() * 0.25f + D_800A8FF8) * motion.size;
    motion.amount1 = (func_150ADA68() * 0.25f + D_800A8FFC) * motion.size;
    motion.count2 = func_150ADA20() % 5U + 4;
    motion.count3 = func_150ADA20() % 5U + 4;
    motion.amount2 = (func_150ADA68() * D_800A9000 + D_800A9004) * motion.size;
    motion.amount3 = (func_150ADA68() * D_800A9008 + D_800A900C) * motion.size;
    burst.rotation = (func_150ADA68() * 60.0f + 21.0f) * D_800A9010;
    spawned = func_151303BC((s32)&burst, 2, 0x28);
    if (spawned != NULL) func_10022EC0(((Func151AB3A4Spawned *)spawned)->unk_A8, &motion, 0x28);
}
s32 func_10010F30(s32, s32, s32, s32, s32);
void func_100111C8(s32, void *);
extern void *D_800DBFF0;

typedef struct Func151AB6B8State {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05[0x1];
    /* 0x06 */ u16 unk_06;
} Func151AB6B8State;

typedef struct Func151AB6B8Arg0 {
    /* 0x00 */ u8 unk_00[0x58];
    /* 0x58 */ u8 unk_58[0x6];
    /* 0x5E */ u16 unk_5E;
} Func151AB6B8Arg0;

u8 func_151AB6B8(void *arg0) {
    u8 result;
    u8 *state;

    result = 1;
    state = ((Func151AB6B8Arg0 *)arg0)->unk_58;
    if ((((Func151AB6B8Arg0 *)arg0)->unk_5E != 0) &&
        ((*(s32 *)((u8 *)D_800DBFF0 + 0x5F0) & 1) == 0)) {
        func_100111C8(((Func151AB6B8State *)state)->unk_06, arg0);
        ((Func151AB6B8State *)state)->unk_06 = 0;
    } else if ((((Func151AB6B8State *)state)->unk_06 == 0) &&
               (*(s32 *)((u8 *)D_800DBFF0 + 0x5F0) & 1)) {
        *(s16 *)&((Func151AB6B8State *)state)->unk_06 = (s16)func_10010F30(0x355, 0x7D00, 0x40, 0, 0);
    }
    if (((Func151AB6B8State *)state)->unk_04 == 0) {
        result = 0;
    }
    ((Func151AB6B8State *)state)->unk_04 = 0;
    return result;
}
/* Call context: func_100111C8: unique active project prototype */
/* Call context: func_151346EC: unique active project prototype */
void func_100111C8(s32, void *);

typedef struct Func151AB788Arg0 {
    /* 0x00 */ u8 unk_00[0x58];
    /* 0x58 */ u8 unk_58[0x6];
    /* 0x5E */ u16 unk_5E;
} Func151AB788Arg0;

typedef struct Func151AB788State {
    /* 0x00 */ u8 unk_00[0x6];
    /* 0x06 */ u16 unk_06;
} Func151AB788State;

typedef struct Func151AB788Data {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ s32 unk_1C;
} Func151AB788Data;

void func_151AB788(void *arg0) {
    u8 *state;
    void *data;

    state = ((Func151AB788Arg0 *)arg0)->unk_58;
    data = (u8 *)*(void **)state + 0x58;
    if (((Func151AB788Arg0 *)arg0)->unk_5E != 0) {
        func_100111C8(((Func151AB788State *)state)->unk_06, arg0);
    }
    ((Func151AB788Data *)data)->unk_1C = 0;
    func_151346EC(arg0);
}
/* Call context: func_100111C8: unique active project prototype */
/* Call context: func_1513470C: unique active project prototype */

typedef struct Func151AB7D8Arg0 {
    /* 0x00 */ u8 unk_00[0x58];
    /* 0x58 */ u8 unk_58[0x6];
    /* 0x5E */ u16 unk_5E;
} Func151AB7D8Arg0;

typedef struct Func151AB7D8State {
    /* 0x00 */ u8 unk_00[0x6];
    /* 0x06 */ u16 unk_06;
} Func151AB7D8State;

typedef struct Func151AB7D8Data {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ s32 unk_1C;
} Func151AB7D8Data;

void func_151AB7D8(void *arg0) {
    u8 *state;
    void *data;

    state = ((Func151AB7D8Arg0 *)arg0)->unk_58;
    data = (u8 *)*(void **)state + 0x58;
    if (((Func151AB7D8Arg0 *)arg0)->unk_5E != 0) {
        func_100111C8(((Func151AB7D8State *)state)->unk_06, arg0);
    }
    ((Func151AB7D8Data *)data)->unk_1C = 0;
    func_1513470C(arg0);
}
void func_15141DA4();

typedef struct Func151AB828Arg0 {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
} Func151AB828Arg0;

void func_151AB828(void *arg0) {
    func_15141DA4(((Func151AB828Arg0 *)arg0)->unk_18, 0, 4, arg0);
}
typedef struct Game1D6E80Event {
    void *object;
    u8 value4;
    u8 pad5;
    s16 value6;
    s8 value8;
    s8 value9;
    s8 valueA;
} Game1D6E80Event;

typedef struct Func151AB854Object {
    /* 0x000 */ u8 unk_00[0x4];
    /* 0x004 */ u8 unk_04;
    /* 0x005 */ u8 unk_05[0x36];
    /* 0x03B */ u8 unk_3B;
    /* 0x03C */ u8 unk_3C[0xEB];
    /* 0x127 */ u8 unk_127;
    /* 0x128 */ u8 unk_128[0x1F4];
    /* 0x31C */ u8 *unk_31C;
} Func151AB854Object;

typedef struct Func151AB854Arg0 {
    /* 0x00 */ u8 unk_00[0x1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[0xA];
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 unk_0D[0xB];
    /* 0x18 */ u8 *unk_18;
} Func151AB854Arg0;

typedef struct Func151AB854ObjectUnk31C {
    /* 0x00 */ u8 unk_00[0x66];
    /* 0x66 */ s16 unk_66;
} Func151AB854ObjectUnk31C;

void func_151AB854(u8 *arg0) {
    u8 *object;
    Game1D6E80Event event;
    s32 type;

    object = ((Func151AB854Arg0 *)arg0)->unk_18;
    type = ((Func151AB854Object *)object)->unk_04;
    if ((type == 0) || (type == 1) || (type == 2) || (type == 3) ||
        (type == 4) || (type == 0x96)) {
        event.object = object;
        event.value4 = ((Func151AB854Object *)object)->unk_3B;
        event.value6 = 0x12C;
        event.value8 = 0;
        event.value9 = 0;
        if (((Func151AB854Object *)object)->unk_04 == 0x96) {
            event.valueA = 3;
        } else {
            event.valueA = 0;
        }
        if (((Func151AB854Object *)object)->unk_127 != 0xFF) {
            ((Func151AB854ObjectUnk31C *)((Func151AB854Object *)object)->unk_31C)->unk_66 = 0x1F4;
        }
        func_15190770(&event, 0, ((Func151AB854Arg0 *)arg0)->unk_0C, ((Func151AB854Arg0 *)arg0)->unk_01);
    }
}
void func_151AB920(s32 arg0, s32 arg1) {
}
