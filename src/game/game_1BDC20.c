#include "types.h"
#include "game_functions.h"
#include "game_vec.h"

/*
 * Reviewed source unit: src/game/game_1BDC20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_owner_particle_lifecycle.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15191520
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void *func_10022EC0(void *, const void *, u32);
void func_100226F0(void *, s32);
void func_15191B8C(void *, u8);
u8 func_151D8E20(void);

void *func_15190770(void *arg0, s32 arg1, u8 arg2, s32 arg3) {
    void *result;
    struct {
        void *field_0;
        u8 field_4;
    } data;

    data.field_0 = *(void **)arg0;
    data.field_4 = *(u8 *)((u8 *)*(void **)arg0 + 0x3B);
    func_15191B8C(&data, 0xE);
    result = func_15167A68(0x20, arg3, arg1 + 0x300, 1, arg2, 1);
    if (result == 0) {
        return 0;
    }
    func_10022EC0((u8 *)result + 0x10, arg0, 0xC);
    *(void **)((u8 *)result + 0x24) = (u8 *)result + 0x30;
    *(void **)((u8 *)result + 0x28) = (u8 *)result + 0x300;
    *(s32 *)((u8 *)result + 0x20) = 0;
    *(f32 *)((u8 *)result + 0x1C) = 0.0f;
    func_100226F0((u8 *)result + 0x30, 0x2D0);
    *(u8 *)((u8 *)result + 0x2C) = func_151D8E20();
    return result;
}
void func_15191400(u8 *);
void func_15190840(void *arg0) {
    func_15191400(arg0);
    func_15169804(arg0);
}

void func_1519086C(void *arg0) {
    func_15191400(arg0);
    func_15169824(arg0);
}
typedef struct Game1BDC20Pair {
    f32 x;
    f32 y;
} Game1BDC20Pair;

typedef struct Game1BDC20Delay {
    s16 base;
    s16 range;
    Game1BDC20Pair low;
    Game1BDC20Pair high;
} Game1BDC20Delay;

typedef struct Game1BDC20Point {
    f32 offset[3];
    u8 joint;
    u8 unk_D[3];
} Game1BDC20Point;

typedef struct Game1BDC20Emitter {
    u8 shape;
    u8 unk_1[3];
    s32 count;
    Game1BDC20Point *points;
    f32 rate;
    s32 limit;
    s16 lifeBase;
    s16 lifeRange;
} Game1BDC20Emitter;

typedef struct Game1BDC20Motion {
    f32 velocity[3];
    f32 gravity;
    f32 dragA;
    s16 timerA;
    s16 timerB;
    f32 spin;
    f32 dragB;
    u8 shape;
    u8 unk_21;
    u8 unk_22;
    u8 sizeA;
    u8 sizeB;
    u8 unk_25[3];
    Game1BDC20Pair low;
    Game1BDC20Pair high;
    u8 orientation[0x24];
    u8 owner;
    u8 unk_5D[3];
} Game1BDC20Motion;

typedef struct Game1BDC20Particle {
    u8 unk_0[0x1C];
    s16 delay;
    u8 unk_1E[0x16];
    Vec3f position;
    Vec3f previous;
    u8 unk_4C[0xC];
    s32 flags;
    u8 unk_5C[0xB4];
    Game1BDC20Motion motion;
} Game1BDC20Particle;

typedef struct Game1BDC20Slot {
    Game1BDC20Particle *particle;
    s32 timer;
    struct Game1BDC20Slot *next;
} Game1BDC20Slot;

typedef struct Game1BDC20Actor {
    s32 unk_0;
    u8 unk_4[0x37];
    u8 id;
    u8 unk_3C[0xDC];
    f32 unk_118;
    u8 unk_11C[0xB8];
    s32 matrices;
} Game1BDC20Actor;

typedef struct Game1BDC20Spawn {
    Game1BDC20Actor *actor;
    u8 id;
    u8 unk_5;
    s16 life;
    u8 flags;
    u8 unk_9;
    u8 emitter;
    u8 unk_B;
} Game1BDC20Spawn;

typedef struct Game1BDC20Owner {
    u8 unk_0[0x10];
    Game1BDC20Spawn spawn;
    f32 accum;
    s32 count;
    Game1BDC20Slot *slots;
    void *unk_28;
    u8 owner;
} Game1BDC20Owner;

typedef struct Game1BDC20Packet {
    s8 kind;
    u8 unk_1;
    s16 flags;
    s16 life;
    u8 unk_6[2];
    s32 unk_8;
    s32 unk_C;
    u8 color[4];
    f32 range[2];
    Vec3f position;
    Vec3f direction;
    Vec3f scale;
    s32 mode;
    u8 unk_44;
    u8 unk_45;
    u8 unk_46[2];
    s32 region;
    u8 unk_4C[0xC];
} Game1BDC20Packet;

typedef struct Game1BDC20Effect {
    u8 unk_0[0x28];
    Game1BDC20Spawn spawn;
} Game1BDC20Effect;

void *func_1513D524(void *, u8, u8, u8, u8, u8, s32, u8, s32);
void func_15143134(f32 *, f32 *, s32);
void func_1504715C(void *, void *);
extern Game1BDC20Emitter D_8008FA70[];
extern f32 D_800A8014;
extern u8 D_800AB310[];
extern u8 D_800AB404[];
extern s32 D_800BE9E4;
extern f32 D_800BE9A8;
extern f32 D_800BE9A4;
extern Game1BDC20Delay D_800A9D40[];

void func_15190898(void *arg0) {
    Game1BDC20Owner *self;
    u8 done;
    Game1BDC20Emitter *emitter;
    Game1BDC20Slot *slot;
    Game1BDC20Slot *head;
    Game1BDC20Slot *tail;
    Game1BDC20Delay *delay;
    u32 alive;
    s32 i;
    s32 keep;
    u32 skip;
    s32 index;
    Game1BDC20Motion *state;
    s32 flags;
    f32 drag;

    Game1BDC20Packet packet;
    Game1BDC20Motion motion;
    s16 life;
    u8 timed;
    Game1BDC20Effect *spawned;

    self = arg0;
    done = 0;
    if (self->spawn.flags & 1) {
        self->spawn.life -= D_800BE9E4;
        if (self->spawn.life < 0) {
            done = 1;
        }
    }
    if (!done && (self->spawn.actor->unk_0 == 0 || self->spawn.actor->id != self->spawn.id)) {
        done = 1;
    }
    if (done == 0) {
        if (self->spawn.actor->matrices != 0) {
            emitter = &D_8008FA70[self->spawn.emitter];
            head = NULL;
            tail = NULL;
            alive = 0;
            for (i = 0, slot = self->slots; i < emitter->count; i++, slot++) {
                if (slot->particle != NULL) {
                    slot->particle->previous = slot->particle->position;
                    func_15143134(&emitter->points[i].offset[0], &slot->particle->position.x,
                                  (emitter->points[i].joint << 6) + self->spawn.actor->matrices);
                    slot->timer -= D_800BE9E4;
                    if (slot->timer < 0) {
                        f32 vx;
                        f32 vz;

                        state = &slot->particle->motion;
                        delay = &D_800A9D40[state->shape];
                        vx = (slot->particle->position.x - slot->particle->previous.x) * D_800BE9A8;
                        vz = (slot->particle->position.z - slot->particle->previous.z) * D_800BE9A8;
                        state->velocity[0] = vx;
                        state->velocity[1] = 0.0f;
                        state->velocity[2] = vz;
                        func_1513F680(slot->particle, 0xD, 0x12, 0, 0xD);
                        slot->particle->delay = (func_150ADA20() % (u32)(delay->range + 1)) + delay->base;
                        slot->particle->flags |= 1;
                        slot->particle = NULL;
                        self->count--;
                        keep = 1;
                    } else {
                        keep = 0;
                    }
                } else {
                    keep = 1;
                }
                if (keep != 0) {
                    alive++;
                    if (tail == NULL) {
                        tail = slot;
                    }
                    slot->next = head;
                    head = slot;
                }
            }
            if (alive != 0) {
                self->accum += emitter->rate * D_800BE9A4;
                if (self->accum > 1.0f) {
                    drag = D_800A8014;
                    {
                        Game1BDC20Delay *shape;

                        shape = &D_800A9D40[emitter->shape];
                        tail->next = head;
                        motion.velocity[0] = 0.0f;
                        motion.velocity[1] = 0.0f;
                        motion.velocity[2] = 0.0f;
                        motion.gravity = -1.0f;
                        motion.dragA = drag;
                        motion.timerA = 0xF;
                        motion.timerB = 0x11;
                        motion.spin = 0.0f;
                        motion.dragB = drag;
                        motion.shape = emitter->shape;
                        func_1504715C(motion.orientation, self->spawn.actor);
                        motion.owner = self->owner;
                        packet.kind = D_800AB310[self->owner];
                        packet.flags = 0x1001;
                        packet.life = 0x12C;
                        packet.unk_8 = 0;
                        packet.unk_C = 0;
                        packet.color[0] = 0;
                        packet.color[1] = 0;
                        packet.color[2] = 0;
                        packet.color[3] = 0xFF;
                        packet.direction.x = 0.0f;
                        packet.direction.y = 0.0f;
                        packet.direction.z = 0.0f;
                        packet.mode = 0;
                        packet.unk_45 = 0xFF;
                        packet.scale.x = 1.0f;
                        packet.scale.y = 1.0f;
                        packet.scale.z = 1.0f;
                        motion.unk_21 = 0;
                        motion.unk_22 = 0;
                        do {
                            skip = func_150ADA20() % alive;
                            while (skip--) {
                                tail = head;
                                head = head->next;
                            }
                            index = head - self->slots;
                            packet.unk_44 = (func_150ADA20() % 101) + 100;
                            packet.range[0] = 0.0f;
                            packet.range[1] = 0.0f;
                            motion.low = shape->low;
                            motion.high = shape->high;
                            motion.sizeA = (func_150ADA20() % 5) + 4;
                            motion.sizeB = (func_150ADA20() % 5) + 4;
                            func_15143134(&emitter->points[index].offset[0], &packet.position.x,
                                          (emitter->points[index].joint << 6) + self->spawn.actor->matrices);
                            packet.direction = packet.position;
                            if (self->spawn.actor->unk_118 < packet.position.y - motion.low.y - motion.high.y) {
                                flags = ((func_150ADA20() % 1) ? 1 : 0) | (D_800AB404[self->owner] ? 0 : 2);
                                head->particle = func_1513D524(&packet, 0xC, 0, 0, 0xD, flags, 0x60, 0xFF, 0);
                                if (head->particle != NULL) {
                                    func_10022EC0(&head->particle->motion, &motion, 0x60);
                                    head->timer = (func_150ADA20() % (u32)(emitter->lifeRange + 1)) + emitter->lifeBase;
                                    alive--;
                                    head = head->next;
                                    tail->next = head;
                                    self->count++;
                                }
                            }
                            self->accum -= 1.0f;
                        } while (self->accum > 1.0f && alive != 0 && self->count < emitter->limit);
                    }
                }
            }
        } else {
            done = 1;
            if (self->spawn.flags & 1) {
                timed = 1;
                life = self->spawn.life;
            } else {
                timed = 0;
                life = 0x12C;
            }
            spawned = func_151491F4(life, -1, 0xD, timed, 8, 0xC, 0xFF, 0);
            if (spawned != NULL) {
                func_10022EC0(&spawned->spawn, &self->spawn, 0xC);
            }
        }
    }
    if (done != 0) {
        func_1516972C(self);
    }
}
/* Call context: func_151423D8: unique active project prototype */
extern s32 D_800BE9E4;

