#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1B9210.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1518BD60
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

f32 func_150ADA68(void);
extern f32 D_800A7440;
extern s32 D_800BE9E4;

typedef struct {
    u8 unknown00[12];
    s16 lifetime;
    s16 flags;
    s32 kind;
    u8 unknown14;
    u8 count;
    u8 unknown16[6];
} Game1B9210Spawn;

typedef struct {
    f32 vertical;
    f32 x;
    f32 zero;
    f32 z;
    f32 scale;
    u8 unknown14[4];
    u8 flags, color, alpha, opacity;
    u8 unknown1C[4];
} Game1B9210Motion;

typedef struct {
    s32 field00, field04, field08, field0C, field10, field14, field18;
    u8 field1C, field1D;
    u8 unknown1E[2];
} Game1B9210Setup;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1518BD60 CURRENT (5261) */
void func_1518BD60(u8 *arg0) {
    Game1B9210Spawn spawn;
    Game1B9210Motion motion;
    Game1B9210Setup setup;
    f32 speed;
    f32 sine;
    f32 cosine;
    f32 scale;
    f32 randomFloat;
    u32 angle;
    s32 positionOffset;
    u8 index;
    u8 *slot;
    u8 *actor;

    scale = D_800A7440;
    index = 0;
    do {
        slot = arg0 + index * 4;
        positionOffset = *(s32 *)(slot + 0x2C) - D_800BE9E4;
        *(s32 *)(slot + 0x2C) = positionOffset;
        actor = *(u8 **)(arg0 + 0x24);
        if (actor != 0 && *(s32 *)actor != 0 && *(s32 *)(actor + 0x1D4) != 0 && arg0[0x28] == actor[0x3B]) {
            if (positionOffset < 0) {
                angle = func_150ADA20() % (u32)(*(s16 *)(arg0 + 0x22) + 1);
                sine = func_151423D8((u8)angle);
                cosine = func_151423D8((u8)(angle - 0x40));
                speed = func_150ADA68() * *(f32 *)(arg0 + 0x14) + *(f32 *)(arg0 + 0x10);
                *(s32 *)(slot + 0x2C) = func_150ADA20() % 23U + 5;
                setup.field00 = 0;
                setup.field04 = 1;
                setup.field08 = 0x160600;
                setup.field0C = 3;
                setup.field10 = 0x10;
                setup.field14 = 0x80;
                setup.field18 = 0x20;
                setup.field1C = 0;
                setup.field1D = 9;
                spawn.count = func_150ADA20() % (u32)(*(s16 *)(arg0 + 0x20) + 1) + 3;
                spawn.kind = 1;
                spawn.flags = 1;
                spawn.lifetime = func_150ADA20() % 21U + 0x50;
                motion.color = arg0[0x29];
                randomFloat = func_150ADA68();
                motion.zero = 0.0f;
                motion.scale = scale;
                motion.x = speed * cosine;
                motion.vertical = randomFloat * *(f32 *)(arg0 + 0x1C) + *(f32 *)(arg0 + 0x18);
                motion.z = speed * sine;
                motion.flags = arg0[0x2A] | 8;
                motion.opacity = 0xFF;
                motion.alpha = 0xFF - ((*(u32 *)(*(u8 **)(arg0 + 0x24) + 0x184) >> 5) << 6);
                actor = func_15147DA0(&spawn, &motion, spawn.count * 12 + 8, 5, 1, 0, 2, 1, 0, 0, 0, &setup, 0, arg0[0xC], arg0[1]);
                if (actor != 0) {
                    actor = *(u8 **)(actor + 0x98) + 0x48;
                    *(u8 **)actor = arg0;
                    actor[4] = index;
                }
                actor = *(u8 **)(arg0 + 0x24);
            }
            positionOffset = index * 6;
            *(f32 *)(slot + 0x34) = (f32)*(s16 *)(actor + positionOffset + 0x1AC);
            *(f32 *)(slot + 0x3C) = (f32)*(s16 *)(*(u8 **)(arg0 + 0x24) + positionOffset + 0x1B0);
        }
        index++;
    } while (index < 2);
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1518BD60 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1B9210/func_1518BD60.s")
extern f32 D_800BE9A4;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

typedef struct Game1B9210Model {
    s32 unk_0;
    u8 unk_4[0x37];
    u8 unk_3B;
    u8 unk_3C[0x170];
    s16 joints[2][3];
    s8 unk_1B8;
    u8 unk_1B9;
    s8 unk_1BA;
    u8 unk_1BB[0x19];
    s32 unk_1D4;
} Game1B9210Model;

typedef struct Game1B9210Emitter {
    u8 unk_0[0x24];
    Game1B9210Model *model;
    u8 unk_28;
    u8 unk_29[3];
    s32 timers[2];
    f32 x[2];
    f32 z[2];
} Game1B9210Emitter;

typedef struct Game1B9210TrailPoint {
    Vec3f position;
    f32 velocity;
    u16 angle;
    u8 unk_12[2];
} Game1B9210TrailPoint;

typedef struct Game1B9210TrailLink {
    Game1B9210Emitter *owner;
    s8 index;
} Game1B9210TrailLink;

typedef struct Game1B9210TrailEffect {
    u8 unk_0[4];
    f32 x;
    u8 unk_8[4];
    f32 z;
    f32 gravity;
    u8 unk_14[4];
    u8 flags;
    u8 unk_19[7];
    u8 state;
    u8 unk_21[0x27];
    Game1B9210TrailLink link;
    Vec3f velocities[1];
} Game1B9210TrailEffect;

typedef struct Game1B9210Trail {
    u8 unk_0[0x25];
    u8 length;
    u8 unk_26[6];
    s8 count;
    s8 tail;
    s8 head;
    u8 unk_2F[0x65];
    Game1B9210TrailPoint *points;
    Game1B9210TrailEffect *effect;
} Game1B9210Trail;

s32 func_1518C0B8(Game1B9210Trail *arg0) {
    Game1B9210TrailEffect *effect;
    Game1B9210TrailPoint *points;
    Game1B9210TrailLink *link;
    Vec3f *velocities;
    s32 i;
    Vec3f base;
    f32 sine;
    f32 cosine;
    f32 dx;
    f32 dz;
    f32 inverse;
    f32 rate;
    f32 rotatedX;
    f32 offsetX;
    f32 offsetZ;
    Vec3f *velocity;
    u16 angle;
    u16 step;
    f32 rotatedZ;

    points = arg0->points;
    effect = arg0->effect;
    link = &effect->link;
    velocities = effect->velocities;
    i = arg0->tail;
    if (link->owner->model == NULL || link->owner->model->unk_0 == 0 ||
        link->owner->model->unk_1D4 == 0 || link->owner->model->unk_3B != link->owner->unk_28) {
        return 0;
    }
    base.x = link->owner->model->joints[link->index][0];
    base.y = link->owner->model->joints[link->index][1];
    base.z = link->owner->model->joints[link->index][2];
    dx = link->owner->model->unk_1B8 * 0.00390625f;
    dz = link->owner->model->unk_1BA * 0.00390625f;
    if (dx * dx + dz * dz != 0.0f) {
        // RULE-EXCEPTION: declaration-only -g3 block, the block boundary schedules the nop at 0x1518C224 before b .L4; without it 200, a real block local (inverse) 20 or frame 0x68 (length) 123
        f32 sqrtf(f32);

        inverse = 1.0f / sqrtf(dx * dx + dz * dz);
        sine = dx * inverse;
        cosine = dz * inverse;
    } else {
        // RULE-EXCEPTION: int zero for floats (as in the stores below), one mtc1 zero,$f0 at 0x1518C230 copied by mov.s; 0.0f scores 465
        cosine = sine = 0;
    }
    while (i != arg0->head) {
        // RULE-EXCEPTION: in-place update, keeps addu t1,a2,t8 (base first) at 0x1518C288; &velocities[i] or velocities + i scores 10
        velocity = velocities;
        velocity += i;
        points[i].velocity -= effect->gravity * D_800BE9A4;
        velocity->x += effect->x * D_800BE9A4;
        velocity->y += points[i].velocity;
        velocity->z += effect->z * D_800BE9A4;
        points[i].position.x = velocity->z * sine + (base.x + velocity->x * cosine);
        points[i].position.y = velocity->y + base.y;
        points[i].position.z = -(velocity->x * sine) + (base.z + velocity->z * cosine);
        i++;
        if (i == arg0->length) {
            i = 0;
        }
    }
    if (arg0->count < arg0->length - 1) {
        angle = 0;
        step = 0;
        if (arg0->count != 0) {
            step = 0x1000 / arg0->count;
        }
        points[arg0->head].position = base;
        points[arg0->head].velocity = 0;
        velocities[arg0->head].x = 0;
        velocities[arg0->head].y = 0;
        velocities[arg0->head].z = 0;
        arg0->count++;
        arg0->head++;
        if (arg0->head == arg0->length) {
            arg0->head = 0;
        }
        i = arg0->tail;
        while (i != arg0->head) {
            points[i].angle = angle;
            i++;
            angle += step;
            if (i == arg0->length) {
                i = 0;
            }
        }
    } else {
        rate = 1.0f / D_800BE9A4;
        rotatedX = effect->x * cosine + effect->z * sine;
        rotatedZ = effect->z * cosine - effect->x * sine;
        offsetX = (base.x - link->owner->x[link->index]) * rate;
        offsetZ = (base.z - link->owner->z[link->index]) * rate;
        effect->x = rotatedX + offsetX;
        effect->z = rotatedZ + offsetZ;
        if (effect->flags & 0x17) {
            effect->state = 3;
        } else {
            effect->state = 2;
        }
    }
    return 1;
}
s32 func_1518C540(void *arg0) {
    s32 var_v1;
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)arg0 + 0x98);
    var_v1 = *(s16 *)((u8 *)arg0 + 0x1C);
    var_v1 *= 8;
    if (var_v1 >= 0x100) {
        var_v1 = 0xFF;
    }
    *(s8 *)((u8 *)temp_v0 + 0x1B) = var_v1;
    if ((var_v1 & 0xFF) < 0) {
        return 0;
    }
    return 1;
}
typedef struct Game1B9210EffectPacket {
    u8 pad0[0x80];
    s32 field80;
    u8 pad84[6];
    s16 field8A;
    s16 field8C;
    s16 field8E;
    s16 field90;
    s16 field92;
    s16 field94;
    s16 field96;
    s16 field98;
    u8 pad9A[6];
    s8 fieldA0;
    s8 fieldA1;
    s8 fieldA2;
    u8 fieldA3;
    u8 fieldA4;
    u8 padA5[3];
} Game1B9210EffectPacket;

