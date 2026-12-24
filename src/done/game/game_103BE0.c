#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_103BE0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_owner_particle_cores.md
 */

typedef struct {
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
    u8 field65, field66, pad67[9];
} Game103BE0Descriptor;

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
    u8 unk_3B;
} Game103BE0Owner;

typedef struct {
    u8 unk_00[0xA8];
    Game103BE0LinkB link;
} Game103BE0Particle;

f32 func_150ADA68(void);
void func_150D6C98(struct127 *, Vec3f *);
void func_15143794(s16, s16, f32, void *);
void *func_10022EC0(void *, const void *, u32);

void func_150D6730(Game103BE0Owner *arg0, u8 arg1, s32 arg2) {
    s32 count;
    Game103BE0Descriptor packet;
    Game103BE0LinkA linkA;
    Game103BE0Particle *p;
    Game103BE0Descriptor packetB;
    Game103BE0LinkB linkB;
    u32 random1;
    u32 random0;

    count = func_150ADA20() % 11U + 15;
    linkA.owner = arg0;
    linkA.id = arg0->unk_3B;
    linkA.value = 0.871118f;
    packet.field1D = 0x6C;
    packet.field08 = 0x5103;
    packet.field00 = 0x200005;
    packet.field04 = 0;
    packet.field0C = 0;
    packet.field10 = 0;
    packet.colors[4] = 0x14;
    packet.colors[5] = 0x14;
    packet.colors[6] = 0x14;
    packet.colors[3] = 0xFF;
    packet.colors[0] = 0x4B;
    packet.colors[1] = 0x4B;
    packet.colors[2] = 0x4B;
    packet.field1C = 0xFF;
    func_150D6C98((struct127 *)arg0, &packet.position);
    packet.field1E = 0xF;
    packet.field20 = 0x11;
    packet.flags = 0x84DE01;
    packet.field60 = 8;
    packet.field61 = 6;
    packet.field62 = 0x1E;
    packet.field63 = -1;
    packet.field64 = -1;
    packet.field65 = 8;
    packet.field5C = 0;
    packet.field66 = 0xFF;
    packet.base.x = 0.0f;
    packet.base.y = 0.0f;
    packet.base.z = 0.0f;
    packet.scale = 1.062733f;
    do {
        packet.colors[7] = func_150ADA20() % 156U + 100;
        packet.field22 = packet.field0A = func_150ADA20() % 14U + 8;
        packet.size1 = packet.size2 = func_150ADA68() * 207.0f + 238.0f;
        random1 = func_150ADA20();
        random0 = func_150ADA20();
        func_15143794((s16)(random1 & 0xFF), (s16)(random0 % 36U - 25),
                      func_150ADA68() * 30.0f + 25.0f, &packet.velocity);
        packet.field54 = func_150ADA68() * 0;
        packet.flags &= ~0xC0;
        random1 = (func_150ADA20() & 1) ? 0x80 : 0;
        random0 = (func_150ADA20() & 1) ? 0x40 : 0;
        packet.flags |= (s32)(random0 | random1);
        p = func_15130280(&packet, 1, 0, 0xC, arg1, arg2);
        if (p != 0) {
            func_10022EC0(&p->link, &linkA, 0xC);
        }
        count--;
    } while (count > 0);
    {
        Game103BE0Particle *particle;

        linkB.owner = arg0;
        linkB.id = arg0->unk_3B;
        linkB.f8 = 0.0f;
        linkB.f10 = 2392.16f;
        linkB.fC = func_150ADA68() * 3.0f + 9.0f;
        linkB.f14 = func_150ADA68() * 80.0f + 100.0f;
        linkB.f18 = linkB.f14 / (linkB.fC * linkB.fC);
        packetB.colors[7] = linkB.f14;
        packetB.field1D = 0x79;
        packetB.field08 = 0x4403;
        packetB.field00 = 0x200005;
        packetB.field04 = 0;
        packetB.field0C = 0;
        packetB.field10 = 0;
        packetB.colors[4] = 0xFF;
        packetB.colors[5] = 0xFF;
        packetB.colors[6] = 0xDF;
        packetB.colors[3] = 0xFF;
        packetB.colors[0] = 0xFF;
        packetB.colors[1] = 0xFF;
        packetB.colors[2] = 0xFF;
        packetB.field1C = 0xFF;
        func_150D6C98((struct127 *)arg0, &packetB.position);
        packetB.base = D_800A5480;
        packetB.field1E = 1;
        packetB.field20 = 0xFF;
        packetB.field22 = 1;
        packetB.scale = 1.0f;
        random1 = (func_150ADA20() & 1) ? 0x40 : 0;
        random0 = (func_150ADA20() & 1) ? 0x80 : 0;
        packetB.flags = random0 | 0x4C000 | random1;
        packetB.field60 = 6;
        packetB.field61 = 6;
        packetB.field62 = 0x1F;
        packetB.field63 = -1;
        packetB.field64 = -1;
        packetB.field65 = 9;
        packetB.field5C = 0;
        packetB.field66 = 0xFF;
        packetB.velocity = D_800A5480;
        packetB.field0A = 0x12C;
        packetB.size2 = 0.0f;
        packetB.size1 = 0.0f;
        packetB.field54 = 0.0f;
        particle = func_15130280(&packetB, 1, 0, 0x1C, arg1, arg2);
        if (particle != 0) {
            func_10022EC0(&particle->link, &linkB, 0x1C);
        }
    }
}