s32 func_15190F9C(u8 *arg0) {
    u8 angle;
    f32 second;
    f32 first;
    u8 *state = arg0 + 0x110;

    arg0[0x131] += *(s8 *)(arg0 + 0x133) * D_800BE9E4;
    arg0[0x132] += *(s8 *)(arg0 + 0x134) * D_800BE9E4;
    angle = arg0[0x131] - 0x40;
    first = func_151423D8(angle);
    second = func_151423D8(state[0x22] - 0x40);
    *(f32 *)(arg0 + 0x2C) += ((*(f32 *)(state + 0x28) + *(f32 *)(state + 0x30) * first) - *(f32 *)(arg0 + 0x2C)) * 0.5f;
    *(f32 *)(arg0 + 0x30) += ((*(f32 *)(state + 0x2C) + *(f32 *)(state + 0x34) * second) - *(f32 *)(arg0 + 0x30)) * 0.5f;
    return 1;
}
void func_151D5D60(void *, s16, s32, void **, u8 *);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern f32 D_800A8018, D_800BE9A8;
extern u8 D_800DD1D8[], D_800DD1E8[];

void *func_1519108C(u8 *arg0, s16 arg1) {
    void *vertices;
    void *base;
    f32 cosine;
    f32 sine;
    f32 widthCos;
    f32 heightCos;
    f32 heightSin;
    f32 widthSin;
    f32 neg;
    f32 x;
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
    x = (*(f32 *)(D_800DD1E8 + arg1 * 4) * (*(f32 *)(arg0 + 0x40) - *(f32 *)(arg0 + 0x34)) -
         (*(f32 *)(arg0 + 0x48) - *(f32 *)(arg0 + 0x3C)) * *(f32 *)(D_800DD1D8 + arg1 * 4)) * D_800BE9A8;
    if (x < 0.0f) {
        sign = 1.0f;
        x = -x;
    }
    angle = *(f32 *)(arg0 + 0x12C) * sqrtf(x);
    if (D_800A8018 < angle) angle = D_800A8018;
    angle *= sign;
    sine = func_15047D60(angle);
    cosine = func_15047C00(angle);
    widthCos = *(f32 *)(arg0 + 0x2C) * cosine;
    widthSin = *(f32 *)(arg0 + 0x2C) * sine;
    heightCos = *(f32 *)(arg0 + 0x30) * cosine;
    heightSin = *(f32 *)(arg0 + 0x30) * sine;
    neg = -widthCos;
    *(s16 *)vertices = (s32)(*(f32 *)(arg0 + 0x34) + *(f32 *)(D_800DD1E8 + arg1 * 4) * neg);
    *(s16 *)((u8 *)vertices + 2) = (s32)(*(f32 *)(arg0 + 0x38) + widthSin);
    *(s16 *)((u8 *)vertices + 4) = (s32)(*(f32 *)(arg0 + 0x3C) - *(f32 *)(D_800DD1D8 + arg1 * 4) * neg);
    *(s16 *)((u8 *)vertices + 6) = 0;
    *(s16 *)((u8 *)vertices + 0x10) = (s32)(*(f32 *)(arg0 + 0x34) + *(f32 *)(D_800DD1E8 + arg1 * 4) * widthCos);
    *(s16 *)((u8 *)vertices + 0x12) = (s32)(*(f32 *)(arg0 + 0x38) - widthSin);
    *(s16 *)((u8 *)vertices + 0x14) = (s32)(*(f32 *)(arg0 + 0x3C) - *(f32 *)(D_800DD1D8 + arg1 * 4) * widthCos);
    *(s16 *)((u8 *)vertices + 0x16) = 0;
    *(s16 *)((u8 *)vertices + 0x20) = (s32)(*(f32 *)(arg0 + 0x34) + *(f32 *)(D_800DD1E8 + arg1 * 4) * (widthCos - heightSin));
    *(s16 *)((u8 *)vertices + 0x22) = (s32)(*(f32 *)(arg0 + 0x38) - widthSin - heightCos);
    *(s16 *)((u8 *)vertices + 0x24) = (s32)(*(f32 *)(arg0 + 0x3C) - *(f32 *)(D_800DD1D8 + arg1 * 4) * (widthCos - heightSin));
    *(s16 *)((u8 *)vertices + 0x26) = 0;
    *(s16 *)((u8 *)vertices + 0x30) = (s32)(*(f32 *)(arg0 + 0x34) + *(f32 *)(D_800DD1E8 + arg1 * 4) * -(widthCos + heightSin));
    *(s16 *)((u8 *)vertices + 0x32) = (s32)(*(f32 *)(arg0 + 0x38) + widthSin - heightCos);
    *(s16 *)((u8 *)vertices + 0x34) = (s32)(*(f32 *)(arg0 + 0x3C) - *(f32 *)(D_800DD1D8 + arg1 * 4) * -(widthCos + heightSin));
    *(s16 *)((u8 *)vertices + 0x36) = 0;
    return base;
}
extern Game1BDC20Delay D_800A9D40[];

