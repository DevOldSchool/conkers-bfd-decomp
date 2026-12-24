#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1B9210.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

f32 func_150ADA68(void);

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

typedef struct Game1B9210Model {
    s32 unk_0;
    u8 unk_4[0x37];
    u8 unk_3B;
    u8 unk_3C[0x148];
    u32 unk_184;
    u8 unk_188[0x24];
    s16 joints[2][3];
    s8 unk_1B8;
    u8 unk_1B9;
    s8 unk_1BA;
    u8 unk_1BB[0x19];
    s32 unk_1D4;
} Game1B9210Model;

typedef struct Game1B9210Emitter {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2[0xA];
    u8 unk_C;
    u8 unk_D[3];
    f32 speedBase;
    f32 speedRange;
    f32 riseBase;
    f32 riseRange;
    s16 countRange;
    s16 angleRange;
    Game1B9210Model *model;
    u8 unk_28;
    u8 unk_29;
    u8 unk_2A;
    u8 unk_2B;
    s32 timers[2];
    f32 x[2];
    f32 z[2];
} Game1B9210Emitter;

typedef struct Game1B9210TrailLink {
    Game1B9210Emitter *owner;
    s8 index;
} Game1B9210TrailLink;

typedef struct Game1B9210TrailPayload {
    TrailMotion motion;
    Game1B9210TrailLink link;
    Vec3f velocities[1];
} Game1B9210TrailPayload;

void func_1518BD60(u8 *arg0) {
    Game1B9210Emitter *emitter = (Game1B9210Emitter *)arg0;
    f32 speed;
    Game1B9210Spawn spawn;
    Game1B9210Motion motion;
    f32 sine;
    Game1B9210Setup setup;
    f32 cosine;
    u32 angle;
    u8 index;
    TrailEffect *trail;
    Game1B9210TrailLink *link;
    Game1B9210Model *model;

    for (index = 0; index < 2; index++) {
        emitter->timers[index] -= D_800BE9E4;
        model = emitter->model;
        if (model != NULL && model->unk_0 != 0 && model->unk_1D4 != 0 && model->unk_3B == emitter->unk_28) {
            if (emitter->timers[index] < 0) {
                angle = func_150ADA20() % (u32)(emitter->angleRange + 1);
                sine = func_151423D8(angle);
                cosine = func_151423D8(angle - 0x40);
                speed = func_150ADA68() * emitter->speedRange + emitter->speedBase;
                emitter->timers[index] = func_150ADA20() % 23U + 5;
                setup.field00 = 0;
                setup.field04 = 1;
                setup.field08 = 0x160600;
                setup.field0C = 3;
                setup.field10 = 0x10;
                setup.field14 = 0x80;
                setup.field18 = 0x20;
                setup.field1C = 0;
                setup.field1D = 9;
                spawn.count = func_150ADA20() % (u32)(emitter->countRange + 1) + 3;
                spawn.kind = 1;
                spawn.flags = 1;
                spawn.lifetime = func_150ADA20() % 21U + 0x50;
                motion.color = emitter->unk_29;
                motion.vertical = func_150ADA68() * emitter->riseRange + emitter->riseBase;
                motion.zero = 0.0f;
                motion.scale = 0.654f;
                motion.x = speed * cosine;
                motion.z = speed * sine;
                motion.flags = emitter->unk_2A | 8;
                motion.alpha = 0xFF - ((emitter->model->unk_184 >> 5) & 3) * 64;
                motion.opacity = 0xFF;
                trail = func_15147DA0(&spawn, &motion, spawn.count * 12 + 8, 5, 1, 0, 2, 1, 0, 0, 0, &setup, 0, emitter->unk_C, emitter->unk_1);
                // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test
                // here, so its wording and position are a guess. The ROM only shows index, promoted to int, saved at
                // 0x1518BE24 (or $s4,$s3,$zero) for the store at 0x1518C018 (sb $s4,0x4($v1)), so index is evaluated on every
                // path of this arm; the test gives the same bytes at each place tried in the arm. Without it 0x1518BE24 is missing.
                if (index == 0) {
                }
                if (trail != NULL) {
                    link = &((Game1B9210TrailPayload *)trail->data)->link;
                    link->owner = emitter;
                    link->index = index;
                }
                model = emitter->model;
            }
            emitter->x[index] = model->joints[index][0];
            emitter->z[index] = emitter->model->joints[index][2];
        }
    }
}

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