void func_150D6C98(struct127 *arg0, Vec3f *arg1) {
    arg1->x = arg0->x_position;
    arg1->y = (arg0->y_position + 60.0f);
    arg1->z = arg0->z_position;
}

void func_15131958(void *, f32);

s32 func_150D6CC4(SpriteEffect *arg0, s32 arg1) {
    Game103BE0LinkA *state;
    struct127 *object;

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

        arg0->velocity.y += arg0->gravity * D_800BE9A4;
        func_15131958(&arg0->velocity, state->value);
        changeX = (arg0->velocity.x - previous.x) * D_800BE9A8;
        changeY = (arg0->velocity.y - previous.y) * D_800BE9A8;
        changeZ = (arg0->velocity.z - previous.z) * D_800BE9A8;
        arg0->offset.x += previous.x * D_800BE9A4 +
            changeX * D_800BE9A4 * D_800BE9A4 * 0.5f;
        arg0->offset.y += previous.y * D_800BE9A4 +
            changeY * D_800BE9A4 * D_800BE9A4 * 0.5f;
        arg0->offset.z += previous.z * D_800BE9A4 +
            changeZ * D_800BE9A4 * D_800BE9A4 * 0.5f;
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
            temp_v0->actor = (struct struct127 *)arg1->unk_04.address;
            temp_v0->actorKey = arg1->unk_09;
        } else if ((s32)temp_v0->actor == arg1->unk_04.address) {
            EffectOwner *dst = temp_v0;

            dst->actor = (struct struct127 *)arg1->subject.address;
            dst->actorKey = arg1->unk_08;
        }
    } else if (temp_t6 == 0) {
        s32 temp_v1 = arg1->subject.address;

        if ((temp_v1 == (s32)temp_v0->actor) ||
            (arg1->unk_04.key == temp_v0->actorKey)) {
            func_1516972C(arg0);
        }
    }
}
/* Call context: func_150D6C98: unique active project prototype */
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

s32 func_150D6F0C(u8 *arg0, s32 arg1) {
    u8 *temp_a3;
    u8 *temp_v0;

    temp_a3 = (void *)(*(void **)((u8 *)arg0 + 0xA8));
    temp_v0 = (void *)(arg0 + 0xA8);
    if ((*(s32 *)((u8 *)temp_a3 + 0) == 0) || (*(u8 *)((u8 *)temp_v0 + 4) != *(u8 *)((u8 *)temp_a3 + 0x3B))) {
        return 0;
    }
    func_150D6C98((struct127 *)temp_a3, (Vec3f *)(arg0 + 0x40));
    *(f32 *)((u8 *)arg0 + 0x38) =
        *(f32 *)((u8 *)arg0 + 0x3C) =
        *(f32 *)((u8 *)temp_v0 + 0x10) * sqrtf(*(f32 *)((u8 *)temp_v0 + 8));
    *(s8 *)((u8 *)arg0 + 0x2B) = (s8) (u32) (*(f32 *)((u8 *)temp_v0 + 0x14) - (*(f32 *)((u8 *)temp_v0 + 8) * (*(f32 *)((u8 *)temp_v0 + 8) * *(f32 *)((u8 *)temp_v0 + 0x18))));
    *(f32 *)((u8 *)temp_v0 + 8) = (f32) (*(f32 *)((u8 *)temp_v0 + 8) + D_800BE9A4);
    if (*(f32 *)((u8 *)temp_v0 + 0xC) < *(f32 *)((u8 *)temp_v0 + 8)) {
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
            temp_v0->actor = (struct struct127 *)arg1->unk_04.address;
            temp_v0->actorKey = arg1->unk_09;
        } else if ((s32)temp_v0->actor == arg1->unk_04.address) {
            EffectOwner *dst = temp_v0;

            dst->actor = (struct struct127 *)arg1->subject.address;
            dst->actorKey = arg1->unk_08;
        }
    } else if (temp_t6 == 0) {
        s32 temp_v1 = arg1->subject.address;

        if ((temp_v1 == (s32)temp_v0->actor) ||
            (arg1->unk_04.key == temp_v0->actorKey)) {
            func_1516972C(arg0);
        }
    }
}
