#include "types.h"
#include "game_functions.h"
#include "game_vec.h"

/*
 * Reviewed source unit: src/game/game_183640.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151564F8
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game183640Copy3 { s32 words[3]; } Game183640Copy3;
void func_100226F0(void *, s32);

typedef struct Game183640Color {
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
} Game183640Color;

typedef struct Game183640Spawn {
    Vec3f position;
    Vec3f direction;
    f32 speed;
    f32 size;
    Game183640Color colors[2];
    u8 flags;
    s16 lifetime;
    u16 variant;
    f32 scale;
    u8 mode;
    s16 fadeStart;
    s16 fadeRate;
} Game183640Spawn;

typedef struct Game183640ParticleColors {
    s16 unk_0;
    s16 unk_2;
    s16 unk_4;
    Game183640Color color0;
    u8 unk_A[6];
    s16 unk_10;
    u8 unk_12[4];
    Game183640Color color1;
    u8 unk_1A[6];
    s16 unk_20;
    u8 unk_22[4];
    Game183640Color color2;
} Game183640ParticleColors;

typedef struct Game183640Particle {
    u8 unk_0[0x10];
    Vec3f position;
    Vec3f velocity;
    Vec3f origin;
    Vec3f growth;
    u8 flags;
    s16 lifetime;
    u16 variant;
    f32 scale;
    u8 mode;
    s16 fadeStart;
    s16 fadeRate;
    u8 unk_52[0xC];
    Game183640ParticleColors colors;
    u8 unk_88[0x10];
} Game183640Particle;


void *func_15156190(Game183640Spawn *arg0, u8 arg1, s32 arg2, u8 arg3, s32 arg4) {
    Game183640Particle *particle;
    s32 var_a0;
    Game183640ParticleColors *colors;
    Vec3f position;

    switch (arg1) {
        case 0:
            var_a0 = 0x2C;
            break;
        case 1:
            var_a0 = 0x53;
            break;
        default:
            var_a0 = 0x2C;
            break;
    }
    particle = func_15167A68(var_a0, arg4, arg2 + 0x98, 1, arg3, 1);
    if (particle == NULL) {
        return NULL;
    }
    // RULE-EXCEPTION: pointer local, colors holds the record being filled; with direct particle->colors stores the copy at 0x151561FC move $v1,$v0 becomes move $a2,$v0 (score 340); a plain Game183640Particle alias also scores 0
    colors = &particle->colors;
    colors->unk_0 = 0;
    colors->color0.red = arg0->colors[1].red;
    colors->color0.green = arg0->colors[1].green;
    colors->color0.blue = arg0->colors[1].blue;
    colors->color0.alpha = arg0->colors[1].alpha;
    colors->unk_2 = 0;
    colors->unk_4 = 0;
    colors->unk_10 = 0;
    colors->color1.red = arg0->colors[0].red;
    colors->color1.green = arg0->colors[0].green;
    colors->color1.blue = arg0->colors[0].blue;
    colors->color1.alpha = arg0->colors[0].alpha;
    colors->unk_20 = 0;
    colors->color2.red = arg0->colors[0].red;
    colors->color2.green = arg0->colors[0].green;
    colors->color2.blue = arg0->colors[0].blue;
    colors->color2.alpha = arg0->colors[0].alpha;
    position = arg0->position;
    particle->origin = position;
    particle->position = position;
    particle->velocity.x = arg0->direction.x * arg0->speed;
    particle->velocity.y = arg0->direction.y * arg0->speed;
    particle->velocity.z = arg0->direction.z * arg0->speed;
    particle->growth.x = arg0->direction.x * arg0->size;
    particle->growth.y = arg0->direction.y * arg0->size;
    particle->growth.z = arg0->direction.z * arg0->size;
    particle->flags = arg0->flags;
    particle->lifetime = arg0->lifetime;
    particle->variant = arg0->variant;
    particle->scale = arg0->scale;
    particle->mode = arg0->mode;
    particle->fadeStart = arg0->fadeStart;
    particle->fadeRate = arg0->fadeRate;
    func_100226F0(particle->unk_88, 0x10);
    return particle;
}

void func_15156388(s32 arg0, u8 arg1, s32 arg2) {
    func_15156190((Game183640Spawn *)arg0, arg1, arg2, 0xFF, 0);
}
extern f32 D_800BE9A4;
extern s32 D_800BE9E4;

void func_151563B8(u8 *arg0) {
    s32 value;
    s16 product;
    s32 expired;

    expired = 0;
    if (arg0[0x40] & 1) {
        *(s16 *)(arg0 + 0x42) = *(s16 *)(arg0 + 0x42) - D_800BE9E4;
        if (*(s16 *)(arg0 + 0x42) < 0) {
            expired = 1;
        }
    }
    if (expired == 0) {
        *(f32 *)(arg0 + 0x10) += *(f32 *)(arg0 + 0x1C) * D_800BE9A4;
        *(f32 *)(arg0 + 0x14) += *(f32 *)(arg0 + 0x20) * D_800BE9A4;
        *(f32 *)(arg0 + 0x18) += *(f32 *)(arg0 + 0x24) * D_800BE9A4;
        *(f32 *)(arg0 + 0x28) += *(f32 *)(arg0 + 0x34) * D_800BE9A4;
        *(f32 *)(arg0 + 0x2C) += *(f32 *)(arg0 + 0x38) * D_800BE9A4;
        *(f32 *)(arg0 + 0x30) += *(f32 *)(arg0 + 0x3C) * D_800BE9A4;
        if (arg0[0x40] & 8) {
            value = *(s16 *)(arg0 + 0x42);
            if (value < *(s16 *)(arg0 + 0x4E)) {
                product = *(s16 *)(arg0 + 0x50) * *(s16 *)(arg0 + 0x42);
                if (product < arg0[0x4C]) {
                    arg0[0x4C] = product;
                }
            }
        }
    }
    if (expired != 0) {
        func_1516972C(arg0);
    }
}
typedef struct Game183640Vertex {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Game183640Vertex;

typedef struct Game183640Command {
    u32 w0;
    u32 w1;
} Game183640Command;

typedef struct Game183640Beam {
    u8 unk_0[0x10];
    Vec3f position;
    Vec3f velocity;
    Vec3f origin;
    Vec3f growth;
    u8 flags;
    s16 lifetime;
    u16 variant;
    f32 scale;
    u8 mode;
    u8 unk_4D[0xB];
    Game183640Vertex vertices[3];
    Game183640Vertex *buffers[4];
} Game183640Beam;

void *func_10022EC0(void *, const void *, u32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void func_151D5D60(void **, s16, s32, void **, u8 *);
Game183640Command *func_15142B7C(Game183640Command *, s32, s32);
Game183640Command *func_15142C10(Game183640Command *, s32, s32, s32, s32, u8 *);
Game183640Command *func_15142CF0(Game183640Command *, s32, s32, s32, s32, s32, s32, u8 *);
Game183640Command *func_1513F4E4(Game183640Command *, u8, u8 *);
Game183640Command *func_15142FBC(Game183640Command *, s32, s32, u8 *);
extern s32 D_800A4AC8[][2];
extern s32 D_800DBFF0;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151564F8 CURRENT (1352) */
Game183640Command *func_151564F8(Game183640Command *gdl, Game183640Beam *beam, s16 index) {
    f32 scale;
    Vec3f delta;
    Vec3f toCamera;
    Vec3f normal;
    Vec3f *camera;
    f32 lengthSquared;
    u8 flag;
    s16 flags;
    s32 geometry;
    Game183640Vertex *vtx;
    u8 renderMode;
    u8 combineMode;
    u8 created;

    func_151D5D60((void **)beam->buffers, index, sizeof(beam->vertices), (void **)&vtx, &created);
    if (created != 0) {
        func_10022EC0(beam->buffers[index], beam->vertices, sizeof(beam->vertices));
        func_10022EC0(beam->buffers[index] + 3, beam->vertices, sizeof(beam->vertices));
    }
    camera = (Vec3f *)((index * 0x9A0) + D_800DBFF0 + 0x2F8);
    flag = 1;
    flags = beam->flags & 6;
    geometry = 0;
    combineMode = (beam->variant & 0xFF00) >> 8;
    renderMode = beam->variant;
    if (flags & 2) {
        geometry = 0x200;
    }
    if (flags & 4) {
        geometry |= 0x400;
    }
    gdl = func_15142C10(func_15142B7C(gdl, geometry | 5 | 0x200000, 0x1F0600), 0, 0, 0, beam->mode, &flag);
    gdl = func_15142CF0(gdl, 0, 0, 0, 0, 0, 0, &flag);
    gdl = func_15142FBC(func_1513F4E4(gdl, combineMode, &flag), 0x82CA0, D_800A4AC8[renderMode][0] | D_800A4AC8[renderMode][1], &flag);
    delta.x = beam->position.x - beam->origin.x;
    delta.y = beam->position.y - beam->origin.y;
    delta.z = beam->position.z - beam->origin.z;
    toCamera.x = beam->position.x - camera->x;
    toCamera.y = beam->position.y - camera->y;
    toCamera.z = beam->position.z - camera->z;
    normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
    normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
    normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
    lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
    if (lengthSquared == 0.0f) {
        normal.x = normal.y = normal.z = 0.0f;
    } else {
        scale = beam->scale / sqrtf(lengthSquared);
        normal.x *= scale;
        normal.y *= scale;
        normal.z *= scale;
    }
    vtx[0].x = beam->origin.x;
    vtx[0].y = beam->origin.y;
    vtx[0].z = beam->origin.z;
    vtx[1].x = beam->position.x + normal.x;
    vtx[1].y = beam->position.y + normal.y;
    vtx[1].z = beam->position.z + normal.z;
    vtx[2].x = beam->position.x - normal.x;
    vtx[2].y = beam->position.y - normal.y;
    vtx[2].z = beam->position.z - normal.z;
    { Game183640Command *command = gdl++; command->w0 = 0x01003006; command->w1 = (u32)vtx; }
    { Game183640Command *command = gdl++; command->w0 = 0x05000204; command->w1 = 0; }
    return gdl;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151564F8 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_183640/func_151564F8.s")
typedef struct { f32 first, second; } Game183640Pair;

typedef struct {
    Vec3f position;
    s16 field_0C, field_0E, field_10, field_12, field_14, field_16;
    f32 field_18, field_1C, field_20, field_24;
    u8 field_28, field_29, field_2A, field_2B, field_2C;
    u8 field_2D, field_2E, field_2F, field_30;
    u8 pad31;
    s16 field_32, field_34;
    u16 field_36;
    f32 field_38, field_3C;
    u8 field_40, field_41;
    s16 field_42, field_44;
    u8 field_46, field_47;
    u16 field_48;
    u8 pad4A[2];
    s32 field_4C, field_50;
    s16 field_54;
    u8 pad56[2];
    s32 field_58, field_5C;
    u8 field_60, field_61, field_62, field_63, field_64;
    u8 field_65, field_66, field_67, field_68;
    u8 pad69[3];
    Game183640Pair pair_6C;
    s16 field_74, field_76, field_78;
    u8 pad7A[2];
    f32 field_7C;
    s32 field_80;
    u8 field_84, field_85;
    s8 field_86, field_87;
    u8 field_88, field_89, field_8A, field_8B, field_8C;
} Game183640CombinedRecord;

typedef struct {
    s16 field_00, field_02;
    Vec3f position;
    s16 field_10, field_12, field_14, field_16;
    f32 field_18, field_1C, field_20, field_24;
    u8 field_28, field_29, field_2A, field_2B, field_2C;
    u8 field_2D, field_2E, field_2F, field_30;
    u8 pad31;
    s16 field_32, field_34;
    u16 field_36;
    f32 field_38, field_3C;
    u8 field_40, field_41;
    s16 field_42, field_44;
    u8 field_46;
} Game183640BurstDescriptor;

typedef struct {
    s32 field_00, field_04;
    u16 field_08;
    s16 field_0A;
    s32 field_0C, field_10;
    u8 field_14, field_15, field_16, field_17, field_18;
    u8 field_19, field_1A, field_1B, field_1C, field_1D;
    s16 field_1E, field_20, field_22;
    f32 field_24;
    Game183640Pair pair_28;
    Vec3f position;
    u8 unused_3C[0xC];
    f32 field_48, field_4C, field_50, field_54;
    s32 field_58;
    u8 unused_5C[4];
    u8 field_60, field_61;
    s8 field_62, field_63;
    u8 unused_64[0xC];
} Game183640SpriteDescriptor;

void func_151539B4(void *, u8);
void *func_15130374(s32, u8, s32, u8, s32);

void func_151568F8(Game183640CombinedRecord *arg0, u8 arg1) {
    Game183640BurstDescriptor burst;
    Game183640SpriteDescriptor sprite;

    burst.field_00 = arg0->field_0C;
    burst.field_02 = arg0->field_0E;
    burst.position = arg0->position;
    burst.field_10 = arg0->field_10;
    burst.field_14 = arg0->field_14;
    burst.field_12 = arg0->field_12;
    burst.field_16 = arg0->field_16;
    burst.field_18 = arg0->field_18;
    burst.field_1C = arg0->field_1C;
    burst.field_20 = arg0->field_20;
    burst.field_24 = arg0->field_24;
    burst.field_28 = arg0->field_28;
    burst.field_29 = arg0->field_29;
    burst.field_2A = arg0->field_2A;
    burst.field_2B = arg0->field_2B;
    burst.field_2C = arg0->field_2C;
    burst.field_2D = arg0->field_2D;
    burst.field_2E = arg0->field_2E;
    burst.field_2F = arg0->field_2F;
    burst.field_30 = arg0->field_30;
    burst.field_32 = arg0->field_32;
    burst.field_34 = arg0->field_34;
    burst.field_36 = arg0->field_36;
    burst.field_38 = arg0->field_38;
    burst.field_3C = arg0->field_3C;
    burst.field_40 = arg0->field_40;
    burst.field_41 = arg0->field_41;
    burst.field_42 = arg0->field_42;
    burst.field_44 = arg0->field_44;
    burst.field_46 = arg0->field_46;
    func_151539B4(&burst, arg1);
    sprite.field_1D = arg0->field_47;
    sprite.field_08 = arg0->field_48;
    sprite.field_04 = arg0->field_50;
    sprite.field_00 = arg0->field_4C;
    sprite.field_0C = arg0->field_58;
    sprite.field_10 = arg0->field_5C;
    sprite.field_14 = arg0->field_60;
    sprite.field_15 = arg0->field_61;
    sprite.field_16 = arg0->field_62;
    sprite.field_17 = arg0->field_63;
    sprite.field_18 = arg0->field_64;
    sprite.field_19 = arg0->field_65;
    sprite.field_1A = arg0->field_66;
    sprite.position = arg0->position;
    sprite.field_58 = arg0->field_80;
    sprite.field_1B = arg0->field_67;
    sprite.field_1C = arg0->field_68;
    sprite.field_62 = arg0->field_86;
    sprite.field_63 = arg0->field_87;
    sprite.field_1E = arg0->field_74;
    sprite.field_20 = arg0->field_76;
    sprite.field_60 = arg0->field_84;
    sprite.field_61 = arg0->field_85;
    sprite.field_22 = arg0->field_78;
    sprite.field_24 = arg0->field_7C;
    sprite.field_0A = arg0->field_54;
    sprite.pair_28 = arg0->pair_6C;
    sprite.field_48 = 0.0f;
    sprite.field_4C = 0.0f;
    sprite.field_50 = 0.0f;
    sprite.field_54 = 0.0f;
    func_15130374((s32)&sprite, arg0->field_88, 0, arg1, 0);
}
s32 func_151602C0(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_15156D24(void *, u8);

typedef struct Game183640Point {
    f32 x, y, z;
    s32 value;
} Game183640Point;
extern Game183640Point D_800DCA30[3][10];

typedef struct Game183640Light {
    u8 kind;
    s8 mode;
    s16 lifetime;
    u8 state;
} Game183640Light;

void func_15156B54(u8 *arg0) {
    u32 index;
    u32 row;
    s16 *timers;
    Game183640Light light;
    s32 position[3];
    *(s16 *)(arg0 + 0x2C) -= D_800BE9E4;
    if (*(s16 *)(arg0 + 0x2C) < 0) {
        row = func_150ADA20() % 3U;
        index = func_150ADA20() % 10U;
        if (D_800DCA30[row][index].x != 0.0f && D_800DCA30[row][index].y != 0.0f && D_800DCA30[row][index].z != 0.0f) {
            func_15156D24(&D_800DCA30[row][index], arg0[0xC]);
            light.kind = 3;
            light.mode = -1;
            light.lifetime = func_150ADA20() % 11U + 5;
            light.state = 0;
            position[0] = D_800DCA30[row][index].x;
            position[1] = D_800DCA30[row][index].y;
            position[2] = D_800DCA30[row][index].z;
            func_151602C0((u8 *)&light, position, func_150ADA20() % 156U + 0x64,
                         0xFF, 0xFF, 0xFF, 0xFF, 0, 0, arg0[0xC], arg0[1]);
        }
        timers = (s16 *)(arg0 + 0x28);
        timers[2] = timers[0] + func_150ADA20() % (timers[1] + 1);
    }
}
void *func_10022EC0(void *, const void *, u32);
f32 func_150ADA68(void);
void func_151568F8(Game183640CombinedRecord *, u8);

void func_15156D24(void *arg0, u8 arg1) {
    Game183640CombinedRecord record;

    func_10022EC0(&record.position, arg0, 0xC);
    record.field_0C = 10;
    record.field_0E = 30;
    record.field_12 = -63;
    record.field_14 = 255;
    record.field_16 = 128;
    record.field_8A = record.field_28 = record.field_64 = 255;
    record.field_8B = record.field_29 = record.field_65 = 255;
    record.field_8C = record.field_2A = record.field_66 = 255;
    record.field_2B = 255;
    record.field_2C = 255;
    record.field_2D = 255;
    record.field_2E = 255;
    record.field_2F = 255;
    record.field_30 = 9;
    record.field_10 = 0;
    record.field_32 = 5;
    record.field_34 = 10;
    record.field_36 = 0x1601;
    record.field_40 = 100;
    record.field_41 = 155;
    record.field_42 = 4;
    record.field_44 = 63;
    record.field_46 = 0;
    record.field_47 = 43;
    record.field_48 = 0x1A01;
    record.field_4C = 0x200005;
    record.field_50 = 0;
    record.field_20 = 1.6899999f;
    record.field_24 = 1.6899999f;
    record.field_18 = 6.97f;
    record.field_1C = 3.37f;
    record.field_38 = 2.01f;
    record.field_3C = 3.02f;
    record.field_54 = (func_150ADA20() % 3U) + 7;
    record.field_58 = 0;
    record.field_5C = 0;
    record.field_60 = 255;
    record.field_61 = 255;
    record.field_62 = 255;
    record.field_63 = 255;
    func_150ADA20();
    record.field_67 = 255;
    record.field_68 = 255;
    record.pair_6C.first = record.pair_6C.second = (func_150ADA68() * 150.0f) + 196.0f;
    record.field_74 = 4;
    record.field_76 = 63;
    record.field_78 = 22;
    record.field_80 = 0xE01;
    record.field_7C = 1.25f;
    if (func_150ADA20() & 1) {
        record.field_80 |= 0x40;
    }
    if (func_150ADA20() & 1) {
        record.field_80 |= 0x80;
    }
    record.field_84 = 4;
    record.field_85 = 4;
    record.field_86 = -1;
    record.field_87 = -1;
    record.field_88 = 1;
    record.field_89 = 1;
    func_151568F8(&record, arg1);
}
void func_15156F94(u8 *arg0) {
    func_151D5E30(arg0 + 0x88, arg0);
}

void func_15156FB8(void *arg0) {
    func_15156F94(arg0);
    func_15169804(arg0);
}

void func_15156FE4(void *arg0) {
    func_15156F94(arg0);
    func_15169824(arg0);
}
