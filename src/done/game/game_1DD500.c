#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1DD500.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

f32 func_150ADA68(void);
void func_15143794(s16, s16, f32, void *);
void *func_151DA6F8(f32 *, f32 *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);

s32 func_151B0050(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5, s32 arg6, s32 arg7, s16 arg8, s16 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, u8 arg14) {
    f32 position[3];
    f32 velocity[3];
    f32 random_speed;
    u32 random_int2;
    f32 random_float1;
    u32 random_int1;
    u32 random_int0;
    f32 random_float0;

    position[0] = arg2;
    position[1] = arg3;
    position[2] = arg4;
    random_speed = func_150ADA68();
    func_15143794(arg9, arg8, (random_speed * 5.3f) + 4.4f, velocity);
    random_float0 = func_150ADA68();
    random_int0 = func_150ADA20();
    random_int1 = func_150ADA20();
    random_float1 = func_150ADA68();
    random_int2 = func_150ADA20();
    func_151DA6F8(position, velocity, (random_float0 * 0) + 0.68f, (s16) ((random_int0 % 20U) + 0x1F), (random_int1 % 101U) + 0x9B, (random_float1 * 2.33f) + 6.7f, (random_int2 & 1) + 3, 1, 1.0f, 1.0f, 0, 0, 0, 0x10, 0xF, 0, arg14, 1);
    return 1;
}
typedef struct Game1DD500Impact {
    s16 field00;
    s16 field02;
    s16 field04;
    s16 field06;
    f32 position[3];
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
    s16 field34;
    s16 field36;
    s16 field38;
    s16 field3A;
    s8 field3C;
    f32 field40;
    s16 field44;
    s16 field46;
    s32 field48;
} Game1DD500Impact;
typedef struct Game1DD500Hit { f32 height; u8 geometry[0x20]; } Game1DD500Hit;
void func_1504715C(void *, void *);
s32 func_15134070(void *);
void func_15143134(const f32 *, f32 *, s32);
void func_15153F18(s16 *, void *, s32, u8, s32);

/* The point of func_151B01B8's effect in the space of its joint.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
static const f32 D_800AA120[3] = { 0.0f, -12.0f, 96.0f };

/*
 * The optional arg1 actor supplies the effect profile; arg0 supplies the
 * position/transform. Model bytes 83/165 or an absent arg1 select profile 4
 * locally, before the descriptor-variant checks.
 */
void func_151B01B8(void *arg0, void *arg1) {
    Game1DD500Impact packet;
    u8 shade;
    Game1DD500Hit hit;
    s32 effectProfileIndex;

    if ((arg0 != 0) && (*(s32 *)((u8 *)arg0 + 0x1D4) != 0) && ((*(u8 *)((u8 *)arg0 + 0x74) & 0xF) != 0xF)) {
        func_1504715C(&hit, arg0);
        effectProfileIndex = arg1 != 0 ?
            ((*(u8 *)((u8 *)arg1 + 4) == 0x53 || *(u8 *)((u8 *)arg1 + 4) == 0xA5) ?
                4 : func_15134070(arg1)) : 4;
        if (effectProfileIndex != 0x63) {
            if (D_800A3FD8[effectProfileIndex].variant != 2) {
                shade = ((s32) *(u16 *)((u8 *)arg0 + 0x7A) >> 8) + 0x40;
                func_15143134(D_800AA120, &packet.position[0], *(s32 *)((u8 *)arg0 + 0x1D4) + 0x180);
                packet.field2C = 0xA;
                packet.field2E = 0x14;
                packet.field00 = shade - 0x68;
                packet.field14 = 7.22f;
                packet.field02 = 0xD0;
                packet.field04 = -0x1B;
                packet.field06 = 0x36;
                packet.field30 = 3;
                packet.field32 = 2;
                packet.field34 = 0x1E;
                packet.field36 = 0x28;
                packet.field38 = 0x9B;
                packet.field3A = 0x64;
                packet.field18 = 3.04f;
                packet.field1C = 0.81000006f;
                packet.field20 = 0.40500003f;
                packet.field24 = 6.0f;
                packet.field28 = 13.900001f;
                packet.field40 = 0.5f;
                if (D_800A3FD8[effectProfileIndex].variant == 1) {
                    packet.field3C = 1;
                } else {
                    packet.field3C = 0;
                }
                packet.field44 = 0x10;
                packet.field46 = 0xF;
                packet.field48 = 0;
                func_15153F18(&packet.field00, &packet.position[0], (s32) &hit, 0xFF, 1);
            }
        }
    }
}
typedef struct Game1DD500Source {
    u8 pad0[0x14];
    Vec3f position;
} Game1DD500Source;
typedef struct Game1DD500Probe {
    f32 height;
    u8 geometry[0x14];
    s32 unk18;
    s8 unk1C;
    u8 unk1D;
    s32 unk20;
} Game1DD500Probe;
s32 func_1504697C(f32 *, s32, f32, Game1DD500Probe *);
s32 func_15046C80(f32 *, u16, f32, void *);
void *func_15136698(f32, f32, u8, u8, s16, s32, void *, u8, u8, u8, s32);
void func_151D9B8C(u8, f32, u8, void *, f32 *, s16, u8, u8, u8, u8, s32);

