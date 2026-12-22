#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1E37D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

typedef struct {
    u8 field04;
    u8 pad05[3];
    f32 copiedPosition[3];
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    u8 pad28[8];
    f32 position[3];
    s16 field3C;
    s16 field3E;
    s32 field40;
    u8 field44;
    s8 field45;
    u8 pad46[2];
} Game1E37D0Spawn;

void *func_10022EC0(void *, const void *, u32);
void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);

void func_151B6320(void *arg0, u8 arg1, s32 arg2) {
    typedef struct { s32 words[3]; } Copy3;
    void *result;
    u8 local[0x48];

    *(s8 *)&local[0x45] = 0xA;
    *(f32 *)&local[0x30] = *(f32 *)((u8 *)arg0 + 0x14);
    *(f32 *)&local[0x34] = *(f32 *)((u8 *)arg0 + 0x18);
    *(f32 *)&local[0x38] = *(f32 *)((u8 *)arg0 + 0x1C);
    *(s16 *)&local[0x3C] = 0x12C;
    *(s16 *)&local[0x3E] = 6;
    *(void **)&local[0] = arg0;
    local[4] = *(u8 *)((u8 *)arg0 + 0x3B);
    *(Copy3 *)&local[8] = *(Copy3 *)&local[0x30];
    *(f32 *)&local[0x14] = 0.0f;
    *(f32 *)&local[0x18] = 0.0f;
    *(f32 *)&local[0x20] = -16384.0f;
    *(f32 *)&local[0x1C] = -16384.0f;
    *(f32 *)&local[0x24] = 0.0f;
    *(s32 *)&local[0x40] = 0xD;
    result = func_15147A80(&local[0x30], (void *)0x30, 0x1C, 0xB,
                           0xB, 0xB, 0, 0, 0, arg1, arg2);
    if (result != 0) {
        func_10022EC0(*(void **)((u8 *)result + 0x98), local, 0x2C);
    }
}
typedef struct Game1B6420Record {
    f32 position[3];
    f32 countdown;
    u8 intensity;
    u8 pad11[3];
    f32 texture;
    f32 time;
} Game1B6420Record;

typedef struct Game1B6420Actor {
    u8 pad0[0x10];
    Vec3f position;
    u8 pad1C[2];
    u16 flags;
    u8 pad20[5];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 head;
    s8 tail;
    u8 pad2F[0x25];
    s32 output[3];
    u8 pad60[0x34];
    Game1B6420Record *records;
} Game1B6420Actor;

extern f32 D_800BE9A4;

s32 func_151B6420(Game1B6420Actor *actor) {
    typedef struct { s32 words[3]; } Copy3;
    Game1B6420Record *records;
    Game1B6420Record *record;
    s32 index;
    s32 intensity;
    f32 baseTime;
    f32 diff;

    records = actor->records;
    if (actor->count < 2 && (actor->flags & 8)) {
        return 0;
    }
    index = actor->tail;
    if (index != actor->head) {
        do {
            index--;
            if (index < 0) {
                index = actor->capacity - 1;
            }
            record = &records[index];
            record->countdown -= D_800BE9A4;
            if (record->countdown < 0.0f && index != actor->head) {
                do {
                    actor->head++;
                    if (actor->head == actor->capacity) {
                        actor->head = 0;
                    }
                    actor->count--;
                } while (index != actor->head);
            }
        } while (index != actor->head);
    }
    if (actor->count > 0) {
        index = actor->head;
        baseTime = records[index].time;
        do {
            record = &records[index];
            diff = record->time - baseTime;
            intensity = diff * 0.49400002f;
            if (intensity >= 0x9C) {
                record->intensity = 0x9B;
            } else {
                record->intensity = intensity;
            }
            index++;
            if (index >= actor->capacity) {
                index = 0;
            }
        } while (index != actor->tail);
    }
    if (actor->count > 0) {
        *(Copy3 *)actor->output = *(Copy3 *)records[actor->head].position;
    } else {
        *(f32 *)&actor->output[0] = 0.0f;
        *(f32 *)&actor->output[1] = 0.0f;
        *(f32 *)&actor->output[2] = 0.0f;
    }
    return 1;
}
extern f32 D_800AA474;
extern f32 D_800AA478;
extern f32 D_800BE9A4;

typedef struct Game1E37D0TrailTarget {
    s32 active;
    u8 unk_4[0x10];
    Vec3f position;
    u8 unk_20[0x1B];
    u8 id;
    f32 health;
} Game1E37D0TrailTarget;

