#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1CC440.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_attachment_cores.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1519FE6C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game1CC440NodeData {
    s32 field0;
    u8 pad4[4];
    s32 field8;
} Game1CC440NodeData;

typedef struct Game1CC440Node {
    u8 pad0[0x18];
    void *field18;
    u8 field1C;
    u8 pad1D[0x17];
    u8 unk_34[0x24];
    Game1CC440NodeData data58;
} Game1CC440Node;

typedef struct Game1CC440State {
    u8 pad0[0x10];
    Vec3f position;
    u8 unk_1C[2];
    u16 flags;
    s32 mode;
    u8 pad24;
    u8 capacity;
    u8 unk_26[6];
    s8 count;
    s8 tail;
    s8 head;
    u8 unk_2F[0x31];
    f32 ground;
    u8 unk_64[0x20];
    void *buffer;
    u8 unk_88[0xC];
    struct Game1CC440TrailPoint *points;
    Game1CC440Node **link98;
} Game1CC440State;

typedef struct Game1CC440Target {
    s32 unk_0;
    u8 unk_4[0x10];
    Vec3f position;
    u8 unk_20[0x1B];
    u8 unk_3B;
    u8 unk_3C[0xDC];
    f32 unk_118;
    u8 unk_11C[0xB8];
    s32 unk_1D4;
} Game1CC440Target;

typedef struct Game1CC440Attachments {
    Game1CC440State *field0;
    Game1CC440State *field4;
    Game1CC440State *field8;
    Game1CC440State *fieldC;
} Game1CC440Attachments;

typedef struct Game1CC440AttachmentOwner {
    u8 pad0[0x58];
    Game1CC440Attachments attachments;
} Game1CC440AttachmentOwner;


/* Call context: func_151423D8: unique active project prototype */
/* Call context: func_15143E08: unique active project prototype */
s32 func_15143E08(u16 *);
extern f32 D_800A8CE0;
extern f32 D_800A8CE4;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 func_1519EF90(u8 *arg0, u8 arg1, u8 *arg2) {
    f32 *state;
    f32 *data;
    f32 dx;
    f32 dz;
    f32 dirX;
    f32 dirZ;
    f32 dist;

    data = (f32 *)(*(u8 **)arg0 + 0x58);
    state = *(f32 **)(*(u8 **)arg0 + 0x18);
    if (*(s32 *)((u8 *)state + 0x1D4) == 0) {
        return 0;
    }
    dx = state[5] - *(f32 *)(arg0 + 0x20);
    dz = state[7] - *(f32 *)(arg0 + 0x24);
    if ((D_800A8CE0 < fabsf(dx)) || (D_800A8CE0 < fabsf(dz))) {
        f32 inv;

        inv = 1.0f / sqrtf((dx * dx) + (dz * dz));
        dirX = dz * inv;
        dirZ = dx * inv;
    } else {
        u8 angle;

        angle = func_15143E08((u16 *)state);
        dirX = func_151423D8(angle);
        dirZ = func_151423D8(angle - 0x40);
    }
    if (arg1 == 6) {
        dist = data[4];
    } else {
        dist = -data[4];
    }
    *(f32 *)(arg2 + 0) = state[5] + (dist * dirX);
    *(f32 *)(arg2 + 8) = state[7] - (dist * dirZ);
    if (state[0x46] < D_800A8CE4) {
        *(f32 *)(arg2 + 4) = state[6];
    } else {
        *(f32 *)(arg2 + 4) = state[0x46];
    }
    return 1;
}
void func_1519F108(Game1CC440State *arg0) {
    Game1CC440Node **link;
    Game1CC440NodeData *data;

    link = arg0->link98;
    if (*link != NULL) {
        data = &(*link)->data58;
        if (arg0->mode == 6) {
            data->field0 = 0;
        }
        if (arg0->mode == 7) {
            data->field8 = 0;
        }
    }
    func_151478F4(arg0);
}
void func_1519F168(Game1CC440State *arg0) {
    Game1CC440Node **link;
    Game1CC440NodeData *data;

    link = arg0->link98;
    if (*link != NULL) {
        data = &(*link)->data58;
        if (arg0->mode == 6) {
            data->field0 = 0;
        }
        if (arg0->mode == 7) {
            data->field8 = 0;
        }
    }
    func_15147928(arg0);
}