void func_1516865C(void *, u8, u8, u8, u8);

typedef struct Game18C69CPosition {
    f32 x;
    f32 y;
    f32 z;
    u8 padC[8];
} Game18C69CPosition;
s32 func_1518C57C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4) {
    Game1B9210EffectPacket packet;
    u8 *effect;
    Game18C69CPosition *positions;

    effect = *(u8 **)(arg0 + 0x98);
    positions = *(Game18C69CPosition **)(arg0 + 0x94);
    packet.field80 = 0;
    packet.field8A = 0x100;
    packet.field8C = (s32)positions[*(s8 *)(arg0 + 0x2D)].x;
    packet.field8E = (s32)arg4;
    packet.field90 = (s32)positions[*(s8 *)(arg0 + 0x2D)].z;
    packet.field92 = packet.field94 = (func_150ADA20() % 21U) + 0x23;
    packet.fieldA2 = -1;
    packet.fieldA0 = 0x12;
    packet.field98 = 0xC;
    packet.fieldA1 = 0;
    packet.field96 = (s32)arg4;
    func_1516865C(&packet, 0xFF, 0xFF, 0xFF, 0xFF);
    func_15168800(&packet, arg0[0xC], arg0[1]);
    effect[0x20] = 4;
    return 1;
}

u8 func_151D8E20(void);
f32 func_150ADA68(void);
void func_151DBCBC(u8, f32, s16, s32, f32 *, u8, s32);