typedef struct Game1E37D0TrailState {
    Game1E37D0TrailTarget *target;
    u8 id;
    u8 unk_5[3];
    Vec3f position;
    f32 distance;
    f32 height;
    f32 speed;
    f32 roll;
    f32 yaw;
} Game1E37D0TrailState;

typedef struct Game1E37D0TrailPoint {
    Vec3f position;
    f32 height;
    u8 alpha;
    u8 unk_11[3];
    f32 roll;
    f32 yaw;
} Game1E37D0TrailPoint;

typedef struct Game1E37D0TrailObject {
    u8 unk_0[0x10];
    Vec3f position;
    u8 unk_1C[2];
    u16 flags;
    u8 unk_20[5];
    u8 capacity;
    u8 unk_26[6];
    s8 count;
    s8 tail;
    s8 head;
    u8 unk_2F;
    s8 active;
    u8 unk_31[0x63];
    Game1E37D0TrailPoint *entries;
    Game1E37D0TrailState *state;
} Game1E37D0TrailObject;

s32 func_151B65D4(Game1E37D0TrailObject *arg0) {
    Game1E37D0TrailState *state;
    Game1E37D0TrailPoint *entries;
    Game1E37D0TrailTarget *target;
    Vec3f delta;
    Game1E37D0TrailPoint *entry;
    f32 stepX;
    f32 stepY;
    f32 stepZ;
    Vec3f position;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0x80 that no instruction touches; without this local the spill slots shift up a word (0x151B6718 swc1 $f2,88(sp) becomes 92(sp)), frame 0xb8 either way (score 24)
    f32 offset;
    f32 dist;
    f32 inv;
    f32 height;
    f32 heightStep;
    f32 roll;
    f32 yaw;
    f32 startRoll;

    state = arg0->state;
    entries = arg0->entries;
    target = state->target;
    if (target->active == 0 || target->id != state->id || target->health < 15.0f) {
        arg0->active = 0;
        arg0->flags |= 8;
        return 1;
    }
    arg0->position.x = target->position.x;
    arg0->position.y = target->position.y;
    arg0->position.z = target->position.z;
    delta.x = arg0->position.x - state->position.x;
    delta.y = arg0->position.y - state->position.y;
    delta.z = arg0->position.z - state->position.z;
    dist = func_15143E64(&delta);
    state->distance += dist * D_800AA474 * D_800BE9A4;
    state->speed += dist * D_800AA478;
    if (state->distance > 1.0f) {
        f32 rollDelta;
        f32 rollStep;

        inv = 1.0f / state->distance;
        height = state->height + D_800BE9A4;
        position = state->position;
        startRoll = state->roll;
        roll = startRoll;
        yaw = state->yaw;
        heightStep = -(height * inv);
        stepX = delta.x * inv;
        stepY = delta.y * inv;
        stepZ = delta.z * inv;
        rollDelta = state->speed - startRoll;
        rollStep = rollDelta * inv;
        do {
            entry = &entries[arg0->head];
            entry->position = position;
            entry->alpha = 0x9B;
            entry->roll = roll;
            offset = 13.0f - height;
            entry->height = offset;
            height += heightStep;
            while (entry->roll > 16384.0f) {
                entry->roll -= 32768.0f;
            }
            entry->yaw = yaw;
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
            position.x += stepX;
            position.y += stepY;
            position.z += stepZ;
            roll += rollStep;
            yaw += dist * inv;
            state->distance -= 1.0f;
        } while (state->distance > 1.0f);
        state->position = position;
        state->roll = roll;
        state->yaw = yaw;
        state->height = height;
    }
    return 1;
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void func_151D5D60(void *, s16, s32, void **, u8 *);
s32 func_15144B34(s32);
s32 func_15142E24(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142B7C(Gfx *, s32, s32);
Gfx *func_15142FBC(Gfx *, s32, s32, u8 *);
extern u8 D_80090CD4[];
extern s32 D_800A4AC8[28][2];
extern u32 D_800D2C9C;

Gfx *func_151B6928(Game1B6420Actor *arg0, Gfx *arg1, s16 arg2) {
    Vtx_t *vtx;
    Game1B6420Record *records;
    Vec3f *camera;
    u8 flag;
    Vec3f next;
    Vec3f cur;
    Vec3f toCamera;
    Vec3f delta;
    Vec3f normal;
    s32 index;
    s32 previous;
    f32 lengthSquared;
    f32 scale;
    f32 nextTexture;
    f32 curTexture;
    s32 curAlpha;
    s32 nextAlpha;

    if (arg0->count >= 2) {
        func_151D5D60((u8 *)arg0 + 0x84, arg2, (arg0->capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
        if (vtx != NULL) {
            records = arg0->records;
            camera = (Vec3f *)func_15144B34(arg2);
            flag = 1;
            arg1 = (Gfx *)func_15142E24((s32)arg1, (s32)D_80090CD4, 0, 0, 0, 0, 0x1F, 0, 0, &flag, 3);
            arg1 = func_15142C10(arg1, 0xFF, 0xFF, 0xFF, 0xFF, &flag);
            arg1 = func_1513F4E4(arg1, 0x4E, &flag);
            arg1 = func_15142B7C(arg1, 0x200005, 0x1F0600);
            arg1 = func_15142FBC(arg1, D_800D2C9C | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, D_800A4AC8[3][0] | D_800A4AC8[3][1], &flag);
            if (arg0->flags & 2) {
                index = arg0->tail - 1;
                if (index < 0) {
                    index = arg0->capacity - 1;
                }
                cur = arg0->position;
                curAlpha = 0x80;
                curTexture = 0.0f;
            } else {
                previous = arg0->tail - 1;
                if (previous < 0) {
                    previous = arg0->capacity - 1;
                }
                index = previous - 1;
                if (index < 0) {
                    index = arg0->capacity - 1;
                }
                cur = *(Vec3f *)records[previous].position;
                curAlpha = records[previous].intensity;
                curTexture = records[previous].texture;
            }
            next = *(Vec3f *)records[index].position;
            nextAlpha = records[index].intensity;
            nextTexture = records[index].texture;
            delta.x = cur.x - next.x;
            delta.y = cur.y - next.y;
            delta.z = cur.z - next.z;
            toCamera.x = cur.x - camera->x;
            toCamera.y = cur.y - camera->y;
            toCamera.z = cur.z - camera->z;
            normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
            normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
            normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
            lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
            if (lengthSquared == 0.0f) {
                normal.x = 0.0f;
                normal.y = 0.0f;
                normal.z = 0.0f;
            } else {
                scale = 10.0f / sqrtf(lengthSquared);
                normal.x *= scale;
                normal.y *= scale;
                normal.z *= scale;
            }
            vtx->ob[0] = cur.x + normal.x;
            vtx->ob[1] = cur.y + normal.y;
            vtx->ob[2] = cur.z + normal.z;
            vtx->tc[0] = curTexture;
            vtx->tc[1] = 0;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = curAlpha;
            vtx->flag = 0;
            vtx++;
            vtx->ob[0] = cur.x - normal.x;
            vtx->ob[1] = cur.y - normal.y;
            vtx->ob[2] = cur.z - normal.z;
            vtx->tc[0] = curTexture;
            vtx->tc[1] = 0x7FF;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = curAlpha;
            vtx->flag = 0;
            vtx++;
            do {
                delta.x = cur.x - next.x;
                delta.y = cur.y - next.y;
                delta.z = cur.z - next.z;
                toCamera.x = next.x - camera->x;
                toCamera.y = next.y - camera->y;
                toCamera.z = next.z - camera->z;
                normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
                normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
                normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
                lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
                if (lengthSquared == 0.0f) {
                    normal.x = 0.0f;
                    normal.y = 0.0f;
                    normal.z = 0.0f;
                } else {
                    scale = 10.0f / sqrtf(lengthSquared);
                    normal.x *= scale;
                    normal.y *= scale;
                    normal.z *= scale;
                }
                vtx->ob[0] = next.x + normal.x;
                vtx->ob[1] = next.y + normal.y;
                vtx->ob[2] = next.z + normal.z;
                vtx->tc[0] = nextTexture;
                vtx->tc[1] = 0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = nextAlpha;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = next.x - normal.x;
                vtx->ob[1] = next.y - normal.y;
                vtx->ob[2] = next.z - normal.z;
                vtx->tc[0] = nextTexture;
                vtx->tc[1] = 0x7FF;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = nextAlpha;
                vtx->flag = 0;
                vtx++;
                gSPVertex(arg1++, vtx - 4, 4, 0);
                gSP1Triangle(arg1++, 0, 1, 2, 0);
                gSP1Triangle(arg1++, 1, 3, 2, 0);
                previous = index;
                index--;
                if (index < 0) {
                    index = arg0->capacity - 1;
                }
                if (previous != arg0->head) {
                    cur = next;
                    next = *(Vec3f *)records[index].position;
                    nextAlpha = records[index].intensity;
                    nextTexture = records[index].texture;
                }
            } while (previous != arg0->head);
        }
    }
    return arg1;
}
void func_151B70B4(void *arg0, void *arg1, u8 arg2) {
    void *target;
    s32 current;
    s32 value;

    target = *(void **)((u8 *)arg0 + 0x98);
    current = *(s32 *)target;
    if (arg2 == 0) {
        if (current == *(s32 *)arg1) {
            u16 *flags = (u16 *)((u8 *)arg0 + 0x1E);

            *(s8 *)((u8 *)arg0 + 0x30) = 0;
            *flags |= 8;
        }
    } else if (arg2 == 0x2D) {
        value = *(s32 *)arg1;
        if (value == *(s32 *)target) {
            *(s32 *)target = *(s32 *)((u8 *)arg1 + 4);
            *(u8 *)((u8 *)target + 4) = *(u8 *)((u8 *)arg1 + 9);
            return;
        }
        if (*(s32 *)((u8 *)arg1 + 4) == *(s32 *)target) {
            *(s32 *)target = value;
            *(u8 *)((u8 *)target + 4) = *(u8 *)((u8 *)arg1 + 8);
        }
    }
}
typedef struct Game1E37D0ParticleSpawn {
    s32 code;
    s32 zero4;
    s16 texture;
    s16 lifetime;
    s32 zeroC;
    s32 zero10;
    u8 colors[8];
    u8 alpha;
    u8 kind;
    s16 width;
    s16 height;
    s16 duration;
    f32 scale;
    f32 sizeX;
    f32 sizeY;
    f32 position[3];
    f32 velocity[3];
    f32 acceleration[3];
    f32 zero54;
    u32 flags;
    s32 field5C;
    s8 mode0;
    s8 mode1;
    s8 negative0;
    s8 negative1;
    s8 negative2;
    s8 zero65;
    u8 unk_66;
    u8 pad67[9];
} Game1E37D0ParticleSpawn;

f32 func_150ADA68(void);
extern f32 D_800AA47C;

void func_151B7144(u8 *arg0, u8 arg1, s32 arg2) {
    Game1E37D0ParticleSpawn spawn;
    s32 secondFlag;
    s32 firstFlag;

    spawn.kind = 0x29;
    spawn.texture = 0xE03;
    spawn.code = 0x200005;
    spawn.zero4 = 0;
    spawn.zeroC = 0;
    spawn.zero10 = 0;
    spawn.width = 0x12;
    spawn.height = 0xE;
    if (func_150ADA20() & 1) {
        firstFlag = 0x40;
    } else {
        firstFlag = 0;
    }
    if (func_150ADA20() & 1) {
        secondFlag = 0x80;
    } else {
        secondFlag = 0;
    }
    spawn.flags = secondFlag | 1 | firstFlag | 0x8000 | 0x4000 | 0x800 | 0x400 | 0x200 | 0x10000;
    spawn.mode0 = 3;
    spawn.mode1 = 3;
    spawn.negative0 = -1;
    spawn.negative1 = -1;
    spawn.negative2 = -1;
    spawn.zero65 = 0;
    spawn.duration = 0x28;
    spawn.colors[0] = 0xDD;
    spawn.colors[1] = 0xD3;
    spawn.colors[2] = 0xCD;
    spawn.colors[3] = 0xFF;
    spawn.colors[4] = 0x57;
    spawn.colors[5] = 0x55;
    spawn.colors[6] = 0x5A;
    spawn.alpha = 0xFF;
    spawn.zero54 = 0.0f;
    spawn.scale = D_800AA47C;
    spawn.position[0] = *(f32 *)(arg0 + 0x14);
    spawn.position[1] = *(f32 *)(arg0 + 0x18);
    spawn.position[2] = *(f32 *)(arg0 + 0x1C);
    spawn.velocity[0] = 0.0f;
    spawn.velocity[1] = 0.0f;
    spawn.velocity[2] = 0.0f;
    spawn.colors[7] = (func_150ADA20() % 56U) + 0xC8;
    spawn.lifetime = (func_150ADA20() % 10U) + 0x1E;
    spawn.sizeX = spawn.sizeY = (func_150ADA68() * 50.0f) + 89.0f;
    spawn.acceleration[0] = 0.0f;
    spawn.acceleration[1] = 0.0f;
    spawn.acceleration[2] = 0.0f;
    func_15130280(&spawn, 1, 0, 0, arg1, arg2);
}

typedef struct Game1E37D0RingEntry {
    Vec3f position;
    f32 distance;
    u8 state;
    u8 pad11[3];
} Game1E37D0RingEntry;

typedef struct Game1E37D0RingState {
    u8 *linked;
    u8 *data;
    u8 selector;
} Game1E37D0RingState;

/* A ring state followed by the caller's copied data. */
typedef struct Game1E37D0RingBlock {
    Game1E37D0RingState state;
    u8 unk_C[4];
    u8 data[1];
} Game1E37D0RingBlock;

typedef struct Game1E37D0RingObject {
    u8 pad0[0x10];
    Vec3f position;
    u8 pad1C[9];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 tail;
    s8 head;
    u8 pad2F[0x65];
    Game1E37D0RingEntry *entries;
    Game1E37D0RingState *state;
} Game1E37D0RingObject;

extern s32 D_800BE9E4;
extern s32 (*D_8008FB90[])(Game1E37D0RingObject *, Vec3f *);


typedef struct Game1E37D0RingConfig {
    Vec3f position;
    s16 lifetime, count;
    s32 flags;
    s8 mode, kind;
} Game1E37D0RingConfig;

typedef struct Game1E37D0FourChoices {
    s32 values[4];
} Game1E37D0FourChoices;

extern Vec3f D_800A5480;
extern Game1E37D0FourChoices D_800AA460;
extern f32 D_800AA480;

Game1E37D0RingObject *func_151B7328(void *arg0, u8 arg1, u32 arg2, u8 arg3, s32 arg4) {
    s32 secondFlag;
    Game1E37D0RingConfig config;
    f32 size;
    Game1E37D0RingState initial;
    Game1E37D0RingState *state;
    Game1E37D0ParticleSpawn packet;
    Game1E37D0FourChoices choices;
    Game1E37D0RingObject *result;
    s32 firstFlag;

    initial.linked = 0;
    initial.data = 0;
    initial.selector = arg1;
    config.kind = 0x14;
    config.position = D_800A5480;
    config.lifetime = 0x12C;
    config.count = 0x14;
    config.flags = 0x10;
    config.mode = 2;
    result = func_15147A80(&config, (void *)(arg2 + 0x10), 0x14, 0, 0xE, 0xE,
                           0, 0, 0, arg3, arg4);
    if (result != 0) {
        state = result->state;
        func_10022EC0(state, &initial, 0xC);
        state->data = ((Game1E37D0RingBlock *)state)->data;
        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test
        // here, so its wording and position are a guess (other deleted tests also match) and firstFlag is not set yet.
        // It keeps firstFlag's $v1 busy in this block, so state is reloaded into $a3 at 0x151B73FC-0x151B7404; without
        // it state takes $v1 (score 15).
        if (firstFlag == 0) {
        }
        func_10022EC0(((Game1E37D0RingBlock *)state)->data, arg0, arg2);
        if (D_8008FB90[arg1](result, &result->position) == 0) {
            func_1516972C(result);
            return 0;
        }
        choices = D_800AA460;
        packet.kind = choices.values[func_150ADA20() & 3];
        packet.texture = 0x1303;
        packet.code = 0x200005;
        packet.zero4 = 0;
        packet.lifetime = 0x12C;
        packet.zeroC = 0;
        packet.zero10 = 0;
        packet.colors[0] = 0xFF;
        packet.colors[1] = 0xFF;
        packet.colors[2] = 0xFF;
        packet.colors[3] = 0xFF;
        packet.colors[4] = 0xFF;
        packet.colors[5] = 0xFF;
        packet.colors[6] = 0xFF;
        packet.colors[7] = 0xFF;
        packet.alpha = 0xFF;
        size = func_150ADA68();
        packet.sizeX = packet.sizeY = size * 800.0f + D_800AA480;
        *(Vec3f *)packet.position = config.position;
        *(Vec3f *)packet.velocity = D_800A5480;
        *(Vec3f *)packet.acceleration = D_800A5480;
        packet.width = 1;
        packet.height = 0xFF;
        packet.duration = 1;
        packet.zero54 = 0.0f;
        packet.scale = 1.0f;
        firstFlag = (func_150ADA20() & 1) ? 0x40 : 0;
        secondFlag = (func_150ADA20() & 1) ? 0x80 : 0;
        packet.flags = secondFlag | firstFlag | 0x8000 | 0x4000 | 0x40000;
        packet.mode0 = 6;
        packet.mode1 = 5;
        packet.negative0 = -1;
        packet.negative1 = -1;
        packet.negative2 = -1;
        packet.zero65 = 0;
        packet.field5C = 0;
        packet.unk_66 = 0xFF;
        state->linked = func_15130280(&packet, 1, 0, 0, arg3, arg4);
    }
    return result;
}
typedef struct {
    s32 field_0;
    u8 pad_4[0x10];
    f32 field_14;
    f32 field_18;
    f32 field_1C;
    u8 pad_20[0x1B];
    u8 field_3B;
} Game1E37D0Data;

typedef struct {
    Game1E37D0Data *field_0;
    u8 field_4;
} Game1E37D0Entry;

typedef struct {
    u8 pad_0[4];
    Game1E37D0Entry *field_4;
} Game1E37D0Root;

typedef struct {
    u8 pad_0[0x98];
    Game1E37D0Root *field_98;
} Game1E37D0State;

s32 func_151B7678(void *arg0, f32 *arg1) {
    u8 *container;
    void *temp_v1;
    void *temp_a2;

    container = *(u8 **)((u8 *)arg0 + 0x98);
    temp_v1 = *(void **)(container + 4);
    temp_a2 = *(void **)temp_v1;
    if ((*(s32 *)temp_a2 == 0) || (*(u8 *)((u8 *)temp_v1 + 4) != *(u8 *)((u8 *)temp_a2 + 0x3B))) {
        return 0;
    }
    arg1[0] = *(f32 *)((u8 *)temp_a2 + 0x14);
    arg1[1] = *(f32 *)((u8 *)temp_a2 + 0x18);
    arg1[2] = *(f32 *)((u8 *)temp_a2 + 0x1C);
    return 1;
}
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_150A8050(f32 *, s32, f32, s32);

typedef struct Game1E37D0TransformLocals {
    u8 pad0[4];
    f32 matrix[12];
    f32 translation[3];
    u8 pad40[4];
} Game1E37D0TransformLocals;

s32 func_151B76CC(void *arg0, f32 *arg1) {
    void *entry;
    void *root;
    void *data;
    Game1E37D0TransformLocals local;

    root = *(void **)((u8 *)arg0 + 0x98);
    entry = *(void **)((u8 *)root + 4);
    data = *(void **)entry;
    func_150A8050(local.matrix, *(s32 *)((u8 *)data + 0x20),
                    *(f32 *)((u8 *)data + 0x24), *(s32 *)((u8 *)data + 0x28));
    local.translation[0] = *(f32 *)((u8 *)data + 0x38);
    local.translation[1] = *(f32 *)((u8 *)data + 0x3C);
    local.translation[2] = *(f32 *)((u8 *)data + 0x40);
    local.matrix[0] *= *(f32 *)((u8 *)data + 0x18);
    local.matrix[1] *= *(f32 *)((u8 *)data + 0x18);
    local.matrix[2] *= *(f32 *)((u8 *)data + 0x18);
    local.matrix[4] *= *(f32 *)((u8 *)data + 0x1C);
    local.matrix[5] *= *(f32 *)((u8 *)data + 0x1C);
    local.matrix[6] *= *(f32 *)((u8 *)data + 0x1C);
    local.matrix[8] *= *(f32 *)((u8 *)data + 0x18);
    local.matrix[9] *= *(f32 *)((u8 *)data + 0x18);
    local.matrix[10] *= *(f32 *)((u8 *)data + 0x18);
    func_150A7960(local.matrix, 0.0f, 0.0f, -250.0f, arg1,
                  (f32 *)((u8 *)arg1 + 4), (f32 *)((u8 *)arg1 + 8));
    return 1;
}

s32 func_151B77F4(Game1E37D0RingObject *arg0) {
    Game1E37D0RingState *state;
    Game1E37D0RingEntry *entries;
    Vec3f previous;
    Vec3f delta;
    f32 distance;

    state = arg0->state;
    entries = arg0->entries;
    if (D_800BE9E4 > 0) {
        previous = arg0->position;
        if (D_8008FB90[state->selector](arg0, &arg0->position) == 0) {
            return 0;
        }
        if (state->linked != 0) {
            *(Vec3f *)(state->linked + 0x40) = arg0->position;
        }
        delta.x = arg0->position.x - previous.x;
        delta.y = arg0->position.y - previous.y;
        delta.z = arg0->position.z - previous.z;
        distance = func_15143E64(&delta);
        {
            Game1E37D0RingEntry *entry = &entries[arg0->head];

            entry->position = arg0->position;
            entry->distance = distance;
            entry->state = 0xFF;
        }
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
    return 1;
}

s32 func_151B7998(Game1E37D0RingObject *arg0) {
    Game1E37D0RingEntry *entries;
    f32 total;
    f32 inverse;
    s32 count;

    entries = arg0->entries;
    count = arg0->count;
    if (count >= 2) {
        f32 limit;
        s32 index;
        s32 current;
        Game1E37D0RingEntry *entry;

        total = 0.0f;
        index = arg0->head - 1;
        if (index < 0) index = arg0->capacity - 1;
        if (index != arg0->tail) {
            limit = 1198.0f;
            do {
                current = index;
                index--;
                if (index < 0) index = arg0->capacity - 1;
                entry = &entries[current];
                total += entry->distance;
                if (limit < total) {
                    if (entry->distance != 0) {
                        Game1E37D0RingEntry *previous;
                        f32 ratio;
                        f32 px, py, pz;
                        f32 dx, dy, dz;

                        ratio = (total - limit) / entry->distance;
                        previous = &entries[index];
                        px = previous->position.x; py = previous->position.y; pz = previous->position.z;
                        dx = px - entry->position.x; dy = py - entry->position.y; dz = pz - entry->position.z;
                        previous->position.x = px - dx * ratio;
                        previous->position.y = py - dy * ratio;
                        previous->position.z = pz - dz * ratio;
                        entry->distance *= 1.0f - ratio;
                    }
                    if (index != arg0->tail) {
                        do {
                            arg0->tail++;
                            if (arg0->tail == arg0->capacity) {
                                arg0->tail = 0;
                            }
                            arg0->count--;
                        } while (index != arg0->tail);
                    }
                    total = limit;
                }
            } while (index != arg0->tail);
            count = arg0->count;
        }
        if (total != 0) {
            inverse = 1.0f / total;
        } else {
            inverse = 0.0f;
        }
    }
    if (count >= 2) {
        f32 scale;
        f32 remaining;
        s32 index;

        index = arg0->head;
        remaining = total;
        scale = 255.0f * inverse;
        do {
            Game1E37D0RingEntry *entry;

            index--;
            if (index < 0) index = arg0->capacity - 1;
            entry = &entries[index];
            entry->state = remaining * scale;
            remaining -= entry->distance;
        } while (index != arg0->tail);
    }
    return 1;
}
extern u8 D_80091100[];

Gfx *func_151B7C38(Game1E37D0RingObject *arg0, Gfx *arg1, s16 arg2) {
    Vec3f next;
    Vec3f cur;
    s32 index;
    s32 previous;
    Vec3f *camera;
    Game1E37D0RingEntry *entries;
    Vec3f toCamera;
    Vec3f delta;
    Vec3f normal;
    f32 lengthSquared;
    u8 flag;
    u8 curAlpha;
    u8 nextAlpha;
    Vtx_t *vtx;

    if (arg0->count < 2) {
        return arg1;
    }
    entries = arg0->entries;
    func_151D5D60((u8 *)arg0 + 0x84, arg2, (arg0->capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
    if (vtx == NULL) {
        return arg1;
    }
    camera = (Vec3f *)func_15144B34(arg2);
    flag = 1;
    arg1 = (Gfx *)func_15142E24((s32)arg1, (s32)D_80091100, 0, 0, 0, 0, 0x78, 0, 0, &flag, 3);
    arg1 = func_15142B7C(arg1, 0x200005, 0x1F0600);
    arg1 = func_1513F4E4(arg1, 0x56, &flag);
    arg1 = func_15142FBC(arg1, D_800D2C9C | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, D_800A4AC8[3][0] | D_800A4AC8[3][1], &flag);
    previous = arg0->head - 1;
    if (previous < 0) {
        previous = arg0->capacity - 1;
    }
    index = previous - 1;
    if (index < 0) {
        index = arg0->capacity - 1;
    }
    cur = entries[previous].position;
    curAlpha = entries[previous].state;
    next = entries[index].position;
    nextAlpha = entries[index].state;
    delta.x = cur.x - next.x;
    delta.y = cur.y - next.y;
    delta.z = cur.z - next.z;
    toCamera.x = cur.x - camera->x;
    toCamera.y = cur.y - camera->y;
    toCamera.z = cur.z - camera->z;
    normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
    normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
    normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
    lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
    if (lengthSquared != 0.0f) {
        f32 scale = 29.0f / sqrtf(lengthSquared);

        normal.x *= scale;
        normal.y *= scale;
        normal.z *= scale;
    } else {
        normal.x = 0.0f;
        normal.y = 0.0f;
        normal.z = 0.0f;
    }
    vtx->ob[0] = cur.x + normal.x;
    vtx->ob[1] = cur.y + normal.y;
    vtx->ob[2] = cur.z + normal.z;
    vtx->tc[0] = 5;
    vtx->tc[1] = 0;
    vtx->cn[3] = curAlpha;
    vtx->flag = 0;
    vtx++;
    vtx->ob[0] = cur.x - normal.x;
    vtx->ob[1] = cur.y - normal.y;
    vtx->ob[2] = cur.z - normal.z;
    vtx->tc[0] = 0x1FA4;
    vtx->tc[1] = 0;
    vtx->cn[3] = curAlpha;
    vtx->flag = 0;
    vtx++;
    do {
        delta.x = cur.x - next.x;
        delta.y = cur.y - next.y;
        delta.z = cur.z - next.z;
        toCamera.x = next.x - camera->x;
        toCamera.y = next.y - camera->y;
        toCamera.z = next.z - camera->z;
        normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
        normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
        normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
        lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
        if (lengthSquared != 0.0f) {
            f32 scale = 29.0f / sqrtf(lengthSquared);

            normal.x *= scale;
            normal.y *= scale;
            normal.z *= scale;
        } else {
            normal.x = 0.0f;
            normal.y = 0.0f;
            normal.z = 0.0f;
        }
        vtx->ob[0] = next.x + normal.x;
        vtx->ob[1] = next.y + normal.y;
        vtx->ob[2] = next.z + normal.z;
        vtx->tc[0] = 5;
        vtx->tc[1] = 0;
        vtx->cn[3] = nextAlpha;
        vtx->flag = 0;
        vtx++;
        vtx->ob[0] = next.x - normal.x;
        vtx->ob[1] = next.y - normal.y;
        vtx->ob[2] = next.z - normal.z;
        vtx->tc[0] = 0x1FA4;
        vtx->tc[1] = 0;
        vtx->cn[3] = nextAlpha;
        vtx->flag = 0;
        vtx++;
        gSPVertex(arg1++, vtx - 4, 4, 0);
        gSP2Triangles(arg1++, 0, 1, 2, 0, 1, 3, 2, 0);
        previous = index;
        index--;
        if (index < 0) {
            index = arg0->capacity - 1;
        }
        if (previous != arg0->tail) {
            cur = entries[previous].position;
            next = entries[index].position;
            nextAlpha = entries[index].state;
        }
    } while (previous != arg0->tail);
    return arg1;
}
extern void (*D_8008FB98[])(void *, s32, u8);

void func_151B82CC(void *arg0, s32 arg1, u8 arg2) {
    u8 *state;
    void (*temp_v1)(void *, s32, u8);

    state = *(u8 **)((u8 *)arg0 + 0x98);
    temp_v1 = D_8008FB98[state[8]];
    if (temp_v1 != 0) {
        temp_v1(arg0, arg1, arg2);
    }
}

void func_151B8318(void *arg0, void *arg1, u8 arg2) {
    u8 *state;
    void *temp_v1;
    s32 value;

    state = *(u8 **)((u8 *)arg0 + 0x98);
    temp_v1 = *(void **)(state + 4);
    if (arg2 == 0) {
        value = *(s32 *)arg1;
        if ((value == *(s32 *)temp_v1) ||
            (*(u8 *)((u8 *)temp_v1 + 4) == *(u8 *)((u8 *)arg1 + 4))) {
            func_1516972C(arg0);
        }
    }
}

/*
 * This unit's complete .data section, 0x8008FB90-0x8008FB9C plus end-of-object padding to 0x8008FBA0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 (*D_8008FB90[])(Game1E37D0RingObject *, Vec3f *) = {
    (s32 (*)(Game1E37D0RingObject *, Vec3f *))func_151B7678,
    (s32 (*)(Game1E37D0RingObject *, Vec3f *))func_151B76CC,
};
void (*D_8008FB98[])(void *, s32, u8) = { (void (*)(void *, s32, u8))func_151B8318 };