typedef struct Game1CC440Spawn {
    Vec3f position;
    s16 duration;
    u16 flags;
    s32 mode;
    u8 pad14;
    u8 field15;
    u8 pad16[2];
} Game1CC440Spawn;

typedef struct Game1CC440Config {
    void *owner;
    u8 type;
    u8 pad5[3];
    f32 field8;
    f32 fieldC;
    Vec3f position;
    f32 field1C;
    f32 field20;
    f32 field24;
    s16 field28;
    u8 color[3];
    u8 pad2D;
    s16 field2E;
    s16 field30;
    s16 field32;
    s16 field34;
    u8 pad36[2];
    f32 field38;
    f32 field3C;
    u8 field40;
    u8 field41;
    u8 field42;
    u8 field43;
    u8 field44;
    u8 field45;
    s16 field46;
    s16 field48;
    s16 field4A;
    f32 field4C;
} Game1CC440Config;

void *func_10022EC0(void *, const void *, u32);
void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);
u8 func_151D8E20(void);
s32 func_1519EF90(u8 *, u8, u8 *);
extern f32 D_800A8CE8;
extern f32 D_800A8CEC;
extern u8 D_800AB414[][3];

s32 func_1519F1C8(Game1CC440Node *arg0, u8 arg1) {
    Game1CC440Target *actor;
    u32 mode;
    Game1CC440Spawn spawn;
    Game1CC440Config config;
    Game1CC440State *result;
    u8 color_id;
    u8 *color;

    actor = arg0->field18;
    color_id = func_151D8E20();
    config.owner = arg0;
    spawn.flags = 0x42;
    spawn.duration = 0x12C;
    spawn.field15 = 0xA;
    config.field2E = 0xC8;
    config.type = 6;
    config.field40 = 3;
    config.field41 = 0x55;
    config.field42 = 3;
    config.field43 = 0x55;
    config.field44 = 0x88;
    config.field45 = 0xC4;
    config.field28 = 0;
    config.field46 = 0;
    config.field30 = 0xFF;
    config.field32 = 0x28;
    config.field34 = 0x19;
    config.field48 = 6;
    config.field4A = 0x325;
    config.field8 = D_800A8CE8;
    config.field38 = D_800A8CEC;
    config.field3C = 1.0f;
    config.fieldC = 0.0f;
    config.field1C = 0.0f;
    // RULE-EXCEPTION: widening copy, mode holds arg1 as u32 for spawn.mode and the call (andi a1,a3,0xff at 0x1519F2D4 narrows it back); using arg1 directly scores 383
    mode = arg1;
    spawn.mode = mode;
    config.field4C = 1.5f;
    config.field20 = actor->position.x;
    config.field24 = actor->position.z;
    if (func_1519EF90((u8 *)&config, mode, (u8 *)&spawn.position) != 0) {
        config.position = spawn.position;
        spawn.flags |= 4;
    }
    color = D_800AB414[color_id];
    config.color[0] = color[0];
    config.color[1] = color[1];
    config.color[2] = color[2];
    result = func_15147A80(&spawn, (void *)0x50, 0x24, 5, 5, 5, 0, 0,
                           (s32)&arg0->unk_34, 0xFF, 1);
    if (result != 0) {
        func_10022EC0(result->link98, &config, 0x50U);
    }
    return (s32)result;
}

void func_1519F3B8(void *arg0) {
    void *temp_v1;

    temp_v1 = (u8 *)arg0 + 0x58;
    *(s32 *)temp_v1 = func_1519F1C8(arg0, 6);
    *(s32 *)((u8 *)temp_v1 + 4) = 0;
    *(s32 *)((u8 *)temp_v1 + 8) = func_1519F1C8(arg0, 7);
    *(s32 *)((u8 *)temp_v1 + 0xC) = 0;
}
void func_1519F48C(Game1CC440State *);
void func_151A0928(void *);

