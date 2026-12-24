#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1CC440.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_attachment_cores.md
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
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 func_1519EF90(u8 *arg0, u8 arg1, u8 *arg2) {
    struct127 *state;
    f32 *data;
    f32 dx;
    f32 dz;
    f32 dirX;
    f32 dirZ;
    f32 dist;

    data = (f32 *)&((Game1CC440Node *)((Game1CC440Config *)arg0)->owner)->data58;
    state = ((Game1CC440Node *)((Game1CC440Config *)arg0)->owner)->field18;
    if ((s32)state->jointMatrices == 0) {
        return 0;
    }
    dx = state->x_position - ((Game1CC440Config *)arg0)->field20;
    dz = state->z_position - ((Game1CC440Config *)arg0)->field24;
    if ((0.0001f < fabsf(dx)) || (0.0001f < fabsf(dz))) {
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
    ((Vec3f *)arg2)->x = state->x_position + (dist * dirX);
    ((Vec3f *)arg2)->z = state->z_position - (dist * dirZ);
    if (state->waterY < -9500.0f) {
        ((Vec3f *)arg2)->y = state->y_position;
    } else {
        ((Vec3f *)arg2)->y = state->waterY;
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

void *func_10022EC0(void *, const void *, u32);
void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);
u8 func_151D8E20(void);
s32 func_1519EF90(u8 *, u8, u8 *);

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
    config.field8 = 0.015000001f;
    config.field38 = 5.8f;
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

void func_1519F3B8(ActorStateEffect *arg0) {
    Game1CC440Attachments *temp_v1;

    temp_v1 = (Game1CC440Attachments *)(arg0 + 1);
    temp_v1->field0 = (Game1CC440State *)func_1519F1C8((Game1CC440Node *)arg0, 6);
    temp_v1->field4 = 0;
    temp_v1->field8 = (Game1CC440State *)func_1519F1C8((Game1CC440Node *)arg0, 7);
    temp_v1->fieldC = 0;
}
void func_1519F48C(Game1CC440State *);
void func_151A0928(struct TimedEffect *);

void func_1519F400(ActorStateEffect *arg0) {
    Game1CC440State *temp_a0;
    register Game1CC440Attachments *temp_s0;

    temp_s0 = (Game1CC440Attachments *)(arg0 + 1);
    if (*(Game1CC440State **)temp_s0 != 0) {
        func_1519F48C(*(Game1CC440State **)temp_s0);
    }
    temp_a0 = temp_s0->field8;
    if (temp_a0 != 0) {
        func_1519F48C(temp_a0);
    }
    temp_a0 = temp_s0->field4;
    if (temp_a0 != 0) {
        func_151A0928((TimedEffect *)temp_a0);
        func_1516972C(temp_s0->field4);
    }
    temp_a0 = temp_s0->fieldC;
    if (temp_a0 != 0) {
        func_151A0928((TimedEffect *)temp_a0);
        func_1516972C(temp_s0->fieldC);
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
        // The four wrap tests in this function assign inside the condition. This function's own bytes do not depend on
        // that, but func_1519FE6C's registers do: splitting all four into two statements gives it a diff of 7340.
        if ((prev = arg0->head - 1) < 0) {
            prev = arg0->capacity - 1;
        }
        stepX = dx * inv;
        stepY = dy * inv;
        stepZ = dz * inv;
        stepC = step * inv;
        if (prev != arg0->tail && arg0->count != 0) {
            if ((index = prev - 1) < 0) {
                index = arg0->capacity - 1;
            }
            (base + index)->velocity.x = ((base + index)->velocity.x + velocity.x) * 0.5f;
            (base + index)->velocity.z = ((base + index)->velocity.z + velocity.z) * 0.5f;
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
                if (++arg0->head == arg0->capacity) {
                    arg0->head = 0;
                }
                arg0->count++;
                if (arg0->head == arg0->tail) {
                    if (++arg0->tail == arg0->capacity) {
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
    s16 x, y, z;
    u16 flags;
    s16 s, t;
    u8 r, g, b, a;
} Game1CC440Vertex;

void func_151D5D60(void **, s16, s32, void **, u8 *);
s32 func_15142E24(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142B7C(Gfx *, s32, s32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142CF0(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *func_15142FBC(Gfx *, s32, s32, u8 *);

Gfx *func_1519FE6C(Game1CC440State *arg0, Gfx *arg1, s16 arg2) {
    Game1CC440Vertex *vtx;
    Game1CC440Config *config;
    Game1CC440TrailPoint *points;
    Vec3f next;
    Vec3f cur;
    f32 dx;
    f32 dz;
    f32 scale;
    f32 nextWidth;
    s32 index;
    s32 previous;
    s32 cursor;
    u8 left;
    u8 right;
    f32 offsetX;
    f32 width;
    s32 curAlpha;
    s32 nextAlpha;
    s16 curTexture;
    s16 tex[3];
    s16 nextTexture;
    u8 flag;
    f32 offsetZ;

    if (arg0->count >= 2) {
        func_151D5D60(&arg0->buffer, arg2, (arg0->capacity * 3 + 18) * sizeof(Game1CC440Vertex), (void **)&vtx, NULL);
        if (vtx != NULL) {
            config = (Game1CC440Config *)arg0->link98;
            points = arg0->points;
            flag = 1;
            if (config->type & 2) {
                s16 remaining;
                u8 fade;

                fade = 0;
                remaining = config->field40;
                cursor = arg0->tail;
                do {
                    points[cursor].alpha = fade;
                    cursor++;
                    fade += config->field41;
                    if (cursor == arg0->capacity) {
                        cursor = 0;
                    }
                    remaining--;
                } while (remaining != 0 && cursor != arg0->head);
            }
            if (config->type & 4) {
                s16 remaining;
                u8 fade;

                fade = 0;
                remaining = config->field42;
                cursor = arg0->head - 1;
                if (cursor < 0) {
                    cursor = arg0->capacity - 1;
                }
                do {
                    points[cursor].alpha = (points[cursor].alpha * fade) >> 8;
                    cursor--;
                    fade += config->field43;
                    if (cursor < 0) {
                        cursor = arg0->capacity - 1;
                    }
                    remaining--;
                } while (remaining != 0 && cursor != arg0->head);
            }
            arg1 = (Gfx *)func_15142E24((s32)arg1, (s32)&D_80090B60[57], 0, 0, 0, 0, 0x39, 0, 0, &flag, 0x3E);
            arg1 = func_15142B7C(arg1, 1, 0x160600);
            arg1 = func_15142C10(arg1, config->color[0], config->color[1], config->color[2], 0xFF, &flag);
            arg1 = func_15142CF0(arg1, 0, 0, 0xFF, 0xFF, 0xFF, 0, &flag);
            arg1 = func_1513F4E4(arg1, 7, &flag);
            arg1 = func_15142FBC(arg1, D_800D2C9C | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, 0x5049D8, &flag);
            if (arg0->flags & 2) {
                index = arg0->head - 1;
                if (index < 0) {
                    index = arg0->capacity - 1;
                }
                cur = arg0->position;
                curTexture = points[index].unk_16;
                curAlpha = (points[index].size * points[index].alpha) >> 8;
                width = config->field38;
            } else {
                previous = arg0->head - 1;
                if (previous < 0) {
                    previous = arg0->capacity - 1;
                }
                index = previous - 1;
                if (index < 0) {
                    index = arg0->capacity - 1;
                }
                cur.x = points[previous].x;
                cur.y = points[previous].y;
                cur.z = points[previous].z;
                curTexture = points[previous].unk_16;
                width = points[previous].fieldC;
                curAlpha = (points[previous].size * points[previous].alpha) >> 8;
            }
            next.x = points[index].x;
            next.y = points[index].y;
            next.z = points[index].z;
            nextTexture = points[index].unk_16;
            nextWidth = points[index].fieldC;
            nextAlpha = (points[index].size * points[index].alpha) >> 8;
            dx = next.x - cur.x;
            dz = next.z - cur.z;
            if (0.0001f < fabsf(dx) || 0.0001f < fabsf(dz)) {
                scale = 1.0f / sqrtf(dx * dx + dz * dz);
            } else {
                scale = 1.0f;
            }
            tex[0] = config->field46;
            tex[2] = config->field46 + config->field4A;
            if (tex[2] < tex[0]) {
                tex[0] = tex[0] % 1024;
                config->field46 = tex[0];
                tex[2] = config->field46 + config->field4A;
            }
            tex[1] = (tex[0] + tex[2]) >> 1;
            if (arg0->mode == 6) {
                left = 0;
                right = 2;
            } else if (arg0->mode == 7) {
                // Both remaining arms are the same in the ROM: mode 7 is tested at 0x151A033C and each arm sets 2 and 0.
                left = 2;
                right = 0;
            } else {
                left = 2;
                right = 0;
            }
            offsetX = -dz * scale * width;
            offsetZ = dx * scale * width;
            vtx->x = cur.x + offsetX;
            vtx->y = cur.y;
            vtx->z = cur.z + offsetZ;
            vtx->s = curTexture;
            vtx->t = tex[left];
            vtx->r = 0xFF;
            vtx->g = 0xFF;
            vtx->b = 0xFF;
            vtx->a = 0;
            vtx->flags = 0;
            vtx++;
            vtx->x = cur.x;
            vtx->y = cur.y;
            vtx->z = cur.z;
            vtx->s = curTexture;
            vtx->t = tex[1];
            vtx->r = 0xFF;
            vtx->g = 0xFF;
            vtx->b = 0xFF;
            vtx->a = curAlpha;
            vtx->flags = 0;
            vtx++;
            vtx->x = cur.x - offsetX;
            vtx->y = cur.y;
            vtx->z = cur.z - offsetZ;
            vtx->s = curTexture;
            vtx->t = tex[right];
            vtx->r = 0xFF;
            vtx->g = 0xFF;
            vtx->b = 0xFF;
            vtx->a = 0;
            vtx->flags = 0;
            vtx++;
            do {
                offsetX = -dz * scale * nextWidth;
                offsetZ = dx * scale * nextWidth;
                vtx->x = next.x + offsetX;
                vtx->y = next.y;
                vtx->z = next.z + offsetZ;
                vtx->s = nextTexture;
                vtx->t = tex[left];
                vtx->r = 0xFF;
                vtx->g = 0xFF;
                vtx->b = 0xFF;
                vtx->a = 0;
                vtx->flags = 0;
                vtx++;
                vtx->x = next.x;
                vtx->y = next.y;
                vtx->z = next.z;
                vtx->s = nextTexture;
                vtx->t = tex[1];
                vtx->r = 0xFF;
                vtx->g = 0xFF;
                vtx->b = 0xFF;
                vtx->a = nextAlpha;
                vtx->flags = 0;
                vtx++;
                vtx->x = next.x - offsetX;
                vtx->y = next.y;
                vtx->z = next.z - offsetZ;
                vtx->s = nextTexture;
                vtx->t = tex[right];
                vtx->r = 0xFF;
                vtx->g = 0xFF;
                vtx->b = 0xFF;
                vtx->a = 0;
                vtx->flags = 0;
                vtx++;
                gSPVertex(arg1++, vtx - 6, 6, 0);
                gSP1Triangle(arg1++, 0, 3, 4, 0);
                gSP1Triangle(arg1++, 0, 4, 1, 0);
                gSP1Triangle(arg1++, 1, 4, 5, 0);
                gSP1Triangle(arg1++, 1, 5, 2, 0);
                // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test
                // here, so its wording and position are a guess (`!=` and `>` give the same bytes); the form follows sibling
                // func_1519D9F4, which compares its two shades at the same place. Without it curTexture is not kept in $t2
                // through the loop and the diff is 4428.
                if (curTexture < nextTexture) {
                }
                previous = index;
                index--;
                if (index < 0) {
                    index = arg0->capacity - 1;
                }
                if (previous != arg0->tail) {
                    cur = next;
                    next.x = points[index].x;
                    next.y = points[index].y;
                    next.z = points[index].z;
                    dx = next.x - cur.x;
                    dz = next.z - cur.z;
                    // RULE-EXCEPTION: compiler-deleted copy (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM has no
                    // instruction for it, only a skipped temporary before 0x151A07A8 (lh $t8,0x10($v0)); without it 6350.
                    curTexture = nextTexture;
                    nextTexture = points[index].unk_16;
                    nextAlpha = (points[index].size * points[index].alpha) >> 8;
                    if (next.x != cur.x || dz != 0.0f) {
                        scale = 1.0f / sqrtf(dx * dx + dz * dz);
                    } else {
                        scale = 1.0f;
                    }
                    nextWidth = points[index].fieldC;
                }
            } while (previous != arg0->tail);
        }
    }
    return arg1;
}
/* Call context: func_151A0928: unique active project prototype */
void func_151A0928(TimedEffect *);
s32 func_1519F1C8(Game1CC440Node *, u8);

void func_151A084C(TimedEffect *arg0) {
    struct Lookup { Game1CC440Node *node; u8 mode; };
    struct Lookup *lookup;
    Game1CC440NodeData *data;
    struct127 *object;
    u8 done;

    done = 0;
    lookup = (struct Lookup *)(arg0 + 1);
    object = (struct127 *)lookup->node->field18;
    data = &lookup->node->data58;
    if (object->interaction_state == 0) {
        done = 1;
    }
    if (object->unique_id != lookup->node->field1C) {
        done = 1;
    }
    if ((done == 0) && (object->jointMatrices != NULL)) {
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
        arg0->timer = -1;
        arg0->flags |= 1;
    }
}
typedef struct Game1CC440Lookup {
    void *field0;
    u8 field4;
} Game1CC440Lookup;

void func_151A0928(TimedEffect *arg0) {
    Game1CC440Attachments *temp_v0;

    temp_v0 = &(*(Game1CC440AttachmentOwner **)(arg0 + 1))->attachments;
    if (((Game1CC440Lookup *)(arg0 + 1))->field4 == 6) {
        temp_v0->field4 = 0;
        return;
    }
    temp_v0->fieldC = 0;
}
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

void func_151A09B4(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    struct127 *temp_v0;

    temp_v0 = (*(ActorStateEffect **)(arg0 + 1))->actor;
    if ((arg2 == 0) && ((temp_v0 == arg1->subject.actor) ||
        (arg1->unk_04.key == temp_v0->unique_id))) {
        func_151A0928(arg0);
        func_1516972C(arg0);
    }
}