void func_151B03B8(Game1DD500Source *arg0, u8 arg1, s32 arg2) {
    Game1DD500Impact packet;
    Game1DD500Hit hit;
    s32 count;
    Game1DD500Probe probe;
    Vec3f top;
    Vec3f pos;
    Vec3f base;
    Game1DD500Probe baseProbe;

    if (arg0 == NULL) {
        return;
    }
    func_1504715C(&hit, arg0);
    packet.position[0] = arg0->position.x;
    packet.position[1] = arg0->position.y;
    packet.position[2] = arg0->position.z;
    packet.field14 = 5.08f;
    packet.field2C = 0xA;
    packet.field02 = 0xFF;
    packet.field04 = -0x3F;
    packet.field2E = 0;
    packet.field00 = 0;
    packet.field06 = 0x2D;
    packet.field30 = 3;
    packet.field32 = 2;
    packet.field34 = 0x28;
    packet.field36 = 0x14;
    packet.field38 = 0x9B;
    packet.field3A = 0x64;
    packet.field3C = 0;
    packet.field44 = 0x10;
    packet.field46 = 0xF;
    packet.field48 = 0;
    packet.field18 = 3.02f;
    packet.field1C = 0.80700004f;
    packet.field20 = 0.70100003f;
    packet.field24 = 18.0f;
    packet.field28 = 11.8f;
    packet.field40 = 0.5f;
    func_15153F18(&packet.field00, &packet.position[0], (s32)&hit, 0xFF, 1);
    count = func_150ADA20() % 6U + 0xC;
    probe.unk18 = 0;
    probe.unk1C = 0;
    probe.unk1D = 0;
    probe.unk20 = 0;
    probe.height = -10000.0f;
    top.y = arg0->position.y + 100.0f;
    if (count != 0) {
        for (;;) {
            func_15143874((s16)(func_150ADA20() & 0xFF), func_150ADA68() * 100.0f + 110.0f, &pos.x, &pos.z);
            pos.x += arg0->position.x;
            pos.z += arg0->position.z;
            top.x = pos.x;
            top.z = pos.z;
            if (func_15046C80(&top.x, 0, arg0->position.y - 500.0f, &probe) == 0) {
                return;
            }
            pos.y = probe.height;
            if (probe.unk1D == 3) {
                return;
            }
            pos.y += 10.0f;
            if (func_150ADA20() & 1) {
                func_151D9B8C(0, func_150ADA68() * 4.5f + 15.0f, func_150ADA68() * 100 + 155, probe.geometry, &pos.x, 0x64, 0, 1, 0, arg1, arg2);
            } else {
                func_151DAB58(0, func_150ADA68() * 5.9f + 6.1f, func_150ADA68() * 100 + 155, &pos.x, 1, arg1, arg2);
            }
            count--;
            if (count == 0) {
                break;
            }
        }
    }
    base.x = arg0->position.x;
    base.y = arg0->position.y;
    base.z = arg0->position.z;
    baseProbe.unk20 = 0;
    baseProbe.unk1D = 0;
    baseProbe.unk1C = 0;
    baseProbe.unk18 = 0;
    baseProbe.height = -10000.0f;
    {
        Vec3f baseTop;

        baseTop.x = base.x;
        baseTop.y = base.y + 100.0f;
        baseTop.z = base.z;
        if (func_1504697C(&baseTop.x, 0, base.y - 500.0f, &baseProbe) == 0) {
            return;
        }
        base.y = baseProbe.height;
        if (baseProbe.unk1D == 3) {
            return;
        }
        base.y += 10.0f;
        func_15136698((func_150ADA68() * 40.0f + 120.0f) * 0.001f, (func_150ADA68() * 123.0f + 123.0f) * 0.00001f, func_150ADA20() % 101U + 0x9B, func_150ADA20() % 101U + 0x64, func_150ADA20() % 56U + 0x46, (s32)baseProbe.geometry, &base, 0, 1, arg1, arg2);
    }
}
void *func_10022EC0(void *, const void *, u32);
/* The independent wrapper preserves the allocator result in v0. */
s32 func_15134070(void *);