void func_1519F400(void *arg0) {
    Game1CC440State *temp_a0;
    register void *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x58;
    if (*(Game1CC440State **)temp_s0 != 0) {
        func_1519F48C(*(Game1CC440State **)temp_s0);
    }
    temp_a0 = *(Game1CC440State **)((u8 *)temp_s0 + 8);
    if (temp_a0 != 0) {
        func_1519F48C(temp_a0);
    }
    temp_a0 = *(Game1CC440State **)((u8 *)temp_s0 + 4);
    if (temp_a0 != 0) {
        func_151A0928(temp_a0);
        func_1516972C(*(void **)((u8 *)temp_s0 + 4));
    }
    temp_a0 = *(Game1CC440State **)((u8 *)temp_s0 + 0xC);
    if (temp_a0 != 0) {
        func_151A0928(temp_a0);
        func_1516972C(*(void **)((u8 *)temp_s0 + 0xC));
    }
}
void func_1519F48C(Game1CC440State *arg0) {
    u8 *record;
    u8 *object;
    u8 *fields;

    record = *(u8 **)((u8 *)arg0 + 0x98);
    object = *(u8 **)record;
    fields = object;
    if (object != 0) {
        fields += 0x58;
        if (*(s32 *)((u8 *)arg0 + 0x20) == 6) {
            *(s32 *)fields = 0;
        }
        if (*(s32 *)((u8 *)arg0 + 0x20) == 7) {
            *(s32 *)(fields + 8) = 0;
        }
        *(void **)record = 0;
    }
    *(s8 *)((u8 *)arg0 + 0x30) = 0;
    *(u16 *)((u8 *)arg0 + 0x1E) = (u16) (*(u16 *)((u8 *)arg0 + 0x1E) & 0xFFFD);
    *(u8 *)((u8 *)record + 4) = (u8) (*(u8 *)((u8 *)record + 4) | 1);
}
typedef struct Game1CC440Velocity {
    f32 x, z;
} Game1CC440Velocity;

typedef struct Game1CC440TrailPoint {
    f32 x, z, y, fieldC;
    s16 size, delay, alpha, unk_16;
    s16 life;
    u8 pad1A[2];
    Game1CC440Velocity velocity;
} Game1CC440TrailPoint;

s32 func_15045800(Vec3f *, u16, f32, void *);
extern f32 D_800BE9A4;
extern s32 D_800BE9E4;