s32 func_1518C0B8(TrailEffect *arg0) {
    Game1B9210TrailPayload *payload;
    TrailMotionPoint *points;
    Game1B9210TrailLink *link;
    Vec3f *velocities;
    s32 i;
    Vec3f base;
    f32 sine;
    f32 cosine;
    f32 dx;
    f32 dz;
    f32 rate;
    f32 rotatedX;
    Vec3f *velocity;
    f32 offsetX;
    f32 offsetZ;
    u16 angle;
    u16 step;

    points = arg0->points;
    payload = arg0->data;
    link = &payload->link;
    velocities = payload->velocities;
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
        f32 inverse;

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
        points[i].velocityY -= payload->motion.gravity * D_800BE9A4;
        velocity->x += payload->motion.velocityX * D_800BE9A4;
        velocity->y += points[i].velocityY;
        velocity->z += payload->motion.velocityZ * D_800BE9A4;
        points[i].position.x = velocity->z * sine + (base.x + velocity->x * cosine);
        points[i].position.y = velocity->y + base.y;
        points[i].position.z = -(velocity->x * sine) + (base.z + velocity->z * cosine);
        i++;
        if (i == arg0->capacity) {
            i = 0;
        }
    }
    if (arg0->count < arg0->capacity - 1) {
        angle = 0;
        step = 0;
        if (arg0->count != 0) {
            step = 0x1000 / arg0->count;
        }
        points[arg0->head].position = base;
        points[arg0->head].velocityY = 0;
        velocities[arg0->head].x = 0;
        velocities[arg0->head].y = 0;
        velocities[arg0->head].z = 0;
        arg0->count++;
        arg0->head++;
        if (arg0->head == arg0->capacity) {
            arg0->head = 0;
        }
        i = arg0->tail;
        while (i != arg0->head) {
            points[i].textureOffset = angle;
            i++;
            angle += step;
            if (i == arg0->capacity) {
                i = 0;
            }
        }
    } else {
        f32 rotatedZ;

        rate = 1.0f / D_800BE9A4;
        rotatedX = payload->motion.velocityX * cosine + payload->motion.velocityZ * sine;
        rotatedZ = payload->motion.velocityZ * cosine - payload->motion.velocityX * sine;
        offsetX = (base.x - link->owner->x[link->index]) * rate;
        offsetZ = (base.z - link->owner->z[link->index]) * rate;
        payload->motion.velocityX = rotatedX + offsetX;
        payload->motion.velocityZ = rotatedZ + offsetZ;
        if (payload->motion.flags & 0x17) {
            payload->motion.update = 3;
        } else {
            payload->motion.update = 2;
        }
    }
    return 1;
}
s32 func_1518C540(TrailEffect *arg0) {
    s32 var_v1;
    TrailMotion *motion;

    motion = arg0->data;
    var_v1 = arg0->timer;
    var_v1 *= 8;
    if (var_v1 >= 0x100) {
        var_v1 = 0xFF;
    }
    motion->alpha = var_v1;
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

s32 func_1518C57C(TrailEffect *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4) {
    Game1B9210EffectPacket packet;
    TrailMotion *motion;
    TrailMotionPoint *points;

    motion = arg0->data;
    points = arg0->points;
    packet.field80 = 0;
    packet.field8A = 0x100;
    packet.field8C = (s32)points[arg0->tail].position.x;
    packet.field8E = (s32)arg4;
    packet.field90 = (s32)points[arg0->tail].position.z;
    packet.field92 = packet.field94 = (func_150ADA20() % 21U) + 0x23;
    packet.fieldA2 = -1;
    packet.fieldA0 = 0x12;
    packet.field98 = 0xC;
    packet.fieldA1 = 0;
    packet.field96 = (s32)arg4;
    func_1516865C(&packet, 0xFF, 0xFF, 0xFF, 0xFF);
    func_15168800(&packet, arg0->unk_0C, arg0->link.group);
    motion->update = 4;
    return 1;
}

u8 func_151D8E20(void);
f32 func_150ADA68(void);
void func_151DBCBC(u8, f32, s16, s32, f32 *, u8, s32);

s32 func_1518C69C(TrailEffect *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4,
                   s32 arg5) {
    Game1B9210EffectPacket packet;
    TrailMotion *motion;
    TrailMotionPoint *points;

    motion = arg0->data;
    points = arg0->points;
    packet.field80 = 0;
    packet.field8A = 0x100;
    packet.field8C = (s32)points[arg0->tail].position.x;
    packet.field8E = (s32)arg4;
    packet.field90 = (s32)points[arg0->tail].position.z;
    packet.field92 = packet.field94 = (func_150ADA20() % 21U) + 0x23;
    packet.fieldA2 = -1;
    packet.fieldA0 = 0x12;
    packet.field98 = 0xC;
    packet.fieldA1 = 0;
    packet.field96 = (s32)arg4;
    func_1516865C(&packet, 0xFF, 0xFF, 0xFF, 0xFF);
    func_15168800(&packet, arg0->unk_0C, arg0->link.group);
    motion->update = 4;
    {
        u8 kind;
        f32 position[3];

        position[0] = points[arg0->tail].position.x;
        position[1] = arg4;
        position[2] = points[arg0->tail].position.z;
        kind = func_151D8E20();
        func_151DBCBC(kind, func_150ADA68() * 40.0f + 100.0f, 0xFF,
                      arg5, position, arg0->unk_0C, arg0->link.group);
    }
    return 1;
}

void func_1518C850(Game1B9210Emitter *arg0, EffectEvent *arg1, u8 arg2) {
    if (arg2 == 0x2D) {
        if (arg0->model == arg1->subject.object) {
            arg0->model = arg1->unk_04.object;
            arg0->unk_28 = arg1->unk_09;
        } else if (arg0->model == arg1->unk_04.object) {
            // RULE-EXCEPTION: copy, after sb $t0,40($a0) the ROM leaves by a branch of its own, with a nop in its delay slot; with
            // arg0 the store moves into that slot
            Game1B9210Emitter *dst = arg0;

            dst->model = arg1->subject.object;
            dst->unk_28 = arg1->unk_08;
        }
    } else if (arg2 == 0) {
        void *temp_v0 = arg1->subject.object;

        if ((temp_v0 == arg0->model) || (arg1->unk_04.key == arg0->unk_28)) {
            func_1516972C(arg0);
        }
    }
}