typedef struct Game1DD500Owner {
    s32 active;
    u8 kind;
    u8 pad5[0x36];
    u8 id;
    u8 pad3C[0x38];
    u8 flags74;
    u8 pad75[0x15F];
    s32 transform;
} Game1DD500Owner;

typedef struct Game1DD500SparkMotion {
    Vec3f velocity;
    f32 fieldC;
    u8 field10;
    u8 field11;
    u8 field12;
    u8 field13;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    u8 field24;
    u8 field25;
    u8 pad26[2];
} Game1DD500SparkMotion;

typedef struct Game1DD500Particle {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02[0xA];
    u8 unk_0C;
    u8 unk_0D[0x23];
    f32 unk_30;
    Vec3f position;
    Vec3f previous;
    u8 pad4C[0xC];
    s32 flags;
    u8 unk_5C;
    u8 unk_5D[0x1B];
    f32 unk_78;
    u8 unk_7C[0x94];
    Game1DD500SparkMotion motion;
} Game1DD500Particle;

typedef struct Game1DD500Node {
    Game1DD500Particle *object;
    s32 state;
    struct Game1DD500Node *next;
} Game1DD500Node;

typedef struct Game1DD500Packet {
    Game1DD500Owner *owner;
    u8 id;
    s32 count;
    Game1DD500Node nodes[11];
    f32 time;
    u8 kind;
} Game1DD500Packet;

typedef struct Game1DD500Marker {
    Game1DD500Owner *owner;
    u8 id;
} Game1DD500Marker;

void *func_151B09BC(Game1DD500Owner *arg0, u8 *arg1, s16 arg2, u8 arg3, s32 arg4) {
    void *result;
    Game1DD500Packet packet;
    s32 classification;
    u8 timed;
    s16 lifetime;
    Game1DD500Marker marker;

    if (arg0 == NULL) {
        return NULL;
    }
    classification = arg1 != NULL ?
        ((arg1[4] == 0x53 || arg1[4] == 0xA5) ? 4 : func_15134070(arg1)) : 4;
    if (classification == 0x63) {
        return NULL;
    }
    if (D_800A3FD8[classification].variant == 2) {
        return NULL;
    }
    if (D_800A3FD8[classification].variant == 1) {
        packet.kind = 1;
    } else {
        packet.kind = 0;
    }
    marker.owner = arg0;
    marker.id = arg0->id;
    func_151494E0(&marker, 0x13);
    timed = 0;
    if (arg2 == -1) {
        lifetime = 0x12C;
    } else {
        lifetime = arg2;
        timed = 1;
    }
    packet.owner = arg0;
    packet.id = arg0->id;
    packet.count = 0;
    packet.time = 0.0f;
    {
        s32 index;

        for (index = 0; index < 11; index++) {
            packet.nodes[index].object = 0;
            packet.nodes[index].state = 0;
            packet.nodes[index].next = 0;
        }
    }
    result = func_151491F4(lifetime, -1, 0x13, timed, 0xF, 0x98, arg3, arg4);
    if (result != NULL) {
        func_10022EC0((u8 *)result + 0x28, &packet, 0x98);
    }
    return result;
}
typedef struct Game1DD500Mount {
    /* 0x00 */ u8 joint;
    /* 0x04 */ Vec3f offset;
} Game1DD500Mount; /* size 0x10 */

typedef struct Game1DD500SparkPacket {
    u8 kind;
    u8 pad1;
    s16 flags;
    s16 life;
    u8 pad6[2];
    s32 field8;
    s32 fieldC;
    u8 color[4];
    f32 range[2];
    Vec3f position;
    Vec3f direction;
    Vec3f scale;
    s32 mode;
    u8 field44;
    u8 field45;
    u8 pad46[0x12];
} Game1DD500SparkPacket;