s32 func_1519F4F0(u8 *arg0) {
    Game1CC440TrailPoint *base;
    Game1CC440TrailPoint *point;
    Game1CC440Config *config;
    s32 index, expired;

    config = *(Game1CC440Config **)(arg0 + 0x98);
    base = *(Game1CC440TrailPoint **)(arg0 + 0x94);
    if (*(s8 *)(arg0 + 0x2C) < 2 && (config->type & 1)) return 0;
    index = *(s8 *)(arg0 + 0x2E);
    if (index != *(s8 *)(arg0 + 0x2D)) {
        do {
            index--;
            expired = 0;
            if (index < 0) index = arg0[0x25] - 1;
            point = base + index;
            point->life = (u32)point->life - (u32)D_800BE9E4;
            if (point->life < 0) expired = 1;
            point->alpha = 255;
            if (point->delay > 0) point->delay = (u32)point->delay - (u32)D_800BE9E4;
            else point->size = (u32)point->size - (u32)config->field34 * (u32)D_800BE9E4;
            point->fieldC += config->field3C * D_800BE9A4;
            point->x += point->velocity.x * D_800BE9A4;
            point->z += point->velocity.z * D_800BE9A4;
            {
                Vec3f probe;
                probe.x = point->x;
                probe.y = point->y + 30.0f;
                probe.z = point->z;
                if (20000.0f < fabsf(probe.x) || 20000.0f < fabsf(probe.z)) expired = 1;
                else if (func_15045800(&probe, 0, point->y - 30.0f, arg0 + 0x60) != 0) {
                    point->y = *(f32 *)(arg0 + 0x60);
                } else expired = 1;
            }
            if (point->size < 0) expired = 1;
            if (expired != 0) {
                if (index != *(s8 *)(arg0 + 0x2D)) {
                    do {
                        *(s8 *)(arg0 + 0x2D) += 1;
                        if (arg0[0x25] == *(s8 *)(arg0 + 0x2D)) *(s8 *)(arg0 + 0x2D) = 0;
                        *(s8 *)(arg0 + 0x2C) -= 1;
                    } while (index != *(s8 *)(arg0 + 0x2D));
                }
                base[*(s8 *)(arg0 + 0x2D)].size = 0;
            }
        } while (index != *(s8 *)(arg0 + 0x2D));
    }
    config->field46 = (u32)config->field46 + (u32)config->field48 * (u32)D_800BE9E4;
    if (*(s8 *)(arg0 + 0x2C) > 0) {
        *(f32 *)(arg0 + 0x54) = base[*(s8 *)(arg0 + 0x2D)].x;
        *(f32 *)(arg0 + 0x58) = base[*(s8 *)(arg0 + 0x2D)].y;
        *(f32 *)(arg0 + 0x5C) = base[*(s8 *)(arg0 + 0x2D)].z;
    } else {
        *(f32 *)(arg0 + 0x54) = 0.0f;
        *(f32 *)(arg0 + 0x58) = 0.0f;
        *(f32 *)(arg0 + 0x5C) = 0.0f;
    }
    return 1;
}
typedef struct Game1CC440TrailSpawn {
    void *object;
    s8 mode;
} Game1CC440TrailSpawn;

typedef struct Game1CC440Spawned {
    u8 pad0[0x28];
    Game1CC440TrailSpawn params;
} Game1CC440Spawned;

