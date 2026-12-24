#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_F9430.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_radial_particle_composite.md
 */

typedef struct GameF9430Actor {
    u8 unk_000[0x7A];
    u16 unk_07A;
    u8 unk_07C[0x158];
    s32 unk_1D4;
} GameF9430Actor;

typedef struct GameF9430Emitter {
    u8 unk_00;
    u8 unk_01;
    f32 unk_04[3];
    u8 unk_10;
    u8 unk_11;
    s16 unk_12;
    s16 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    s16 unk_28;
} GameF9430Emitter;

/* The three ground spray emitters of func_150CBF80: kind, joint and joint-space point, the base and
 * random part of the particle count, of the two durations and of the two sizes, and a turn of the
 * heading. game_981E0 calls it with emitters 0, 1 and 2.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const GameF9430Emitter D_800A0640[3] = {
    { 78, 27, { -68.0f, 0.0f, -3.0f }, 190, 65, 12, 6, 0.18f, 0.040000003f, 0.1f, 0.060000002f, -114 },
    { 78, 27, { -68.0f, 0.0f, -3.0f }, 190, 65, 17, 6, 0.18f, 0.040000003f, 0.09f, 0.05f, -114 },
    { 77, 27, { 0.0f, 0.0f, 40.0f }, 150, 50, 15, 8, 0.2f, 0.1f, 0.080000006f, 0.040000003f, 0 },
};

typedef struct GameF9430Spray {
    u8 unk_00;
    u8 unk_01;
    s16 kind;
    s16 duration;
    u8 unk_06[2];
    s32 unk_08;
    s32 unk_0C;
    u8 color[4];
    f32 size0;
    f32 size1;
    f32 position[3];
    f32 rotation[3];
    f32 scale[3];
    s32 flags;
    u8 unk_44;
    u8 unk_45;
    u8 unk_46;
    u8 unk_47;
    u8 unk_48[0x10];
} GameF9430Spray;

typedef struct GameF9430SprayTail {
    s16 duration;
    f32 scale;
} GameF9430SprayTail;

typedef struct GameF9430SprayEffect {
    u8 unk_000[0x128];
    GameF9430SprayTail tail;
} GameF9430SprayEffect;

typedef struct GameF9430RadialDesc {
    Vec3f position;
    u8 flags;
    s8 checkCallback;
    u8 unk_0E[2];
    f32 speed;
    s32 segments;
    s16 remaining, growUntil;
    f32 growRate;
    s16 shrinkFrom;
    u8 unk_22[2];
    f32 shrinkRate, emissionRate;
    s8 emitCallback, updateCallback;
    u8 unk_2E[2];
} GameF9430RadialDesc;

void func_15143134(const f32 *, f32 *, s32);
s32 func_15046C80(f32 *, u16, f32, void *);
void func_1504715C(void *, void *);
void func_150CCD90(f32, f32 *, f32 *, f32 *);
f32 func_150ADA68(void);
void *func_10022EC0(void *, const void *, u32);
void func_1514C678(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, s32, u8);
void *func_150C88D0(GameF9430RadialDesc *, s32, u8, s32);

void func_150CBF80(GameF9430Actor *arg0, u8 arg1, s32 arg2, u8 arg3) {
    Vec3f position;
    const GameF9430Emitter *entry;
    f32 red;
    f32 green;
    f32 blue;
    u8 r;
    u8 g;
    u8 b;
    u8 buffer[0x20];
    f32 ground;

    if (arg0 == NULL) {
        return;
    }
    if (arg0->unk_1D4 == 0) {
        return;
    }
    func_1504715C(&ground, arg0);
    entry = &D_800A0640[arg1];
    func_15143134(entry->unk_04, &position.x, arg0->unk_1D4 + (entry->unk_01 << 6));
    {
        f32 probe[3];

        probe[0] = position.x;
        probe[1] = position.y + 200.0f;
        probe[2] = position.z;
        if (func_15046C80(probe, 0, position.y - 2000.0f, &ground) != 0) {
            position.y = ground;
        } else {
            return;
        }
    }
    func_150CCD90(position.z, &red, &green, &blue);
    r = red;
    g = green;
    b = blue;
    {
        GameF9430SprayTail tail;
        GameF9430Spray packet;
        GameF9430SprayEffect *result;
        s16 colors[4][5];

        colors[0][0] = r;
        colors[0][1] = g;
        colors[0][2] = b;
        colors[0][3] = 0xFF;
        colors[0][4] = 0;
        colors[1][0] = r;
        colors[1][1] = g;
        colors[1][2] = b;
        colors[1][3] = 0xFF;
        colors[1][4] = 0;
        colors[2][0] = r;
        colors[2][1] = g;
        colors[2][2] = b;
        colors[2][3] = 0xFF;
        colors[2][4] = 0;
        colors[3][0] = r;
        colors[3][1] = g;
        colors[3][2] = b;
        colors[3][3] = 0xFF;
        colors[3][4] = 0;
        packet.unk_00 = entry->unk_00;
        packet.kind = 0x2601;
        packet.duration = (func_150ADA20() % 51U) + 0x84;
        packet.unk_08 = 0;
        packet.unk_0C = 0;
        packet.color[0] = 0xFF;
        packet.color[1] = 0xFF;
        packet.color[2] = 0xFF;
        packet.color[3] = 0xFF;
        packet.size0 = packet.size1 = (func_150ADA68() * entry->unk_1C) + entry->unk_18;
        packet.position[0] = position.x;
        packet.position[1] = position.y + 10.0f;
        packet.flags = 0x1C0001;
        packet.scale[0] = 1.0f;
        packet.scale[1] = 1.0f;
        packet.scale[2] = 1.0f;
        packet.rotation[0] = 0.0f;
        packet.rotation[1] = 0.0f;
        packet.rotation[2] = 0.0f;
        packet.position[2] = position.z;
        packet.unk_44 = (func_150ADA20() % (entry->unk_11 + 1)) + entry->unk_10;
        packet.unk_45 = 0xFF;
        packet.unk_46 = 0;
        packet.unk_47 = 6;
        tail.duration = packet.duration - (func_150ADA20() % (entry->unk_14 + 1)) - entry->unk_12;
        tail.scale = ((func_150ADA68() * entry->unk_24) + entry->unk_20) * packet.size0;
        result = func_1513D668((s32)&packet, (s32)colors, 0, 0x18, 0, 0,
                               (arg0->unk_07A >> 8) + entry->unk_28, 500.0f, 500.0f, 0,
                               (s32)buffer, 1, 8, arg3, arg2);
        if (result != NULL) {
            func_10022EC0(&result->tail, &tail, 8);
        }
    }
    {
        s16 dustCount;

        dustCount = (func_150ADA20() % 1U) + 0x29;
        func_1514C678(position.x, position.y, position.z, (func_150ADA68() * 50.0f) + 80.0f,
                      0, 0xFF, dustCount, 0x11, 0, 0.0f, 0, arg3);
    }
    {
        GameF9430RadialDesc ring;
        // RULE-EXCEPTION: frame, the reference reserves a home at 0x6C that no instruction touches; without this local rgb sits at 0x68 not 0x64 (sb $t1,0x64(sp) at 0x150CC584; score 17)
        s32 frames;

        ring.position = position;
        ring.flags = 1;
        ring.checkCallback = -1;
        ring.speed = 70.6f;
        ring.segments = 0xC;
        ring.remaining = 0x28;
        ring.growUntil = 0x1E;
        frames = ring.remaining - ring.growUntil;
        ring.growRate = 13.900001f / frames;
        ring.shrinkFrom = 0x19;
        ring.shrinkRate = 13.900001f / ring.shrinkFrom;
        ring.emissionRate = 0.0f;
        ring.emitCallback = -1;
        ring.updateCallback = -1;
        func_150C88D0(&ring, 0, 0xFF, 1);
    }
    {
        s16 debrisCount;
        u8 rgb[3];

        debrisCount = (func_150ADA20() % 14U) + 0xF;
        rgb[0] = r;
        rgb[1] = g;
        rgb[2] = b;
        func_1514C678(position.x, position.y, position.z, (func_150ADA68() * 70.0f) + 70.0f,
                      0, 0xFF, debrisCount, 0x12, 0, 0.0f, (s32)rgb, arg3);
    }
    func_151D5404(&position, 500.0f, 5000.0f, 0.0002f, 0xC, 0xF, 0xFF, 0);
}

s32 func_150CC638(u8 *arg0) {
    f32 temp_fv0;
    u8 *subrecord;
    s32 temp_v0;

    if (*(s32 *)((u8 *)arg0 + 0x58) & 1) {
        subrecord = arg0 + 0x128;
        if (*(s16 *)(arg0 + 0x1C) < 0x20) {
            temp_v0 = *(s16 *)(arg0 + 0x1C) * 8;
            if (temp_v0 < (s32) *(u8 *)((u8 *)arg0 + 0x5C)) {
                *(u8 *)((u8 *)arg0 + 0x5C) = (u8) temp_v0;
            }
        }
        if (*(s16 *)subrecord < *(s16 *)((u8 *)arg0 + 0x1C)) {
            temp_fv0 = *(f32 *)(subrecord + 4) * D_800BE9A4;
            *(f32 *)((u8 *)arg0 + 0x2C) = (f32) (*(f32 *)((u8 *)arg0 + 0x2C) + temp_fv0);
            *(f32 *)((u8 *)arg0 + 0x30) = (f32) (*(f32 *)((u8 *)arg0 + 0x30) + temp_fv0);
        }
    }
    return 1;
}
typedef struct GameF9430Particle {
    s32 flags, field4;
    s16 kind, duration;
    s32 fieldC, field10;
    u8 color0[4], color1[4];
    u8 field1C, field1D;
    s16 field1E, field20, field22;
    f32 field24, size0, size1;
    f32 position[3];
    u8 pad3C[0xC];
    f32 direction[3];
    f32 field54;
    s32 flags58;
    u8 pad5C[4];
    u8 field60, field61, field62;
    s8 field63;
    u8 pad64[0xC];
} GameF9430Particle;

void *func_10022EC0(void *, const void *, u32);
void *func_15130374(s32, u8, s32, u8, s32);
void func_15143794(s16, s16, f32, void *);
f32 func_150ADA68(void);

s32 func_150CC6B8(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                   s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14) {
    void *temp_v0;
    GameF9430Particle packet;
    f32 size;
    f32 sp2C;
    f32 magnitude;
    u32 sp24;

    packet.field1D = 0x29;
    packet.kind = 0xE03;
    packet.flags = 0x200005;
    packet.field4 = 0;
    packet.duration = (func_150ADA20() & 0xF) + 0x14;
    packet.fieldC = 0;
    packet.field10 = 0;
    packet.color1[0] = 0xB0;
    packet.color1[1] = 0xA0;
    packet.color1[2] = 0x2A;
    packet.color0[0] = 0x40;
    packet.color0[1] = 0xB;
    packet.color0[2] = 0x6A;
    packet.color0[3] = 0xFF;
    packet.color1[3] = (func_150ADA20() % 156U) + 0x64;
    packet.field1C = 0xFF;
    packet.field60 = 3;
    packet.field61 = 3;
    size = (func_150ADA68() * D_800A06CC) + 300.0f;
    packet.position[0] = arg2;
    packet.position[1] = arg3;
    packet.position[2] = arg4;
    packet.size0 = size;
    packet.size1 = size;
    sp24 = func_150ADA20();
    magnitude = ((func_150ADA68() * 200.0f) + 350.0f) * 0.1f;
    func_15143794(((s16 *)&arg8)[1], (s16) ((sp24 % 21U) - 0x19), magnitude, &packet.direction);
    packet.flags58 = 0xE05;
    packet.field54 = 0.0f;
    if (func_150ADA20() & 1) {
        packet.flags58 |= 0x40;
    }
    if (func_150ADA20() & 1) {
        packet.flags58 |= 0x80;
    }
    packet.field62 = 8;
    packet.field63 = -1;
    packet.field1E = 0xA;
    packet.field20 = 0x19;
    packet.field22 = 0x1B;
    packet.field24 = 1.04f;
    sp2C = 0.901f;
    temp_v0 = func_15130374((s32) &packet, 1U, 4, ((u8 *)&arg14)[3], 1);
    if (temp_v0 != 0) {
        func_10022EC0((u8 *)temp_v0 + 0xA8, &sp2C, 4U);
    }
    return 1;
}

s32 func_150CC8D4(SpriteEffect *arg0, s32 arg1) {
    f32 *factor;
    s32 remaining;

    factor = (f32 *)(arg0 + 1);
    remaining = D_800BE9E4;
    while (remaining != 0) {
        arg0->velocity.x *= *factor;
        arg0->velocity.z *= *factor;
        remaining--;
    }
    return 1;
}
typedef struct GameF9430TransformParticle {
    f32 field0, field4, size0, size1;
    f32 rotation[3], scale[3], position[3], velocity[3];
    f32 rotationRate[3], field4C;
    s32 flags;
    s16 lifetime;
    u16 resource;
    u8 field58, pad59[3];
    s32 field5C;
    u8 alpha, update, secondary, field63, field64, field65;
    u8 cleanup, special, field68, pad69, field6A, pad6B;
    s32 field6C;
    u8 field70, pad71;
    s16 threshold, rate;
    u8 pad76[6];
} GameF9430TransformParticle;

void *func_15132A4C(void *, s32, s32, s32, u8, s32);

s32 func_150CCA7C(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                  s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                  s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14) {
    f32 size;
    GameF9430TransformParticle packet;
    f32 magnitude;
    u32 random;

    packet.position[0] = arg2;
    packet.position[1] = arg3;
    packet.scale[0] = 1.0f;
    packet.scale[1] = 1.0f;
    packet.scale[2] = 1.0f;
    packet.flags = 0x29E8;
    packet.rotation[0] = 0.0f;
    packet.rotation[1] = 0.0f;
    packet.rotation[2] = 0.0f;
    packet.rotationRate[1] = 0.0f;
    packet.field0 = 1.0f;
    packet.resource = 0x20;
    packet.position[2] = arg4;
    packet.field4 = D_800A06DC;
    random = func_150ADA20();
    magnitude = func_150ADA68();
    func_15143794(((s16 *)&arg8)[1], (s16)((random % 44U) - 0x3F),
                 ((magnitude * 200.0f) + 300.0f) * D_800A06E0,
                 packet.velocity);
    packet.rotationRate[0] = ((func_150ADA68() * 260.0f) + -130.0f) * D_800A06E4;
    packet.rotationRate[2] = ((func_150ADA68() * 260.0f) + -130.0f) * D_800A06E8;
    packet.lifetime = (func_150ADA20() % 51U) + 0x32;
    packet.field4C = ((func_150ADA68() * D_800A06EC) + D_800A06F0) * D_800A06F4;
    size = ((func_150ADA68() * 500.0f) + 100.0f) * D_800A06F8;
    packet.field58 = 0;
    packet.field5C = 0;
    packet.size0 = size;
    packet.size1 = size;
    packet.alpha = (func_150ADA20() % 101U) + 0x9B;
    packet.update = 3;
    packet.secondary = 0;
    packet.field63 = 0;
    packet.field64 = 0;
    packet.field65 = 0;
    packet.cleanup = 0;
    packet.special = 0;
    packet.field68 = 0;
    packet.field6A = 2;
    packet.field6C = 0;
    packet.field70 = 0;
    packet.threshold = 0x20;
    packet.rate = 7;
    func_15132A4C(&packet, 3, 0xFF, 0, ((u8 *)&arg14)[3], 0);
    return 1;
}

s32 func_150CCCB4(ModelEffect *arg0) {
    f32 *rate = &D_800BE9A4;

    arg0->position.x += arg0->velocity.x * *rate;
    arg0->position.y += (arg0->velocity.y * *rate) + (arg0->gravity * *rate * *rate * 0.5f);
    arg0->position.z += arg0->velocity.z * *rate;
    arg0->velocity.y += arg0->gravity * *rate;
    arg0->rotation.x += arg0->rotationSpeed.x * *rate;
    arg0->rotation.y += arg0->rotationSpeed.y * *rate;
    arg0->rotation.z += arg0->rotationSpeed.z * *rate;
    return 1;
}