void *func_1513D524(void *, u8, u8, u8, u8, u8, s32, u8, s32);
void func_151B1918(u8 *arg0);

/* Joint and joint-space point of the eleven nodes of func_151B0B88's list. */
static const Game1DD500Mount D_800AA12C[11] = {
    { 5, { 0.0f, -10.0f, 159.0f } },
    { 5, { 34.0f, -8.0f, 145.0f } },
    { 5, { -34.0f, -8.0f, 145.0f } },
    { 5, { -52.0f, 10.0f, 104.0f } },
    { 5, { 52.0f, 10.0f, 104.0f } },
    { 5, { 52.0f, 34.0f, 38.0f } },
    { 5, { -52.0f, 34.0f, 38.0f } },
    { 6, { 20.0f, -46.0f, 131.0f } },
    { 6, { -20.0f, -46.0f, 131.0f } },
    { 6, { -46.0f, -26.0f, 84.0f } },
    { 6, { 46.0f, -26.0f, 84.0f } },
};

/* The same for an owner of kind 0x36. */
static const Game1DD500Mount D_800AA1DC[11] = {
    { 4, { 0.0f, -32.0f, 195.0f } },
    { 4, { 40.0f, -25.0f, 154.0f } },
    { 4, { 69.0f, 8.0f, 86.0f } },
    { 4, { 79.0f, 29.0f, 62.0f } },
    { 4, { -79.0f, 29.0f, 62.0f } },
    { 4, { -69.0f, 8.0f, 86.0f } },
    { 4, { -40.0f, -25.0f, 154.0f } },
    { 5, { 0.0f, -47.0f, 101.0f } },
    { 5, { -40.0f, -42.0f, 69.0f } },
    { 5, { 40.0f, -42.0f, 69.0f } },
    { 5, { -72.0f, 10.0f, 3.0f } },
};

void func_151B0B88(u8 *arg0) {
    Game1DD500Packet *list = (Game1DD500Packet *)(arg0 + 0x28);
    u8 failed;

    failed = 0;
    if (list->owner->active == 0 || list->owner->id != list->id) {
        failed = 1;
    }
    if (!failed) {
        Game1DD500Node *head;
        Game1DD500Node *last;
        s32 i;
        u32 count;

        if (list->owner->transform == 0) {
            goto clear;
        }
        head = NULL;
        last = NULL;
        if ((list->owner->flags74 & 0xF) != 0xF) {
            count = 0;
            for (i = 0; i < 11; i++) {
                Game1DD500Node *node = &list->nodes[i];
                s32 keep;

                if (node->object != NULL) {
                    node->object->previous = node->object->position;
                    func_15143134(list->owner->kind == 0x36 ? &D_800AA1DC[i].offset : &D_800AA12C[i].offset,
                                  &node->object->position,
                                  list->owner->kind == 0x36 ? (D_800AA1DC[i].joint << 6) + list->owner->transform : (D_800AA12C[i].joint << 6) + list->owner->transform);
                    node->state -= D_800BE9E4;
                    if (node->state < 0) {
                        Vec3f *velocity = &node->object->motion.velocity;

                        velocity->x = (node->object->position.x - node->object->previous.x) * D_800BE9A8;
                        velocity->y = 0.0f;
                        velocity->z = (node->object->position.z - node->object->previous.z) * D_800BE9A8;
                        func_1513F680(node->object, 0x10, 0x1B, 0, 0x10);
                        node->object->flags |= 1;
                        node->object = NULL;
                        list->count--;
                        keep = 1;
                    } else {
                        keep = 0;
                    }
                } else {
                    keep = 1;
                }
                if (keep) {
                    if (last == NULL) {
                        last = node;
                    }
                    node->next = head;
                    head = node;
                    count++;
                }
            }
            if (count != 0) {
                list->time += func_150ADA68() * 307.0f * 0.001f * D_800BE9A4;
                if (list->time > 1.0f) {
                    Game1DD500SparkPacket packet;
                    Game1DD500SparkMotion motion;

                    last->next = head;
                    packet.kind = D_800AB310[list->kind];
                    packet.flags = 0x1001;
                    packet.life = func_150ADA20() % 51 + 0x34;
                    packet.field8 = 0;
                    packet.fieldC = 0;
                    packet.color[0] = 0;
                    packet.color[1] = 0;
                    packet.color[2] = 0;
                    packet.color[3] = 0xFF;
                    packet.mode = 0;
                    packet.scale.x = 1.0f;
                    packet.scale.y = 1.0f;
                    packet.scale.z = 1.0f;
                    motion.field10 = 0;
                    motion.field11 = 0;
                    packet.direction.x = 0.0f;
                    packet.direction.y = 0.0f;
                    packet.direction.z = 0.0f;
                    motion.field25 = list->kind;
                    motion.field24 = func_150ADA20() & 1;
                    packet.range[0] = 0.0f;
                    packet.range[1] = 0.0f;
                    motion.field14 = 5.0f;
                    motion.field18 = 25.0f;
                    motion.field1C = 2.0f;
                    motion.field20 = 8.0f;
                    do {
                        u32 skip;
                        s32 index;
                        void *result;

                        skip = func_150ADA20() % count;
                        while (skip--) {
                            last = head;
                            head = head->next;
                        }
                        index = head - list->nodes;
                        packet.field45 = func_150ADA20() % 101 + 100;
                        packet.field44 = func_150ADA20() % 101 + 0x9B;
                        motion.field12 = func_150ADA20() % 5 + 4;
                        motion.field13 = func_150ADA20() % 5 + 4;
                        motion.fieldC = (func_150ADA68() * 506.0f + -703.0f) * 0.001f;
                        func_15143134(&D_800AA12C[index].offset, &packet.position, (D_800AA12C[index].joint << 6) + list->owner->transform);
                        packet.direction = packet.position;
                        result = func_1513D524(&packet, 0x11, 0, 0, 0x10, ((func_150ADA20() % 1) ? 1 : 0) | 2, 0x28, arg0[0xC], arg0[1]);
                        head->object = result;
                        if (result != NULL) {
                            func_10022EC0((u8 *)result + 0x110, &motion, sizeof(motion));
                            head->state = func_150ADA20() % 31 + 20;
                            head = head->next;
                            count--;
                            last->next = head;
                            list->count++;
                        }
                        list->time -= 1.0f;
                    } while (list->time > 1.0f && count != 0);
                }
            }
        } else {
        clear:
            if (list->count != 0) {
                func_151B1918(arg0);
            }
        }
    }
    if (failed) {
        *(s16 *)(arg0 + 0xE) = -1;
    }
}
s32 func_15046C80(f32 *, u16, f32, void *);
void func_151D9B8C(u8, f32, u8, void *, f32 *, s16, u8, u8, u8, u8, s32);

