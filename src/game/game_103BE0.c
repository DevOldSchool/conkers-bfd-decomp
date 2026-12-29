#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_103BE0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_owner_particle_cores.md
 */

typedef struct {
    void *owner;
    u8 id;
    f32 value;
} Game103BE0LinkA;

typedef struct {
    void *owner;
    u8 id;
    f32 f8, fC, f10, f14, f18;
} Game103BE0LinkB;

typedef struct Game103BE0Owner {
    u8 unk_00[0x3B];
    u8 uniqueId;
} Game103BE0Owner;

typedef struct {
    u8 unk_00[0xA8];
    Game103BE0LinkB link;
} Game103BE0Particle;

f32 random_fraction(void);
void func_150D6C98(Actor *, Vec3f *);
void math_spherical_to_vector(s16, s16, f32, void *);
void *memcpy(void *, const void *, u32);

void func_150D6730(Game103BE0Owner *owner, u8 arg1, s32 group) {
    s32 count;
    SpriteEffectParams packet;
    Game103BE0LinkA linkA;
    Game103BE0Particle *p;
    SpriteEffectParams packetB;
    Game103BE0LinkB linkB;
    u32 random1;
    u32 random0;

    count = random_u32() % 11U + 15;
    linkA.owner = owner;
    linkA.id = owner->uniqueId;
    linkA.value = 0.871118f;
    packet.texture = 0x6C;
    packet.modes = 0x5103;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red2 = 0x14;
    packet.green2 = 0x14;
    packet.blue2 = 0x14;
    packet.colorAlpha = 0xFF;
    packet.red = 0x4B;
    packet.green = 0x4B;
    packet.blue = 0x4B;
    packet.intensity = 0xFF;
    func_150D6C98((Actor *)owner, &packet.position);
    packet.fadeTime = 0xF;
    packet.fadeRate = 0x11;
    packet.flags = 0x84DE01;
    packet.primMode = 8;
    packet.envMode = 6;
    packet.updateCallback = 0x1E;
    packet.expiredCallback = -1;
    packet.drawCallback = -1;
    packet.callbackSet = 8;
    packet.visibility = 0;
    packet.viewMask = 0xFF;
    packet.offset.x = 0.0f;
    packet.offset.y = 0.0f;
    packet.offset.z = 0.0f;
    packet.resizeRate = 1.062733f;
    do {
        packet.alpha = random_u32() % 156U + 100;
        packet.resizeTime = packet.timer = random_u32() % 14U + 8;
        packet.halfWidth = packet.halfHeight = random_fraction() * 207.0f + 238.0f;
        random1 = random_u32();
        random0 = random_u32();
        math_spherical_to_vector((s16)(random1 & 0xFF), (s16)(random0 % 36U - 25),
                      random_fraction() * 30.0f + 25.0f, &packet.velocity);
        packet.gravity = random_fraction() * 0;
        packet.flags &= ~0xC0;
        random1 = (random_u32() & 1) ? 0x80 : 0;
        random0 = (random_u32() & 1) ? 0x40 : 0;
        packet.flags |= (s32)(random0 | random1);
        p = sprite_effect_create_with_ground(&packet, 1, 0, 0xC, arg1, group);
        if (p != 0) {
            memcpy(&p->link, &linkA, 0xC);
        }
        count--;
    } while (count > 0);
    {
        Game103BE0Particle *particle;

        linkB.owner = owner;
        linkB.id = owner->uniqueId;
        linkB.f8 = 0.0f;
        linkB.f10 = 2392.16f;
        linkB.fC = random_fraction() * 3.0f + 9.0f;
        linkB.f14 = random_fraction() * 80.0f + 100.0f;
        linkB.f18 = linkB.f14 / (linkB.fC * linkB.fC);
        packetB.alpha = linkB.f14;
        packetB.texture = 0x79;
        packetB.modes = 0x4403;
        packetB.geometrySet = 0x200005;
        packetB.geometryClear = 0;
        packetB.frame = 0;
        packetB.frameSpeed = 0;
        packetB.red2 = 0xFF;
        packetB.green2 = 0xFF;
        packetB.blue2 = 0xDF;
        packetB.colorAlpha = 0xFF;
        packetB.red = 0xFF;
        packetB.green = 0xFF;
        packetB.blue = 0xFF;
        packetB.intensity = 0xFF;
        func_150D6C98((Actor *)owner, &packetB.position);
        packetB.offset = gVectorZero;
        packetB.fadeTime = 1;
        packetB.fadeRate = 0xFF;
        packetB.resizeTime = 1;
        packetB.resizeRate = 1.0f;
        random1 = (random_u32() & 1) ? 0x40 : 0;
        random0 = (random_u32() & 1) ? 0x80 : 0;
        packetB.flags = random0 | 0x4C000 | random1;
        packetB.primMode = 6;
        packetB.envMode = 6;
        packetB.updateCallback = 0x1F;
        packetB.expiredCallback = -1;
        packetB.drawCallback = -1;
        packetB.callbackSet = 9;
        packetB.visibility = 0;
        packetB.viewMask = 0xFF;
        packetB.velocity = gVectorZero;
        packetB.timer = 0x12C;
        packetB.halfHeight = 0.0f;
        packetB.halfWidth = 0.0f;
        packetB.gravity = 0.0f;
        particle = sprite_effect_create_with_ground(&packetB, 1, 0, 0x1C, arg1, group);
        if (particle != 0) {
            memcpy(&particle->link, &linkB, 0x1C);
        }
    }
}