s32 func_1518C69C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4,
                   s32 arg5) {
    Game1B9210EffectPacket packet;
    u8 *effect;
    Game18C69CPosition *positions;

    effect = *(u8 **)(arg0 + 0x98);
    positions = *(Game18C69CPosition **)(arg0 + 0x94);
    packet.field80 = 0;
    packet.field8A = 0x100;
    packet.field8C = (s32)positions[*(s8 *)(arg0 + 0x2D)].x;
    packet.field8E = (s32)arg4;
    packet.field90 = (s32)positions[*(s8 *)(arg0 + 0x2D)].z;
    packet.field92 = packet.field94 = (func_150ADA20() % 21U) + 0x23;
    packet.fieldA2 = -1;
    packet.fieldA0 = 0x12;
    packet.field98 = 0xC;
    packet.fieldA1 = 0;
    packet.field96 = (s32)arg4;
    func_1516865C(&packet, 0xFF, 0xFF, 0xFF, 0xFF);
    func_15168800(&packet, arg0[0xC], arg0[1]);
    effect[0x20] = 4;
    {
        u8 kind;
        f32 position[3];

        position[0] = positions[*(s8 *)(arg0 + 0x2D)].x;
        position[1] = arg4;
        position[2] = positions[*(s8 *)(arg0 + 0x2D)].z;
        kind = func_151D8E20();
        func_151DBCBC(kind, func_150ADA68() * 40.0f + 100.0f, 0xFF,
                      arg5, position, arg0[0xC], arg0[1]);
    }
    return 1;
}

void func_1518C850(void *arg0, void *arg1, u8 arg2) {
    if (arg2 == 0x2D) {
        if (*(s32 *)arg1 == *(s32 *)((u8 *)arg0 + 0x24)) {
            *(s32 *)((u8 *)arg0 + 0x24) = *(s32 *)((u8 *)arg1 + 4);
            *(u8 *)((u8 *)arg0 + 0x28) = *(u8 *)((u8 *)arg1 + 9);
        } else if (*(s32 *)((u8 *)arg1 + 4) == *(s32 *)((u8 *)arg0 + 0x24)) {
            u8 *dst = arg0;

            *(s32 *)(dst + 0x24) = *(s32 *)arg1;
            *(u8 *)(dst + 0x28) = *(u8 *)((u8 *)arg1 + 8);
        }
    } else if (arg2 == 0) {
        s32 temp_v0 = *(s32 *)arg1;

        if ((temp_v0 == *(s32 *)((u8 *)arg0 + 0x24)) ||
            (*(u8 *)((u8 *)arg0 + 0x28) == *(u8 *)((u8 *)arg1 + 4))) {
            func_1516972C(arg0);
        }
    }
}