s32 func_151B118C(Game1DD500Particle *arg0) {
    f32 displacementX;
    f32 displacementZ;
    f32 displacementY;
    Game1DD500SparkMotion *motion;
    s8 alive;
    f32 oldY;
    f32 previousZ;
    f32 previousX;
    f32 collisionPosition[3];
    f32 effectPosition[3];
    f32 effectSize;

    oldY = arg0->position.y;
    motion = &arg0->motion;
    previousX = motion->velocity.x;
    previousZ = motion->velocity.z;
    alive = 1;
    motion->velocity.x *= 0.25f * D_800BE9A4;
    motion->velocity.z *= 0.25f * D_800BE9A4;
    displacementX = (motion->velocity.x + previousX) * 0.5f * D_800BE9A4;
    displacementY = motion->velocity.y * D_800BE9A4 + motion->fieldC * D_800BE9A4 * D_800BE9A4 * 0.5f;
    displacementZ = (motion->velocity.z + previousZ) * 0.5f * D_800BE9A4;
    motion->velocity.y += motion->fieldC * D_800BE9A4;
    arg0->position.x += displacementX;
    arg0->position.y += displacementY;
    arg0->position.z += displacementZ;
    arg0->previous.x += displacementX;
    arg0->previous.y += displacementY;
    arg0->previous.z += displacementZ;
    arg0->previous.x = arg0->position.x + (arg0->previous.x - arg0->position.x) * 0.70600003f;
    arg0->previous.y = arg0->position.y + (arg0->previous.y - arg0->position.y) * 0.70600003f;
    arg0->previous.z = arg0->position.z + (arg0->previous.z - arg0->position.z) * 0.70600003f;
    if (motion->field24 != 0) {
        collisionPosition[0] = arg0->position.x;
        collisionPosition[1] = oldY - arg0->unk_30;
        collisionPosition[2] = arg0->position.z;
        if (func_15046C80(collisionPosition, 0, arg0->position.y - arg0->unk_30, &arg0->unk_78) != 0) {
            effectPosition[0] = collisionPosition[0];
            effectPosition[1] = arg0->unk_78 + 5.0f;
            effectPosition[2] = collisionPosition[2];
            effectSize = ((motion->field14 + motion->field1C * 0.5f) + (motion->field18 + motion->field20 * 0.5f)) * 0.5f;
            if (func_150ADA20() & 1) {
                func_151D9B8C(motion->field25, effectSize * 1.7f, arg0->unk_5C, arg0->unk_7C,
                              effectPosition, 0x64, 0, 1, 0, arg0->unk_0C, arg0->unk_01);
            } else {
                func_151DAB58(motion->field25, effectSize * 0.68f, arg0->unk_5C, effectPosition, 1,
                              arg0->unk_0C, arg0->unk_01);
            }
            alive = 0;
        }
    }
    return alive;
}
s32 func_151B1478(void *arg0) {
    s16 temp_v0;
    s32 temp_v1;

    temp_v0 = *(s16 *)((u8 *)arg0 + 0x1C);
    if (temp_v0 < 0x20) {
        temp_v1 = temp_v0 * 8;
        if (temp_v1 < (s32) *(u8 *)((u8 *)arg0 + 0x5C)) {
            *(u8 *)((u8 *)arg0 + 0x5C) = (u8) temp_v1;
        }
    }
    return 1;
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 func_15047C00(f32);
f32 func_15047D60(f32);
void func_151D5D60(void *, s16, s32, void **, u8 *);

void *func_151B14AC(u8 *arg0, s16 arg1) {
    void *vertices;
    void *base;
    f32 sine;
    f32 cosine;
    f32 heightCos;
    f32 heightSin;
    f32 widthCos;
    f32 widthSin;
    f32 negativeWidth;
    f32 sign;
    f32 angle;
    u8 fresh;

    func_151D5D60(arg0 + 0x100, arg1, 0x40, &vertices, &fresh);
    base = vertices;
    if (vertices != 0) {
        if (fresh != 0) {
            func_10022EC0(((void **)(arg0 + 0x100))[arg1], arg0 + 0xC0, 0x40U);
            func_10022EC0(((u8 **)(arg0 + 0x100))[arg1] + 0x40, arg0 + 0xC0, 0x40U);
        }
    } else {
        return 0;
    }
    sign = -1.0f;
    negativeWidth = (D_800DD1E8[arg1] * (*(f32 *)(arg0 + 0x40) - *(f32 *)(arg0 + 0x34)) -
             (*(f32 *)(arg0 + 0x48) - *(f32 *)(arg0 + 0x3C)) * D_800DD1D8[arg1]) * D_800BE9A8;
    if (negativeWidth < 0.0f) {
        sign = 1.0f;
        negativeWidth = -negativeWidth;
    }
    angle = sqrtf(negativeWidth) * 0.25f;
    if (1.5707964f < angle) angle = 1.5707964f;
    angle *= sign;
    sine = func_15047D60(angle);
    cosine = func_15047C00(angle);
    widthCos = *(f32 *)(arg0 + 0x2C) * cosine;
    widthSin = *(f32 *)(arg0 + 0x2C) * sine;
    heightCos = *(f32 *)(arg0 + 0x30) * cosine;
    heightSin = *(f32 *)(arg0 + 0x30) * sine;
    negativeWidth = -widthCos;
    *(s16 *)vertices = (s32)(*(f32 *)(arg0 + 0x34) + D_800DD1E8[arg1] * negativeWidth);
    *(s16 *)((u8 *)vertices + 2) = (s32)(*(f32 *)(arg0 + 0x38) + widthSin);
    *(s16 *)((u8 *)vertices + 4) = (s32)(*(f32 *)(arg0 + 0x3C) - D_800DD1D8[arg1] * negativeWidth);
    *(s16 *)((u8 *)vertices + 6) = 0;
    *(s16 *)((u8 *)vertices + 0x10) = (s32)(*(f32 *)(arg0 + 0x34) + D_800DD1E8[arg1] * widthCos);
    *(s16 *)((u8 *)vertices + 0x12) = (s32)(*(f32 *)(arg0 + 0x38) - widthSin);
    *(s16 *)((u8 *)vertices + 0x14) = (s32)(*(f32 *)(arg0 + 0x3C) - D_800DD1D8[arg1] * widthCos);
    *(s16 *)((u8 *)vertices + 0x16) = 0;
    cosine = widthCos - heightSin;
    *(s16 *)((u8 *)vertices + 0x20) = (s32)(*(f32 *)(arg0 + 0x34) + D_800DD1E8[arg1] * cosine);
    *(s16 *)((u8 *)vertices + 0x22) = (s32)(*(f32 *)(arg0 + 0x38) - widthSin - heightCos);
    *(s16 *)((u8 *)vertices + 0x24) = (s32)(*(f32 *)(arg0 + 0x3C) - D_800DD1D8[arg1] * cosine);
    *(s16 *)((u8 *)vertices + 0x26) = 0;
    cosine = -(widthCos + heightSin);
    *(s16 *)((u8 *)vertices + 0x30) = (s32)(*(f32 *)(arg0 + 0x34) + D_800DD1E8[arg1] * cosine);
    *(s16 *)((u8 *)vertices + 0x32) = (s32)(*(f32 *)(arg0 + 0x38) + widthSin - heightCos);
    *(s16 *)((u8 *)vertices + 0x34) = (s32)(*(f32 *)(arg0 + 0x3C) - D_800DD1D8[arg1] * cosine);
    *(s16 *)((u8 *)vertices + 0x36) = 0;
    return base;
}
/* Call context: func_151423D8: unique active project prototype */

s32 func_151B1828(u8 *arg0) {
    u8 angle;
    f32 second;
    f32 first;
    Game1DD500SparkMotion *state = (Game1DD500SparkMotion *)(arg0 + 0x110);

    arg0[0x120] += *(s8 *)(arg0 + 0x122) * D_800BE9E4;
    arg0[0x121] += *(s8 *)(arg0 + 0x123) * D_800BE9E4;
    angle = arg0[0x120] - 0x40;
    first = func_151423D8(angle);
    second = func_151423D8(state->field11 - 0x40);
    *(f32 *)(arg0 + 0x2C) += ((state->field14 + state->field1C * first) - *(f32 *)(arg0 + 0x2C)) * 0.5f;
    *(f32 *)(arg0 + 0x30) += ((state->field18 + state->field20 * second) - *(f32 *)(arg0 + 0x30)) * 0.5f;
    return 1;
}

void func_151B1918(u8 *arg0) {
    struct {
        s32 head[2];
        s32 count;
        s32 entries[11][3];
    } *list;
    s32 i;

    list = (void *)(arg0 + 0x28);
    list->count = 0;
    *(f32 *)(arg0 + 0xB8) = 0.0f;
    for (i = 0; i < 11; i++) {
        s32 *entry = list->entries[i];

        if (list->entries[i][0] != 0) {
            func_1516972C((void *)entry[0]);
        }
        entry[0] = 0;
        entry[1] = 0;
        entry[2] = 0;
    }
}
void func_151B19A4(void *arg0, void *arg1, u8 arg2) {
    s32 temp_v1;
    u8 *temp_v0;

    temp_v1 = *(s32 *)((u8 *)arg0 + 0x28);
    if ((arg2 == 0) || (arg2 == 0x13)) {
        if ((temp_v1 == *(s32 *)arg1) ||
            (*(u8 *)((u8 *)arg0 + 0x2C) == *(u8 *)((u8 *)arg1 + 4))) {
            func_1516972C(arg0);
        }
    } else {
        temp_v0 = (u8 *)arg0 + 0x28;
        if (arg2 == 0x2D) {
            if (*(s32 *)arg1 == *(s32 *)temp_v0) {
                *(s32 *)temp_v0 = *(s32 *)((u8 *)arg1 + 4);
                *(u8 *)(temp_v0 + 4) = *(u8 *)((u8 *)arg1 + 9);
                return;
            }
            if (*(s32 *)((u8 *)arg1 + 4) == *(s32 *)temp_v0) {
                *(s32 *)temp_v0 = *(s32 *)arg1;
                *(u8 *)(temp_v0 + 4) = *(u8 *)((u8 *)arg1 + 8);
            }
        }
    }
}
void func_151B1918(u8 *arg0);

void func_151B1A58(void *arg0) {
    func_151B1918(arg0);
    func_1514933C(arg0);
}
void func_151B1A84(void *arg0) {
    func_151B1918(arg0);
    func_15149368(arg0);
}
