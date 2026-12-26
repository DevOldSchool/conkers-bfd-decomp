#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_125A50.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_continued.md
 */

typedef struct Game125A50Position {
    u8 pad0[0x14];
    Vec3f position14;
} Game125A50Position;

/* The raw callee consumes only a0-a2; incoming a3 is not saved before its call. */
void func_15152B38(Game152B38Config *, u8, s32);

void func_150F85A0(s32 arg0, Game125A50Position *arg1, s32 arg2) {
    Vec3f position;

    position.x = arg1->position14.x;
    position.y = arg1->position14.y + 50.0f;
    position.z = arg1->position14.z;
    {
        LightSettings light;
        s32 coordinates[3];
        Game152B38Config descriptor;

        light.flags = 3;
        light.updateCallback = -1;
        light.timer = (func_150ADA20() % 9U) + 5;
        coordinates[0] = (s32) position.x;
        light.callbackSet = 0;
        coordinates[1] = (s32) position.y;
        coordinates[2] = (s32) position.z;
        light_effect_create(&light, coordinates, (func_150ADA20() % 31U) + 0x5A,
                     0xFF, 0xFF, 0xFF, 0xFF, 0, 0, 0xFF, 1);
        descriptor.countBase = 8;
        descriptor.countRange = 0xC;
        descriptor.position = position;
        descriptor.sizeBase = 3.07f;
        descriptor.sizeRange = 6.2f;
        descriptor.spreadBase = -0.96900004f;
        descriptor.spreadRange = 0.71800005f;
        descriptor.speedBase = 15.0f;
        descriptor.speedRange = 30.0f;
        descriptor.yawBase = 0;
        descriptor.yawRange = 0xFF;
        descriptor.pitchBase = -0x40;
        descriptor.pitchRange = 0x50;
        descriptor.burstBase = 3;
        descriptor.burstRange = 1;
        descriptor.lifeBase = 0x14;
        descriptor.lifeRange = 0xF;
        descriptor.kind = 1;
        descriptor.unk_42 = 4;
        descriptor.unk_43 = 2;
        descriptor.unk_44 = 3;
        descriptor.colorBase[0] = 0xFF;
        descriptor.colorBase[1] = 0xFF;
        descriptor.colorBase[2] = 0xFF;
        descriptor.colorBase[3] = 0xFF;
        descriptor.colorRange[0] = 0;
        descriptor.colorRange[1] = 0;
        descriptor.colorRange[2] = 0;
        descriptor.colorRange[3] = 0;
        descriptor.fadeBase[0] = 0xFF;
        descriptor.fadeBase[1] = 0xFF;
        descriptor.fadeBase[2] = 0xFF;
        descriptor.fadeBase[3] = 0xFF;
        descriptor.fadeRange[0] = 0;
        descriptor.fadeRange[1] = 0;
        descriptor.fadeRange[2] = 0;
        descriptor.fadeRange[3] = 0;
        descriptor.unk_55 = 0xFF;
        descriptor.unk_56 = 0;
        descriptor.unk_57 = 3;
        descriptor.unk_58 = 0x24;
        descriptor.flags = 0x200005;
        descriptor.mode = 0x60600;
        descriptor.duration = 8;
        descriptor.period = 0x1F;
        descriptor.repeat = 1;
        descriptor.unk_6A = 0;
        descriptor.scale = 1.0f;
        descriptor.unk_70 = -1;
        descriptor.unk_71 = 0;
        descriptor.unk_72 = -1;
        descriptor.unk_73 = -1;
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
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void *func_15164F0C(u8, u8, void *, u8, s32);
void *func_151D8868(Game205C90EffectParams *, s32, u8, s32);
f32 func_150ADA68(void);
void func_151C329C(Vec3f *, u8, s32);
void math_spherical_to_vector(s16, s16, f32, void *);
void *func_1513264C(ModelEffectParams *, s32, s32, void *, s32, u8, s32);
void *func_151DB5D0(u8, f32 *, f32 *, f32, f32, f32, f32, s16, u8, s16, s16, u8, u8, s32);

void func_150F892C(Game125A50Owner *arg0) {
    Game125A50Group *group;
    s32 count;

    count = 0;
    {
        Actor *actor;
        s32 i;

        actor = gActors;
        for (i = 0; i < 25; i++) {
            if (actor->id == 0x98 && actor->animationId.uh == 0x1EB && actor->unk222 == 0) {
                count++;
            }
            actor++;
        }
    }
    group = &arg0->group;
    if (count != 0) {
        if (group->count < 7) {
            group->timer -= gFrameTicks * count;
            if (group->timer < 0) {
                Game205C90EffectParams event;

                sound_play((func_150ADA20() % 3U) + 0x2B3, 0x5DC0, 0, 0, -1, group->items[group->count]->x,
                              group->items[group->count]->y, group->items[group->count]->z, 500, 1000);
                group->items[group->count]->active = 1;
                group->count++;
                group->items[group->count]->active = 0;
                func_15164F0C(7, 0, NULL, arg0->unk_C, arg0->unk_1);
                event.flags = 1;
                event.timer = 0x19;
                event.viewMask = 1;
                event.strength = 8;
                event.updateCallback = -1;
                func_151D8868(&event, 0, arg0->unk_C, arg0->unk_1);
                group->timer = (func_150ADA20() % 31U) + 0x46;
            }
        }
        group->soundTimer -= gFrameTicks * count;
        if (group->soundTimer < 0) {
            Game205C90EffectParams event;

            event.flags = 1;
            event.timer = (func_150ADA20() % 21U) + 0xA;
            event.viewMask = 1;
            event.strength = (func_150ADA20() & 3) + 1;
            event.updateCallback = -1;
            func_151D8868(&event, 0, arg0->unk_C, arg0->unk_1);
            sound_play((func_150ADA20() & 3) + 0x6D6, 0x5DC0, 0, 0, -1, group->items[group->count]->x,
                          group->items[group->count]->y, group->items[group->count]->z, 500, 1000);
            group->soundTimer = (func_150ADA20() % 151U) + 0x96;
        }
        group->debrisRate += (0.020000001f + func_150ADA68() * 0.025f) * (gFrameTimeStep * count);
        if (group->debrisRate > 1.0f) {
            s16 sign;
            Vec3f position;

            sign = (group->flags & 1) ? -1 : 1;
            do {
                math_polar_to_xy(((func_150ADA20() % 126U) - 0xDC) * sign, group->radius, &position.x, &position.z);
                position.y = (func_150ADA68() * 150.0f) + 30.0f;
                position.x += group->originX;
                position.z += group->originZ;
                func_151C329C(&position, arg0->unk_C, arg0->unk_1);
                group->debrisRate -= 1.0f;
            } while (group->debrisRate > 1.0f);
        }
        group->sparkRate += (0.020000001f + func_150ADA68() * 0.060000002f) * (gFrameTimeStep * count);
        if (group->sparkRate > 1.0f) {
            s16 sign;
            s16 m;
            ModelEffectParams debris;

            sign = (group->flags & 1) ? -1 : 1;
            debris.unk_00 = 1.0f;
            debris.unk_04 = 1.0f;
            debris.scale.x = 1.0f;
            debris.scale.y = 1.0f;
            debris.scale.z = 1.0f;
            debris.flags = 0x39E8;
            debris.modelIndex = 0x86;
            debris.callbackSet = 0;
            debris.visibility = 0;
            debris.alpha = 0xFF;
            debris.updateCallback = 8;
            debris.updateCallback2 = 0;
            debris.groundCallback = 0;
            debris.unk_64 = 0;
            debris.wallCallback = 0;
            debris.expiredCallback = 0;
            debris.unk_67 = 0;
            debris.matrixCallback = 0;
            debris.unk_6A = 2;
            debris.actor = 0;
            debris.actorKey = 0;
            debris.fadeTime = 0xC;
            debris.fadeRate = 0x15;
            debris.soundHandle = 0;
            debris.rotationSpeed.y = 0.0f;
            do {
                s16 angle;

                m = (func_150ADA20() % 7U) + 5;
                angle = ((func_150ADA20() % 126U) - 0xDC) * sign;
                math_polar_to_xy(angle, group->radius, &debris.position.x, &debris.position.z);
                debris.position.y = (func_150ADA68() * 150.0f) + 30.0f;
                debris.position.x += group->originX;
                debris.position.z += group->originZ;
                while (m > 0) {
                    debris.timer = (func_150ADA20() & 0xF) + 0x23;
                    debris.unk_08 = debris.unk_0C = (func_150ADA68() * 0.012f) + 0.005f;
                    debris.rotation.x = func_150ADA68() * 360.0f;
                    debris.rotation.y = func_150ADA68() * 360.0f;
                    debris.rotation.z = func_150ADA68() * 360.0f;
                    math_spherical_to_vector((func_150ADA20() & 0xF) + (angle - 7), (func_150ADA20() % 37U) - 0x3F,
                                  (func_150ADA68() * 8.0f) + 10.0f, &debris.velocity);
                    debris.rotationSpeed.x = (func_150ADA68() * 32.41f) + -16.205f;
                    debris.rotationSpeed.z = (func_150ADA68() * 32.41f) + -16.205f;
                    debris.gravity = (func_150ADA68() * 0.337f) + -1.177f;
                    func_1513264C(&debris, 3, 1, NULL, 0, 0xFF, 1);
                    m--;
                }
                group->sparkRate -= 1.0f;
            } while (group->sparkRate > 1.0f);
        }
        group->smokeRate += (0.055000003f + func_150ADA68() * 0.05f) * (gFrameTimeStep * count);
        if (group->smokeRate > 1.0f) {
            s16 sign;
            s32 n;
            SpriteEffectParams smoke;

            sign = (group->flags & 1) ? -1 : 1;
            smoke.texture = 0x86;
            smoke.modes = 0x4404;
            smoke.geometrySet = 0x200005;
            smoke.geometryClear = 0x9F0600;
            smoke.frame = 0;
            smoke.frameSpeed = 0;
            smoke.red = 0xFF;
            smoke.green = 0xFF;
            smoke.blue = 0xFF;
            smoke.colorAlpha = 0xFF;
            smoke.red2 = 0xFF;
            smoke.green2 = 0xFF;
            smoke.blue2 = 0xFF;
            smoke.offset = gVectorZero;
            smoke.fadeTime = 8;
            smoke.fadeRate = 0x1F;
            smoke.unk_22 = 1;
            smoke.flags = 0x1C207;
            smoke.unk_60 = 6;
            smoke.unk_61 = 5;
            smoke.updateCallback = -1;
            smoke.expiredCallback = -1;
            smoke.drawCallback = -1;
            smoke.callbackSet = 0;
            smoke.visibility = 0;
            smoke.viewMask = 0xFF;
            smoke.minSize = 0;
            smoke.unk_24 = 1.0f;
            smoke.maxSize = 0.0f;
            do {
                u32 random1;
                u32 random0;
                s16 angle;

                n = (func_150ADA20() % 13U) + 7;
                angle = ((func_150ADA20() % 126U) - 0xDC) * sign;
                math_polar_to_xy(angle, group->radius, &smoke.position.x, &smoke.position.z);
                smoke.position.y = (func_150ADA68() * 150.0f) + 30.0f;
                smoke.position.x += group->originX;
                smoke.position.z += group->originZ;
                while (n > 0) {
                    smoke.timer = (func_150ADA20() % 21U) + 0x1E;
                    smoke.alpha = (func_150ADA20() % 156U) + 100;
                    smoke.halfWidth = smoke.halfHeight = (func_150ADA68() * 110.0f) + 70.0f;
                    smoke.flags &= ~0xC0;
                    random1 = (func_150ADA20() & 1) ? 0x80 : 0;
                    random0 = (func_150ADA20() & 1) ? 0x40 : 0;
                    smoke.flags |= (s32)(random0 | random1);
                    random1 = func_150ADA20();
                    random0 = func_150ADA20();
                    math_spherical_to_vector((random1 % 9U) + (angle - 4), (random0 & 7) - 0x10,
                                  (func_150ADA68() * 10.0f) + 6.0f, &smoke.velocity);
                    smoke.gravity = (func_150ADA68() * 0.268f) + -0.38700002f;
                    func_15130280(&smoke, 1, NULL, 0, 0xFF, 1);
                    n--;
                }
                group->smokeRate -= 1.0f;
            } while (group->smokeRate > 1.0f);
        }
        group->dustRate += (0.33600003f + func_150ADA68() * 0.126f) * (gFrameTimeStep * count);
        if (group->dustRate > 1.0f) {
            s16 sign;
            Vec3f position;
            Vec3f velocity;

            sign = (group->flags & 1) ? -1 : 1;
            do {
                s16 angle;

                angle = ((func_150ADA20() % 126U) - 0xDC) * sign;
                math_polar_to_xy(angle, group->radius, &position.x, &position.z);
                position.y = (func_150ADA68() * 150.0f) + 30.0f;
                position.x += group->originX;
                position.z += group->originZ;
                math_spherical_to_vector((func_150ADA20() % 9U) + angle - 4, (func_150ADA20() & 7) - 0x10,
                              (func_150ADA68() * 6.0f) + 4.0f, &velocity);
                func_151DB5D0(8, &position.x, &velocity.x, (func_150ADA68() * 200.0f) + 200.0f, 1.025439f, 0.938816f,
                              (func_150ADA68() * 0.20700002f) + -0.16900001f, (func_150ADA20() % 21U) + 0x23,
                              (func_150ADA20() % 121U) + 100, 0x32, 5, 0, 0xFF, 1);
                group->dustRate -= 1.0f;
            } while (group->dustRate > 1.0f);
        }
    }
}