void func_15191400(u8 *arg0) {
    s32 i;
    u8 **entry;
    Game1BDC20Delay *delay;
    u8 *state;

    *(f32 *)(arg0 + 0x1C) = 0.0f;
    *(s32 *)(arg0 + 0x20) = 0;
    entry = *(u8 ***)(arg0 + 0x24);
    for (i = 0; i < 0x3C; i++, entry += 3) {
        state = *entry + 0x110;
        if (*entry != 0) {
            *(f32 *)(state + 0) = 0.0f;
            *(f32 *)(state + 4) = 0.0f;
            *(f32 *)(state + 8) = 0.0f;
            delay = &D_800A9D40[state[0x20]];
            func_1513F680(*entry, 0xD, 0x12, 0, 0xD);
            *(s16 *)(*entry + 0x1C) = (func_150ADA20() % (u32)(delay->range + 1)) + delay->base;
            *(s32 *)(*entry + 0x58) |= 1;
        }
    }
    func_100226F0(*(void **)(arg0 + 0x24), 0x2D0);
}
s32 func_1514672C(f32 *);
s32 func_15046C80(f32 *, u16, f32, void *);
void func_151DBCBC(u8, f32, s16, s32, f32 *, u8, s32);
void func_151D9B8C(u8, f32, s32, s32, f32 *, s32, s32, s32, s32, s32, s32);
extern f32 D_800BE9A4, D_800A801C, D_800A8020;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15191520 CURRENT (5362) */
s32 func_15191520(u8 *arg0) {
    f32 dx;
    f32 dz;
    f32 dy;
    s8 alive;
    volatile f32 oldY;
    volatile f32 oldZ;
    volatile f32 oldX;
    f32 position[3];
    f32 *motion;
    f32 damping;
    volatile f32 oldVelocityY;
    volatile f32 acceleration;

    oldY = *(f32 *)(arg0 + 0x38);
    oldX = *(f32 *)(arg0 + 0x110);
    motion = (f32 *)(arg0 + 0x110);
    oldZ = *(f32 *)(arg0 + 0x118);
    alive = 1;
    damping = *(f32 *)(arg0 + 0x120);
    *(f32 *)(arg0 + 0x110) = oldX * (damping * D_800BE9A4);
    *(f32 *)(arg0 + 0x118) = oldZ * (damping * D_800BE9A4);
    oldVelocityY = *(f32 *)(arg0 + 0x114);
    dx = (*(f32 *)(arg0 + 0x110) + oldX) * 0.5f * D_800BE9A4;
    acceleration = *(f32 *)(arg0 + 0x11C) * D_800BE9A4;
    dy = oldVelocityY * D_800BE9A4 + acceleration * D_800BE9A4 * 0.5f;
    dz = (*(f32 *)(arg0 + 0x118) + oldZ) * 0.5f * D_800BE9A4;
    *(f32 *)(arg0 + 0x114) = oldVelocityY + acceleration;
    *(f32 *)(arg0 + 0x34) += dx;
    *(f32 *)(arg0 + 0x38) = oldY + dy;
    *(f32 *)(arg0 + 0x3C) += dz;
    *(f32 *)(arg0 + 0x40) += dx;
    *(f32 *)(arg0 + 0x44) += dy;
    *(f32 *)(arg0 + 0x48) += dz;
    *(f32 *)(arg0 + 0x40) = *(f32 *)(arg0 + 0x34) + (*(f32 *)(arg0 + 0x40) - *(f32 *)(arg0 + 0x34)) * motion[6];
    *(f32 *)(arg0 + 0x44) = *(f32 *)(arg0 + 0x38) + (*(f32 *)(arg0 + 0x44) - *(f32 *)(arg0 + 0x38)) * motion[6];
    *(f32 *)(arg0 + 0x48) = *(f32 *)(arg0 + 0x3C) + (*(f32 *)(arg0 + 0x48) - *(f32 *)(arg0 + 0x3C)) * motion[6];
    position[0] = *(f32 *)(arg0 + 0x34);
    position[1] = oldY - *(f32 *)(arg0 + 0x30);
    position[2] = *(f32 *)(arg0 + 0x3C);
    if (func_1514672C(position) == 0) {
        return 0;
    }
    if (func_15046C80(position, 0, *(f32 *)(arg0 + 0x38) - *(f32 *)(arg0 + 0x30), (u8 *)motion + 0x38) != 0) {
        position[1] = motion[14];
        if (((u8 *)motion)[0x55] == 3) {
            func_151DBCBC(((u8 *)motion)[0x5C], *(f32 *)(arg0 + 0x2C) * *(f32 *)(arg0 + 0x30) * 0.25f,
                         arg0[0x5C], (s32)((u8 *)motion + 0x3C), position, arg0[0xC], arg0[1]);
        } else if (func_150ADA20() & 1) {
            func_151D9B8C(((u8 *)motion)[0x5C], *(f32 *)(arg0 + 0x2C) * *(f32 *)(arg0 + 0x30) * D_800A801C,
                         arg0[0x5C], (s32)((u8 *)motion + 0x3C), position, func_150ADA20() % 41U + 0x50,
                         1, 1, 0, arg0[0xC], arg0[1]);
        } else {
            func_151DAB58(((u8 *)motion)[0x5C], *(f32 *)(arg0 + 0x2C) * *(f32 *)(arg0 + 0x30) * D_800A8020,
                         arg0[0x5C], position, 1, arg0[0xC], arg0[1]);
        }
        alive = 0;
    }
    return alive;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15191520 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1BDC20/func_15191520.s")
s32 func_1519187C(void *arg0) {
    s16 temp_v0;
    s32 temp_lo;

    temp_v0 = *(s16 *)((u8 *)arg0 + 0x1C);
    if (temp_v0 < *(s16 *)((u8 *)arg0 + 0x124)) {
        temp_lo = temp_v0;
        temp_lo *= *(s16 *)((u8 *)arg0 + 0x126);
        if (temp_lo < (s32) *(u8 *)((u8 *)arg0 + 0x5C)) {
            *(u8 *)((u8 *)arg0 + 0x5C) = (u8) temp_lo;
        }
    }
    return 1;
}

void func_151918BC(void *arg0) {
    u8 *temp_v1;
    u8 *temp_a0;
    u8 var_v0;

    temp_a0 = (u8 *)arg0 + 0x28;
    temp_v1 = *(u8 **)temp_a0;
    var_v0 = 0;
    if (*(s32 *)temp_v1 == 0) {
        var_v0 = 1;
    } else if (temp_a0[4] != temp_v1[0x3B]) {
        var_v0 = 1;
    }
    if (!var_v0 && (*(s32 *)(temp_v1 + 0x1D4) != 0)) {
        if ((*(u8 *)((u8 *)arg0 + 0xD) & 1) != 0) {
            *(s16 *)(temp_a0 + 6) = *(s16 *)((u8 *)arg0 + 0xE);
            temp_a0[8] |= 1;
        } else {
            *(s16 *)(temp_a0 + 6) = 0x12C;
        }
        var_v0 = 1;
        func_15190770(temp_a0, 0, *(u8 *)((u8 *)arg0 + 0xC), *(u8 *)((u8 *)arg0 + 1));
    }
    if (var_v0) {
        func_1516972C(arg0);
    }
}
void func_15169850(void *, u8, s32 *, u8 *, void *);

void func_15191980(void *arg0, void *arg1, u8 arg2) {
    if (arg2 == 0xD) {
        if (*(s32 *)((u8 *)arg0 + 0x10) == *(s32 *)arg1) {
            goto hit2;
        }
        if (*((u8 *)arg0 + 0x14) != ((u8 *)arg1)[4]) {
            goto skip;
        }
    hit2:
        *((u8 *)arg0 + 0x18) |= 1;
        *(s16 *)((u8 *)arg0 + 0x16) = 0x64;
    skip:;
    } else if ((arg2 == 0xC) || (arg2 == 0x50) || (arg2 == 0xE)) {
        if (*(s32 *)((u8 *)arg0 + 0x10) == *(s32 *)arg1) {
            goto hit;
        }
        if (*((u8 *)arg0 + 0x14) == ((u8 *)arg1)[4]) {
        hit:
            func_1516972C(arg0);
        }
    } else if (arg2 == 0x4E) {
        func_1516972C(arg0);
    } else {
        func_15169850(arg1, arg2, (s32 *)((u8 *)arg0 + 0x10), (u8 *)arg0 + 0x14, arg0);
    }
}
void func_15191A84(void *arg0, void *arg1, u8 arg2) {
    u8 *temp_a2;

    temp_a2 = (u8 *)arg0 + 0x28;
    if ((arg2 == 0xC) || (arg2 == 0xE) || (arg2 == 0x50)) {
        if (*(s32 *)temp_a2 == *(s32 *)arg1) {
            goto hit;
        }
        if (temp_a2[4] == ((u8 *)arg1)[4]) {
        hit:
            func_1516972C(arg0);
        }
    } else if (arg2 == 0x4E) {
        func_1516972C(arg0);
    } else if (arg2 == 0xD) {
        if (*(s32 *)temp_a2 == *(s32 *)arg1) {
            goto hit2;
        }
        if (temp_a2[4] != ((u8 *)arg1)[4]) {
            goto skip;
        }
    hit2:
        *(u8 *)((u8 *)arg0 + 0xD) |= 1;
        *(s16 *)((u8 *)arg0 + 0xE) = 0x64;
    skip:;
    } else {
        func_15169850(arg1, arg2, (s32 *)temp_a2, temp_a2 + 4, arg0);
    }
}
void func_15169260(s32 *, s32, void *, u8);
extern s32 D_800A8010;

void func_15191B8C(void *arg0, u8 arg1) {
    s32 sp1C;

    sp1C = D_800A8010;
    func_151494E0(arg0, arg1);
    func_15169260(&sp1C, 1, arg0, arg1);
}