s32 func_1519F7F0(Game1CC440State *arg0) {
    Game1CC440Config *config;
    Game1CC440TrailPoint *base;
    Game1CC440Node *node;
    Game1CC440Target *target;
    s32 found;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 invLength;
    Game1CC440TrailSpawn spawn;
    Game1CC440Attachments *attachments;
    void *result;
    s32 prev;
    s32 index;

    config = (Game1CC440Config *)arg0->link98;
    base = arg0->points;
    node = config->owner;
    target = node->field18;
    if (target->unk_0 == 0) {
        return 0;
    }
    if (target->unk_1D4 == 0) {
        return 0;
    }
    if (target->unk_3B != node->field1C) {
        return 0;
    }
    found = 0;
    if (!(arg0->flags & 4)) {
        if (func_1519EF90((u8 *)config, arg0->mode, (u8 *)&arg0->position) != 0) {
            found = 1;
            config->position = arg0->position;
            arg0->flags |= 4;
        } else {
            return 1;
        }
    }
    if (found == 0 && func_1519EF90((u8 *)config, arg0->mode, (u8 *)&arg0->position) == 0) {
        func_1519F48C(arg0);
        attachments = &((Game1CC440AttachmentOwner *)config->owner)->attachments;
        spawn.object = config->owner;
        spawn.mode = arg0->mode;
        result = func_151491F4(0x12C, -1, 0xB, 0, 6, 8, 0xFF, 0);
        if (result != NULL) {
            func_10022EC0(&((Game1CC440Spawned *)result)->params, &spawn, 8);
        }
        if (arg0->mode == 6) {
            attachments->field4 = result;
        } else {
            attachments->fieldC = result;
        }
        return 1;
    }
    config->field20 = target->position.x;
    config->field24 = target->position.z;
    dx = arg0->position.x - config->position.x;
    dy = arg0->position.y - config->position.y;
    dz = arg0->position.z - config->position.z;
    if (0.0001f < fabsf(dx) || 0.0001f < fabsf(dy) || 0.0001f < fabsf(dz)) {
        invLength = sqrtf(dx * dx + dy * dy + dz * dz);
        config->fieldC += invLength * config->field8;
        invLength = 1.0f / invLength;
    }
    if (config->fieldC > 1.0f) {
        f32 decrement;
        f32 scale;
        Vec3f position;
        f32 fieldC;
        f32 step;
        f32 stepX;
        f32 stepY;
        f32 stepZ;
        f32 stepC;
        Game1CC440Velocity velocity;
        f32 inv;

        inv = 1.0f / config->fieldC;
        scale = config->field1C + D_800BE9A4;
        decrement = scale * inv;
        position = config->position;
        fieldC = config->field38 + config->field3C * scale;
        step = config->field38 - fieldC;
        if (arg0->mode == 7) {
            velocity.x = -dz * invLength * config->field4C;
            velocity.z = dx * invLength * config->field4C;
        } else {
            velocity.x = dz * invLength * config->field4C;
            velocity.z = -dx * invLength * config->field4C;
        }
        prev = arg0->head - 1;
        if (prev < 0) {
            prev = arg0->capacity - 1;
        }
        stepX = dx * inv;
        stepY = dy * inv;
        stepZ = dz * inv;
        stepC = step * inv;
        if (prev != arg0->tail) {
            if (arg0->count != 0) {
                index = prev - 1;
                if (index < 0) {
                    index = arg0->capacity - 1;
                }
                (base + index)->velocity.x = ((base + index)->velocity.x + velocity.x) * 0.5f;
                (base + index)->velocity.z = ((base + index)->velocity.z + velocity.z) * 0.5f;
            }
        }
        do {
            Game1CC440TrailPoint *point;
            s32 valid;
            u32 random;

            valid = 1;
            point = &base[arg0->head];
            point->velocity = velocity;
            point->x = position.x;
            point->z = position.z;
            point->life = config->field2E;
            point->fieldC = fieldC;
            point->size = config->field30;
            point->delay = config->field32;
            point->alpha = 0xFF;
            point->unk_16 = config->field28;
            random = func_150ADA20();
            config->field28 = config->field28 + config->field44 + random % (config->field45 + 1);
            point->x += point->velocity.x * scale;
            point->z += point->velocity.z * scale;
            {
            Vec3f probe;
            f32 height;

            probe.x = point->x;
            height = target->unk_118;
            if (height < -9500.0f) {
                probe.y = target->position.y + 100.0f;
            } else {
                probe.y = height + 100.0f;
            }
            probe.z = point->z;
            if (20000.0f < fabsf(probe.x) || 20000.0f < fabsf(probe.z)) {
                valid = 0;
            } else if (func_15045800(&probe, 0, probe.y - 200.0f, &arg0->ground) != 0) {
                point->y = arg0->ground;
            } else {
                valid = 0;
            }
            }
            if (valid != 0) {
                arg0->head++;
                if (arg0->head == arg0->capacity) {
                    arg0->head = 0;
                }
                arg0->count++;
                if (arg0->head == arg0->tail) {
                    arg0->tail++;
                    if (arg0->tail == arg0->capacity) {
                        arg0->tail = 0;
                    }
                    arg0->count--;
                }
            }
            position.x += stepX;
            position.y += stepY;
            position.z += stepZ;
            fieldC += stepC;
            scale -= decrement;
            config->fieldC -= 1.0f;
        } while (config->fieldC > 1.0f);
        config->position = position;
        config->field1C = scale;
    }
    return 1;
}
typedef struct Game1CC440Vertex {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    u8 cn[4];
} Game1CC440Vertex;

typedef struct Game1CC440Command {
    u32 w0;
    void *w1;
} Game1CC440Command;