void func_150D6C98(Actor *arg0, Vec3f *arg1) {
    arg1->x = arg0->x_position;
    arg1->y = (arg0->y_position + 60.0f);
    arg1->z = arg0->z_position;
}

void vector_damp(void *, f32);

s32 func_150D6CC4(SpriteEffect *arg0, s32 arg1) {
    Game103BE0LinkA *state;
    Actor *object;

    state = (Game103BE0LinkA *)(arg0 + 1);
    object = state->owner;
    if (object->interaction_state == 0 || object->unique_id != state->id) {
        return 0;
    }
    func_150D6C98(object, &arg0->position);
    {
        Vec3f previous = arg0->velocity;
        f32 changeX;
        f32 changeY;
        f32 changeZ;

        arg0->velocity.y += arg0->gravity * gFrameTimeStep;
        vector_damp(&arg0->velocity, state->value);
        changeX = (arg0->velocity.x - previous.x) * gFrameTimeStepInverse;
        changeY = (arg0->velocity.y - previous.y) * gFrameTimeStepInverse;
        changeZ = (arg0->velocity.z - previous.z) * gFrameTimeStepInverse;
        arg0->offset.x += previous.x * gFrameTimeStep +
            changeX * gFrameTimeStep * gFrameTimeStep * 0.5f;
        arg0->offset.y += previous.y * gFrameTimeStep +
            changeY * gFrameTimeStep * gFrameTimeStep * 0.5f;
        arg0->offset.z += previous.z * gFrameTimeStep +
            changeZ * gFrameTimeStep * gFrameTimeStep * 0.5f;
    }
    return 1;
}

void func_150D6E60(SpriteEffect *arg0, EffectEvent *arg1, u8 arg2) {
    s32 temp_t6;
    EffectOwner *temp_v0;

    temp_t6 = arg2;
    temp_v0 = (EffectOwner *)(arg0 + 1);
    if (temp_t6 == 0x2D) {
        if ((s32)temp_v0->actor == arg1->subject.address) {
            temp_v0->actor = (struct Actor *)arg1->unk_04.address;
            temp_v0->actorKey = arg1->unk_09;
        } else if ((s32)temp_v0->actor == arg1->unk_04.address) {
            EffectOwner *dst = temp_v0;

            dst->actor = (struct Actor *)arg1->subject.address;
            dst->actorKey = arg1->unk_08;
        }
    } else if (temp_t6 == 0) {
        s32 temp_v1 = arg1->subject.address;

        if ((temp_v1 == (s32)temp_v0->actor) ||
            (arg1->unk_04.key == temp_v0->actorKey)) {
            effect_destroy(arg0);
        }
    }
}
/* Call context: func_150D6C98: unique active project prototype */
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

s32 func_150D6F0C(SpriteEffect *arg0, s32 arg1) {
    Actor *owner;
    Game103BE0LinkB *link;

    owner = ((Game103BE0LinkB *)(arg0 + 1))->owner;
    link = (Game103BE0LinkB *)(arg0 + 1);
    if ((owner->interaction_state == 0) || (owner->unique_id != link->id)) {
        return 0;
    }
    func_150D6C98(owner, &arg0->position);
    arg0->halfWidth =
        arg0->halfHeight =
        link->f10 * sqrtf(link->f8);
    arg0->alpha = (s8) (u32) (link->f14 - ((link->f18 * link->f8) * link->f8));
    link->f8 = (f32) (link->f8 + gFrameTimeStep);
    if (link->fC < link->f8) {
        return 0;
    }
    return 1;
}
void func_150D7068(SpriteEffect *arg0, EffectEvent *arg1, u8 arg2) {
    s32 temp_t6;
    EffectOwner *temp_v0;

    temp_t6 = arg2;
    temp_v0 = (EffectOwner *)(arg0 + 1);
    if (temp_t6 == 0x2D) {
        if ((s32)temp_v0->actor == arg1->subject.address) {
            temp_v0->actor = (struct Actor *)arg1->unk_04.address;
            temp_v0->actorKey = arg1->unk_09;
        } else if ((s32)temp_v0->actor == arg1->unk_04.address) {
            EffectOwner *dst = temp_v0;

            dst->actor = (struct Actor *)arg1->subject.address;
            dst->actorKey = arg1->unk_08;
        }
    } else if (temp_t6 == 0) {
        s32 temp_v1 = arg1->subject.address;

        if ((temp_v1 == (s32)temp_v0->actor) ||
            (arg1->unk_04.key == temp_v0->actorKey)) {
            effect_destroy(arg0);
        }
    }
}
