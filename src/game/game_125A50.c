#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_125A50.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_continued.md
 */

typedef struct Game125A50Particle {
    s32 field0;
    s32 field4;
    Vec3f position8;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    s16 field2C;
    s16 field2E;
    s16 field30;
    s16 field32;
    s32 field34;
    s32 field38;
    s16 field3C;
    s16 field3E;
    s16 field40;
    u8 fields42[23];
    s32 field5C;
    s32 field60;
    s16 field64;
    s16 field66;
    s16 field68;
    u8 field6A;
    f32 field6C;
    s8 fields70[4];
} Game125A50Particle;

typedef struct Game125A50Light {
    u8 field0;
    s8 field1;
    s16 field2;
    u8 field4;
} Game125A50Light;

typedef struct Game125A50Position {
    u8 pad0[0x14];
    Vec3f position14;
} Game125A50Position;

/* The raw callee consumes only a0-a2; incoming a3 is not saved before its call. */
void func_15152B38(void *, u8, s32);
s32 func_151602C0(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void func_150F85A0(s32 arg0, Game125A50Position *arg1, s32 arg2) {
    Vec3f position;

    position.x = arg1->position14.x;
    position.y = arg1->position14.y + 50.0f;
    position.z = arg1->position14.z;
    {
        Game125A50Light light;
        s32 coordinates[3];
        Game125A50Particle descriptor;

        light.field0 = 3;
        light.field1 = -1;
        light.field2 = (func_150ADA20() % 9U) + 5;
        coordinates[0] = (s32) position.x;
        light.field4 = 0;
        coordinates[1] = (s32) position.y;
        coordinates[2] = (s32) position.z;
        func_151602C0((u8 *)&light, coordinates, (func_150ADA20() % 31U) + 0x5A,
                     0xFF, 0xFF, 0xFF, 0xFF, 0, 0, 0xFF, 1);
        descriptor.field0 = 8;
        descriptor.field4 = 0xC;
        descriptor.position8 = position;
        descriptor.field14 = 3.07f;
        descriptor.field18 = 6.2f;
        descriptor.field1C = -0.96900004f;
        descriptor.field20 = 0.71800005f;
        descriptor.field24 = 15.0f;
        descriptor.field28 = 30.0f;
        descriptor.field2C = 0;
        descriptor.field2E = 0xFF;
        descriptor.field30 = -0x40;
        descriptor.field32 = 0x50;
        descriptor.field34 = 3;
        descriptor.field38 = 1;
        descriptor.field3C = 0x14;
        descriptor.field3E = 0xF;
        descriptor.field40 = 1;
        descriptor.fields42[0] = 4;
        descriptor.fields42[1] = 2;
        descriptor.fields42[2] = 3;
        descriptor.fields42[3] = 0xFF;
        descriptor.fields42[4] = 0xFF;
        descriptor.fields42[5] = 0xFF;
        descriptor.fields42[6] = 0xFF;
        descriptor.fields42[7] = 0;
        descriptor.fields42[8] = 0;
        descriptor.fields42[9] = 0;
        descriptor.fields42[10] = 0;
        descriptor.fields42[11] = 0xFF;
        descriptor.fields42[12] = 0xFF;
        descriptor.fields42[13] = 0xFF;
        descriptor.fields42[14] = 0xFF;
        descriptor.fields42[15] = 0;
        descriptor.fields42[16] = 0;
        descriptor.fields42[17] = 0;
        descriptor.fields42[18] = 0;
        descriptor.fields42[19] = 0xFF;
        descriptor.fields42[20] = 0;
        descriptor.fields42[21] = 3;
        descriptor.fields42[22] = 0x24;
        descriptor.field5C = 0x200005;
        descriptor.field60 = 0x60600;
        descriptor.field64 = 8;
        descriptor.field66 = 0x1F;
        descriptor.field68 = 1;
        descriptor.field6A = 0;
        descriptor.field6C = 1.0f;
        descriptor.fields70[0] = -1;
        descriptor.fields70[1] = 0;
        descriptor.fields70[2] = -1;
        descriptor.fields70[3] = -1;
        func_15152B38(&descriptor, 0xFF, 1);
    }
}

void func_150F884C(s32 arg0, s32 arg1) {
    s32 sp18[2];

    sp18[0] = arg1;
    func_151494E0(&sp18[0], 0x3F);
}
typedef struct Game125A50Item {
    u8 pad0[0x10];
    s16 x;
    s16 y;
    s16 z;
    u8 pad16[0x58];
    u8 active;
} Game125A50Item;

typedef struct Game125A50Group {
    s32 id;
    u8 key;
    u8 flags;
    s16 timer;
    u8 count;
    u8 pad9[3];
    Game125A50Item *items[8];
    f32 dustRate;
    f32 smokeRate;
    f32 sparkRate;
    f32 debrisRate;
    s16 soundTimer;
    u8 pad3E[2];
    f32 originX;
    f32 originZ;
    f32 radius;
} Game125A50Group;

typedef struct Game125A50Owner {
    u8 pad0;
    u8 unk_1;
    u8 pad2[0xA];
    u8 unk_C;
    u8 padD[0x1B];
    Game125A50Group group;
} Game125A50Owner;

typedef struct Game125A50Message {
    s32 id;
    u8 key;
} Game125A50Message;

void func_150F892C(Game125A50Owner *arg0);

void func_150F887C(Game125A50Owner *arg0, Game125A50Message *arg1, u8 arg2) {
    Game125A50Group *group = &arg0->group;

    if (arg2 == 0x42) {
        if (group->key == arg1->key) {
            u8 i;

            for (i = 0; i < 7; i++) {
                group->items[i]->active = 1;
            }
            group->items[7]->active = 0;
            group->count = 7;
        }
    } else if (arg2 == 0x3F) {
        if (group->id == arg1->id) {
            func_150F892C(arg0);
        }
    }
}
typedef struct Game125A50Actor {
    u8 pad0[4];
    u8 kind;
    u8 pad5[0x7F];
    u16 type;
    u8 pad86[0x19C];
    u8 busy;
    u8 pad223[0x109];
} Game125A50Actor;

typedef struct Game125A50Event {
    u8 type;
    u8 pad1;
    s16 duration;
    u8 field4;
    u8 field5;
    s8 field6;
} Game125A50Event;

typedef struct Game125A50Debris {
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
    Vec3f position;
    Vec3f velocity;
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
    u8 pad76[0x2];
    s32 field78;
} Game125A50Debris;

typedef struct Game125A50Smoke {
    s32 field00, field04;
    s16 field08, field0A;
    s32 field0C, field10;
    u8 colors[8];
    u8 field1C, field1D;
    s16 field1E, field20, field22;
    f32 scale, size1, size2;
    Vec3f position, base, velocity;
    f32 field54;
    s32 flags, field5C;
    u8 field60, field61;
    s8 field62, field63, field64;
    u8 field65, field66, pad67;
    s16 field68;
    u8 pad6A[2];
    f32 field6C;
} Game125A50Smoke;

extern Game125A50Actor D_800CC2D0[];
extern s32 D_800BE9E4;
extern f32 D_800BE9A4;
extern Vec3f D_800A5480;
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void *func_15164F0C(u8, u8, void *, u8, s32);
void *func_151D8868(void *, s32, u8, s32);
f32 func_150ADA68(void);
void func_151C329C(Vec3f *, u8, s32);
void func_15143794(s16, s16, f32, void *);
void *func_1513264C(void *, s32, s32, void *, s32, u8, s32);
void *func_151DB5D0(s32, f32 *, f32 *, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32);

void func_150F892C(Game125A50Owner *arg0) {
    Game125A50Group *group;
    s32 count;

    count = 0;
    {
        Game125A50Actor *actor;
        s32 i;

        actor = D_800CC2D0;
        for (i = 0; i < 25; i++) {
            if (actor->kind == 0x98 && actor->type == 0x1EB && actor->busy == 0) {
                count++;
            }
            actor++;
        }
    }
    group = &arg0->group;
    if (count != 0) {
        if (group->count < 7) {
            group->timer -= D_800BE9E4 * count;
            if (group->timer < 0) {
                Game125A50Event event;

                func_10010F88((func_150ADA20() % 3U) + 0x2B3, 0x5DC0, 0, 0, -1, group->items[group->count]->x,
                              group->items[group->count]->y, group->items[group->count]->z, 500, 1000);
                group->items[group->count]->active = 1;
                group->count++;
                group->items[group->count]->active = 0;
                func_15164F0C(7, 0, NULL, arg0->unk_C, arg0->unk_1);
                event.type = 1;
                event.duration = 0x19;
                event.field5 = 1;
                event.field4 = 8;
                event.field6 = -1;
                func_151D8868(&event, 0, arg0->unk_C, arg0->unk_1);
                group->timer = (func_150ADA20() % 31U) + 0x46;
            }
        }
        group->soundTimer -= D_800BE9E4 * count;
        if (group->soundTimer < 0) {
            Game125A50Event event;

            event.type = 1;
            event.duration = (func_150ADA20() % 21U) + 0xA;
            event.field5 = 1;
            event.field4 = (func_150ADA20() & 3) + 1;
            event.field6 = -1;
            func_151D8868(&event, 0, arg0->unk_C, arg0->unk_1);
            func_10010F88((func_150ADA20() & 3) + 0x6D6, 0x5DC0, 0, 0, -1, group->items[group->count]->x,
                          group->items[group->count]->y, group->items[group->count]->z, 500, 1000);
            group->soundTimer = (func_150ADA20() % 151U) + 0x96;
        }
        group->debrisRate += (0.020000001f + func_150ADA68() * 0.025f) * (D_800BE9A4 * count);
        if (group->debrisRate > 1.0f) {
            s16 sign;
            Vec3f position;

            sign = (group->flags & 1) ? -1 : 1;
            do {
                func_15143874(((func_150ADA20() % 126U) - 0xDC) * sign, group->radius, &position.x, &position.z);
                position.y = (func_150ADA68() * 150.0f) + 30.0f;
                position.x += group->originX;
                position.z += group->originZ;
                func_151C329C(&position, arg0->unk_C, arg0->unk_1);
                group->debrisRate -= 1.0f;
            } while (group->debrisRate > 1.0f);
        }
        group->sparkRate += (0.020000001f + func_150ADA68() * 0.060000002f) * (D_800BE9A4 * count);
        if (group->sparkRate > 1.0f) {
            s16 sign;
            s16 m;
            Game125A50Debris debris;

            sign = (group->flags & 1) ? -1 : 1;
            debris.field0 = 1.0f;
            debris.field4 = 1.0f;
            debris.field1C = 1.0f;
            debris.field20 = 1.0f;
            debris.field24 = 1.0f;
            debris.field50 = 0x39E8;
            debris.field56 = 0x86;
            debris.field58 = 0;
            debris.field5C = 0;
            debris.field60 = 0xFF;
            debris.field61 = 8;
            debris.field62 = 0;
            debris.field63 = 0;
            debris.field64 = 0;
            debris.field65 = 0;
            debris.field66 = 0;
            debris.field67 = 0;
            debris.field68 = 0;
            debris.field6A = 2;
            debris.field6C = 0;
            debris.field70 = 0;
            debris.field72 = 0xC;
            debris.field74 = 0x15;
            debris.field78 = 0;
            debris.field44 = 0.0f;
            do {
                s16 angle;

                m = (func_150ADA20() % 7U) + 5;
                angle = ((func_150ADA20() % 126U) - 0xDC) * sign;
                func_15143874(angle, group->radius, &debris.position.x, &debris.position.z);
                debris.position.y = (func_150ADA68() * 150.0f) + 30.0f;
                debris.position.x += group->originX;
                debris.position.z += group->originZ;
                while (m > 0) {
                    debris.field54 = (func_150ADA20() & 0xF) + 0x23;
                    debris.field8 = debris.fieldC = (func_150ADA68() * 0.012f) + 0.005f;
                    debris.field10 = func_150ADA68() * 360.0f;
                    debris.field14 = func_150ADA68() * 360.0f;
                    debris.field18 = func_150ADA68() * 360.0f;
                    func_15143794((func_150ADA20() & 0xF) + (angle - 7), (func_150ADA20() % 37U) - 0x3F,
                                  (func_150ADA68() * 8.0f) + 10.0f, &debris.velocity);
                    debris.field40 = (func_150ADA68() * 32.41f) + -16.205f;
                    debris.field48 = (func_150ADA68() * 32.41f) + -16.205f;
                    debris.field4C = (func_150ADA68() * 0.337f) + -1.177f;
                    func_1513264C(&debris, 3, 1, NULL, 0, 0xFF, 1);
                    m--;
                }
                group->sparkRate -= 1.0f;
            } while (group->sparkRate > 1.0f);
        }
        group->smokeRate += (0.055000003f + func_150ADA68() * 0.05f) * (D_800BE9A4 * count);
        if (group->smokeRate > 1.0f) {
            s16 sign;
            s32 n;
            Game125A50Smoke smoke;

            sign = (group->flags & 1) ? -1 : 1;
            smoke.field1D = 0x86;
            smoke.field08 = 0x4404;
            smoke.field00 = 0x200005;
            smoke.field04 = 0x9F0600;
            smoke.field0C = 0;
            smoke.field10 = 0;
            smoke.colors[0] = 0xFF;
            smoke.colors[1] = 0xFF;
            smoke.colors[2] = 0xFF;
            smoke.colors[3] = 0xFF;
            smoke.colors[4] = 0xFF;
            smoke.colors[5] = 0xFF;
            smoke.colors[6] = 0xFF;
            smoke.base = D_800A5480;
            smoke.field1E = 8;
            smoke.field20 = 0x1F;
            smoke.field22 = 1;
            smoke.flags = 0x1C207;
            smoke.field60 = 6;
            smoke.field61 = 5;
            smoke.field62 = -1;
            smoke.field63 = -1;
            smoke.field64 = -1;
            smoke.field65 = 0;
            smoke.field5C = 0;
            smoke.field66 = 0xFF;
            smoke.field68 = 0;
            smoke.scale = 1.0f;
            smoke.field6C = 0.0f;
            do {
                u32 random1;
                u32 random0;
                s16 angle;

                n = (func_150ADA20() % 13U) + 7;
                angle = ((func_150ADA20() % 126U) - 0xDC) * sign;
                func_15143874(angle, group->radius, &smoke.position.x, &smoke.position.z);
                smoke.position.y = (func_150ADA68() * 150.0f) + 30.0f;
                smoke.position.x += group->originX;
                smoke.position.z += group->originZ;
                while (n > 0) {
                    smoke.field0A = (func_150ADA20() % 21U) + 0x1E;
                    smoke.colors[7] = (func_150ADA20() % 156U) + 100;
                    smoke.size1 = smoke.size2 = (func_150ADA68() * 110.0f) + 70.0f;
                    smoke.flags &= ~0xC0;
                    random1 = (func_150ADA20() & 1) ? 0x80 : 0;
                    random0 = (func_150ADA20() & 1) ? 0x40 : 0;
                    smoke.flags |= (s32)(random0 | random1);
                    random1 = func_150ADA20();
                    random0 = func_150ADA20();
                    func_15143794((random1 % 9U) + (angle - 4), (random0 & 7) - 0x10,
                                  (func_150ADA68() * 10.0f) + 6.0f, &smoke.velocity);
                    smoke.field54 = (func_150ADA68() * 0.268f) + -0.38700002f;
                    func_15130280(&smoke, 1, NULL, 0, 0xFF, 1);
                    n--;
                }
                group->smokeRate -= 1.0f;
            } while (group->smokeRate > 1.0f);
        }
        group->dustRate += (0.33600003f + func_150ADA68() * 0.126f) * (D_800BE9A4 * count);
        if (group->dustRate > 1.0f) {
            s16 sign;
            Vec3f position;
            Vec3f velocity;

            sign = (group->flags & 1) ? -1 : 1;
            do {
                s16 angle;

                angle = ((func_150ADA20() % 126U) - 0xDC) * sign;
                func_15143874(angle, group->radius, &position.x, &position.z);
                position.y = (func_150ADA68() * 150.0f) + 30.0f;
                position.x += group->originX;
                position.z += group->originZ;
                func_15143794((func_150ADA20() % 9U) + angle - 4, (func_150ADA20() & 7) - 0x10,
                              (func_150ADA68() * 6.0f) + 4.0f, &velocity);
                func_151DB5D0(8, &position.x, &velocity.x, (func_150ADA68() * 200.0f) + 200.0f, 1.025439f, 0.938816f,
                              (func_150ADA68() * 0.20700002f) + -0.16900001f, (func_150ADA20() % 21U) + 0x23,
                              (func_150ADA20() % 121U) + 100, 0x32, 5, 0, 0xFF, 1);
                group->dustRate -= 1.0f;
            } while (group->dustRate > 1.0f);
        }
    }
}