void func_151D5D60(void **, s16, s32, void **, u8 *);
Game1CC440Command *func_15142E24(Game1CC440Command *, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Game1CC440Command *func_1513F4E4(Game1CC440Command *, s32, u8 *);
Game1CC440Command *func_15142B7C(Game1CC440Command *, s32, s32);
Game1CC440Command *func_15142C10(Game1CC440Command *, u8, u8, u8, s32, u8 *);
Game1CC440Command *func_15142CF0(Game1CC440Command *, s32, s32, s32, s32, s32, s32, u8 *);
Game1CC440Command *func_15142FBC(Game1CC440Command *, s32, s32, u8 *);
extern u8 D_80090E0C[];
extern f32 D_800A8D00;
extern s32 D_800D2C9C;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1519FE6C CURRENT (12778) */
Game1CC440Command *func_1519FE6C(Game1CC440State *arg0, Game1CC440Command *gdl, s16 arg2) {
    Game1CC440Vertex *vertices;
    Game1CC440Config *config;
    Game1CC440TrailPoint *points;
    Vec3f next;
    Vec3f current;
    Game1CC440TrailPoint *point;
    s32 index;
    s32 last;
    s32 level;
    s32 remaining;
    s32 tex;
    s32 nextTex;
    s32 alpha;
    s32 nextAlpha;
    f32 width;
    s32 first;
    s32 second;
    s16 texcoords[3];
    u8 changed;
    f32 dx;
    f32 dz;
    f32 scale;
    f32 nextWidth;

    if (arg0->count >= 2) {
        func_151D5D60(&arg0->buffer, arg2, arg0->capacity * 0x30 + 0x120, (void **)&vertices, NULL);
        if (vertices != NULL) {
            config = (Game1CC440Config *)arg0->link98;
            points = arg0->points;
            changed = 1;
            level = 0;
            if (config->type & 2) {
                remaining = config->field40;
                index = arg0->tail;
                do {
                    points[index].alpha = level;
                    index++;
                    level = (level + config->field41) & 0xFF;
                    if (index == arg0->capacity) {
                        index = 0;
                    }
                    remaining--;
                } while (remaining != 0 && index != arg0->head);
            }
            if (config->type & 4) {
                level = 0;
                remaining = config->field42;
                index = arg0->head - 1;
                if (index < 0) {
                    index = arg0->capacity - 1;
                }
                do {
                    points[index].alpha = (points[index].alpha * level) >> 8;
                    index--;
                    remaining--;
                    level = (level + config->field43) & 0xFF;
                    if (index < 0) {
                        index = arg0->capacity - 1;
                    }
                } while (remaining != 0 && index != arg0->head);
            }
            gdl = func_15142FBC(
                func_1513F4E4(
                    func_15142CF0(
                        func_15142C10(
                            func_15142B7C(func_15142E24(gdl, (s32)D_80090E0C, 0, 0, 0, 0, 0x39, 0, 0, &changed, 0x3E), 1,
                                          0x160600),
                            config->color[0], config->color[1], config->color[2], 0xFF, &changed),
                        0, 0, 0xFF, 0xFF, 0xFF, 0, &changed),
                    7, &changed),
                D_800D2C9C | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, 0x5049D8, &changed);
            if (arg0->flags & 2) {
                index = arg0->head - 1;
                if (index < 0) {
                    index = arg0->capacity - 1;
                }
                current = arg0->position;
                point = &points[index];
                tex = point->unk_16;
                width = config->field38;
                alpha = (point->alpha * point->size) >> 8;
            } else {
                last = arg0->head - 1;
                if (last < 0) {
                    last = arg0->capacity - 1;
                }
                index = last - 1;
                if (index < 0) {
                    index = arg0->capacity - 1;
                }
                point = &points[last];
                current.x = point->x;
                current.y = point->y;
                current.z = point->z;
                tex = point->unk_16;
                width = point->fieldC;
                alpha = (point->alpha * point->size) >> 8;
                point = &points[index];
            }
            next.x = point->x;
            next.y = point->y;
            next.z = point->z;
            dx = next.x - current.x;
            dz = next.z - current.z;
            nextTex = point->unk_16;
            nextWidth = point->fieldC;
            nextAlpha = (point->alpha * point->size) >> 8;
            if (D_800A8D00 < fabsf(dx) || D_800A8D00 < fabsf(dz)) {
                scale = 1.0f / sqrtf(dx * dx + dz * dz);
            } else {
                scale = 1.0f;
            }
            texcoords[0] = config->field46;
            texcoords[2] = config->field46 + config->field4A;
            if (texcoords[2] < texcoords[0]) {
                texcoords[0] = texcoords[0] % 1024;
                config->field46 = texcoords[0];
                texcoords[2] = config->field46 + config->field4A;
            }
            texcoords[1] = (texcoords[2] + texcoords[0]) >> 1;
            second = 2;
            if (arg0->mode == 6) {
                first = 0;
            } else {
                second = 0;
                if (arg0->mode == 7) {
                    first = 2;
                    second = 0;
                } else {
                    first = 2;
                }
            }
            vertices[0].ob[0] = current.x + (-dz * scale * nextWidth);
            vertices[0].ob[1] = current.y;
            vertices[0].ob[2] = current.z + (dx * scale * nextWidth);
            vertices[0].tc[0] = tex;
            vertices[0].tc[1] = texcoords[first];
            vertices[0].cn[0] = 0xFF;
            vertices[0].cn[1] = 0xFF;
            vertices[0].cn[2] = 0xFF;
            vertices[0].cn[3] = 0;
            vertices[0].flag = 0;
            vertices++;
            vertices[0].ob[0] = current.x;
            vertices[0].ob[1] = current.y;
            vertices[0].ob[2] = current.z;
            vertices[0].tc[0] = tex;
            vertices[0].tc[1] = texcoords[1];
            vertices[0].cn[0] = 0xFF;
            vertices[0].cn[1] = 0xFF;
            vertices[0].cn[2] = 0xFF;
            vertices[0].cn[3] = alpha;
            vertices[0].flag = 0;
            vertices++;
            vertices[0].ob[0] = current.x - (-dz * scale * nextWidth);
            vertices[0].ob[1] = current.y;
            vertices[0].tc[0] = tex;
            vertices[0].ob[2] = current.z - (dx * scale * nextWidth);
            vertices[0].cn[0] = 0xFF;
            vertices[0].cn[1] = 0xFF;
            vertices[0].cn[2] = 0xFF;
            vertices[0].cn[3] = 0;
            vertices[0].flag = 0;
            vertices[0].tc[1] = texcoords[second];
            vertices++;
            do {
                vertices[0].ob[0] = next.x + (-dz * scale * nextWidth);
                vertices[0].ob[1] = next.y;
                vertices[0].ob[2] = next.z + (dx * scale * nextWidth);
                vertices[0].tc[0] = nextTex;
                vertices[0].tc[1] = texcoords[first];
                vertices[0].cn[0] = 0xFF;
                vertices[0].cn[1] = 0xFF;
                vertices[0].cn[2] = 0xFF;
                vertices[0].cn[3] = 0;
                vertices[0].flag = 0;
                vertices++;
                vertices[0].ob[0] = next.x;
                vertices[0].ob[1] = next.y;
                vertices[0].ob[2] = next.z;
                vertices[0].tc[0] = nextTex;
                vertices[0].tc[1] = texcoords[1];
                vertices[0].cn[0] = 0xFF;
                vertices[0].cn[1] = 0xFF;
                vertices[0].cn[2] = 0xFF;
                vertices[0].cn[3] = nextAlpha;
                vertices[0].flag = 0;
                vertices++;
                vertices[0].ob[0] = next.x - (-dz * scale * nextWidth);
                vertices[0].ob[1] = next.y;
                vertices[0].ob[2] = next.z - (dx * scale * nextWidth);
                vertices[0].tc[0] = nextTex;
                vertices[0].tc[1] = texcoords[second];
                vertices[0].cn[0] = 0xFF;
                vertices[0].cn[1] = 0xFF;
                vertices[0].cn[2] = 0xFF;
                vertices[0].cn[3] = 0;
                vertices[0].flag = 0;
                vertices++;
                gdl->w0 = 0x0100600C;
                gdl->w1 = vertices - 6;
                gdl++;
                gdl->w0 = 0x05000608;
                gdl->w1 = 0;
                gdl++;
                gdl->w0 = 0x05000802;
                gdl->w1 = 0;
                gdl++;
                gdl->w0 = 0x0502080A;
                gdl->w1 = 0;
                gdl++;
                gdl->w0 = 0x05020A04;
                gdl->w1 = 0;
                gdl++;
                last = index;
                index--;
                if (index < 0) {
                    index = arg0->capacity - 1;
                }
                if (last != arg0->tail) {
                    current = next;
                    point = &arg0->points[index];
                    next.x = point->x;
                    next.y = point->y;
                    next.z = point->z;
                    dx = next.x - current.x;
                    nextTex = point->unk_16;
                    dz = next.z - current.z;
                    nextAlpha = (point->alpha * point->size) >> 8;
                    if (next.x != current.x || dz != 0.0f) {
                        scale = 1.0f / sqrtf(dx * dx + dz * dz);
                    } else {
                        scale = 1.0f;
                    }
                    nextWidth = point->fieldC;
                }
            } while (last != arg0->tail);
        }
    }
    return gdl;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1519FE6C */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1CC440/func_1519FE6C.s")
/* Call context: func_151A0928: unique active project prototype */
void func_151A0928(void *);
s32 func_1519F1C8(Game1CC440Node *, u8);

void func_151A084C(u8 *arg0) {
    struct Lookup { Game1CC440Node *node; u8 mode; };
    struct Lookup *lookup;
    Game1CC440NodeData *data;
    u8 *object;
    u8 done;

    done = 0;
    lookup = (struct Lookup *)(arg0 + 0x28);
    object = lookup->node->field18;
    data = &lookup->node->data58;
    if (*(s32 *)object == 0) {
        done = 1;
    }
    if (lookup->node->field1C != object[0x3B]) {
        done = 1;
    }
    if ((done == 0) && (*(s32 *)(object + 0x1D4) != 0)) {
        s32 result;

        done = 1;
        result = func_1519F1C8(lookup->node, lookup->mode);
        if (lookup->mode == 6) {
            data->field0 = result;
        } else {
            data->field8 = result;
        }
    }
    if (done) {
        func_151A0928(arg0);
        *(s16 *)(arg0 + 0xE) = -1;
        arg0[0xD] |= 1;
    }
}
void func_151A0928(void *arg0) {
    void *temp_v0;

    temp_v0 = (void *)(*(s32 *)((u8 *)arg0 + 0x28) + 0x58);
    if (*(u8 *)((u8 *)arg0 + 0x2C) == 6) {
        *(s32 *)((u8 *)temp_v0 + 4) = 0;
        return;
    }
    *(s32 *)((u8 *)temp_v0 + 0xC) = 0;
}
typedef struct {
    void *field0;
    u8 field4;
} Game1CC440Lookup;

void func_1519F48C(Game1CC440State *);

void func_151A0950(Game1CC440State *arg0, Game1CC440Lookup *arg1, u8 arg2) {
    Game1CC440Node **temp_v1;
    Game1CC440Node *temp_v0;

    temp_v1 = arg0->link98;
    if (arg2 == 0xA) {
        temp_v0 = *temp_v1;
        if (temp_v0 != 0) {
            void *key = temp_v0->field18;
            if ((arg1->field0 == key) ||
                (arg1->field4 == temp_v0->field1C)) {
                func_1519F48C(arg0);
            }
        }
    }
}

void func_151A09B4(void *arg0, void *arg1, u8 arg2) {
    void *temp_v0;

    temp_v0 = *(void **)(*(u8 **)((u8 *)arg0 + 0x28) + 0x18);
    if ((arg2 == 0) && ((temp_v0 == *(void **)arg1) ||
        (*(u8 *)((u8 *)temp_v0 + 0x3B) == *(u8 *)((u8 *)arg1 + 4)))) {
        func_151A0928(arg0);
        func_1516972C(arg0);
    }
}
